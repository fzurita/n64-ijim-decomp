#!/usr/bin/env python3
"""gen_data_layout.py — generate compiler-verified typed endianness spans
for static ELF .main.data and .ovl.data (pc_port/src/loader/pc_data_layout_table.c).

Replaces pc_loader.c's blind PC_SWAP_BE32 + printable_str() guessing +
33-entry hardcoded apply_known_short_strings() table with an exact,
deterministic run-length-encoded layout table built from:
  1. GCC DWARF (-g) field layouts of all structs in rom_match/rom_build/include/*.h
     and libultra (OSViMode, __OSViContext, OSDevMgr).
  2. All C `extern` type declarations across the 252 unified TUs + headers.
  3. All C call-site string references (symbols passed directly to sprintf,
     res_load_by_name, drive_mount_load, inflateInit_, engine_task_alloc_thunk,
     etc.) and pointer-table targets into .ovl.data/.main.data string pools.
  4. All string literals in compiled matching C TUs matched against their own
     .rodata chunks in ijim_game.map / ijim_game.elf.
  5. All `.byte` directives in main_data_*.s and ovl_data_*.s.
  6. Explicit RSP microcode DMEM data blobs (width=4 for RT64 GBI hash parity).

Each byte of .main.data (33,840 B) and .ovl.data (40,112 B) gets an exact
element width in {1, 2, 4, 8}:
  1 = raw bytes / strings / u8 / s8 / char (copied verbatim, zero swap)
  2 = u16 / s16 (bswap16 every 2 bytes — NO BE32 pair-swap!)
  4 = u32 / s32 / f32 / pointers / fnptrs (bswap32 every 4 bytes)
  8 = u64 / s64 / f64 / double (bswap64 every 8 bytes)
"""
import argparse
import glob
import os
import re
import struct
import subprocess
import sys
import tempfile


def read_elf32_sections(elf_path):
    data = open(elf_path, "rb").read()
    assert data[:6] == b"\x7fELF\x01\x02", f"{elf_path}: not ELF32-BE"
    shoff = struct.unpack_from(">I", data, 32)[0]
    shentsize, shnum, shstrndx = struct.unpack_from(">HHH", data, 46)
    shstr_off = struct.unpack_from(">I", data, shoff + shstrndx * shentsize + 16)[0]
    secs = {}
    text_secs = {}
    symtab_raw = None
    strtab_raw = None
    for i in range(shnum):
        off = shoff + i * shentsize
        name_off, stype, flags, addr, foff, size = struct.unpack_from(">IIIIII", data, off)
        end = data.find(b"\x00", shstr_off + name_off)
        name = data[shstr_off + name_off:end].decode("ascii", "ignore")
        if name in (".main.data", ".ovl.data"):
            secs[name] = (addr, size, data[foff:foff + size])
        elif name in (".main.text", ".ovl.text"):
            text_secs[name] = (addr, size, data[foff:foff + size])
        elif stype == 2:  # SHT_SYMTAB
            symtab_raw = data[foff:foff + size]
            link = struct.unpack_from(">I", data, off + 24)[0]
            loff = shoff + link * shentsize
            _, _, _, _, lfoff, lsize = struct.unpack_from(">IIIIII", data, loff)
            strtab_raw = data[lfoff:lfoff + lsize]
    # Collect all guest function entry VAs from ELF symtab (STT_FUNC or text symbols)
    fn_vas = set()
    if symtab_raw and strtab_raw:
        text_ranges = [(a, a + s) for a, s, _ in text_secs.values()]
        for off in range(0, len(symtab_raw), 16):
            st_name, st_value, st_size, st_info, st_other, st_shndx = struct.unpack_from(">IIIBBH", symtab_raw, off)
            st_type = st_info & 0xF
            if st_value == 0:
                continue
            if st_type == 2 or any(lo <= st_value < hi for lo, hi in text_ranges):
                if st_type in (0, 2) and (st_value & 3) == 0:
                    nm_end = strtab_raw.find(b"\x00", st_name)
                    nm = strtab_raw[st_name:nm_end].decode("ascii", "ignore")
                    if nm and not nm.startswith("$") and not nm.startswith("."):
                        fn_vas.add(st_value)
    return secs, text_secs, fn_vas


def scan_mips_data_accesses(text_secs, data_secs):
    """Lightweight pure-Python MIPS32 lui+load/store decoder over .main.text and
    .ovl.text to collect exact static data VAs referenced by lwc1/swc1 (f32),
    ldc1/sdc1 (f64), and lb/lbu/sb (byte-only .rodata)."""
    data_ranges = [(base, base + sz) for base, sz, _ in data_secs.values()]
    def in_data(va):
        return any(lo <= va < hi for lo, hi in data_ranges)

    lwc1_vas = set()
    ldc1_vas = set()
    byte_vas = set()
    nonbyte_vas = set()

    # Load/store opcodes:
    # 0x20 lb, 0x24 lbu, 0x28 sb
    # 0x21 lh, 0x25 lhu, 0x29 sh
    # 0x23 lw, 0x2b sw, 0x22 lwl, 0x26 lwr, 0x2a swl, 0x2e swr
    # 0x31 lwc1, 0x39 swc1
    # 0x35 ldc1, 0x3d sdc1, 0x37 ld, 0x3f sd
    for _, (tbase, tsz, traw) in text_secs.items():
        lui_val = [None] * 32
        for off in range(0, tsz, 4):
            w = struct.unpack_from(">I", traw, off)[0]
            op = (w >> 26) & 0x3F
            rs = (w >> 21) & 0x1F
            rt = (w >> 16) & 0x1F
            imm_u = w & 0xFFFF
            imm_s = imm_u - 0x10000 if (imm_u & 0x8000) else imm_u

            if op == 0x0F:  # lui rt, imm
                lui_val[rt] = imm_u << 16
                continue
            if op in (0x20, 0x24, 0x28, 0x21, 0x25, 0x29, 0x23, 0x2B,
                      0x22, 0x26, 0x2A, 0x2E, 0x31, 0x39, 0x35, 0x3D, 0x37, 0x3F):
                base_hi = lui_val[rs]
                if base_hi is not None:
                    va = (base_hi + imm_s) & 0xFFFFFFFF
                    if in_data(va):
                        if op in (0x31, 0x39):
                            lwc1_vas.add(va)
                            nonbyte_vas.add(va)
                        elif op in (0x35, 0x3D):
                            ldc1_vas.add(va)
                            nonbyte_vas.add(va)
                            nonbyte_vas.add(va + 4)
                        elif op in (0x20, 0x24, 0x28):
                            byte_vas.add(va)
                        else:
                            nonbyte_vas.add(va)
                # Clobber destination GPR on integer loads
                if op in (0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x37):
                    lui_val[rt] = None
                continue
            # Clear lui tracking on branches, jumps, or writes to a register
            if op in (0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
                      0x14, 0x15, 0x16, 0x17):
                lui_val = [None] * 32
            elif op == 0x00:
                func = w & 0x3F
                if func in (0x08, 0x09):  # jr / jalr
                    lui_val = [None] * 32
                else:
                    rd = (w >> 11) & 0x1F
                    if rd:
                        lui_val[rd] = None
            elif op in (0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E):
                if rt:
                    lui_val[rt] = None
            lui_val[0] = None

    return lwc1_vas, ldc1_vas, byte_vas - nonbyte_vas


def extract_dwarf_structs(inc_dir):
    """Compile each rom_match header + libultra VI/DevMgr types with
    GCC -g -gdwarf-4 -fno-eliminate-unused-debug-types and parse DWARF DIEs
    into {type_name: (sizeof, [width_per_byte])}."""
    headers = [
        "f5_shared_types.h", "f5_main_types.h",
        "f5_ovl_types.h", "f5_ovl_ui_types.h", "f5_ovl_rs3d_types.h",
        "f5_ovl_gs_types.h", "f5jpeg_types.h", "musyx_types.h",
        "sith_types.h", "sith_world_types.h", "sith_ai_types.h",
        "cluster_structs.h",
    ]
    libultra_c = """
#include "types.h"
typedef struct {
    u32 ctrl, width, burst, vSync, hSync, leap, hStart, xScale, vCurrent;
} OSViCommonRegs;
typedef struct {
    u32 origin, yScale, vStart, vBurst, vIntr;
} OSViFieldRegs;
typedef struct {
    u8 type;
    OSViCommonRegs comRegs;
    OSViFieldRegs fldRegs[2];
} OSViMode;
typedef struct {
    u16 state;
    u16 retraceCount;
    u32 framep;
    u32 modep;
    u32 control;
    u32 msgq;
    u32 msg;
    u32 x_factor;
    u16 x_offset;
    u16 x_pad;
    u32 x_scale;
    u32 y_factor;
    u16 y_offset;
    u16 y_pad;
    u32 y_scale;
} __OSViContext;
typedef struct {
    s32 active;
    u32 thread, cmdQueue, evtQueue, acsQueue, dma, edma;
} OSDevMgr;
OSViMode _u0; __OSViContext _u1; OSDevMgr _u2;
"""
    units = [
        (h, f'#include "types.h"\n#include "{h}"\nint _dummy;\n')
        for h in headers
    ] + [("libultra_vi", libultra_c)]

    layouts = {}
    die_re = re.compile(r"^\s*<(\d+)><([0-9a-f]+)>:\s+Abbrev Number:\s+\d+\s+\((DW_TAG_\w+)\)")
    attr_re = re.compile(r"^\s*<[0-9a-f]+>\s+(DW_AT_\w+)\s*:\s*(.*)$")

    with tempfile.TemporaryDirectory() as td:
        for tag_name, src in units:
            cpath = os.path.join(td, tag_name.replace(".", "_") + ".c")
            opath = cpath + ".o"
            open(cpath, "w").write(src)
            subprocess.run(
                ["gcc", "-m64", "-std=gnu89", "-g", "-gdwarf-4",
                 "-fno-eliminate-unused-debug-types", "-w",
                 f"-I{inc_dir}", "-c", cpath, "-o", opath],
                capture_output=True, text=True, check=True,
            )
            dump = subprocess.run(
                ["readelf", "--debug-dump=info", opath],
                capture_output=True, text=True, check=True,
            ).stdout

            dies = {}
            children = {}
            stack = []
            cur = None
            for line in dump.splitlines():
                m = die_re.match(line)
                if m:
                    lvl = int(m.group(1))
                    off = int(m.group(2), 16)
                    tag = m.group(3)
                    cur = {"tag": tag, "off": off, "lvl": lvl}
                    dies[off] = cur
                    while stack and stack[-1][0] >= lvl:
                        stack.pop()
                    if stack:
                        children.setdefault(stack[-1][1], []).append(off)
                    stack.append((lvl, off))
                    continue
                if cur is not None:
                    am = attr_re.match(line)
                    if am:
                        cur[am.group(1)] = am.group(2).strip()

            def ref_off(val):
                m = re.search(r"<0x([0-9a-f]+)>", val or "")
                return int(m.group(1), 16) if m else None

            def name_of(d):
                v = d.get("DW_AT_name", "")
                if ":" in v:
                    v = v.split(":")[-1].strip()
                return v

            def int_of(v):
                if v is None:
                    return 0
                m = re.search(r"(-?(?:0x[0-9a-fA-F]+|\d+))", v)
                return int(m.group(1), 0) if m else 0

            def layout_of(toff):
                d = dies.get(toff)
                if not d:
                    return (0, [])
                tag = d["tag"]
                if tag in ("DW_TAG_typedef", "DW_TAG_const_type", "DW_TAG_volatile_type"):
                    sub = ref_off(d.get("DW_AT_type"))
                    return layout_of(sub) if sub else (0, [])
                if tag == "DW_TAG_base_type":
                    sz = int_of(d.get("DW_AT_byte_size"))
                    w = sz if sz in (1, 2, 4, 8) else 1
                    return (sz, [w] * sz)
                if tag == "DW_TAG_pointer_type":
                    return (4, [4] * 4)
                if tag == "DW_TAG_enumeration_type":
                    sz = int_of(d.get("DW_AT_byte_size")) or 4
                    return (sz, [sz if sz in (1, 2, 4, 8) else 4] * sz)
                if tag == "DW_TAG_array_type":
                    sub = ref_off(d.get("DW_AT_type"))
                    esz, ew = layout_of(sub)
                    cnt = 1
                    for ch_off in children.get(toff, []):
                        ch = dies[ch_off]
                        if ch["tag"] == "DW_TAG_subrange_type" and "DW_AT_upper_bound" in ch:
                            cnt *= (int_of(ch["DW_AT_upper_bound"]) + 1)
                    return (esz * cnt, ew * cnt)
                if tag == "DW_TAG_structure_type":
                    sz = int_of(d.get("DW_AT_byte_size"))
                    arr = [1] * sz
                    for ch_off in children.get(toff, []):
                        ch = dies[ch_off]
                        if ch["tag"] != "DW_TAG_member":
                            continue
                        moff = int_of(ch.get("DW_AT_data_member_location"))
                        mtype = ref_off(ch.get("DW_AT_type"))
                        msz, mw = layout_of(mtype)
                        for k in range(min(msz, sz - moff)):
                            arr[moff + k] = mw[k]
                    return (sz, arr)
                if tag == "DW_TAG_union_type":
                    sz = int_of(d.get("DW_AT_byte_size"))
                    best_w = None
                    best_score = -1
                    for ch_off in children.get(toff, []):
                        ch = dies[ch_off]
                        if ch["tag"] != "DW_TAG_member":
                            continue
                        mtype = ref_off(ch.get("DW_AT_type"))
                        msz, mw = layout_of(mtype)
                        is_struct = dies.get(mtype, {}).get("tag") == "DW_TAG_structure_type"
                        score = (100 if is_struct else 0) + sum(1 for x in mw if x < 4)
                        if score > best_score and msz == sz:
                            best_score = score
                            best_w = mw
                    if best_w is not None:
                        return (sz, best_w)
                    return (sz, [4] * sz if sz % 4 == 0 else [1] * sz)
                return (0, [])

            def resolves_to_aggregate(toff):
                seen = set()
                while toff and toff not in seen:
                    seen.add(toff)
                    d = dies.get(toff)
                    if not d:
                        return False
                    tag = d["tag"]
                    if tag in ("DW_TAG_structure_type", "DW_TAG_union_type"):
                        return True
                    if tag in ("DW_TAG_typedef", "DW_TAG_const_type", "DW_TAG_volatile_type"):
                        toff = ref_off(d.get("DW_AT_type"))
                        continue
                    return False
                return False

            for off, d in dies.items():
                if d["tag"] in ("DW_TAG_typedef", "DW_TAG_structure_type", "DW_TAG_union_type"):
                    if not resolves_to_aggregate(off):
                        continue
                    nm = name_of(d)
                    if nm and nm not in layouts:
                        sz, w = layout_of(off)
                        if sz > 0:
                            layouts[nm] = (sz, w)
    return layouts


def parse_map_chunks(map_path):
    txt = open(map_path).read()
    chunks = []
    for sec in (".main.data", ".ovl.data"):
        idx = txt.find(f"\n{sec} ")
        if idx < 0:
            continue
        end = txt.find("\n.", idx + 10)
        blk = txt[idx:end]
        for l in blk.splitlines():
            mm = re.match(r"^\s+(\.[a-zA-Z0-9_.$]+)\s+0x([0-9a-f]+)\s+0x([0-9a-f]+)\s+(build/\S+)", l)
            if mm:
                sn, va, sz, obj = mm.group(1), int(mm.group(2), 16), int(mm.group(3), 16), mm.group(4)
                chunks.append((sec, va, sz, sn, obj))
    return chunks


def extract_c_string_literals(c_path):
    """Extract raw byte values of all C string literals in a matching .c file."""
    txt = open(c_path, errors="ignore").read()
    # Strip comments
    txt = re.sub(r"/\*.*?\*/", "", txt, flags=re.S)
    txt = re.sub(r"//.*", "", txt)
    out = set()
    # Match adjacent string literals
    for m in re.finditer(r'(?:"(?:\\.|[^"\\])*"\s*)+', txt):
        raw = m.group(0)
        parts = re.findall(r'"((?:\\.|[^"\\])*)"', raw)
        joined = "".join(parts)
        try:
            b = joined.encode("latin1").decode("unicode_escape").encode("latin1") + b"\x00"
            if len(b) >= 2:
                out.add(b)
        except Exception:
            pass
    return out


def main():
    here = os.path.dirname(os.path.abspath(__file__))
    rb = os.path.normpath(os.path.join(here, "../../decomp"))
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--elf", default=os.path.join(rb, "build/ijim_game.elf"))
    ap.add_argument("--map", default=os.path.join(rb, "build/ijim_game.map"))
    ap.add_argument("--out", default=os.path.normpath(os.path.join(
        here, "../src/loader/pc_data_layout_table.c")))
    a = ap.parse_args()

    secs, text_secs, fn_vas = read_elf32_sections(a.elf)
    lwc1_vas, ldc1_vas, rodata_byte_only_vas = scan_mips_data_accesses(text_secs, secs)
    layouts = extract_dwarf_structs(os.path.join(rb, "include"))
    print(f"gen_data_layout: extracted {len(layouts)} DWARF struct layouts "
          f"(elf: fn_vas={len(fn_vas)} lwc1={len(lwc1_vas)} ldc1={len(ldc1_vas)})", file=sys.stderr)

    # Initialize per-byte width maps (default 4 = 32-bit BE word)
    wmap = {}
    for sec, (base, sz, raw) in secs.items():
        wmap[sec] = bytearray([4] * sz)

    def sec_of(va):
        for sec, (base, sz, _) in secs.items():
            if base <= va < base + sz:
                return sec, base, sz
        return None, 0, 0

    def stamp(va, widths):
        sec, base, sz = sec_of(va)
        if not sec:
            return
        off = va - base
        wm = wmap[sec]
        for k, w in enumerate(widths):
            if 0 <= off + k < sz:
                wm[off + k] = w

    def stamp_const(va, length, width):
        stamp(va, [width] * length)

    # 1. Gather all ELF data symbols and their sorted addresses per section
    elf_nm = subprocess.run(["nm", "-n", a.elf], capture_output=True, text=True, check=True).stdout
    sym_to_va = {}
    sec_sym_addrs = {s: set() for s in secs}
    for l in elf_nm.splitlines():
        p = l.split()
        if len(p) == 3 and p[1] in ("D", "d", "R", "r", "A"):
            va = int(p[0], 16)
            nm = p[2]
            sec, base, sz = sec_of(va)
            if sec:
                sym_to_va[nm] = va
                if not nm.startswith("__sn64"):
                    sec_sym_addrs[sec].add(va)

    sorted_addrs = {s: sorted(v) for s, v in sec_sym_addrs.items()}

    chunks = parse_map_chunks(a.map)
    def chunk_end_of(va):
        for _, cva, csz, _, _ in chunks:
            if cva <= va < cva + csz:
                return cva + csz
        sec, base, sz = sec_of(va)
        return base + sz if sec else va

    def span_until_next_sym(va):
        sec, base, sz = sec_of(va)
        if not sec:
            return 0
        arr = sorted_addrs[sec]
        import bisect
        idx = bisect.bisect_right(arr, va)
        nxt = arr[idx] if idx < len(arr) else base + sz
        nxt = min(nxt, chunk_end_of(va))
        return max(0, nxt - va)

    # 2. Parse all C extern declarations across src/**/*.c and include/*.h
    c_decls = {}
    decl_re = re.compile(
        r"^\s*extern\s+(?:(?:const|volatile)\s+)*([^;()\[\]]+?)\s+([A-Za-z_]\w*)\s*((?:\[[^\]]*\])*)\s*;",
        re.M,
    )
    all_c = sorted(glob.glob(os.path.join(rb, "src/**/*.c"), recursive=True))
    all_h = sorted(glob.glob(os.path.join(rb, "include/*.h")))
    for f in all_c + all_h:
        txt = open(f, errors="ignore").read()
        for m in decl_re.finditer(txt):
            nm = m.group(2)
            if nm in sym_to_va:
                ty = re.sub(r"\s+", " ", m.group(1).strip())
                arr = m.group(3) or ""
                c_decls.setdefault(nm, set()).add((ty, arr))

    def parse_array_count(arr_str):
        """Parse single or multi-dimensional array dims like '[3][2]' or '[][9]'.
        Returns positive total element count, -1 if leading dim is unsized, or None."""
        if not arr_str:
            return None
        dims = re.findall(r"\[([^\]]*)\]", arr_str)
        if not dims:
            return None
        prod = 1
        for d in dims:
            d = d.strip()
            if not d:
                return -1
            if not re.match(r"^(?:\d+|0x[0-9a-fA-F]+)$", d):
                return -1
            prod *= int(d, 0)
        return prod

    def clean_type_name(ty):
        return re.sub(r"^(?:(?:struct|union|const|volatile)\s+)+", "", ty).strip()

    # Also detect string-argument call sites in C!
    str_funcs = (
        "sprintf|fmt_snprintf|res_load_by_name|dir_tree_find_entry_by_name|"
        "drive_mount_load|drive_ring_post_open|engine_task_alloc_thunk|"
        "inflateInit_|inflateInit2_|strcmp|strncmp|strchr|str_char_search|"
        "strlen|get_string_length|strcpy|strncpy|strcat|tex_desc_severed_caller3|"
        "font_loader|jpeg_open|title_ctx_field_store|string_compare_max_len_bound|"
        "drive_entry_stored_size|drive_formatted_entry_size_lookup|"
        "pak_staging_block_reset|rs3d_name_hash_lookup"
    )
    str_call_re = re.compile(r"\b(?:" + str_funcs + r")\s*\(([^;\n]{1,220})\)")
    str_syms = set()
    for f in all_c:
        txt = open(f, errors="ignore").read()
        for m in str_call_re.finditer(txt):
            args = m.group(1)
            for idm in re.finditer(r"&?\s*\b([A-Za-z_]\w*)\b", args):
                nm = idm.group(1)
                if nm in sym_to_va:
                    # Only if raw bytes at sym look like a valid NUL-terminated ASCII string
                    va = sym_to_va[nm]
                    sec, base, sz = sec_of(va)
                    raw = secs[sec][2]
                    off = va - base
                    # Check printable ASCII terminated by NUL
                    j = 0
                    while off + j < sz and 0x20 <= raw[off + j] < 0x7f and j < 128:
                        j += 1
                    if j >= 1 and off + j < sz and raw[off + j] == 0:
                        str_syms.add(nm)

    # 2b. Apply raw `.byte` directives in main_data_*.s and ovl_data_*.s BEFORE
    #     authoritative C/DWARF types (since splitter `.byte` padding can cover
    #     2B-aligned fields inside typed structs like ModeCfg or __OSViContext).
    sdata_files = sorted(glob.glob(os.path.join(rb, "extracted/data/*/*_data_*.s")))
    if not sdata_files:
        sdata_files = sorted(glob.glob(os.path.join(rb, "src/*/*_data_*.s")))
    for f in sdata_files:
        lines = open(f).readlines()
        m0 = re.search(r"\(0x([0-9a-f]+)\.\.", lines[0])
        if not m0:
            continue
        cur = int(m0.group(1), 16)
        for l in lines:
            if re.match(r"^\s*\.(?:word|4byte)\b", l):
                cur += 4 * (l.count(",") + 1)
            elif re.match(r"^\s*\.byte\b", l):
                nb = l.count(",") + 1
                stamp_const(cur, nb, 1)
                cur += nb

    # 3. Apply primitive and struct C declarations (structs beat generic u8/s32!)
    PRIM_W = {
        "u8": 1, "s8": 1, "char": 1, "unsigned char": 1, "signed char": 1, "undefined1": 1, "byte": 1,
        "u16": 2, "s16": 2, "short": 2, "unsigned short": 2, "signed short": 2, "undefined2": 2, "ushort": 2,
        "u32": 4, "s32": 4, "int": 4, "uint": 4, "uInt": 4, "unsigned int": 4, "f32": 4, "float": 4,
        "undefined4": 4, "F5Ptr32": 4, "F5Ptr32B": 4, "F5S32Long": 4, "OSIntMask": 4,
        "u64": 8, "s64": 8, "f64": 8, "double": 8, "long long": 8, "unsigned long long": 8, "OSTime": 8,
    }

    # Track all VAs declared as f32/float/f64/double so fnptr fixup never touches them
    float_declared_vas = set()

    # Pass 3a: primitive declarations (u8/char/u16/u64/f64)
    for nm, decls in sorted(c_decls.items(), key=lambda x: sym_to_va[x[0]]):
        va = sym_to_va[nm]
        # Track declared float spans (e.g. stream_track_table_float_table_second[13])
        for ty, arr in decls:
            tclean = clean_type_name(ty)
            if tclean in ("f32", "float", "f64", "double"):
                fw = 8 if tclean in ("f64", "double") else 4
                cnt = parse_array_count(arr)
                if cnt is None:
                    flen = fw
                elif cnt > 0:
                    flen = cnt * fw
                else:
                    flen = max(fw, (span_until_next_sym(va) // fw) * fw)
                for off_f in range(0, flen, 4):
                    float_declared_vas.add(va + off_f)
        # Skip if this symbol also has a richer struct declaration
        has_struct = any(clean_type_name(ty) in layouts for ty, _ in decls)
        if has_struct:
            continue
        best_w = None
        best_cnt = None
        for ty, arr in decls:
            tclean = clean_type_name(ty)
            if tclean in PRIM_W and PRIM_W[tclean] != 4:
                w = PRIM_W[tclean]
                cnt = parse_array_count(arr)
                if best_w is None or (w in (2, 8) and best_w == 1):
                    best_w = w
                    best_cnt = cnt
        if best_w is not None:
            if best_cnt is None:
                length = best_w
            elif best_cnt > 0:
                length = best_cnt * best_w
            else:
                # Unsized array `T sym[]`: span up to next symbol (aligned down to width)
                length = (span_until_next_sym(va) // best_w) * best_w
                if length == 0:
                    length = best_w
            stamp_const(va, length, best_w)

    # Pass 3b: DWARF struct declarations (exact field-by-field widths!)
    # Override table for symbols with multiple struct aliases or known array counts
    STRUCT_OVERRIDES = [
        # (va, struct_name, count_or_None_for_next_sym_span)
        (0x40045890, "ModeCfg", 1),                # canvas_display_mode_cfg_block (ModeCfg 0x48 B)
        (0x400458d8, "F5ColorRGBA", 5),            # 5 RGBA colors @ 400458d8..400458ec
        (0x40047a20, "__OSViContext", 2),          # vi[2] (0x30 B each -> 0x40047a20..0x40047a80)
        (0x40047ab0, "OSViMode", 17),              # osViMode{Mpal,Ntsc,Pal}Lan1 + vi_display_mode_tables (0x40047ab0..0x40048000)
        (0x40048000, "OSViMode", 28),              # NTSC[14] + PAL[14] mode tables (0x40048000..0x400488c0)
        (0x40048970, "SectorGlowAnimRow", 17),     # 0x40048970..0x40048ac4 (17 x 20 B)
        (0x40048ac4, "Rs3dModeDesc", 17),          # 0x40048ac4..0x40048c5c (17 x 24 B)
        (0x40048c5c, "Rs3dDimPair", 9),            # 0x40048c5c..0x40048c80 (9 x 4 B)
        (0x40048cb0, "LevelFogPreset", 17),        # 0x40048cb0..0x40048d7c (17 x 12 B)
        (0x40048de0, "Rs3dKeyPair", 144),          # 0x40048de0..0x40048f00 (144 x 2 B)
        (0x40048f00, "SithCogStateFlags", 18),     # 0x40048f00..0x40048f24 (18 x 2 B)
        (0x40048f24, "PanelItemDef", 134),         # 0x40048f24..0x4004956c (134 x 12 B)
        (0x40049698, "Rs3dOptionsToggleEntry", 4), # 0x40049698..0x400496b0 (4 x 6 B)
        (0x400497a4, "Rs3dMuzzleQuadPlaceCfg", 25),# 0x400497a4..0x40049a60 (25 x 28 B)
        (0x4004c100, "FrontendCanvasModeEntry", 10),# 0x4004c100..0x4004c218 (10 x 28 B)
        (0x4004c320, "TblSlotEntry", 3),           # 0x4004c320..0x4004c332 (3 x 6 B)
        (0x4004c6f0, "MenuRowDesc", 14),           # 0x4004c6f0..0x4004c760 (14 x 8 B)
        (0x4004cb40, "SceneBundleGradTableEntry", 17), # 0x4004cb40..0x4004cbc8 (17 x 8 B)
    ]

    for nm, decls in sorted(c_decls.items(), key=lambda x: sym_to_va[x[0]]):
        va = sym_to_va[nm]
        # Pick the best struct layout from decls
        chosen = None
        for ty, arr in decls:
            tclean = clean_type_name(ty)
            if tclean in layouts:
                cnt = parse_array_count(arr)
                if chosen is None or layouts[tclean][0] > layouts[chosen[0]][0]:
                    chosen = (tclean, cnt)
        if not chosen:
            continue
        tname, cnt = chosen
        ssz, sw = layouts[tname]
        if cnt is None:
            # Clamp single-struct templates ONLY if an ldc1 f64 constant sits
            # inside the struct's nominal sizeof (e.g. 0x38-byte TexDesc template
            # at 0x410bae74 directly precedes an f64 at 0x410baeb0).
            # Never clamp to span_until_next_sym() here because interior alias
            # symbols (e.g. base_p_word_47 at +4) exist inside full structs.
            clamp_len = ssz
            for off_c in range(4, ssz, 4):
                if (va + off_c) in ldc1_vas:
                    clamp_len = off_c
                    break
            if clamp_len < ssz:
                stamp(va, sw[:clamp_len])
                continue
            n = 1
        elif cnt > 0:
            n = cnt
        else:
            sp = span_until_next_sym(va)
            n = max(1, sp // ssz)
        for i in range(n):
            stamp(va + i * ssz, sw)

    for va, tname, cnt in STRUCT_OVERRIDES:
        if tname not in layouts:
            raise RuntimeError(f"Missing DWARF layout for {tname}")
        ssz, sw = layouts[tname]
        if cnt is None:
            # Find next symbol NOT inside this array (or span until known next table)
            # For rs3d_lo_mode_desc_table (0x40048ac4..0x40048c5c) and
            # mode_table_entry_frontend_canvas_init_table (0x4004c100..0x4004c220)
            if va == 0x40048ac4:
                cnt = (0x40048c5c - va) // ssz
            elif va == 0x4004c100:
                cnt = (0x4004c220 - va) // ssz
            else:
                cnt = max(1, span_until_next_sym(va) // ssz)
        for i in range(cnt):
            stamp(va + i * ssz, sw)

    # Explicit libultra / gameplay static data tables whose ASM-only definitions
    # lack complete C extern types or carry mixed-width RGBA/s16/f32 fields:
    stamp_const(0x40044c00, 4, 1)    # g_engine_dbg_tag_str ("DBG\0")
    stamp_const(0x400455e0, 32, 1)   # __osIntOffTable (u8[32])
    stamp_const(0x40045660, 128, 2)  # __osRcpImTable (u16[64])
    stamp_const(0x40045830, 0x48, 8) # _Ldtob powers-of-10 double[9] (1e1..1e256)
    stamp_const(0x40047970, 8, 8)    # osClockRate (u64; low word aliased by g_vi_ticks_per_frame)
    stamp_const(0x40049d48, 0x200, 8) # sector_resolution_table (u64[64]; interior alias at +4)
    stamp_const(0x40049f48, 0x200, 8) # sector_resolution_table_first (u64[64])
    stamp_const(0x4004a148, 0x200, 8) # sector_resolution_table_second (u64[64])
    stamp_const(0x4004a500, 16, 1)   # base_p_4004a4c0+0x40: u8[16] COG opcode lookup table
    stamp_const(0x40048954, 0x1c, 1) # g_hud_slot_item_gather_ids (u8[])
    # rs3d_lo_table_row_table (0x40048970, 17 x 20 B): { u8 val, u8 rgb[3], f32[3], u8 flags, u8 pad[3] }
    for _i in range(17):
        stamp_const(0x40048970 + _i * 20 + 0x04, 12, 4)
    # rs3d_lo_mode_desc_table (0x40048ac4..0x40048c5c, 17 x 0x18 B): +0x14 mode_flags is u16 (not u32)
    for _i in range((0x40048c5c - 0x40048ac4) // 0x18):
        stamp_const(0x40048ac4 + _i * 0x18 + 0x14, 4, 2)
    stamp_const(0x40048d80, 0x40, 1) # glyph_advance_deltas / tex_record_ptr_value (char, s8) pairs
    stamp_const(0x40048dc0, 0x10, 1) # snow flake RGBA color ramp (4 x F5ColorRGBA)
    stamp_const(0x40048dd0, 0x10, 2) # g_snow_flake_size_keyframes (4 x {s16 u, s16 v})
    stamp_const(0x40049a5c, 0x14, 1) # blood particle RGBA color ramp (5 x F5ColorRGBA)
    stamp_const(0x40049a70, 0x10, 2) # g_particle_blood_rgba5551_ramp (4 x {s16 u, s16 v} size LUT)
    stamp_const(0x40049a80, 0x10, 1) # debris particle RGBA color ramp (4 x F5ColorRGBA)
    stamp_const(0x40049a90, 0x10, 2) # g_particle_debris_uv_keyframes (4 x {s16 u, s16 v} size LUT)
    stamp_const(0x4004bb40, 0x0c, 1) # sith_intersect_projection_axes_table (u8[3][2] + pad)
    stamp_const(0x4004c2e0, 0x30, 2) # g_boot_screen_{no_,}exp_pak_line_y[12] (s16[])
    # Title letter-wheel Rs3dLightRec nodes (2 x 0x50 B at 0x4004c338 & 0x4004c388): +0x04 active is s8
    stamp_const(0x4004c338, 0x50, 4)
    stamp_const(0x4004c33c, 0x04, 1)
    stamp_const(0x4004c388, 0x50, 4)
    stamp_const(0x4004c38c, 0x04, 1)
    # Title/attract strip heights, 7x RspLightSource (+0x04 s8 enabled), particle RGBA & size ramps:
    stamp_const(0x4004c3ec, 0x24, 2) # g_title_logo_strip_heights[18] (u16[])
    for _i in range(7):
        stamp_const(0x4004c430 + _i * 0x50, 0x50, 4)
        stamp_const(0x4004c430 + _i * 0x50 + 0x04, 0x04, 1)
    stamp_const(0x4004c660, 0x6c, 1) # g_attract_{spark_*,gear_smoke}_rgba_ramp (F5ColorRGBA[])
    stamp_const(0x4004c6cc, 0x24, 4) # g_attract_gear_smoke_size_ramp (f32[])
    # 6 x 0x28-byte static CaptionCtx font bank headers (0x4004cc60..0x4004cd50),
    # immediately followed by g_caption_ctx_table[6] @ 0x4004cd50 and zlib border[19] @ 0x4004cd70:
    _cap_sw = layouts["CaptionCtx"][1][:0x28]
    for _i in range(6):
        stamp(0x4004cc60 + _i * 0x28, _cap_sw)
    # Text gradient TexRef templates: { u16 flags, u16 hmt_idx, char name[16] }
    stamp_const(0x410bae04, 0x04, 2) # g_text_grad1_name_template flags/hmt_idx
    stamp_const(0x410bae08, 0x10, 1) # "GRAD1"
    stamp_const(0x410bae18, 0x04, 2) # g_text_grad2_name_template flags/hmt_idx
    stamp_const(0x410bae1c, 0x18, 1) # "GRAD2" + "GRAD1A"
    # Short ASCII strings whose C extern types are non-char structs/scalars:
    # g_text_page_tag_prefix ("P____\0"), z_errmsg (" \0"), g_audio_f5_stream_tag ("f5\0") + "data\0"
    stamp_const(0x410badec, 8, 1)
    stamp_const(0x410be614, 4, 1)    # " " (z_errmsg empty-slot string)
    stamp_const(0x410be618, 16, 1)   # "f5\0" + "data\0"

    # 5. All C call-site string symbols -> width 1 up through trailing NUL padding
    for nm in sorted(str_syms):
        va = sym_to_va[nm]
        sec, base, sz = sec_of(va)
        raw = secs[sec][2]
        off = va - base
        j = 0
        while off + j < sz and 0x20 <= raw[off + j] < 0x7f:
            j += 1
        while off + j < sz and raw[off + j] == 0:
            j += 1
            if (off + j) % 4 == 0:
                break
        stamp_const(va, j, 1)

    # 6. Compiled matching C .rodata string literals (matched against each TU's own .rodata chunk!)
    for sec, va, sz, sn, obj in chunks:
        if not obj.startswith("build/src/") or sn != ".rodata":
            continue
        c_rel = obj[len("build/src/"):-2] + ".c"
        c_path = os.path.join(rb, "src", c_rel)
        if not os.path.isfile(c_path):
            continue
        sbase, ssz, sraw = secs[sec]
        chunk_bytes = sraw[va - sbase:va - sbase + sz]
        for lit in extract_c_string_literals(c_path):
            pos = 0
            while True:
                idx = chunk_bytes.find(lit, pos)
                if idx < 0:
                    break
                # Never overwrite lwc1/ldc1 float/double constants with short string
                # literals (e.g. "?" == b"?\x00" colliding with 0.5f == 0x3f000000).
                if (va + idx) in lwc1_vas or (va + idx) in ldc1_vas or ((va + idx) & ~7) in ldc1_vas:
                    pos = idx + 1
                    continue
                if len(lit) < 4 and ((va + idx) & 3) == 0:
                    # Only allow <4-byte literal if the 4-byte word is not a float constant
                    # (e.g. 0x3f000000 = 0.5f)
                    if idx + 4 <= sz and chunk_bytes[idx:idx + 4] == b"\x3f\x00\x00\x00":
                        pos = idx + 1
                        continue
                # Include NUL padding up to next 4-byte boundary
                end = idx + len(lit)
                while end < sz and chunk_bytes[end] == 0 and (end % 4) != 0:
                    end += 1
                stamp_const(va + idx, end - idx, 1)
                pos = idx + 1

    # 7. Dedicated string-table data files in .ovl.data (ovl_data_074.s credits
    #    text, ovl_data_078.s track/menu names) + any pointer-table string targets
    #    inside *_data_*.s.
    # Scan all pointer words in .main.data / .ovl.data pointing into *_data_*.s
    # where the target bytes are a NUL-terminated ASCII string of length >= 2.
    sdata_ranges = [(va, va + sz) for _, va, sz, _, obj in chunks if not obj.startswith("build/src/")]
    def in_sdata(addr):
        return any(lo <= addr < hi for lo, hi in sdata_ranges)

    for sec, (base, sz, raw) in secs.items():
        wm = wmap[sec]
        for off in range(0, sz - 3, 4):
            if wm[off] != 4:
                continue
            target = struct.unpack_from(">I", raw, off)[0]
            if not in_sdata(target):
                continue
            tsec, tbase, tsz = sec_of(target)
            if not tsec:
                continue
            traw = secs[tsec][2]
            toff = target - tbase
            j = 0
            while toff + j < tsz and 0x20 <= traw[toff + j] < 0x7f and j < 512:
                j += 1
            if j >= 2 and toff + j < tsz and traw[toff + j] == 0:
                end = j + 1
                while toff + end < tsz and traw[toff + end] == 0 and ((toff + end) % 4) != 0:
                    end += 1
                stamp_const(target, end, 1)

    # Known pure-string-pool .s spans (legal/boot text in ovl_data_073.s
    # @0x410bb010..0x410bb1f4 containing Latin-1/control font escapes, credits
    # text in ovl_data_074.s @0x410bb454..0x410bc520, track/menu string pool
    # in ovl_data_078.s @0x410bd834..0x410be154)
    stamp_const(0x410bb010, 0x410bb1f4 - 0x410bb010, 1)
    stamp_const(0x410bb454, 0x410bc520 - 0x410bb454, 1)
    stamp_const(0x410bd834, 0x410be154 - 0x410bd834, 1)

    # Also mark any word-aligned NUL-terminated ASCII strings in ovl_data_*.s /
    # main_data_*.s (e.g. "backdrop/...", "sound/...", "level/..." tables that
    # aren't referenced by static ptrs), rejecting IEEE-754 float bit patterns
    # (e.g. 0.65f = 0x3f266666, 0.79f = 0x3f4a3d71, 0.9f = 0x3f666666,
    # 0.95f = 0x3f733333, 2.6f = 0x40266666, 3.5f = 0x40600000, 11.9f = 0x413e6666)
    # whose 4 bytes happen to fall in printable ASCII.
    def looks_like_f32_word(b4):
        w = struct.unpack(">I", b4)[0]
        exp = (w >> 23) & 0xFF
        # Printable ASCII first bytes 0x20..0x7E map to sign+exp in [0x40..0xFD].
        # Real game f32 constants lie in ~[1e-6 .. 1e6] -> exp in [0x6B..0x93].
        if not (0x6B <= exp <= 0x93):
            return False
        # Reject words starting with float exponent bytes (0x3D..0x43 = '=', '>', '?', '@', 'A', 'B', 'C')
        # that contain non-identifier punctuation ('?', '=', '@', '`', '~', etc.) or repeating mantissa bytes.
        if not any((0x41 <= c <= 0x5A) or (0x61 <= c <= 0x7A) for c in b4):
            return True
        if b4[0] in (0x3D, 0x3E, 0x3F, 0x40):
            return True
        if b4[0] in (0x41, 0x42, 0x43) and b4[2] == b4[3] and b4[2] in (0x33, 0x66, 0x4C, 0x55):
            return True
        return False

    for _, cva, csz, _, obj in chunks:
        if obj.startswith("build/src/"):
            continue
        sec, base, sz = sec_of(cva)
        raw = secs[sec][2]
        wm = wmap[sec]
        off0 = cva - base
        off1 = off0 + csz
        k = (off0 + 3) & ~3
        while k < off1:
            if wm[k] != 4:
                k += 4
                continue
            # Never stamp lwc1/ldc1 float/double constants as ASCII strings
            if (base + k) in lwc1_vas or (base + k) in ldc1_vas or ((base + k) & ~7) in ldc1_vas:
                k += 4
                continue
            # Check for >=4 printable ASCII bytes ending in NUL, starting on a 4-byte boundary
            j = 0
            while k + j < off1 and 0x20 <= raw[k + j] < 0x7f:
                j += 1
            if j >= 4 and k + j < off1 and raw[k + j] == 0:
                end = j + 1
                while k + end < off1 and raw[k + end] == 0 and ((k + end) % 4) != 0:
                    end += 1
                # Reject 4-byte IEEE-754 float words (and pairs of floats followed by 0.0f)
                first_w = raw[k:k + 4]
                if looks_like_f32_word(first_w) or (j >= 8 and looks_like_f32_word(raw[k + 4:k + 8])):
                    k += 4
                    continue
                # Require at least 2 ASCII letters or path/format chars so random floats never match
                run = raw[k:k + j]
                n_alpha = sum(1 for c in run if (0x41 <= c <= 0x5A) or (0x61 <= c <= 0x7A))
                if n_alpha < 2:
                    k += 4
                    continue
                # Ensure all covered bytes were default width 4 (don't clobber typed structs!)
                if all(wm[k + t] == 4 for t in range(end)):
                    stamp_const(base + k, end, 1)
                k = (k + end + 3) & ~3
            else:
                k += 4

    # 8. Explicit RSP microcode data blobs (must stay BE32-swapped width=4 for RT64 GBI hash)
    stamp_const(0x40047610, 0x40047930 - 0x40047610, 4)

    # 8b. Authoritative ELF .text width enforcement:
    #   - Every 8-byte aligned ldc1/sdc1 VA is an IEEE-754 f64 (width=8).
    #   - Every C .rodata VA accessed strictly via lb/lbu/sb (e.g. static const s8[])
    #     is width=1.
    for va in sorted(ldc1_vas):
        if (va & 7) == 0:
            stamp_const(va, 8, 8)
    rodata_c_ranges = [(cva, cva + csz) for _, cva, csz, sn, obj in chunks
                       if obj.startswith("build/src/") and sn == ".rodata"]
    for va in sorted(rodata_byte_only_vas):
        if any(lo <= va < hi for lo, hi in rodata_c_ranges):
            stamp_const(va, 1, 1)

    # 8c. Collect ELF-verified static function-pointer slots (for pc_loader.c)
    #     and lock every verified fnptr slot to width=4.
    #     Excludes non-pointer coincidences where 0x41000000 (poll_mode_progress)
    #     collides with IEEE-754 8.0f (lwc1_vas / float_declared_vas) or 'A' (0x4004cc50).
    NON_FNPTR_COINCIDENCES = {
        0x4004cc50,  # g_gfx_grid_name_prefix_char ('A' == 0x41000000)
    }
    fnptr_slots = []
    for sec in (".main.data", ".ovl.data"):
        base, sz, raw = secs[sec]
        wm = wmap[sec]
        for off in range(0, sz - 3, 4):
            va = base + off
            val = struct.unpack_from(">I", raw, off)[0]
            if val not in fn_vas:
                continue
            if va in NON_FNPTR_COINCIDENCES:
                continue
            if va in lwc1_vas or va in ldc1_vas or (va & ~7) in ldc1_vas or va in float_declared_vas:
                continue
            # Verified guest function-pointer slot: enforce width=4
            assert all(wm[off + b] == 4 for b in range(4)), (
                f"FnPtr slot 0x{va:08x} (-> 0x{val:08x}) fell inside non-4 span: "
                f"{list(wm[off:off + 4])}"
            )
            fnptr_slots.append(va)
    fnptr_slots.sort()
    fnptr_slot_set = set(fnptr_slots)

    # 8d. Build-time guard against STRUCT_OVERRIDES overruns (e.g. a grown struct
    #     clobbering an adjacent table like zlib border[19] @ 0x4004cd70):
    #     verify STRUCT_OVERRIDES ranges never overlap each other, and every
    #     verified lwc1 float VA stays width=4 and ldc1 double VA stays width=8.
    ov_ranges = []
    for va, tname, cnt in STRUCT_OVERRIDES:
        ssz, _ = layouts[tname]
        c = cnt if cnt is not None else 1
        end = va + c * ssz
        for pva, pend, pnm in ov_ranges:
            assert end <= pva or va >= pend, (
                f"STRUCT_OVERRIDES overlap: {tname} [0x{va:08x},0x{end:08x}) "
                f"vs {pnm} [0x{pva:08x},0x{pend:08x})"
            )
        ov_ranges.append((va, end, tname))
    for va in sorted(lwc1_vas):
        sec_f, base_f, sz_f = sec_of(va)
        if sec_f and (va & 3) == 0 and (va - base_f + 4) <= sz_f:
            if va not in ldc1_vas and (va & ~7) not in ldc1_vas:
                assert all(wmap[sec_f][va - base_f + b] == 4 for b in range(4)), (
                    f"lwc1 float VA 0x{va:08x} fell in non-4 span: "
                    f"{list(wmap[sec_f][va - base_f:va - base_f + 4])}"
                )
    for va in sorted(ldc1_vas):
        sec_d, base_d, sz_d = sec_of(va)
        if sec_d and (va & 7) == 0 and (va - base_d + 8) <= sz_d:
            assert all(wmap[sec_d][va - base_d + b] == 8 for b in range(8)), (
                f"ldc1 double VA 0x{va:08x} fell in non-8 span: "
                f"{list(wmap[sec_d][va - base_d:va - base_d + 8])}"
            )
    # Also verify zlib border[19] (and every pure sized uInt/f32[] array) stays width=4
    for nm in ("border", "inflate_mask"):
        if nm in sym_to_va:
            va = sym_to_va[nm]
            sec_a, base_a, _ = sec_of(va)
            assert all(wmap[sec_a][va - base_a + b] == 4 for b in range(16)), (
                f"Table {nm} @ 0x{va:08x} corrupted: {list(wmap[sec_a][va - base_a:va - base_a + 16])}"
            )

    # 9. Validate alignment & run-length encode spans cleanly.
    # Every multi-byte scalar span (width in {2,4,8}) MUST begin at an address
    # aligned to its element width and have a length divisible by its width;
    # any unaligned leading/trailing padding bytes stay width=1.
    spans = []
    stats = {1: 0, 2: 0, 4: 0, 8: 0}
    for sec in (".main.data", ".ovl.data"):
        base, sz, _ = secs[sec]
        wm = wmap[sec]
        i = 0
        while i < sz:
            w = wm[i]
            j = i + 1
            while j < sz and wm[j] == w:
                j += 1
            length = j - i
            va = base + i
            if w > 1:
                lead = (w - (va % w)) % w
                if lead > length:
                    lead = length
                if lead:
                    spans.append((va, lead, 1))
                    stats[1] += lead
                rem_len = length - lead
                aligned = (rem_len // w) * w
                if aligned:
                    spans.append((va + lead, aligned, w))
                    stats[w] += aligned
                tail = rem_len - aligned
                if tail:
                    spans.append((va + lead + aligned, tail, 1))
                    stats[1] += tail
            else:
                spans.append((va, length, 1))
                stats[1] += length
            i = j

    # Merge adjacent spans of the same width
    merged = []
    for va, length, w in spans:
        if merged and merged[-1][0] + merged[-1][1] == va and merged[-1][2] == w:
            merged[-1] = (merged[-1][0], merged[-1][1] + length, w)
        else:
            merged.append((va, length, w))

    for va, length, w in merged:
        assert w == 1 or (va % w == 0 and length % w == 0), (
            f"Misaligned span 0x{va:08x} len=0x{length:x} w={w}"
        )

    # Hard build-time invariants over final merged spans & fnptr slots:
    import bisect as _bisect
    span_starts = [s[0] for s in merged]
    def width_at(va):
        idx = _bisect.bisect_right(span_starts, va) - 1
        assert idx >= 0 and merged[idx][0] <= va < merged[idx][0] + merged[idx][1], (
            f"VA 0x{va:08x} uncovered by layout table"
        )
        return merged[idx][2]

    for va in fnptr_slots:
        assert width_at(va) == 4, f"FnPtr slot 0x{va:08x} in elem != 4 span ({width_at(va)})"
    for va in sorted(lwc1_vas):
        assert width_at(va) == 4, f"lwc1 f32 VA 0x{va:08x} has wrong width {width_at(va)}"
        assert va not in fnptr_slot_set, f"lwc1 f32 VA 0x{va:08x} erroneously in fnptr_slots"
    for va in sorted(ldc1_vas):
        if (va & 7) == 0:
            assert width_at(va) == 8, f"ldc1 f64 VA 0x{va:08x} has wrong width {width_at(va)}"
            assert va not in fnptr_slot_set, f"ldc1 f64 VA 0x{va:08x} erroneously in fnptr_slots"
    assert 0x40049b14 not in fnptr_slot_set and 0x40049b18 not in fnptr_slot_set, (
        "stream_track_table_float_table_second[3..4] (8.0f) must never be in fnptr_slots"
    )

    with open(a.out, "w") as f:
        f.write("/* GENERATED by tools/gen_data_layout.py — do not edit by hand.\n")
        f.write(" * Compiler-verified typed endianness spans + fnptr slot list for .main.data + .ovl.data.\n")
        f.write(f" * Spans: {len(merged)} | fnptr slots: {len(fnptr_slots)} | bytes by width: 1B={stats[1]}, 2B={stats[2]}, 4B={stats[4]}, 8B={stats[8]} */\n")
        f.write("#include <stdint.h>\n")
        f.write("#include <stddef.h>\n\n")
        f.write("typedef struct {\n")
        f.write("    uint32_t va;\n")
        f.write("    uint32_t size;\n")
        f.write("    uint8_t  width; /* 1=raw bytes/strings, 2=bswap16, 4=bswap32, 8=bswap64 */\n")
        f.write("} pc_data_span_t;\n\n")
        f.write("const pc_data_span_t g_pc_data_layout[] = {\n")
        for va, length, w in merged:
            f.write(f"    {{ 0x{va:08x}u, 0x{length:05x}u, {w}u }},\n")
        f.write("};\n")
        f.write("const size_t g_pc_data_layout_count = sizeof(g_pc_data_layout) / sizeof(g_pc_data_layout[0]);\n\n")
        f.write("const uint32_t g_pc_fnptr_slots[] = {\n")
        for va in fnptr_slots:
            f.write(f"    0x{va:08x}u,\n")
        f.write("};\n")
        f.write("const size_t g_pc_fnptr_slot_count = sizeof(g_pc_fnptr_slots) / sizeof(g_pc_fnptr_slots[0]);\n")

    print(
        f"gen_data_layout: emitted {len(merged)} typed spans + {len(fnptr_slots)} verified fnptr slots -> {a.out}\n"
        f"  bytes by width: 1B={stats[1]} B, 2B={stats[2]} B, 4B={stats[4]} B, 8B={stats[8]} B "
        f"(total={sum(stats.values())} B)",
        file=sys.stderr,
    )
    return 0


if __name__ == "__main__":
    sys.exit(main())
