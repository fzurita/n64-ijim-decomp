#!/usr/bin/env python3
"""Apply PC-port feature patches onto decomp/src/matching into a staged build dir.

Pure-Python zero-fuzz unified diff applier (no external GNU `patch` needed, works
identically on Linux, macOS, and Windows).

Usage:
  apply_decomp_patches.py --src-dir DECOMP_MATCHING --patch-dir PATCH_DIR \
                          --out-dir BUILD_PATCHED_DIR [--manifest FILE] [--check]
"""
import argparse
import os
import re
import sys

HUNK_RE = re.compile(r"^@@ -(\d+)(?:,(\d+))? \+(\d+)(?:,(\d+))? @@")


def parse_unified_diff(patch_path):
    """Return list of (rel_path, [hunks]) where each hunk is (old_start, old_len, new_start, new_len, lines)."""
    with open(patch_path, "r", encoding="utf-8", newline="") as f:
        raw_lines = f.read().splitlines(keepends=True)

    files = []
    i = 0
    n = len(raw_lines)
    while i < n:
        line = raw_lines[i]
        if line.startswith("--- "):
            if i + 1 >= n or not raw_lines[i + 1].startswith("+++ "):
                raise ValueError(f"{patch_path}:{i + 1}: missing '+++' header after '---'")
            old_hdr = line[4:].split("\t", 1)[0].strip()
            new_hdr = raw_lines[i + 1][4:].split("\t", 1)[0].strip()
            rel = new_hdr[2:] if new_hdr.startswith("b/") else new_hdr
            if rel.startswith("./"):
                rel = rel[2:]
            i += 2
            hunks = []
            while i < n and not raw_lines[i].startswith("--- ") and not raw_lines[i].startswith("diff "):
                m = HUNK_RE.match(raw_lines[i])
                if not m:
                    if raw_lines[i].startswith("\\ No newline"):
                        i += 1
                        continue
                    # Ignore preamble/trailing comments between file blocks
                    if raw_lines[i].startswith("Index:") or raw_lines[i].startswith("==="):
                        i += 1
                        continue
                    raise ValueError(f"{patch_path}:{i + 1}: unexpected line outside hunk: {raw_lines[i]!r}")
                old_start = int(m.group(1))
                old_len = int(m.group(2)) if m.group(2) is not None else 1
                new_start = int(m.group(3))
                new_len = int(m.group(4)) if m.group(4) is not None else 1
                i += 1
                hlines = []
                oc = 0
                nc = 0
                while i < n and (oc < old_len or nc < new_len):
                    hl = raw_lines[i]
                    if hl.startswith(" "):
                        hlines.append((" ", hl[1:]))
                        oc += 1
                        nc += 1
                    elif hl.startswith("-"):
                        hlines.append(("-", hl[1:]))
                        oc += 1
                    elif hl.startswith("+"):
                        hlines.append(("+", hl[1:]))
                        nc += 1
                    elif hl.startswith("\\ No newline"):
                        hlines.append(("\\", hl))
                    elif hl in ("\n", "\r\n"):
                        # Empty context line with stripped leading space
                        hlines.append((" ", hl))
                        oc += 1
                        nc += 1
                    else:
                        raise ValueError(
                            f"{patch_path}:{i + 1}: malformed hunk line for {rel} "
                            f"(expected {old_len}/{new_len}, got {oc}/{nc}): {hl!r}"
                        )
                    i += 1
                if oc != old_len or nc != new_len:
                    raise ValueError(
                        f"{patch_path}: hunk count mismatch in {rel} at -{old_start},{old_len}: "
                        f"counted old={oc}, new={nc}"
                    )
                # Consume optional "\ No newline at end of file" immediately following hunk
                if i < n and raw_lines[i].startswith("\\ No newline"):
                    hlines.append(("\\", raw_lines[i]))
                    i += 1
                hunks.append((old_start, old_len, new_start, new_len, hlines))
            files.append((rel, hunks))
        else:
            i += 1
    return files


def apply_hunks_strict(orig_lines, hunks, rel, patch_name):
    """Apply hunks with zero fuzz. Exact context/removed lines must match."""
    # Allow exact line-offset shift ONLY when a prior patch in the same series
    # shifted line numbers in this file, while still requiring 100% exact
    # context + removed-line equality (zero fuzz!).
    out = list(orig_lines)
    cum_delta = 0

    for h_idx, (old_start, old_len, new_start, new_len, hlines) in enumerate(hunks, 1):
        expected = [txt for tag, txt in hlines if tag in (" ", "-")]
        replacement = [txt for tag, txt in hlines if tag in (" ", "+")]
        # Handle "\ No newline at end of file" trailing newline stripping if present
        for k, (tag, _) in enumerate(hlines):
            if tag == "\\" and k > 0:
                prev_tag = hlines[k - 1][0]
                if prev_tag in (" ", "-") and expected and expected[-1].endswith("\n"):
                    expected[-1] = expected[-1][:-1]
                if prev_tag in (" ", "+") and replacement and replacement[-1].endswith("\n"):
                    replacement[-1] = replacement[-1][:-1]

        base_idx = (old_start - 1 if old_len > 0 else old_start) + cum_delta

        def matches_at(idx):
            if idx < 0 or idx + len(expected) > len(out):
                return False
            return out[idx : idx + len(expected)] == expected

        match_idx = None
        if matches_at(base_idx):
            match_idx = base_idx
        else:
            # Search outward for an exact zero-fuzz match (handles shifts from an earlier patch)
            max_dist = len(out)
            for d in range(1, max_dist + 1):
                if matches_at(base_idx + d):
                    match_idx = base_idx + d
                    break
                if matches_at(base_idx - d):
                    match_idx = base_idx - d
                    break

        if match_idx is None:
            ctx_preview = "".join(expected[:4]).rstrip("\n")
            raise RuntimeError(
                f"FAILED to apply {patch_name} hunk #{h_idx} to {rel} "
                f"(expected near line {old_start}, zero fuzz):\n  {ctx_preview}"
            )

        out[match_idx : match_idx + len(expected)] = replacement
        cum_delta += len(replacement) - len(expected)

    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--src-dir", required=True)
    ap.add_argument("--patch-dir", required=True)
    ap.add_argument("--out-dir", required=True)
    ap.add_argument("--manifest", default=None)
    ap.add_argument("--check", action="store_true")
    args = ap.parse_args()

    patch_files = sorted(
        os.path.join(args.patch_dir, fn)
        for fn in os.listdir(args.patch_dir)
        if fn.endswith(".patch")
    ) if os.path.isdir(args.patch_dir) else []

    # Cache working lines per rel_path so multiple patches compose cleanly
    buffers = {}
    for pf in patch_files:
        pname = os.path.basename(pf)
        for rel, hunks in parse_unified_diff(pf):
            if rel not in buffers:
                src_path = os.path.join(args.src_dir, rel)
                if not os.path.isfile(src_path):
                    raise FileNotFoundError(f"{pname}: source file not found: {src_path}")
                with open(src_path, "r", encoding="utf-8", newline="") as f:
                    buffers[rel] = f.read().splitlines(keepends=True)
            buffers[rel] = apply_hunks_strict(buffers[rel], hunks, rel, pname)

    touched = sorted(buffers.keys())
    if args.check:
        print(f"OK: {len(patch_files)} patches applied cleanly (zero fuzz) to {len(touched)} files")
        return 0

    os.makedirs(args.out_dir, exist_ok=True)
    written = 0
    for rel in touched:
        dst = os.path.join(args.out_dir, rel)
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        new_content = "".join(buffers[rel]).encode("utf-8")
        if os.path.isfile(dst):
            with open(dst, "rb") as f:
                if f.read() == new_content:
                    continue
        with open(dst, "wb") as f:
            f.write(new_content)
        written += 1

    # Remove stale staged files no longer referenced by any patch
    touched_set = set(touched)
    for dp, _, fns in os.walk(args.out_dir):
        for fn in fns:
            if not fn.endswith((".c", ".h")):
                continue
            full = os.path.join(dp, fn)
            rel = os.path.relpath(full, args.out_dir).replace("\\", "/")
            if rel not in touched_set:
                os.remove(full)

    if args.manifest:
        manifest_content = ("\n".join(touched) + ("\n" if touched else "")).encode("utf-8")
        need_write = True
        if os.path.isfile(args.manifest):
            with open(args.manifest, "rb") as f:
                if f.read() == manifest_content:
                    need_write = False
        if need_write:
            with open(args.manifest, "wb") as f:
                f.write(manifest_content)

    print(
        f"[decomp-patches] {len(patch_files)} patches -> {len(touched)} staged files "
        f"({written} updated)"
    )
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except Exception as e:
        print(f"ERROR: {e}", file=sys.stderr)
        sys.exit(1)
