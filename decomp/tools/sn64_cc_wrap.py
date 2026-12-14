#!/usr/bin/env python3
"""sn64_cc_wrap.py — Multi-Profile Era N64 Compiler Driver (SN64 2.7.2, GCC 2.8.1, IDO 5.3/7.1).

Supports both legacy flags (-O, --isa, --v3fz, --flt-at) and named profiles (--profile=<name>):
  - sn64_o2, sn64_o2_gas0, sn64_o2_nodb, sn64_o2_nodb_gas0, sn64_flt_o2, sn64_o1, sn64_o1_gas0, sn64_o0
  - v3fz_o2, wbest_o2
  - gcc281_o2, gcc281_o2_gas0, gcc281_o2_nosp, gcc281_o2_flt, gcc281_o2_nodb, gcc281_o1, gcc281_o0
  - kmc_o2
  - egcs_o2, egcs_o2_fstrict, gcc295_o2, gcc295_o2_nabi
  - ido53_o2, ido53_o1, ido53_o2_m1, ido71_o2, ido71_o1
"""

import argparse
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile


_HERE = os.path.dirname(os.path.abspath(__file__))
_REPO_ROOT = os.path.normpath(os.path.join(_HERE, "..", ".."))


def _resolve_toolchain_dir():
    for cand in (
        os.environ.get("IJIM_TOOLCHAIN_DIR", ""),
        os.environ.get("TOOLCHAIN_DIR", ""),
        "/opt/n64-ijim-toolchain",
        os.path.join(_REPO_ROOT, ".toolchain"),
    ):
        if cand and os.path.isdir(cand):
            return cand
    return "/opt/n64-ijim-toolchain"


TOOLCHAIN_DIR = _resolve_toolchain_dir()


def _first_existing(*paths):
    for p in paths:
        if not p:
            continue
        ep = os.path.expanduser(p)
        if os.path.exists(ep):
            return ep
    return os.path.expanduser(paths[0])


def _tc(*rel):
    return os.path.join(TOOLCHAIN_DIR, *rel)


def _find_tool(name, *fallbacks):
    for f in fallbacks:
        if f and os.path.exists(f):
            return f
    w = shutil.which(name)
    return w or name


SN64_CC1 = _first_existing(_tc("sn64", "cc1"))
V3FZ_CC1 = _first_existing(_tc("sn64", "cc1_v3fz"))
WBEST_CC1 = _first_existing(_tc("sn64", "cc1_wbest"))
GCC281_CC1 = _first_existing(_tc("gcc2.8.1pm", "cc1"))
KMC_CC1 = _first_existing(_tc("kmc", "cc1"))
IDO53_CC = _first_existing(_tc("ido53", "cc"), _tc("ido-static-recomp", "5.3", "cc"))
IDO71_CC = _first_existing(_tc("ido71", "cc"), _tc("ido-static-recomp", "7.1", "cc"))
EGCS_CC1 = _first_existing(_tc("egcs", "cc1"))
EGCS11B_CC1 = _first_existing(_tc("egcs-1.1b", "cc1"))
EGCS111_CC1 = _first_existing(_tc("egcs-1.1.1", "cc1"))
GCC295_CC1 = _first_existing(_tc("gcc2.95.2-n64", "cc1"))
GCC295_DIAG_CC1 = _first_existing(_tc("gcc2.95.2-n64", "cc1_diag"))
GCC295_FPFIX_CC1 = _first_existing(_tc("gcc2.95.2-n64-fpfix", "cc1"))
GCC295_FPFIX_DIAG_CC1 = _first_existing(_tc("gcc2.95.2-n64-fpfix", "cc1_diag"))
GCC295_W32_CC1 = _first_existing(_tc("gcc2.95.2-n64-w32", "cc1"))
GCC295_W32_DIAG_CC1 = _first_existing(_tc("gcc2.95.2-n64-w32", "cc1_diag"))
GCC2951_W32_CC1 = _first_existing(_tc("gcc2951_w32", "cc1"), _tc("gcc2.95.1-n64-w32", "cc1"))

BINUTILS = _first_existing(_tc("binutils", "usr", "bin"), "/usr/bin")
LIBDIR = _tc("binutils", "usr", "lib", "x86_64-linux-gnu")
GAS = _find_tool("mips-linux-gnu-as", os.path.join(BINUTILS, "mips-linux-gnu-as"))
OBJCOPY = _find_tool("mips-linux-gnu-objcopy", os.path.join(BINUTILS, "mips-linux-gnu-objcopy"))


def _tool_env():
    env = dict(os.environ)
    if os.path.isdir(LIBDIR):
        prev = env.get("LD_LIBRARY_PATH", "")
        env["LD_LIBRARY_PATH"] = f"{LIBDIR}:{prev}" if prev else LIBDIR
    return env

MOVE_RE = re.compile(r"^(\s*)move\s+(\$\w+)\s*,\s*(\$\w+)(\s*(?:#.*)?)$")
BREAK7_RE = re.compile(r"^(\s*)break\s+7(\s*(?:#.*)?)$")
LUI_HI_RE = re.compile(r"^\s*lui\s+(\$\d+|\$\w+)\s*,\s*%hi\(([A-Za-z_][A-Za-z0-9_]*)\)")
LI_FP_RE = re.compile(r"^(\s*)li\.(s|d)\s+(\$f\d+)\s*,\s*([^\s#]+)(.*)$")
RODATA_DIRECTIVE_RE = re.compile(r"@rodata_f(32|64)\s+([^\n*]+)")
FP_LIT_RE = re.compile(r"(?<![A-Za-z0-9_])-?(?:\d+\.\d*(?:[eE][+-]?\d+)?|\.\d+(?:[eE][+-]?\d+)?|\d+[eE][+-]?\d+)([fF])?(?![A-Za-z0-9_])")
COP1_CMP_MNEMS = {"c.lt.s", "c.le.s", "c.eq.s", "c.lt.d", "c.le.d", "c.eq.d"}
COP1_BR_MNEMS = {"bc1t", "bc1f", "bc1tl", "bc1fl"}
CALLER_SAVED_REGS = {
    "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25",
    "$v0", "$v1", "$a0", "$a1", "$a2", "$a3", "$t0", "$t1", "$t2", "$t3", "$t4", "$t5", "$t6", "$t7", "$t8", "$t9",
}
BRANCH_JMP_RE = re.compile(
    r"^(?:j|jal|jr|jalr|b|beq|bne|blez|bgtz|bltz|bgez|beql|bnel|blezl|bgtzl|bltzl|bgezl|bc1t|bc1f|bc1tl|bc1fl)\b"
)
ASN64_BRANCH_RE = re.compile(
    r"^(?:j|jal|jr|jalr|b|beq|bne|blez|bgtz|bltz|bgez|beqz|bnez|"
    r"bgezal|bltzal|bgezall|bltzall|beql|bnel|blezl|bgtzl|bltzl|bgezl|"
    r"bc1t|bc1f|bc1tl|bc1fl|blt|ble|bgt|bge|bltu|bleu|bgtu|bgeu)\b"
)
ASN64_IDX_SYM_RE = re.compile(
    r"^(\s*)(lw|lh|lhu|lb|lbu|sw|sh|sb)\s+(\$\w+)\s*,\s*(\.?[A-Za-z_][A-Za-z0-9_]*(?:\s*[+-]\s*\d+)?)\((\$\w+)\)(\s*(?:#.*)?)$"
)

PROFILES = {
    "sn64_o2":          dict(kind="gcc", cc="sn64",   cc_flags=["-O2", "-fno-exceptions", "-mips2"]),
    "sn64_o2_gas0":     dict(kind="gcc", cc="sn64",   cc_flags=["-O2", "-fno-exceptions", "-mips2"], gas_flags=["-O0"]),
    "sn64_o2_nodb":     dict(kind="gcc", cc="sn64",   cc_flags=["-O2", "-fno-exceptions", "-mips2", "-fno-delayed-branch"]),
    "sn64_o2_nodb_gas0":dict(kind="gcc", cc="sn64",   cc_flags=["-O2", "-fno-exceptions", "-mips2", "-fno-delayed-branch"], gas_flags=["-O0"]),
    "sn64_flt_o2":      dict(kind="gcc", cc="sn64",   cc_flags=["-O2", "-fno-exceptions", "-mips2"], flt_at=True),
    "sn64_flt_o2_gas0": dict(kind="gcc", cc="sn64",   cc_flags=["-O2", "-fno-exceptions", "-mips2"], flt_at=True, gas_flags=["-O0"]),
    "sn64_o3":          dict(kind="gcc", cc="sn64",   cc_flags=["-O3", "-fno-exceptions", "-mips2"]),
    "sn64_o3_gas0":     dict(kind="gcc", cc="sn64",   cc_flags=["-O3", "-fno-exceptions", "-mips2"], gas_flags=["-O0"]),
    "sn64_o2_asn64":    dict(kind="gcc", cc="sn64",   cc_flags=["-O2", "-fno-exceptions", "-mips2"], asn64=True, cop1_nop=True, gas_flags=["-O0"]),
    "sn64_o3_asn64":    dict(kind="gcc", cc="sn64",   cc_flags=["-O3", "-fno-exceptions", "-mips2"], asn64=True, cop1_nop=True, gas_flags=["-O0"]),
    "v3fz_o2":          dict(kind="gcc", cc="v3fz",   cc_flags=["-O2", "-fno-exceptions", "-mips2"]),
    "wbest_o2":         dict(kind="gcc", cc="wbest",  cc_flags=["-O2", "-fno-exceptions", "-mips2"]),
    "sn64_o2_r4k":      dict(kind="gcc", cc="sn64",   cc_flags=["-O2", "-fno-exceptions", "-mips2", "-mcpu=r4000"]),
    "sn64_o2_4300":     dict(kind="gcc", cc="sn64",   cc_flags=["-O2", "-fno-exceptions", "-mips2", "-mcpu=4300"]),
    "sn64_o1":          dict(kind="gcc", cc="sn64",   cc_flags=["-O1", "-fno-exceptions", "-mips2"]),
    "sn64_o1_gas0":     dict(kind="gcc", cc="sn64",   cc_flags=["-O1", "-fno-exceptions", "-mips2"], gas_flags=["-O0"]),
    "sn64_o0":          dict(kind="gcc", cc="sn64",   cc_flags=["-O0", "-fno-exceptions", "-mips2"]),
    "gcc281_o2":        dict(kind="gcc", cc="gcc281", cc_flags=["-O2", "-mips2", "-msplit-addresses"], cop1_nop=True),
    "gcc281_o2_gas0":   dict(kind="gcc", cc="gcc281", cc_flags=["-O2", "-mips2", "-msplit-addresses"], cop1_nop=True, gas_flags=["-O0"]),
    "gcc281_o2_nosp":   dict(kind="gcc", cc="gcc281", cc_flags=["-O2", "-mips2", "-mno-split-addresses"], cop1_nop=True),
    "gcc281_o2_flt":    dict(kind="gcc", cc="gcc281", cc_flags=["-O2", "-mips2", "-msplit-addresses"], flt_at=True, cop1_nop=True),
    "gcc281_o2_nodb":   dict(kind="gcc", cc="gcc281", cc_flags=["-O2", "-mips2", "-msplit-addresses", "-fno-delayed-branch"], cop1_nop=True, gas_flags=["-O0"]),
    "gcc281_o1":        dict(kind="gcc", cc="gcc281", cc_flags=["-O1", "-mips2", "-msplit-addresses"], cop1_nop=True),
    "gcc281_o0":        dict(kind="gcc", cc="gcc281", cc_flags=["-O0", "-mips2"], cop1_nop=True),
    "kmc_o2":           dict(kind="gcc", cc="kmc",    cc_flags=["-O2", "-mips2"]),
    "kmc_o2_gas0":      dict(kind="gcc", cc="kmc",    cc_flags=["-O2", "-mips2"], gas_flags=["-O0"]),
    "kmc_o3_gas0":      dict(kind="gcc", cc="kmc",    cc_flags=["-O3", "-mips2", "-funsigned-char"], gas_flags=["-O0"]),
    "kmc_o2_schar_asn64": dict(kind="gcc", cc="kmc",  cc_flags=["-O2", "-mips2"], asn64=True, gas_flags=["-O0"]),
    "kmc_o2_asn64":     dict(kind="gcc", cc="kmc",    cc_flags=["-O2", "-mips2", "-funsigned-char"], asn64=True, gas_flags=["-O0"]),
    "kmc_o3_asn64":     dict(kind="gcc", cc="kmc",    cc_flags=["-O3", "-mips2", "-funsigned-char"], asn64=True, gas_flags=["-O0"]),
    "egcs_o2":             dict(kind="gcc", cc="egcs",   cc_flags=["-O2", "-mips2", "-msplit-addresses", "-mno-abicalls"]),
    "egcs_o2_fstrict":     dict(kind="gcc", cc="egcs",   cc_flags=["-O2", "-mips2", "-msplit-addresses", "-mno-abicalls", "-fstrict-aliasing"]),
    "egcs_o2_cop1":        dict(kind="gcc", cc="egcs",   cc_flags=["-O2", "-mips2", "-msplit-addresses", "-mno-abicalls", "-fno-pic"], cop1_nop=True),
    "egcs_o2_cop1_gas0":   dict(kind="gcc", cc="egcs",   cc_flags=["-O2", "-mips2", "-msplit-addresses", "-mno-abicalls", "-fno-pic"], cop1_nop=True, gas_flags=["-O0"]),
    "egcs_o2_gas0":        dict(kind="gcc", cc="egcs",   cc_flags=["-O2", "-mips2", "-msplit-addresses", "-mno-abicalls", "-fno-pic"], gas_flags=["-O0"]),
    "egcs_o2_flt":         dict(kind="gcc", cc="egcs",   cc_flags=["-O2", "-mips2", "-msplit-addresses", "-mno-abicalls", "-fno-pic"], cop1_nop=True, flt_at=True),
    "egcs_o2_flt_gas0":    dict(kind="gcc", cc="egcs",   cc_flags=["-O2", "-mips2", "-msplit-addresses", "-mno-abicalls", "-fno-pic"], cop1_nop=True, flt_at=True, gas_flags=["-O0"]),
    "egcs_o2_nosp":        dict(kind="gcc", cc="egcs",   cc_flags=["-O2", "-mips2", "-mno-split-addresses", "-mno-abicalls", "-fno-pic"], cop1_nop=True),
    "egcs_o2_4300":        dict(kind="gcc", cc="egcs",   cc_flags=["-O2", "-mips2", "-mcpu=4300", "-msplit-addresses", "-mno-abicalls", "-fno-pic"], cop1_nop=True),
    "egcs_o2_r4k":         dict(kind="gcc", cc="egcs",   cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-msplit-addresses", "-mno-abicalls", "-fno-pic"]),
    "egcs_o2_r4k_cop1":    dict(kind="gcc", cc="egcs",   cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-msplit-addresses", "-mno-abicalls", "-fno-pic"], cop1_nop=True),
    "egcs_o2_r4k_flt":     dict(kind="gcc", cc="egcs",   cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-msplit-addresses", "-mno-abicalls", "-fno-pic"], cop1_nop=True, flt_at=True),
    "egcs_o1":             dict(kind="gcc", cc="egcs",   cc_flags=["-O1", "-mips2", "-msplit-addresses", "-mno-abicalls", "-fno-pic"], cop1_nop=True),
    "egcs_o1_gas0":        dict(kind="gcc", cc="egcs",   cc_flags=["-O1", "-mips2", "-msplit-addresses", "-mno-abicalls", "-fno-pic"], cop1_nop=True, gas_flags=["-O0"]),
    "egcs11b_o2_cop1":     dict(kind="gcc", cc="egcs11b",cc_flags=["-O2", "-mips2", "-msplit-addresses", "-mno-abicalls", "-fno-pic"], cop1_nop=True),
    "egcs11b_o2_mgas":     dict(kind="gcc", cc="egcs11b",cc_flags=["-O2", "-mips2", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic"], rodata_fp_extern=True),
    "egcs11b_o2_mgas_cop1":dict(kind="gcc", cc="egcs11b",cc_flags=["-O2", "-mips2", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic"], cop1_nop=True, rodata_fp_extern=True),
    "egcs111_o2_cop1":     dict(kind="gcc", cc="egcs111",cc_flags=["-O2", "-mips2", "-msplit-addresses", "-mno-abicalls", "-fno-pic"], cop1_nop=True),
    "egcs111_o2_mgas":     dict(kind="gcc", cc="egcs111",cc_flags=["-O2", "-mips2", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic"], cop1_nop=True, rodata_fp_extern=True),
    "gcc295_o2":           dict(kind="gcc", cc="gcc295", cc_flags=["-O2", "-mips2", "-msplit-addresses", "-fstrict-aliasing"]),
    "gcc295_o2_nabi":      dict(kind="gcc", cc="gcc295", cc_flags=["-O2", "-mips2", "-msplit-addresses", "-fstrict-aliasing", "-mno-abicalls"]),
    "gcc295_o2_cop1":      dict(kind="gcc", cc="gcc295", cc_flags=["-O2", "-mips2", "-msplit-addresses", "-fstrict-aliasing"], cop1_nop=True),
    "gcc295_o2_cop1_gas0": dict(kind="gcc", cc="gcc295", cc_flags=["-O2", "-mips2", "-msplit-addresses", "-fstrict-aliasing"], cop1_nop=True, gas_flags=["-O0"]),
    "gcc295_o2_gas0":      dict(kind="gcc", cc="gcc295", cc_flags=["-O2", "-mips2", "-msplit-addresses", "-fstrict-aliasing"], gas_flags=["-O0"]),
    "gcc295_o2_fnoalias":  dict(kind="gcc", cc="gcc295", cc_flags=["-O2", "-mips2", "-msplit-addresses", "-fno-strict-aliasing"], cop1_nop=True),
    "gcc295_o2_nosp":      dict(kind="gcc", cc="gcc295", cc_flags=["-O2", "-mips2", "-mno-split-addresses", "-fstrict-aliasing"], cop1_nop=True),
    "gcc295_o1":           dict(kind="gcc", cc="gcc295", cc_flags=["-O1", "-mips2", "-msplit-addresses", "-fstrict-aliasing"], cop1_nop=True),
    "gcc295_o2_mgas":         dict(kind="gcc", cc="gcc295", cc_flags=["-O2", "-mips2", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], rodata_fp_extern=True),
    "gcc295_o2_mgas_cop1":    dict(kind="gcc", cc="gcc295", cc_flags=["-O2", "-mips2", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], cop1_nop=True, rodata_fp_extern=True),
    "gcc295_o2_mgas_flt":     dict(kind="gcc", cc="gcc295", cc_flags=["-O2", "-mips2", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], cop1_nop=True, flt_at=True, rodata_fp_extern=True),
    "gcc295_o2_mgas_roflt":   dict(kind="gcc", cc="gcc295", cc_flags=["-O2", "-mips2", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], cop1_nop=True, flt_at=True, rodata_fp_extern=True, rodata_fp_li_s=True),
    "gcc295_o2_mgas_fnoalias":dict(kind="gcc", cc="gcc295", cc_flags=["-O2", "-mips2", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fno-strict-aliasing"], cop1_nop=True, rodata_fp_extern=True),
    "gcc295_o2_mgas_4300":    dict(kind="gcc", cc="gcc295", cc_flags=["-O2", "-mips2", "-mcpu=4300", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], cop1_nop=True, rodata_fp_extern=True),
    "gcc295_o2_mgas_gas0":    dict(kind="gcc", cc="gcc295", cc_flags=["-O2", "-mips2", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], gas_flags=["-O0"], rodata_fp_extern=True),
    "gcc295_o1_mgas":         dict(kind="gcc", cc="gcc295", cc_flags=["-O1", "-mips2", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic"], cop1_nop=True, rodata_fp_extern=True),
    "gcc295_o2_r4k":          dict(kind="gcc", cc="gcc295", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], rodata_fp_extern=True),
    "gcc295_o2_r4k_cop1":     dict(kind="gcc", cc="gcc295", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], cop1_nop=True, rodata_fp_extern=True),
    "gcc295_o2_r4k_flt":      dict(kind="gcc", cc="gcc295", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], cop1_nop=True, flt_at=True, rodata_fp_extern=True),
    "gcc295_o2_r4k_roflt":    dict(kind="gcc", cc="gcc295", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], cop1_nop=True, flt_at=True, rodata_fp_extern=True, rodata_fp_li_s=True),
    "gcc295_o2_r4k_fnoalias": dict(kind="gcc", cc="gcc295", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fno-strict-aliasing"], cop1_nop=True, rodata_fp_extern=True),
    "gcc295_o2_r4k_gas0":     dict(kind="gcc", cc="gcc295", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], gas_flags=["-O0"], rodata_fp_extern=True),
    "ido53_o2":         dict(kind="ido", cc="ido53",  ido_flags=["-O2", "-mips2"]),
    "ido53_o1":         dict(kind="ido", cc="ido53",  ido_flags=["-O1", "-mips2"]),
    "ido53_o2_m1":      dict(kind="ido", cc="ido53",  ido_flags=["-O2", "-mips1"]),
    "ido53_o1_mul":     dict(kind="ido", cc="ido53",  ido_flags=["-O1", "-mips2", "-Wab,-r4300_mul", "-Xcpluscomm"]),
    "ido53_o1_m3":      dict(kind="ido", cc="ido53",  ido_flags=["-O1", "-mips3", "-32", "-Wab,-r4300_mul", "-Xcpluscomm"], set_o32abi=True),
    "ido53_o2_m3":      dict(kind="ido", cc="ido53",  ido_flags=["-O2", "-mips3", "-32", "-Wab,-r4300_mul", "-Xcpluscomm"], set_o32abi=True),
    "ido53_o2_mul":     dict(kind="ido", cc="ido53",  ido_flags=["-O2", "-mips2", "-Wab,-r4300_mul", "-Xcpluscomm"]),
    "ido53_o3_mul":     dict(kind="ido", cc="ido53",  ido_flags=["-O3", "-mips2", "-Wab,-r4300_mul", "-Xcpluscomm"]),
    "ido71_o2":         dict(kind="ido", cc="ido71",  ido_flags=["-O2", "-mips2"]),
    "ido71_o1":         dict(kind="ido", cc="ido71",  ido_flags=["-O1", "-mips2"]),
    "ido71_o1_mul":     dict(kind="ido", cc="ido71",  ido_flags=["-O1", "-mips2", "-Wab,-r4300_mul", "-Xcpluscomm"]),
    "ido71_o2_mul":     dict(kind="ido", cc="ido71",  ido_flags=["-O2", "-mips2", "-Wab,-r4300_mul", "-Xcpluscomm"]),
    "gcc295_o2_mgas+freduce-all-givs": dict(kind="gcc", cc="gcc295", cc_flags=["-O2", "-mips2", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing", "-freduce-all-givs"], rodata_fp_extern=True),
    "gcc295_o2_mgas_givs": dict(kind="gcc", cc="gcc295", cc_flags=["-O2", "-mips2", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing", "-freduce-all-givs"], rodata_fp_extern=True),
    "egcs_o2_givs":        dict(kind="gcc", cc="egcs",   cc_flags=["-O2", "-mips2", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-freduce-all-givs"], cop1_nop=True),
    "gcc295_o2_r4k_givs":  dict(kind="gcc", cc="gcc295", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing", "-freduce-all-givs"], rodata_fp_extern=True),
    "gcc295_o2_r4k_flt2":  dict(kind="gcc", cc="gcc295", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], cop1_nop=True, flt_at=True, flt_at_trunc=True, rodata_fp_extern=True),
    "gcc295_o2_mgas_flt2": dict(kind="gcc", cc="gcc295", cc_flags=["-O2", "-mips2", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], cop1_nop=True, flt_at=True, flt_at_trunc=True, rodata_fp_extern=True),
    "egcs_o2_flt2":        dict(kind="gcc", cc="egcs",   cc_flags=["-O2", "-mips2", "-msplit-addresses", "-mno-abicalls", "-fno-pic"], cop1_nop=True, flt_at=True, flt_at_trunc=True),
    "egcs_o2_r4k_flt2":    dict(kind="gcc", cc="egcs",   cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-msplit-addresses", "-mno-abicalls", "-fno-pic"], cop1_nop=True, flt_at=True, flt_at_trunc=True),
    "gcc295_fpfix_o2_r4k":            dict(kind="gcc", cc="gcc295_fpfix", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], li_fp_to_rodata=True),
    "gcc295_fpfix_o2_r4k_gas0":       dict(kind="gcc", cc="gcc295_fpfix", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], gas_flags=["-O0"], li_fp_to_rodata=True),
    "gcc295_fpfix_o2_r4k_cop1":       dict(kind="gcc", cc="gcc295_fpfix", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], cop1_nop=True, li_fp_to_rodata=True),
    "gcc295_fpfix_o2_r4k_cop1_gas0":  dict(kind="gcc", cc="gcc295_fpfix", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], cop1_nop=True, gas_flags=["-O0"], li_fp_to_rodata=True),
    "gcc295_fpfix_o2_mgas":           dict(kind="gcc", cc="gcc295_fpfix", cc_flags=["-O2", "-mips2", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], li_fp_to_rodata=True),
    "gcc295_fpfix_o2_mgas_gas0":      dict(kind="gcc", cc="gcc295_fpfix", cc_flags=["-O2", "-mips2", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], gas_flags=["-O0"], li_fp_to_rodata=True),
    "gcc295_fpfix_o2_mgas_cop1":      dict(kind="gcc", cc="gcc295_fpfix", cc_flags=["-O2", "-mips2", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], cop1_nop=True, li_fp_to_rodata=True),
    "gcc295_fpfix_o2_mgas_cop1_gas0": dict(kind="gcc", cc="gcc295_fpfix", cc_flags=["-O2", "-mips2", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], cop1_nop=True, gas_flags=["-O0"], li_fp_to_rodata=True),
    "gcc295_fpfix_o2_r4k_gas1":       dict(kind="gcc", cc="gcc295_fpfix", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], gas_flags=["-O1"], li_fp_to_rodata=True),
    "gcc295_fpfix_o2_r4k_cop1_gas1":  dict(kind="gcc", cc="gcc295_fpfix", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], cop1_nop=True, gas_flags=["-O1"], li_fp_to_rodata=True),
    "gcc295_fpfix_o2_mgas_gas1":      dict(kind="gcc", cc="gcc295_fpfix", cc_flags=["-O2", "-mips2", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], gas_flags=["-O1"], li_fp_to_rodata=True),
    "gcc295_fpfix_o2_mgas_cop1_gas1": dict(kind="gcc", cc="gcc295_fpfix", cc_flags=["-O2", "-mips2", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], cop1_nop=True, gas_flags=["-O1"], li_fp_to_rodata=True),
    "gcc295_o2_r4k_gas1":             dict(kind="gcc", cc="gcc295", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], gas_flags=["-O1"], rodata_fp_extern=True),
    "gcc295_o2_mgas_gas1":            dict(kind="gcc", cc="gcc295", cc_flags=["-O2", "-mips2", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], gas_flags=["-O1"], rodata_fp_extern=True),
    "egcs_o2_gas1":                   dict(kind="gcc", cc="egcs", cc_flags=["-O2", "-mips2", "-msplit-addresses", "-mno-abicalls", "-fno-pic"], gas_flags=["-O1"]),
    "egcs_o2_cop1_gas1":              dict(kind="gcc", cc="egcs", cc_flags=["-O2", "-mips2", "-msplit-addresses", "-mno-abicalls", "-fno-pic"], cop1_nop=True, gas_flags=["-O1"]),
    "gcc295_fpfix_o2_r4k_asn64":      dict(kind="gcc", cc="gcc295_fpfix", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], asn64=True, cop1_nop=True, gas_flags=["-O0"], li_fp_to_rodata=True),
    "gcc295_fpfix_o2_mgas_asn64":     dict(kind="gcc", cc="gcc295_fpfix", cc_flags=["-O2", "-mips2", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], asn64=True, cop1_nop=True, gas_flags=["-O0"], li_fp_to_rodata=True),
    "gcc295_fpfix_o2_r4k_asn64_gas1": dict(kind="gcc", cc="gcc295_fpfix", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], asn64=True, cop1_nop=True, gas_flags=["-O1"], li_fp_to_rodata=True),
    "gcc295_fpfix_o2_mgas_asn64_gas1":dict(kind="gcc", cc="gcc295_fpfix", cc_flags=["-O2", "-mips2", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], asn64=True, cop1_nop=True, gas_flags=["-O1"], li_fp_to_rodata=True),
    "gcc295_w32_o2_r4k":              dict(kind="gcc", cc="gcc295_w32", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], li_fp_to_rodata=True),
    "gcc295_w32_o2_r4k_gas0":         dict(kind="gcc", cc="gcc295_w32", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], gas_flags=["-O0"], li_fp_to_rodata=True),
    "gcc295_w32_o2_r4k_gas1":         dict(kind="gcc", cc="gcc295_w32", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], gas_flags=["-O1"], li_fp_to_rodata=True),
    "gcc295_w32_o2_r4k_cop1":         dict(kind="gcc", cc="gcc295_w32", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], cop1_nop=True, li_fp_to_rodata=True),
    "gcc295_w32_o2_r4k_cop1_gas0":    dict(kind="gcc", cc="gcc295_w32", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], cop1_nop=True, gas_flags=["-O0"], li_fp_to_rodata=True),
    "gcc295_w32_o2_r4k_cop1_gas1":    dict(kind="gcc", cc="gcc295_w32", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], cop1_nop=True, gas_flags=["-O1"], li_fp_to_rodata=True),
    "gcc295_w32_o2_r4k_asn64":        dict(kind="gcc", cc="gcc295_w32", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], asn64=True, cop1_nop=True, gas_flags=["-O0"], li_fp_to_rodata=True),
    "gcc295_w32_o2_r4k_asn64_gas1":   dict(kind="gcc", cc="gcc295_w32", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], asn64=True, cop1_nop=True, gas_flags=["-O1"], li_fp_to_rodata=True),
    "gcc295_w32_o2_mgas":             dict(kind="gcc", cc="gcc295_w32", cc_flags=["-O2", "-mips2", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], li_fp_to_rodata=True),
    "gcc295_w32_o2_mgas_gas0":        dict(kind="gcc", cc="gcc295_w32", cc_flags=["-O2", "-mips2", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], gas_flags=["-O0"], li_fp_to_rodata=True),
    "gcc295_w32_o2_mgas_gas1":        dict(kind="gcc", cc="gcc295_w32", cc_flags=["-O2", "-mips2", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], gas_flags=["-O1"], li_fp_to_rodata=True),
    "gcc295_w32_o2_mgas_cop1":        dict(kind="gcc", cc="gcc295_w32", cc_flags=["-O2", "-mips2", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], cop1_nop=True, li_fp_to_rodata=True),
    "gcc295_w32_o2_mgas_cop1_gas0":   dict(kind="gcc", cc="gcc295_w32", cc_flags=["-O2", "-mips2", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], cop1_nop=True, gas_flags=["-O0"], li_fp_to_rodata=True),
    "gcc295_w32_o2_mgas_cop1_gas1":   dict(kind="gcc", cc="gcc295_w32", cc_flags=["-O2", "-mips2", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], cop1_nop=True, gas_flags=["-O1"], li_fp_to_rodata=True),
    "gcc295_w32_o2_mgas_asn64":       dict(kind="gcc", cc="gcc295_w32", cc_flags=["-O2", "-mips2", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], asn64=True, cop1_nop=True, gas_flags=["-O0"], li_fp_to_rodata=True),
    "gcc295_w32_o2_mgas_asn64_gas1":  dict(kind="gcc", cc="gcc295_w32", cc_flags=["-O2", "-mips2", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], asn64=True, cop1_nop=True, gas_flags=["-O1"], li_fp_to_rodata=True),
    "gcc295_fpfix_o2_r4k_cop1_gas0_fnoalias":  dict(kind="gcc", cc="gcc295_fpfix", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fno-strict-aliasing"], cop1_nop=True, gas_flags=["-O0"], li_fp_to_rodata=True),
    "gcc295_fpfix_o2_r4k_asn64_fnoalias":      dict(kind="gcc", cc="gcc295_fpfix", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fno-strict-aliasing"], asn64=True, cop1_nop=True, gas_flags=["-O0"], li_fp_to_rodata=True),
    "gcc295_fpfix_o2_mgas_cop1_gas0_fnoalias": dict(kind="gcc", cc="gcc295_fpfix", cc_flags=["-O2", "-mips2", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fno-strict-aliasing"], cop1_nop=True, gas_flags=["-O0"], li_fp_to_rodata=True),
    "gcc295_fpfix_o2_mgas_asn64_fnoalias":     dict(kind="gcc", cc="gcc295_fpfix", cc_flags=["-O2", "-mips2", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fno-strict-aliasing"], asn64=True, cop1_nop=True, gas_flags=["-O0"], li_fp_to_rodata=True),
    "gcc295_w32_o2_r4k_cop1_gas0_fnoalias":    dict(kind="gcc", cc="gcc295_w32", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fno-strict-aliasing"], cop1_nop=True, gas_flags=["-O0"], li_fp_to_rodata=True),
    "gcc295_w32_o2_r4k_asn64_fnoalias":        dict(kind="gcc", cc="gcc295_w32", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fno-strict-aliasing"], asn64=True, cop1_nop=True, gas_flags=["-O0"], li_fp_to_rodata=True),
    "gcc295_w32_o2_mgas_cop1_gas0_fnoalias":   dict(kind="gcc", cc="gcc295_w32", cc_flags=["-O2", "-mips2", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fno-strict-aliasing"], cop1_nop=True, gas_flags=["-O0"], li_fp_to_rodata=True),
    "gcc295_w32_o2_mgas_asn64_fnoalias":       dict(kind="gcc", cc="gcc295_w32", cc_flags=["-O2", "-mips2", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fno-strict-aliasing"], asn64=True, cop1_nop=True, gas_flags=["-O0"], li_fp_to_rodata=True),
    # Wave 55 forensics-proven profiles (-freduce-all-givs on fpfix/w32 + -fno-schedule-insns on sn64_o2_nodb)
    "gcc295_fpfix_o2_r4k_asn64_givs":          dict(kind="gcc", cc="gcc295_fpfix", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing", "-freduce-all-givs"], asn64=True, cop1_nop=True, gas_flags=["-O0"], li_fp_to_rodata=True),
    "gcc295_fpfix_o2_r4k_cop1_gas0_givs":      dict(kind="gcc", cc="gcc295_fpfix", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing", "-freduce-all-givs"], cop1_nop=True, gas_flags=["-O0"], li_fp_to_rodata=True),
    "gcc295_fpfix_o2_mgas_asn64_givs":         dict(kind="gcc", cc="gcc295_fpfix", cc_flags=["-O2", "-mips2", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing", "-freduce-all-givs"], asn64=True, cop1_nop=True, gas_flags=["-O0"], li_fp_to_rodata=True),
    "gcc295_fpfix_o2_mgas_cop1_gas0_givs":     dict(kind="gcc", cc="gcc295_fpfix", cc_flags=["-O2", "-mips2", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing", "-freduce-all-givs"], cop1_nop=True, gas_flags=["-O0"], li_fp_to_rodata=True),
    "gcc295_w32_o2_r4k_asn64_givs":            dict(kind="gcc", cc="gcc295_w32", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing", "-freduce-all-givs"], asn64=True, cop1_nop=True, gas_flags=["-O0"], li_fp_to_rodata=True),
    "gcc295_w32_o2_r4k_cop1_gas0_givs":        dict(kind="gcc", cc="gcc295_w32", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing", "-freduce-all-givs"], cop1_nop=True, gas_flags=["-O0"], li_fp_to_rodata=True),
    "gcc295_w32_o2_mgas_asn64_givs":           dict(kind="gcc", cc="gcc295_w32", cc_flags=["-O2", "-mips2", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing", "-freduce-all-givs"], asn64=True, cop1_nop=True, gas_flags=["-O0"], li_fp_to_rodata=True),
    "gcc295_w32_o2_mgas_cop1_gas0_givs":       dict(kind="gcc", cc="gcc295_w32", cc_flags=["-O2", "-mips2", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing", "-freduce-all-givs"], cop1_nop=True, gas_flags=["-O0"], li_fp_to_rodata=True),
    "sn64_o2_nodb_nosched":                    dict(kind="gcc", cc="sn64", cc_flags=["-O2", "-fno-exceptions", "-mips2", "-fno-delayed-branch", "-fno-schedule-insns"]),
    # Wave 121 archaeology-proven GCC 2.95.1 (w32 + fpfix) profiles
    "gcc2951_w32_o2_r4k_asn64":                dict(kind="gcc", cc="gcc2951_w32", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], asn64=True, cop1_nop=True, gas_flags=["-O0"], li_fp_to_rodata=True),
    "gcc2951_w32_o2_r4k_asn64_gas1":           dict(kind="gcc", cc="gcc2951_w32", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], asn64=True, cop1_nop=True, gas_flags=["-O1"], li_fp_to_rodata=True),
    "gcc2951_w32_o2_r4k_asn64_fnoalias":       dict(kind="gcc", cc="gcc2951_w32", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fno-strict-aliasing"], asn64=True, cop1_nop=True, gas_flags=["-O0"], li_fp_to_rodata=True),
    "gcc2951_w32_o2_r4k_asn64_givs":           dict(kind="gcc", cc="gcc2951_w32", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing", "-freduce-all-givs"], asn64=True, cop1_nop=True, gas_flags=["-O0"], li_fp_to_rodata=True),
    "gcc2951_w32_o2_r4k_cop1":                 dict(kind="gcc", cc="gcc2951_w32", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], cop1_nop=True, li_fp_to_rodata=True),
    "gcc2951_w32_o2_r4k_cop1_gas0":            dict(kind="gcc", cc="gcc2951_w32", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], cop1_nop=True, gas_flags=["-O0"], li_fp_to_rodata=True),
    "gcc2951_w32_o2_r4k_cop1_gas1":            dict(kind="gcc", cc="gcc2951_w32", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], cop1_nop=True, gas_flags=["-O1"], li_fp_to_rodata=True),
    "gcc2951_w32_o2_r4k_asn64_gas1_fnoalias":  dict(kind="gcc", cc="gcc2951_w32", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fno-strict-aliasing"], asn64=True, cop1_nop=True, gas_flags=["-O1"], li_fp_to_rodata=True),
    "gcc2951_w32_o2_r4k_asn64_gas1_givs":      dict(kind="gcc", cc="gcc2951_w32", cc_flags=["-O2", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing", "-freduce-all-givs"], asn64=True, cop1_nop=True, gas_flags=["-O1"], li_fp_to_rodata=True),
    "gcc2951_w32_o1_r4k_asn64":                dict(kind="gcc", cc="gcc2951_w32", cc_flags=["-O1", "-mips2", "-mcpu=r4000", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], asn64=True, cop1_nop=True, gas_flags=["-O0"], li_fp_to_rodata=True),
    "gcc2951_w32_o2_nosp":                     dict(kind="gcc", cc="gcc2951_w32", cc_flags=["-O2", "-mips2", "-mno-split-addresses", "-fstrict-aliasing"], cop1_nop=True, gas_flags=["-O0"], li_fp_to_rodata=True),
    "gcc2951_w32_o2_mgas_asn64":               dict(kind="gcc", cc="gcc2951_w32", cc_flags=["-O2", "-mips2", "-mgas", "-msplit-addresses", "-mno-abicalls", "-fno-pic", "-fstrict-aliasing"], asn64=True, cop1_nop=True, gas_flags=["-O0"], li_fp_to_rodata=True),
}

# Profiles consolidated 2026-12-13 onto the 6 authentic retail build profiles
# across the 3 true retail toolchains:
#   - 1 GCC 2.95.1 profile for 100% of Factor 5 code (2,272 functions)
#   - 1 KMC profile for 100% of precompiled zlib + gsm (36 functions)
#   - 4 SGI IDO 5.3 profiles matching Nintendo's libultra build rules (131 functions)
# All historical/retired profile definitions are retained above for provenance,
# but selecting any non-active profile is a hard error.
ACTIVE_PROFILES = {
    # GCC 2.95.1 (100% of Factor 5 game/engine/Sith/MusyX/libjpeg: 2,272 functions)
    "gcc2951_w32_o2_r4k_asn64",
    # SGI IDO 5.3 (Nintendo precompiled libultra: 131 functions)
    "ido53_o1_mul",
    "ido53_o1_m3",
    "ido53_o2_mul",
    "ido53_o3_mul",
    # KMC (precompiled zlib + gsm: 36 functions)
    "kmc_o3_asn64",
}
DISABLED_PROFILES = set(PROFILES.keys()) - ACTIVE_PROFILES
for _dpn in DISABLED_PROFILES:
    if _dpn in PROFILES:
        PROFILES[_dpn]["disabled"] = True


_MEMBER_RODATA_MARKER_RE = re.compile(r"/\*\s*---\s*member\s*\d+(?:\s*\([^)]*\))?\s*:\s*([A-Za-z_]\w*)\s*---\s*\*/")


def parse_rodata_fp_directives(c_text: str) -> dict:
    """Parse /* @rodata_f32 0x<hex>=sym[,sym2] */ and @rodata_f64 directives from C source.

    When a merged multi-function TU contains `/* --- member N: fn --- */` markers,
    also builds a per-function map under `out["by_func"][fn]` so sibling functions
    never steal each other's @rodata_f32/@rodata_f64 symbols.
    """
    out = {"s": {}, "d": {}}
    if "@rodata_f" not in c_text:
        return out

    def _add_matches(chunk: str, target: dict) -> None:
        for m in RODATA_DIRECTIVE_RE.finditer(chunk):
            kind = "s" if m.group(1) == "32" else "d"
            for tok in m.group(2).strip().split():
                if "=" not in tok:
                    continue
                hex_s, syms_s = tok.split("=", 1)
                try:
                    bits = int(hex_s, 16)
                except ValueError:
                    continue
                syms = [s.strip() for s in syms_s.split(",") if s.strip()]
                if syms:
                    target[kind].setdefault(bits, []).extend(syms)

    _add_matches(c_text, out)
    markers = list(_MEMBER_RODATA_MARKER_RE.finditer(c_text))
    if markers:
        by_func = {}
        for idx_m, mm in enumerate(markers):
            fn_nm = mm.group(1)
            start = mm.end()
            end = markers[idx_m + 1].start() if idx_m + 1 < len(markers) else len(c_text)
            chunk = c_text[start:end]
            sub = {"s": {}, "d": {}}
            _add_matches(chunk, sub)
            by_func[fn_nm] = sub
        out["by_func"] = by_func
    return out


REG_OVERWRITE_TMPL = (
    r"^(?:li|la|lui|lw|lh|lhu|lb|lbu|lwl|lwr|addu|addiu|subu|negu|sll|srl|sra|"
    r"and|andi|or|ori|xor|xori|nor|not|slt|slti|sltu|sltiu|move|mfc1|mflo|mfhi)\s+{reg}\s*,"
)


def _is_reg_dead_after(lines: list, start_k: int, reg: str, start_noreorder: bool, flt_at_trunc: bool = False) -> bool:
    """Return True if reg is overwritten or dead before any read after line start_k."""
    reg_re = re.compile(rf"{re.escape(reg)}\b")
    wm_re = re.compile(REG_OVERWRITE_TMPL.format(reg=re.escape(reg)))
    tr_re = re.compile(rf"^trunc\.w\.[sd]\s+\$f\d+\s*,\s*\$f\d+\s*,\s*{re.escape(reg)}\b") if flt_at_trunc else None
    nr_k = start_noreorder
    saw_branch = False
    overwritten = False
    for k in range(start_k, len(lines)):
        lk = lines[k].strip()
        if lk in (".set\tnoreorder", ".set noreorder"):
            nr_k = True
            continue
        if lk in (".set\treorder", ".set reorder"):
            nr_k = False
            continue
        if lk.startswith(".end"):
            return True
        if lk.endswith(":"):
            if saw_branch:
                overwritten = False
            continue
        cp = lk.split("#", 1)[0].strip()
        if not cp or cp.startswith("."):
            continue
        if cp.startswith(("j\t$31", "jr\t$31", "j $31", "jr $31")):
            if not overwritten and nr_k and k + 1 < len(lines) and reg_re.search(lines[k + 1]):
                ds_lk = lines[k + 1].strip()
                ds_wm = wm_re.match(ds_lk)
                if not (ds_wm and not reg_re.search(ds_lk[ds_wm.end():])):
                    return False
            if not saw_branch:
                return True
            overwritten = True
            continue
        if cp.startswith(("jal\t", "jal ", "jalr\t", "jalr ")):
            if not overwritten and nr_k and k + 1 < len(lines) and reg_re.search(lines[k + 1]):
                ds_lk = lines[k + 1].strip()
                ds_wm = wm_re.match(ds_lk)
                if not (ds_wm and not reg_re.search(ds_lk[ds_wm.end():])):
                    return False
            if reg in CALLER_SAVED_REGS:
                if not saw_branch:
                    return True
                overwritten = True
            continue
        if BRANCH_JMP_RE.match(cp):
            if not overwritten and reg_re.search(cp):
                return False
            saw_branch = True
            continue
        if not overwritten and reg_re.search(cp):
            if tr_re is not None and tr_re.match(cp):
                if not saw_branch:
                    return True
                overwritten = True
                continue
            wm = wm_re.match(cp)
            if wm and not reg_re.search(cp[wm.end():]):
                if not saw_branch:
                    return True
                overwritten = True
                continue
            return False
    return True


def apply_asn64_rules(asm_text: str) -> str:
    """Emulate SN Systems asn64 hazard delays, delay-slot mul hoists, and indexed symbol loads."""
    out = ["\t.set\tnoreorder"]
    is_reorder = True
    in_noat = False
    mfhilo_delay = 0
    mfhilo_loc = 0
    delay_slot = False
    prev_mul = False
    prev_mul_before_br = False
    asn64_div_seq = 0

    for raw_ln in asm_text.splitlines():
        ln = re.sub(r"(?<![A-Za-z0-9_])\$L(\d+)\b", r".L\1", raw_ln)
        cp = ln.strip().split("#", 1)[0].strip()
        if not cp:
            out.append(ln)
            continue
        toks = cp.split()
        ident = toks[0]

        if ident == ".set" and len(toks) >= 2:
            if toks[1] == "noreorder":
                is_reorder = False
                continue
            if toks[1] == "reorder":
                is_reorder = True
                continue
            if toks[1] == "noat":
                in_noat = True
                out.append(ln)
                continue
            if toks[1] == "at":
                in_noat = False
                out.append(ln)
                continue

        if ident.startswith(".") or ident.endswith(":"):
            out.append(ln)
            continue

        m_idx = None if not (is_reorder and not in_noat) else ASN64_IDX_SYM_RE.match(ln)
        if m_idx and m_idx.group(5) not in ("$1", "$at"):
            ind, op_m, rd, sym_expr, rs, tl = m_idx.groups()
            out.extend([
                f"{ind}.set\tnoat",
                f"{ind}lui\t$1,%hi({sym_expr})",
                f"{ind}addu\t$1,$1,{rs}",
                f"{ind}{op_m}\t{rd},%lo({sym_expr})($1){tl}",
                f"{ind}.set\tat",
            ])
            mfhilo_delay = 0
            prev_mul = False
            delay_slot = False
            continue

        if ident in ("mflo", "mfhi"):
            out.append(ln)
            mfhilo_delay = 2
            mfhilo_loc = len(out)
            prev_mul = False
            delay_slot = False
            continue

        if ident in ("mult", "multu"):
            if delay_slot and not is_reorder and mfhilo_delay <= 0:
                br_ln = out.pop()
                if prev_mul_before_br:
                    out.append("\tnop")
                out.append(ln)
                out.append(br_ln)
                out.append("\tnop")
                prev_mul = False
                prev_mul_before_br = False
                delay_slot = False
                continue
            while mfhilo_delay > 0:
                if delay_slot:
                    out.insert(mfhilo_loc, "\tnop")
                else:
                    out.append("\tnop")
                mfhilo_delay -= 1
            if prev_mul:
                out.append("\tnop")
            out.append(ln)
            prev_mul = True
            prev_mul_before_br = False
            delay_slot = False
            continue

        if ident in ("mul.s", "mul.d"):
            if delay_slot and not is_reorder and mfhilo_delay <= 0:
                br_ln = out.pop()
                if prev_mul_before_br:
                    out.append("\tnop")
                out.append(ln)
                out.append(br_ln)
                out.append("\tnop")
                prev_mul = True
                prev_mul_before_br = False
                delay_slot = False
                continue
            if mfhilo_delay > 0:
                mfhilo_delay -= 1
            if prev_mul:
                out.append("\tnop")
            out.append(ln)
            prev_mul = True
            prev_mul_before_br = False
            delay_slot = False
            continue

        if ident in ("div", "divu", "rem", "remu"):
            ops = [x.strip() for x in cp[len(ident):].split(",")]
            if (
                ident in ("div", "divu")
                and (len(ops) == 2 or (len(ops) == 3 and ops[0] in ("$0", "$zero")))
                and delay_slot
                and not is_reorder
                and mfhilo_delay <= 0
            ):
                br_ln = out.pop()
                if prev_mul_before_br:
                    out.append("\tnop")
                out.append(ln)
                out.append(br_ln)
                out.append("\tnop")
                prev_mul = False
                prev_mul_before_br = False
                delay_slot = False
                continue
            while mfhilo_delay > 0:
                if delay_slot:
                    out.insert(mfhilo_loc, "\tnop")
                else:
                    out.append("\tnop")
                mfhilo_delay -= 1
            if (
                ident in ("divu", "remu")
                and len(ops) == 3
                and ops[0] not in ("$0", "$zero")
                and ops[2].startswith("$")
            ):
                # Authentic KMC/asn64 expansion for 3-operand unsigned divu/remu:
                # emits `divu $0, rs, rt; bnez rt, 1f; nop; break 7; 1: mfhi/mflo rd`
                # instead of GNU gas's hoisted `bnez rt, 1f; divu $0, rs, rt; break 7`.
                asn64_div_seq += 1
                lbl = f".L_asn64_div_{asn64_div_seq}"
                rd_op, rs_op, rt_op = ops[0], ops[1], ops[2]
                mf_op = "mfhi" if ident == "remu" else "mflo"
                out.append(f"\tdivu\t$0,{rs_op},{rt_op}")
                out.append(f"\tbnez\t{rt_op},{lbl}")
                out.append("\tnop")
                out.append("\tbreak\t7,0")
                out.append(f"{lbl}:")
                out.append(f"\t{mf_op}\t{rd_op}")
                mfhilo_delay = 2
                mfhilo_loc = len(out)
            else:
                out.append(ln)
                if len(ops) == 3 and ops[0] not in ("$0", "$zero"):
                    mfhilo_delay = 2
                    mfhilo_loc = len(out)
            prev_mul = False
            prev_mul_before_br = False
            delay_slot = False
            continue

        if mfhilo_delay > 0:
            mfhilo_delay -= 1
        is_br = bool(ASN64_BRANCH_RE.match(cp))
        if ident == "b":
            # Authentic SN Systems asn64 assembles unconditional `b <lbl>`
            # (emitted e.g. by GCC mips.md ashldi3_internal) as `bgez $0,<lbl>` (0x0401),
            # whereas GNU gas assembles `b <lbl>` as `beq $0,$0,<lbl>` (0x1000).
            tgt = cp[1:].strip()
            if tgt:
                ln = f"\tbgez\t$0,{tgt}"
        out.append(ln)
        if is_br and is_reorder:
            out.append("\tnop")
            delay_slot = False
            prev_mul_before_br = False
        else:
            delay_slot = is_br and not is_reorder
            prev_mul_before_br = prev_mul if delay_slot else False
        prev_mul = False

    return "\n".join(out) + "\n"


def _apply_cop1_nop_lines(lines):
    """Insert hardware COP1 compare->branch hazard nops (including across cross-jump labels)."""
    prev_mnem = ""
    new_lines = []
    for ln in lines:
        s = ln.strip()
        if s == "#nop" and prev_mnem in COP1_CMP_MNEMS:
            new_lines.append("\tnop")
            prev_mnem = "nop"
            continue
        code_part = s.split("#", 1)[0].strip()
        if code_part and not code_part.startswith(".") and not code_part.endswith(":"):
            mnem = code_part.split()[0]
            if mnem in COP1_BR_MNEMS and prev_mnem in COP1_CMP_MNEMS:
                new_lines.append("\tnop")
            prev_mnem = mnem
        new_lines.append(ln)
    return new_lines


def fixup_sn64_asm(
    asm_text: str,
    section_name: str = ".text",
    flt_at: bool = False,
    cop1_nop: bool = False,
    rodata_fp: dict = None,
    rodata_fp_syms: set = None,
    flt_at_trunc: bool = False,
    li_fp_to_rodata: bool = False,
) -> str:
    lines = asm_text.splitlines()
    if cop1_nop:
        # Authentic asn64 behavior: `#nop` immediately following COP1 compare emits an actual `nop`,
        # and a COP1 branch (`bc1t/bc1f/bc1tl/bc1fl`) reached directly after a COP1 compare across
        # a cross-jump label (with no intervening instruction) also receives the hardware hazard `nop`.
        lines = _apply_cop1_nop_lines(lines)

    if rodata_fp and (rodata_fp.get("s") or rodata_fp.get("d")):
        by_func_raw = rodata_fp.get("by_func")
        if by_func_raw:
            by_func_copy = {
                fn: {
                    "s": {k: list(v) for k, v in sub.get("s", {}).items()},
                    "d": {k: list(v) for k, v in sub.get("d", {}).items()},
                }
                for fn, sub in by_func_raw.items()
            }
            pool_copy = None
        else:
            by_func_copy = None
            pool_copy = {
                "s": {k: list(v) for k, v in rodata_fp.get("s", {}).items()},
                "d": {k: list(v) for k, v in rodata_fp.get("d", {}).items()},
            }
        cur_ent_fn = None
        for idx, ln in enumerate(lines):
            if by_func_copy is not None:
                s_ln = ln.strip()
                if s_ln.startswith((".ent\t", ".ent ")):
                    parts_ent = s_ln.split()
                    if len(parts_ent) >= 2:
                        cur_ent_fn = parts_ent[1]
                    continue
                if s_ln.startswith((".end\t", ".end ")):
                    cur_ent_fn = None
                    continue
            m_li = LI_FP_RE.match(ln)
            if not m_li:
                continue
            ind, kind, freg, val_s, tail = m_li.groups()
            active_pool = by_func_copy.get(cur_ent_fn) if by_func_copy is not None else pool_copy
            if not active_pool:
                continue
            pmap = active_pool.get(kind)
            if not pmap:
                continue
            try:
                if val_s.startswith(("0x", "0X")):
                    bits = int(val_s, 16)
                else:
                    fv = float(val_s)
                    bits = (
                        struct.unpack(">I", struct.pack(">f", fv))[0]
                        if kind == "s"
                        else struct.unpack(">Q", struct.pack(">d", fv))[0]
                    )
            except (ValueError, OverflowError, struct.error):
                continue
            syms = pmap.get(bits)
            if not syms:
                continue
            sym_nm = syms.pop(0) if len(syms) > 1 else syms[0]
            lines[idx] = f"{ind}l.{kind}\t{freg},{sym_nm}{tail}"

    if li_fp_to_rodata:
        def _is_rodata_dir(ln_str: str) -> bool:
            st = ln_str.strip()
            return st == ".rdata" or bool(re.match(r"^\.section\s+\.r(?:o)?data\b", st))

        first_text_idx = next((k for k, ln in enumerate(lines) if ln.strip() == ".text"), 0)
        has_mid_rodata = any(_is_rodata_dir(lines[k]) for k in range(first_text_idx + 1, len(lines)))

        def _parse_li_fp_bits(kind: str, val_s: str):
            if val_s.startswith(("0x", "0X")):
                return int(val_s, 16)
            fv = float(val_s)
            return (
                struct.unpack(">I", struct.pack(">f", fv))[0]
                if kind == "s"
                else struct.unpack(">Q", struct.pack(">d", fv))[0]
            )

        def _append_lcfp_entry(buf: list, lbl: str, kind: str, bits: int) -> None:
            if kind == "s":
                buf.extend(["\t.align\t2", f"{lbl}:", f"\t.word\t0x{bits & 0xFFFFFFFF:08x}"])
            else:
                hi = (bits >> 32) & 0xFFFFFFFF
                lo = bits & 0xFFFFFFFF
                buf.extend(["\t.align\t3", f"{lbl}:", f"\t.word\t0x{hi:08x}", f"\t.word\t0x{lo:08x}"])

        lcfp_idx = 0
        if not has_mid_rodata:
            lcfp_lines = []
            for idx, ln in enumerate(lines):
                m_li = LI_FP_RE.match(ln)
                if not m_li:
                    continue
                ind, kind, freg, val_s, tail = m_li.groups()
                try:
                    bits = _parse_li_fp_bits(kind, val_s)
                except (ValueError, OverflowError, struct.error):
                    continue
                lbl = f"$LCFP{lcfp_idx}"
                lcfp_idx += 1
                if not lcfp_lines:
                    lcfp_lines.append("\t.rdata")
                _append_lcfp_entry(lcfp_lines, lbl, kind, bits)
                lines[idx] = f"{ind}l.{kind}\t{freg},{lbl}{tail}"
            if lcfp_lines:
                lcfp_lines.append("\t.text")
                lines[first_text_idx:first_text_idx] = lcfp_lines
        else:
            # Emit each float pool chunk before the next mid-function .rdata block (switch jump table) or .end
            new_lines = []
            pending_lcfp = []
            for idx, ln in enumerate(lines):
                s = ln.strip()
                if idx > first_text_idx and _is_rodata_dir(s) and pending_lcfp:
                    new_lines.append("\t.rdata")
                    new_lines.extend(pending_lcfp)
                    pending_lcfp = []
                elif (s.startswith((".end\t", ".end ")) or s == ".end") and pending_lcfp:
                    new_lines.append("\t.rdata")
                    new_lines.extend(pending_lcfp)
                    new_lines.append("\t.text")
                    pending_lcfp = []
                m_li = LI_FP_RE.match(ln)
                if m_li:
                    ind, kind, freg, val_s, tail = m_li.groups()
                    try:
                        bits = _parse_li_fp_bits(kind, val_s)
                    except (ValueError, OverflowError, struct.error):
                        new_lines.append(ln)
                        continue
                    lbl = f"$LCFP{lcfp_idx}"
                    lcfp_idx += 1
                    _append_lcfp_entry(pending_lcfp, lbl, kind, bits)
                    new_lines.append(f"{ind}l.{kind}\t{freg},{lbl}{tail}")
                else:
                    new_lines.append(ln)
            if pending_lcfp:
                new_lines.append("\t.rdata")
                new_lines.extend(pending_lcfp)
                new_lines.append("\t.text")
            lines = new_lines

    if rodata_fp_syms:
        # Restore 32-bit cc1 `li.s` delay-slot exclusion when @rodata_f32 symbols were split by 64-bit host cc1.
        i = 0
        in_noreorder = False
        while i < len(lines):
            si = lines[i].strip()
            if si in (".set\tnoreorder", ".set noreorder"):
                in_noreorder = True
                i += 1
                continue
            if si in (".set\treorder", ".set reorder"):
                in_noreorder = False
                i += 1
                continue
            m_lui = None if in_noreorder else LUI_HI_RE.match(lines[i])
            if m_lui and m_lui.group(2) in rodata_fp_syms:
                reg, sym = m_lui.group(1), m_lui.group(2)
                reg_re = re.compile(rf"{re.escape(reg)}\b")
                ds_pat = re.compile(
                    rf"^(\s*)l\.s\s+(\$f\d+)\s*,\s*%lo\({re.escape(sym)}\)\({re.escape(reg)}\)(.*)$"
                )
                nr = in_noreorder
                matched = None
                for j in range(i + 1, min(len(lines), i + 10)):
                    sj = lines[j].strip()
                    if sj in (".set\tnoreorder", ".set noreorder"):
                        nr = True
                        continue
                    if sj in (".set\treorder", ".set reorder"):
                        nr = False
                        continue
                    if sj in (".set\tnoat", ".set noat") or sj.endswith(":"):
                        break
                    cp = sj.split("#", 1)[0].strip()
                    if not cp or cp.startswith("."):
                        continue
                    if nr and BRANCH_JMP_RE.match(cp):
                        if not reg_re.search(cp):
                            for j_ds in range(j + 1, min(len(lines), j + 4)):
                                sds = lines[j_ds].strip()
                                if not sds or sds.startswith("#") or sds in (".set\tnomacro", ".set nomacro", ".set\tmacro", ".set macro"):
                                    continue
                                if sds.startswith(".") or sds.endswith(":"):
                                    break
                                m_ds = ds_pat.match(lines[j_ds])
                                if m_ds and _is_reg_dead_after(lines, j_ds + 1, reg, True):
                                    matched = (j, j_ds, m_ds.group(1), m_ds.group(2), m_ds.group(3))
                                break
                        break
                    if reg_re.search(cp):
                        break
                if matched is not None:
                    j_br, j_ds, ds_ind, freg, ds_tail = matched
                    lines[j_ds] = f"{ds_ind}nop"
                    lines[j_br:j_br] = [
                        "\t.set\tnoat",
                        f"\tlui\t$1,%hi({sym})",
                        f"\tlwc1\t{freg},%lo({sym})($1){ds_tail}",
                        "\t.set\tat",
                    ]
                    lines.pop(i)
                    continue
            i += 1

    if flt_at:
        # Reproduce win32-sn0001's float assembler-macro route:
        # collapse single-use `lui $rX, %hi(sym)` + `l.s/s.s $fN, %lo(sym)($rX)` -> `l.s/s.s $fN, sym`
        i = 0
        in_noreorder = False
        while i < len(lines):
            si = lines[i].strip()
            if si in (".set\tnoreorder", ".set noreorder"):
                in_noreorder = True
                i += 1
                continue
            if si in (".set\treorder", ".set reorder"):
                in_noreorder = False
                i += 1
                continue
            m_lui = LUI_HI_RE.match(lines[i])
            if m_lui:
                reg, sym = m_lui.group(1), m_lui.group(2)
                fp_op_pat = r"(?:l\.s|s\.s|l\.d|s\.d)" if flt_at_trunc else r"(?:l\.s|s\.s)"
                lo_pat = re.compile(rf"^(\s*{fp_op_pat}\s+\$f\d+\s*,\s*)%lo\({re.escape(sym)}\)\({re.escape(reg)}\)(.*)$")
                match_j = None
                reg_re = re.compile(rf"{re.escape(reg)}\b")
                nr = in_noreorder
                prev_ins = ""
                for j in range(i + 1, min(len(lines), i + 8)):
                    sj = lines[j].strip()
                    if sj in (".set\tnoreorder", ".set noreorder"):
                        nr = True
                        continue
                    if sj in (".set\treorder", ".set reorder"):
                        nr = False
                        continue
                    m_lo = lo_pat.match(lines[j])
                    if m_lo:
                        # Do not expand a 1-word %lo insn into a 2-word macro inside a branch delay slot.
                        if nr and BRANCH_JMP_RE.match(prev_ins):
                            break
                        match_j = (j, m_lo.group(1), m_lo.group(2), nr)
                        break
                    if reg_re.search(lines[j]) or sj.endswith(":"):
                        break
                    cp = sj.split("#", 1)[0].strip()
                    if cp and not cp.startswith("."):
                        prev_ins = cp
                if match_j is not None:
                    j, prefix, suffix, nr_at_j = match_j
                    if _is_reg_dead_after(lines, j + 1, reg, nr_at_j, flt_at_trunc=flt_at_trunc):
                        lines[j] = f"{prefix}{sym}{suffix}"
                        lines.pop(i)
                        continue
            i += 1

    out = []
    last_end_idx = -1
    in_rodata = False
    last_rodata_idx = -1
    for line in lines:
        s = line.strip()
        if s == ".rdata" or re.match(r"^\.section\s+\.r(?:o)?data\b", s):
            in_rodata = True
        elif s in (".text", ".data", ".sdata", ".bss", ".sbss", ".previous") or s.startswith((".section", ".ident", ".comm", ".lcomm")):
            in_rodata = False

        if section_name != ".text" and s == ".text":
            out.append(f'\t.section {section_name}, "ax", @progbits')
            continue
        m = MOVE_RE.match(line)
        if m:
            indent, rd, rs, tail = m.groups()
            out.append(f"{indent}addu\t{rd},{rs},$0{tail}")
        else:
            m_brk = BREAK7_RE.match(line)
            if m_brk:
                out.append(f"{m_brk.group(1)}break\t0,7{m_brk.group(2)}")
            else:
                out.append(line)

        if in_rodata and s and not s.startswith((".rdata", ".section", ".align", ".p2align", ".balign", "#")):
            last_rodata_idx = len(out)
        if line.lstrip().startswith(".size\t") or line.lstrip().startswith(".size ") or line.lstrip().startswith(".end\t") or line.lstrip().startswith(".end "):
            last_end_idx = len(out)

    if last_rodata_idx != -1:
        out.insert(last_rodata_idx, "__sn64_rodata_end:")
        if last_end_idx != -1 and last_end_idx >= last_rodata_idx:
            last_end_idx += 1
    if last_end_idx != -1:
        out.insert(last_end_idx, "__sn64_text_end:")
    return "\n".join(out) + "\n"


_ASM_ROT_INSTR_RE = re.compile(r"^\s+[a-z][a-z0-9.]*\s")


def apply_asm_window_rotation(asm_txt: str, asm_rot: tuple) -> tuple:
    """Apply a recorded L11 asm window rotation (run_start, k, s, rot) to normalized asm."""
    run_start, k, s, rot = (int(x) for x in asm_rot)
    if k < 3 or s < 0 or rot <= 0 or rot >= k:
        return None, f"asm_rot invalid parameters: {asm_rot!r}"
    lines = asm_txt.splitlines()

    def _is_instr(ln: str) -> bool:
        st = ln.strip()
        if not st or st.startswith((".", "#", "@")) or st.endswith(":"):
            return False
        return bool(_ASM_ROT_INSTR_RE.match(ln))

    idx = [i for i, ln in enumerate(lines) if _is_instr(ln)]
    runs, cur = [], [idx[0]] if idx else []
    for a, b in zip(idx, idx[1:]):
        if b == a + 1:
            cur.append(b)
        else:
            if len(cur) >= 3:
                runs.append(cur)
            cur = [b]
    if len(cur) >= 3:
        runs.append(cur)

    for run in runs:
        if run[0] == run_start:
            if s + k > len(run):
                return None, f"asm_rot spec overflow: run@L{run_start} len={len(run)} < s+k={s+k}"
            win = run[s : s + k]
            new = lines[:]
            for pos, srci in zip(win, win[rot:] + win[:rot]):
                new[pos] = lines[srci]
            return "\n".join(new) + "\n", ""
    return None, f"asm_rot spec miss: no instruction run starting at line {run_start}"


SYM_PROVIDE_RE = re.compile(r"^PROVIDE\((\w+)\s*=\s*0x([0-9a-fA-F]+)\);$")


def load_sym_ld_state(sym_ld_path: str, extra_ld_paths: tuple, db) -> tuple:
    """Read primary+secondary .ld symbol scripts without modifying disk; return (lines, pairs, extra_provides)."""
    existing_lines = []
    existing_pairs = set()
    extra_provides = []
    seen_names = set(db.all_symbols.values())
    for ldp in (sym_ld_path,) + tuple(extra_ld_paths):
        if not ldp or not os.path.exists(ldp):
            continue
        is_primary = (ldp == sym_ld_path)
        for ln in open(ldp):
            st = ln.strip()
            if not st:
                continue
            if is_primary:
                existing_lines.append(st + "\n")
            m = SYM_PROVIDE_RE.match(st)
            if m:
                nm, va = m.group(1), int(m.group(2), 16)
                if is_primary:
                    existing_pairs.add((nm, va))
                if va not in db.all_symbols and nm not in seen_names:
                    db.data_names[va] = nm
                    db.all_symbols[va] = nm
                    seen_names.add(nm)
                elif db.all_symbols.get(va) != nm and nm not in seen_names:
                    extra_provides.append((va, nm))
                    seen_names.add(nm)
    return existing_lines, existing_pairs, extra_provides


def write_temp_merged_sym_ld(tmpd: str, existing_lines: list, existing_pairs: set, db, extra_provides=()) -> str:
    """Write a complete temporary merged symbol linker script inside tmpd for read-only linking."""
    out_path = os.path.join(tmpd, "all_syms_run.ld")
    pairs_seen = set(existing_pairs)
    with open(out_path, "w") as f:
        f.writelines(existing_lines)
        for svma, snm in sorted(db.all_symbols.items()):
            if (snm, svma) not in pairs_seen:
                f.write(f"PROVIDE({snm} = 0x{svma:08x});\n")
                pairs_seen.add((snm, svma))
        for svma, snm in extra_provides:
            if (snm, svma) not in pairs_seen:
                f.write(f"PROVIDE({snm} = 0x{svma:08x});\n")
                pairs_seen.add((snm, svma))
    return out_path


def append_needed_syms_to_ld(
    sym_ld_path: str,
    existing_lines: list,
    existing_pairs: set,
    db,
    extra_provides: list,
    c_sources: list,
) -> int:
    """Append ONLY symbols referenced in c_sources (never blind-dumping SymbolDB on zero-match runs)."""
    if not c_sources:
        return 0
    used_tokens = set()
    for src in c_sources:
        if src:
            used_tokens.update(re.findall(r"\b[A-Za-z_]\w*\b", src))
    to_add = []
    for svma, snm in sorted(db.all_symbols.items()):
        if snm in used_tokens and (snm, svma) not in existing_pairs:
            to_add.append((snm, svma))
    for svma, snm in extra_provides:
        if snm in used_tokens and (snm, svma) not in existing_pairs:
            to_add.append((snm, svma))
    if not to_add:
        return 0
    new_lines = list(existing_lines)
    for snm, svma in to_add:
        if (snm, svma) not in existing_pairs:
            line = f"PROVIDE({snm} = 0x{svma:08x});\n"
            new_lines.append(line)
            existing_lines.append(line)
            existing_pairs.add((snm, svma))
    tmp_p = sym_ld_path + ".tmp"
    with open(tmp_p, "w") as f:
        f.writelines(new_lines)
    os.replace(tmp_p, sym_ld_path)
    return len(to_add)


def get_alloc_sections(o_path: str, allowed_section: str = ".text") -> dict:
    """Return {sec_name: sh_size} for any non-empty SHF_ALLOC section other than allowed_section."""
    _, extras, _ = inspect_obj_text_fast(o_path, allowed_section=allowed_section, need_relocs=False)
    return extras


def inspect_obj_text_fast(o_path: str, allowed_section: str = ".text", need_relocs: bool = True) -> tuple:
    """Read raw section bytes, extra alloc sections, and relocated word indices from ELF32 BE in one pass."""
    buf = open(o_path, "rb").read()
    if len(buf) < 52 or buf[:4] != b"\x7fELF" or buf[4] != 1 or buf[5] != 2:
        return b"", {"<invalid>": 1}, set()
    e_shoff, _, _, _, _, e_shentsize, e_shnum, e_shstrndx = struct.unpack_from(">IIHHHHHH", buf, 32)
    if e_shoff == 0 or e_shnum == 0 or e_shstrndx >= e_shnum:
        return b"", {"<invalid>": 1}, set()

    shdrs = [struct.unpack_from(">IIIIIIIIII", buf, e_shoff + i * e_shentsize) for i in range(e_shnum)]
    shstr_sh = shdrs[e_shstrndx]
    shstr = buf[shstr_sh[4] : shstr_sh[4] + shstr_sh[5]]

    extras = {}
    target_idx = None
    raw_text = b""
    for i, sh in enumerate(shdrs):
        sh_name, sh_type, sh_flags, _, sh_offset, sh_size = sh[:6]
        end = shstr.find(b"\x00", sh_name)
        nm = shstr[sh_name:end].decode("ascii", errors="replace")
        if nm == allowed_section:
            target_idx = i
            raw_text = buf[sh_offset : sh_offset + sh_size]
        elif (sh_flags & 0x2) and sh_size > 0 and nm not in (".reginfo", ".MIPS.abiflags", ".pdr"):
            extras[nm] = sh_size

    reloc_words = set()
    if need_relocs and target_idx is not None:
        for sh in shdrs:
            sh_type = sh[1]
            sh_offset, sh_size, _, sh_info, _, sh_entsize = sh[4:10]
            if sh_info != target_idx or sh_type not in (4, 9) or sh_size == 0:
                continue
            step = sh_entsize or (12 if sh_type == 4 else 8)
            for off in range(sh_offset, sh_offset + sh_size, step):
                r_offset = struct.unpack_from(">I", buf, off)[0]
                reloc_words.add(r_offset >> 2)
    return raw_text, extras, reloc_words


def preproc_c_to_i(c_path: str, i_path: str, include_dirs=(), defines=()) -> tuple:
    """Run GNU C preprocessor once onto i_path so multi-profile compiles reuse it cleanly."""
    cpp_cmd = ["cpp", "-P", "-undef", "-D__GNUC__=2", "-D_MIPS_SZINT=32", "-D_MIPS_SZLONG=32", "-D_MIPS_SZPTR=32"]
    for inc in include_dirs:
        cpp_cmd.extend(["-I", inc])
    for d in defines:
        cpp_cmd.append(f"-D{d}")
    cpp_cmd.extend([c_path, "-o", i_path])
    r_cpp = subprocess.run(cpp_cmd, capture_output=True, text=True)
    if r_cpp.returncode != 0:
        return False, r_cpp.stderr
    return True, ""


def count_unreloc_diff_words(got_bytes: bytes, retail_bytes: bytes, reloc_words: set) -> int:
    """Lower-bound word diff using ELF .o bytes by ignoring linker-relocated word indices."""
    na = len(got_bytes) // 4
    nb = len(retail_bytes) // 4
    wa = struct.unpack(f">{na}I", got_bytes[: 4 * na]) if na else ()
    wb = struct.unpack(f">{nb}I", retail_bytes[: 4 * nb]) if nb else ()
    diffs = abs(na - nb)
    for i in range(min(na, nb)):
        if i not in reloc_words and wa[i] != wb[i]:
            diffs += 1
    return diffs


def profile_family(prof_name: str) -> str:
    """Map compiler profile name to its base family for tier-B gating."""
    spec = PROFILES.get(prof_name)
    if not spec:
        return "other"
    cc = spec["cc"]
    if cc in ("egcs11b", "egcs111"):
        return "egcs"
    if cc in ("v3fz", "wbest"):
        return "sn64"
    if cc == "ido71":
        return "ido53"
    if cc in ("gcc295_fpfix", "gcc295_w32"):
        return "gcc295"
    return cc


def has_extra_alloc_sections(o_path: str, allowed_section: str = ".text") -> bool:
    """Return True if the ELF32 object contains any non-empty SHF_ALLOC section other than allowed_section."""
    return bool(get_alloc_sections(o_path, allowed_section=allowed_section))


def trim_elf32_be_text_section(o_path: str, section_name: str = ".text"):
    """Set target code/data section sh_addralign=4 and sh_size to exact end sentinel
    (__sn64_text_end / __sn64_rodata_end / __sn64_data_end or max STT_FUNC end)."""
    buf = bytearray(open(o_path, "rb").read())
    if buf[:4] != b"\x7fELF" or buf[4] != 1 or buf[5] != 2:
        return
    e_shoff, _, _, _, _, e_shentsize, e_shnum, e_shstrndx = struct.unpack_from(">IIHHHHHH", buf, 32)
    if e_shoff == 0 or e_shnum == 0:
        return

    def get_shdr(idx):
        off = e_shoff + idx * e_shentsize
        return struct.unpack_from(">IIIIIIIIII", buf, off)

    shstr_sh = get_shdr(e_shstrndx)
    shstr = bytes(buf[shstr_sh[4]:shstr_sh[4] + shstr_sh[5]])

    def sh_name_str(name_off):
        end = shstr.find(b"\x00", name_off)
        return shstr[name_off:end].decode("ascii", errors="replace")

    target_sec_idx = None
    rodata_sec_idxs = []
    symtab_sh = None
    strtab_bytes = b""
    for i in range(e_shnum):
        sh = get_shdr(i)
        nm = sh_name_str(sh[0])
        if nm == section_name:
            target_sec_idx = i
        elif nm in (".rdata", ".rodata"):
            rodata_sec_idxs.append(i)
        elif sh[1] == 2:  # SHT_SYMTAB
            symtab_sh = sh
            str_sh = get_shdr(sh[6])
            strtab_bytes = bytes(buf[str_sh[4]:str_sh[4] + str_sh[5]])

    if target_sec_idx is None and not rodata_sec_idxs:
        return

    exact_ends = {}
    max_func_end = 0
    if symtab_sh is not None:
        sym_off, sym_sz, sym_entsz = symtab_sh[4], symtab_sh[5], symtab_sh[9] or 16
        for pos in range(sym_off, sym_off + sym_sz, sym_entsz):
            st_name, st_value, st_size, st_info, st_other, st_shndx = struct.unpack_from(">IIIBBH", buf, pos)
            end_z = strtab_bytes.find(b"\x00", st_name)
            sname = strtab_bytes[st_name:end_z].decode("ascii", errors="replace")
            if sname in ("__sn64_text_end", "__sn64_rodata_end", "__sn64_data_end"):
                exact_ends[(st_shndx, sname)] = st_value
            if st_shndx == target_sec_idx and (st_info & 0xF) == 2 and st_size > 0:  # STT_FUNC
                max_func_end = max(max_func_end, st_value + st_size)

    def _apply_trim(sec_idx, sentinel_names, fallback_sz=0):
        sh_off_pos = e_shoff + sec_idx * e_shentsize
        sh = list(get_shdr(sec_idx))
        cur_size = sh[5]
        new_size = None
        for snm in sentinel_names:
            if (sec_idx, snm) in exact_ends:
                new_size = exact_ends[(sec_idx, snm)]
                break
        if new_size is None:
            new_size = fallback_sz if fallback_sz > 0 else cur_size
        sec_file_off = sh[4]
        if 0 < new_size <= cur_size and all(b == 0 for b in buf[sec_file_off + new_size : sec_file_off + cur_size]):
            sh[5] = new_size
        sh[8] = 4  # sh_addralign = 4
        struct.pack_into(">IIIIIIIIII", buf, sh_off_pos, *sh)

    if target_sec_idx is not None:
        _apply_trim(target_sec_idx, ("__sn64_text_end", "__sn64_data_end"), fallback_sz=max_func_end)
    for ridx in rodata_sec_idxs:
        _apply_trim(ridx, ("__sn64_rodata_end",), fallback_sz=0)
    open(o_path, "wb").write(buf)


def set_elf32_o32abi_bit(o_path: str):
    """Set EF_MIPS_ABI_O32 (0x00001000) in big-endian ELF32 e_flags (needed for IDO -mips3 -32)."""
    with open(o_path, "r+b") as f:
        hdr = f.read(40)
        if len(hdr) < 40 or hdr[:4] != b"\x7fELF" or hdr[4] != 1 or hdr[5] != 2:
            raise ValueError(f"Expected big-endian ELF32 object: {o_path}")
        flags = struct.unpack_from(">I", hdr, 36)[0]
        flags |= 0x00001000
        f.seek(36)
        f.write(struct.pack(">I", flags))


def _load_rodata_fp_for_source(c_path: str, rodata_meta_path: str = None) -> dict:
    rfp = parse_rodata_fp_directives(open(c_path, "r").read())
    if not (rfp.get("s") or rfp.get("d")) and rodata_meta_path and os.path.exists(rodata_meta_path):
        rfp = parse_rodata_fp_directives(open(rodata_meta_path, "r").read())
    return rfp


def rewrite_rodata_fp_to_externs(i_text: str, rodata_fp: dict) -> tuple:
    """Replace non-zero float/double literals with extern const symbols to bypass 64-bit host real.c corruption."""
    pool = {
        "s": {k: list(v) for k, v in (rodata_fp or {}).get("s", {}).items()},
        "d": {k: list(v) for k, v in (rodata_fp or {}).get("d", {}).items()},
    }
    needed_decls = {}
    unmapped = [False]

    def _repl(m):
        tok = m.group(0)
        is_f = bool(m.group(1))
        kind = "s" if is_f else "d"
        ctype = "float" if is_f else "double"
        num_s = tok[:-1] if is_f else tok
        try:
            fv = float(num_s)
            bits = struct.unpack(">I", struct.pack(">f", fv))[0] if is_f else struct.unpack(">Q", struct.pack(">d", fv))[0]
        except (ValueError, OverflowError, struct.error):
            unmapped[0] = True
            return tok
        if bits == 0:
            return tok
        pmap = pool[kind]
        syms = pmap.get(bits)
        if syms:
            sym = syms.pop(0) if len(syms) > 1 else syms[0]
            needed_decls[sym] = ctype
            return sym
        if num_s.startswith("-"):
            pos_bits = bits & (0x7FFFFFFF if is_f else 0x7FFFFFFFFFFFFFFF)
            syms = pmap.get(pos_bits)
            if syms:
                sym = syms.pop(0) if len(syms) > 1 else syms[0]
                needed_decls[sym] = ctype
                return f"(-{sym})"
        unmapped[0] = True
        return tok

    new_body = FP_LIT_RE.sub(_repl, i_text)
    if unmapped[0]:
        return i_text, False
    decls = [
        f"extern const {ct} {sym};"
        for sym, ct in sorted(needed_decls.items())
        if not re.search(rf"\bextern\b[^;]*\b{re.escape(sym)}\b", new_body)
    ]
    if not decls:
        return new_body, True
    return "\n".join(decls) + "\n" + new_body, True


def compile_c_with_profile(
    c_path: str,
    o_path: str,
    profile: str,
    include_dirs=(),
    defines=(),
    section_name: str = ".text",
    keep_s_path: str = None,
    rodata_meta_path: str = None,
    asm_rot=None,
    preproc_i_path: str = None,
):
    spec = PROFILES.get(profile)
    if spec is None:
        return False, f"unknown profile: {profile}"
    if spec.get("disabled"):
        return False, f"profile disabled (consolidated; see DISABLED_PROFILES): {profile}"
    rodata_fp = _load_rodata_fp_for_source(c_path, rodata_meta_path=rodata_meta_path)
    has_rodata_fp = bool(rodata_fp.get("s") or rodata_fp.get("d"))
    env = _tool_env()

    if spec["kind"] == "ido":
        cc_bin = IDO53_CC if spec["cc"] == "ido53" else IDO71_CC
        if not os.path.exists(cc_bin):
            return False, f"IDO binary missing: {cc_bin}"
        with tempfile.TemporaryDirectory(prefix="ido_") as tmpd:
            tmp_o = os.path.join(tmpd, "ido_raw.o")
            cmd = [cc_bin, "-c", "-G", "0"] + list(spec["ido_flags"]) + ["-non_shared"]
            for inc in include_dirs:
                cmd.extend(["-I", inc])
            for d in defines:
                cmd.append(f"-D{d}")
            cmd.extend([c_path, "-o", tmp_o])
            r = subprocess.run(cmd, capture_output=True, text=True, env=env)
            if r.returncode != 0 or not os.path.exists(tmp_o):
                return False, f"ido failed:\n{r.stderr or r.stdout}"
            oc_cmd = [
                OBJCOPY,
                "--remove-section=.mdebug",
                "--remove-section=.gptab.bss",
                "--remove-section=.gptab.data",
            ]
            if section_name != ".text":
                oc_cmd.extend(["--rename-section", f".text={section_name}"])
            oc_cmd.extend([tmp_o, o_path])
            r_oc = subprocess.run(oc_cmd, capture_output=True, text=True, env=env)
            if r_oc.returncode != 0 or not os.path.exists(o_path):
                return False, f"objcopy failed:\n{r_oc.stderr}"
            trim_elf32_be_text_section(o_path, section_name=section_name)
            if spec.get("set_o32abi"):
                set_elf32_o32abi_bit(o_path)
        return True, ""

    cc_key = spec["cc"]
    if has_rodata_fp and cc_key in ("gcc295", "egcs11b", "egcs111") and not spec.get("rodata_fp_extern"):
        return False, f"profile {profile} skips @rodata_fp (64-bit host float-literal bug)"
    cc_map = {
        "sn64": SN64_CC1,
        "v3fz": V3FZ_CC1,
        "wbest": WBEST_CC1,
        "gcc281": GCC281_CC1,
        "kmc": KMC_CC1,
        "egcs": EGCS_CC1,
        "egcs11b": EGCS11B_CC1,
        "egcs111": EGCS111_CC1,
        "gcc295": GCC295_CC1,
        "gcc295_fpfix": GCC295_FPFIX_CC1,
        "gcc295_w32": GCC295_W32_CC1,
        "gcc2951_w32": GCC2951_W32_CC1,
    }
    cc1 = cc_map[cc_key]
    if not os.path.exists(cc1):
        return False, f"cc1 binary missing: {cc1}"
    if cc_key == "v3fz":
        env["SN_ZEROFRAME"] = "1"
    elif cc_key == "wbest":
        env.update({
            "SN_ZEROFRAME": "1",
            "RM81_FPROUTE": "1",
            "RM81_STROUTE": "1",
            "RM81_SCRATCH": "1",
            "RM83_CALLS": "hi1",
        })

    with tempfile.TemporaryDirectory(prefix="sn64_") as tmpd:
        i_path = os.path.join(tmpd, "in.i")
        raw_s_path = os.path.join(tmpd, "raw.s")
        norm_s_path = keep_s_path or os.path.join(tmpd, "norm.s")

        if preproc_i_path is not None:
            cc1_in_path = preproc_i_path
        else:
            ok_cpp, err_cpp = preproc_c_to_i(c_path, i_path, include_dirs=include_dirs, defines=defines)
            if not ok_cpp:
                return False, f"cpp failed:\n{err_cpp}"
            cc1_in_path = i_path

        rodata_fp_for_asm = rodata_fp
        rodata_fp_syms = None
        if cc_key in ("gcc295", "egcs11b", "egcs111") and spec.get("rodata_fp_extern"):
            new_i, fp_ok = rewrite_rodata_fp_to_externs(open(cc1_in_path, "r").read(), rodata_fp)
            if not fp_ok:
                return False, f"profile {profile} has unmapped non-zero float literal on 64-bit host"
            open(i_path, "w").write(new_i)
            cc1_in_path = i_path
            rodata_fp_for_asm = None
            if spec.get("rodata_fp_li_s") and rodata_fp and rodata_fp.get("s"):
                rodata_fp_syms = {sym for syms in rodata_fp["s"].values() for sym in syms}

        cc1_cmd = [cc1, "-quiet", "-G", "0"] + list(spec["cc_flags"]) + [cc1_in_path, "-o", raw_s_path]
        r_cc1 = subprocess.run(cc1_cmd, capture_output=True, text=True, env=env)
        if r_cc1.returncode != 0 or not os.path.exists(raw_s_path):
            return False, f"cc1 failed:\n{r_cc1.stderr}"

        raw_asm = open(raw_s_path, "r").read()
        if spec.get("asn64"):
            if spec.get("cop1_nop"):
                # Run COP1 compare->branch hazard insertion BEFORE asn64 delay-slot mul hoisting,
                # matching real single-pass asn64 (prevents hoisted mul.s from masking c.*.s->bc1*l).
                raw_asm = "\n".join(_apply_cop1_nop_lines(raw_asm.splitlines())) + "\n"
            raw_asm = apply_asn64_rules(raw_asm)
        asm_txt = fixup_sn64_asm(
            raw_asm,
            section_name=section_name,
            flt_at=bool(spec.get("flt_at", False)),
            cop1_nop=bool(spec.get("cop1_nop", False)),
            rodata_fp=rodata_fp_for_asm,
            rodata_fp_syms=rodata_fp_syms,
            flt_at_trunc=bool(spec.get("flt_at_trunc", False)),
            li_fp_to_rodata=bool(spec.get("li_fp_to_rodata", False)),
        )
        if asm_rot is not None:
            asm_txt, rot_err = apply_asm_window_rotation(asm_txt, asm_rot)
            if asm_txt is None:
                return False, rot_err
        open(norm_s_path, "w").write(asm_txt)

        gas_arch = spec.get("gas_arch", "vr4300")
        if gas_arch == "vr4300":
            gas_cmd = [GAS, "-EB", "-march=vr4300", "-mtune=vr4300", "-mabi=32", "-G", "0"] + list(spec.get("gas_flags", []))
        else:
            gas_cmd = [GAS, "-EB", f"-march={gas_arch}", "-mabi=32", "-G", "0"] + list(spec.get("gas_flags", []))
        for inc in include_dirs:
            gas_cmd.extend(["-I", inc])
        gas_cmd.extend(["-o", o_path, norm_s_path])
        r_gas = subprocess.run(gas_cmd, capture_output=True, text=True, env=env)
        if r_gas.returncode != 0:
            return False, f"gas failed:\n{r_gas.stderr}"

        trim_elf32_be_text_section(o_path, section_name=section_name)

    return True, ""


def run_cc1_whitebox_diag(c_path: str, profile: str, out_dir: str, include_dirs=(), defines=()) -> dict:
    """Run white-box RTL dumps + cc1_diag instrumentation for a candidate C file (asserting zero codegen perturbation)."""
    spec = PROFILES.get(profile)
    if not spec or spec["kind"] != "gcc":
        return {"ok": False, "error": f"whitebox diag requires GCC profile; got {profile}"}
    cc_key = spec["cc"]
    cc_map = {
        "sn64": SN64_CC1,
        "v3fz": V3FZ_CC1,
        "wbest": WBEST_CC1,
        "gcc281": GCC281_CC1,
        "kmc": KMC_CC1,
        "egcs": EGCS_CC1,
        "egcs11b": EGCS11B_CC1,
        "egcs111": EGCS111_CC1,
        "gcc295": GCC295_CC1,
        "gcc295_fpfix": GCC295_FPFIX_CC1,
        "gcc295_w32": GCC295_W32_CC1,
        "gcc2951_w32": GCC2951_W32_CC1,
    }
    stock_cc1 = cc_map[cc_key]
    if not os.path.exists(stock_cc1):
        return {"ok": False, "error": f"cc1 binary missing: {stock_cc1}"}
    diag_map = {
        "gcc295": GCC295_DIAG_CC1,
        "gcc295_fpfix": GCC295_FPFIX_DIAG_CC1,
        "gcc295_w32": GCC295_W32_DIAG_CC1,
    }
    diag_cand = diag_map.get(cc_key)
    use_diag_bin = bool(diag_cand and os.path.exists(diag_cand))
    diag_cc1 = diag_cand if use_diag_bin else stock_cc1

    env = _tool_env()
    if cc_key == "v3fz":
        env["SN_ZEROFRAME"] = "1"
    elif cc_key == "wbest":
        env.update({
            "SN_ZEROFRAME": "1",
            "RM81_FPROUTE": "1",
            "RM81_STROUTE": "1",
            "RM81_SCRATCH": "1",
            "RM83_CALLS": "hi1",
        })

    os.makedirs(out_dir, exist_ok=True)
    i_path = os.path.join(out_dir, "in.i")
    stock_s_path = os.path.join(out_dir, "stock.s")
    diag_s_path = os.path.join(out_dir, "diag.s")
    log_path = os.path.join(out_dir, "cc1_diag.log")
    if os.path.exists(log_path):
        os.remove(log_path)

    ok_cpp, err_cpp = preproc_c_to_i(c_path, i_path, include_dirs=include_dirs, defines=defines)
    if not ok_cpp:
        return {"ok": False, "error": f"cpp failed:\n{err_cpp}"}

    rodata_fp = _load_rodata_fp_for_source(c_path)
    if cc_key in ("gcc295", "egcs11b", "egcs111") and spec.get("rodata_fp_extern"):
        new_i, fp_ok = rewrite_rodata_fp_to_externs(open(i_path, "r").read(), rodata_fp)
        if not fp_ok:
            return {"ok": False, "error": f"profile {profile} has unmapped non-zero float literal on 64-bit host"}
        open(i_path, "w").write(new_i)

    r_stock = subprocess.run([stock_cc1, "-quiet", "-G", "0"] + list(spec["cc_flags"]) + ["in.i", "-o", "stock.s"], cwd=out_dir, capture_output=True, text=True, env=env)
    if r_stock.returncode != 0 or not os.path.exists(stock_s_path):
        return {"ok": False, "error": f"stock cc1 failed:\n{r_stock.stderr}"}

    env_diag = dict(env)
    if use_diag_bin:
        env_diag["IJIM_CC1_DIAG_LOG"] = log_path
    r_diag = subprocess.run(
        [diag_cc1, "-quiet", "-G", "0"] + list(spec["cc_flags"]) + ["-dL", "-dc", "-dl", "-dg", "-dR", "in.i", "-o", "diag.s"],
        cwd=out_dir,
        capture_output=True,
        text=True,
        env=env_diag,
    )
    if r_diag.returncode != 0 or not os.path.exists(diag_s_path):
        return {"ok": False, "error": f"diag cc1 failed:\n{r_diag.stderr}"}

    byte_exact = open(stock_s_path, "rb").read() == open(diag_s_path, "rb").read()
    rtl_dumps = {}
    for sfx in ("loop", "combine", "lreg", "greg", "sched2"):
        for base_nm in (f"in.i.{sfx}", f"in.{sfx}"):
            dp = os.path.join(out_dir, base_nm)
            if os.path.exists(dp):
                rtl_dumps[sfx] = dp
                break

    return {
        "ok": True,
        "profile": profile,
        "cc_key": cc_key,
        "c_path": c_path,
        "used_cc1_diag": use_diag_bin,
        "byte_exact_diag_cc1": byte_exact,
        "log_path": log_path if os.path.exists(log_path) else None,
        "stock_s_path": stock_s_path,
        "diag_s_path": diag_s_path,
        "rtl_dumps": rtl_dumps,
        "out_dir": out_dir,
    }


def _strip_comments_preserve(text):
    return re.sub(r"/\*.*?\*/|//[^\n]*", " ", text, flags=re.S)


def _strip_rodata_directives(text):
    text = re.sub(r"/\*[^*]*@rodata_f(?:32|64)\b.*?\*/", "", text, flags=re.S)
    text = re.sub(r"//[^\n]*@rodata_f(?:32|64)[^\n]*", "", text)
    return text


def _skip_c_literal(text, i):
    # text[i] is a quote; return index just past the closing quote.
    q = text[i]
    j = i + 1
    while j < len(text):
        if text[j] == "\\":
            j += 2
            continue
        if text[j] == q:
            return j + 1
        j += 1
    return j


def _skip_c_comment(text, i):
    if text.startswith("/*", i):
        j = text.find("*/", i + 2)
        return len(text) if j < 0 else j + 2
    if text.startswith("//", i):
        j = text.find("\n", i + 2)
        return len(text) if j < 0 else j
    return i


def _find_func_name_in_header(header_clean):
    # First '(' whose preceding identifier (skipping whitespace only) exists.
    for m in re.finditer(r"\(", header_clean):
        p = m.start()
        q = p - 1
        while q >= 0 and header_clean[q] in " \t\r\n":
            q -= 1
        end = q + 1
        while q >= 0 and (header_clean[q].isalnum() or header_clean[q] == "_"):
            q -= 1
        name = header_clean[q + 1:end]
        if name and not name[0].isdigit() and name not in ("if", "for", "while", "switch", "sizeof", "return"):
            return name, p
    return None, -1


def _matching_paren(text, open_idx):
    depth = 0
    j = open_idx
    while j < len(text):
        c = text[j]
        if c in "\"'":
            j = _skip_c_literal(text, j)
            continue
        if c == "/" and j + 1 < len(text) and text[j + 1] in "*/":
            j = _skip_c_comment(text, j)
            continue
        if c == "(":
            depth += 1
        elif c == ")":
            depth -= 1
            if depth == 0:
                return j
        j += 1
    return -1


def _externify_var_decl(core_text):
    # Cut at first top-level '=' (depth 0 outside literals/comments).
    depth_paren = depth_brack = depth_brace = 0
    j = 0
    cut = -1
    t = core_text
    while j < len(t):
        c = t[j]
        if c in "\"'":
            j = _skip_c_literal(t, j)
            continue
        if c == "/" and j + 1 < len(t) and t[j + 1] in "*/":
            j = _skip_c_comment(t, j)
            continue
        if c == "(":
            depth_paren += 1
        elif c == ")":
            depth_paren -= 1
        elif c == "[":
            depth_brack += 1
        elif c == "]":
            depth_brack -= 1
        elif c == "{":
            depth_brace += 1
        elif c == "}":
            depth_brace -= 1
        elif c == "=" and depth_paren == 0 and depth_brack == 0 and depth_brace == 0:
            # ignore ==, >=, <=, !=
            nxt = t[j + 1] if j + 1 < len(t) else ""
            prv = t[j - 1] if j > 0 else ""
            if nxt != "=" and prv not in ("=", ">", "<", "!", "+", "-", "*", "/", "%", "&", "|", "^", "~"):
                cut = j
                break
        j += 1
    decl = t[:cut].rstrip() if cut >= 0 else t.rstrip()
    if decl.endswith(";"):
        decl = decl[:-1].rstrip()
    decl = _strip_comments_preserve(decl).strip()
    # Collapse internal whitespace/newlines for a clean one-line extern.
    decl = re.sub(r"\s+", " ", decl).strip()
    if re.match(r"^static\b", decl):
        decl = "extern " + re.sub(r"^static\s+", "", decl)
    elif not re.match(r"^extern\b", decl):
        decl = "extern " + decl
    return decl + ";"


def _collect_header_type_names(header_names, include_dirs, defined_guards=()):
    """Collect typedef alias names and struct/union/enum tag names defined in included headers."""
    names = set()
    visited = set()
    guards = set(defined_guards)

    def _find_hdr(hname):
        for d in include_dirs or ():
            p = os.path.join(d, hname)
            if os.path.isfile(p):
                return p
        return None

    def _scan_file(hname):
        if hname in visited:
            return
        visited.add(hname)
        hp = _find_hdr(hname)
        if not hp:
            return
        txt = open(hp, "r", errors="replace").read()
        # Honor simple top-level #ifndef GUARD include guard if already defined by target member.
        m_g = re.match(r"\s*(?:/\*.*?\*/\s*)*#\s*ifndef\s+([A-Za-z_]\w*)", txt, flags=re.S)
        if m_g and m_g.group(1) in guards:
            return
        clean = re.sub(r"/\*.*?\*/", " ", txt, flags=re.S)
        clean = re.sub(r"//[^\n]*", " ", clean)
        for inc_m in re.finditer(r'(?m)^[ \t]*#[ \t]*include[ \t]+"([^"]+)"', clean):
            _scan_file(inc_m.group(1))
        for tm in re.finditer(r"\b(?:struct|union|enum)\s+([A-Za-z_]\w*)\s*\{", clean):
            names.add(tm.group(1))
        # Multi-line or single-line typedef ... } Alias; or typedef ... Alias;
        for tm in re.finditer(r"\}\s*([A-Za-z_]\w*)\s*;", clean):
            names.add(tm.group(1))
        for ln in clean.splitlines():
            s = ln.strip()
            if s.startswith("typedef ") and s.endswith(";") and "{" not in s and "}" not in s:
                mfp = re.search(r"\(\s*\*\s*([A-Za-z_]\w*)\s*\)", s)
                if mfp:
                    names.add(mfp.group(1))
                else:
                    pre = s[:-1].split("[")[0]
                    ids = re.findall(r"[A-Za-z_]\w*", pre)
                    if ids:
                        names.add(ids[-1])

    for hn in header_names:
        _scan_file(hn)
    return names


def _type_def_names(clean):
    """Extract typedef alias and/or struct/union/enum tag names defined by a top-level type def."""
    out_n = set()
    for tm in re.finditer(r"\b(?:struct|union|enum)\s+([A-Za-z_]\w*)\s*\{", clean):
        out_n.add(tm.group(1))
    if re.match(r"typedef\b", clean):
        if "}" in clean:
            tail = clean.rsplit("}", 1)[1]
            for nm in re.findall(r"[A-Za-z_]\w*", tail):
                out_n.add(nm)
        else:
            mfp = re.search(r"\(\s*\*\s*([A-Za-z_]\w*)\s*\)", clean)
            if mfp:
                out_n.add(mfp.group(1))
            else:
                pre = clean.rstrip(";").split("[")[0]
                ids = re.findall(r"[A-Za-z_]\w*", pre)
                if ids:
                    out_n.add(ids[-1])
    return out_n


def slice_c_for_func(src_text: str, target_fn: str, include_dirs=()) -> str:
    """Slice a multi-function pure-C file down to one target function.

    Comment/string/char-literal/brace-depth aware top-level slicer:
    - keeps typedefs, tagged types, externs, prototypes, preprocessor
      directives (in place) and static-inline helpers verbatim;
    - keeps the target function body verbatim (name matched pre- or
      post-object-like-macro expansion);
    - turns every other function definition into a prototype (`;`);
    - strips @rodata_f32/@rodata_f64 directives that do not belong to
      the target (trivia preceding non-target items and bodies dropped);
    - extern-ifies variable definitions owned by non-target members
      (ownership from /* --- member N: NAME --- */ markers when present).
    Works identically for GCC and IDO profiles (pure text transform
    before preprocessing, so both see only the target body).
    """
    if not target_fn:
        raise ValueError("slice_c_for_func: empty target_fn")
    # Object-like macro alias maps (for #define orig real renaming).
    fwd = {}
    rev = {}
    for m in re.finditer(r"(?m)^[ \t]*#[ \t]*define[ \t]+([A-Za-z_]\w*)(?![ \t]*\()[ \t]+([^/\n]+?)[ \t]*$", src_text):
        nm = m.group(1)
        repl = m.group(2).strip()
        # strip trailing comment from replacement (roughly)
        repl = re.sub(r"/\*.*$", "", repl).strip()
        fwd[nm] = repl
        if re.fullmatch(r"[A-Za-z_]\w*", repl or ""):
            rev.setdefault(repl, nm)
    has_markers = "--- member" in src_text

    def _name_matches(candidate):
        if candidate is None:
            return False
        if candidate == target_fn:
            return True
        if fwd.get(candidate) == target_fn:
            return True
        if rev.get(target_fn) == candidate:
            return True
        if fwd.get(target_fn) == candidate:
            return True
        return False

    def _filter_trivia(text, owner):
        # @rodata directives belong to the member section they appear in
        # (typically at the top of that member's text, before its typedefs).
        # Keep them only when that section is the target's; with no member
        # markers at all, keep everything (single-function file assumption).
        if owner is None:
            return text if not has_markers else _strip_rodata_directives(text)
        return text if _name_matches(owner) else _strip_rodata_directives(text)

    def _extern_var_name(clean):
        body = re.sub(r"^extern\b", "", clean).strip()
        m = re.search(r"\(\*\s*([A-Za-z_]\w*)", body)
        if m:
            return m.group(1)
        body = body.rstrip(";")
        body = re.split(r"\[|=", body)[0]
        ids = re.findall(r"[A-Za-z_]\w*", body)
        return ids[-1] if ids else None

    def _expand_name(nm, mstate):
        if nm is None:
            return None
        seen_e = set()
        cur = nm
        while cur in mstate and cur not in seen_e:
            seen_e.add(cur)
            nxt = mstate[cur].strip()
            if re.fullmatch(r"[A-Za-z_]\w*", nxt):
                cur = nxt
            else:
                break
        return cur

    # Pre-scan single-line extern VARIABLE and FUNCTION declarations in one
    # unified ordinary-identifier namespace (functions and variables cannot
    # share a name in C, and fn-ptr variables like `extern void (*cb)(void);`
    # may collide with `extern void *cb;` across members): target member wins.
    chosen_extern_sigs = {}
    _target_extern_sigs = {}
    _pre_macro = {}
    _pre_member = None
    _MEMBER_MARKER_RE = re.compile(r"---\s*member\s*\d+(?:\s*\([^)]*\))?\s*(?::\s*([A-Za-z_]\w*))?\s*---")

    def _extern_sym_name(clean_decl):
        body = re.sub(r"^extern\b", "", clean_decl).strip()
        mfp = re.match(r"^[^()]*\(\s*\*\s*([A-Za-z_]\w*)\s*(?:\[[^\]]*\])?\s*\)", body)
        if mfp:
            return mfp.group(1)
        fnm, fpidx = _find_func_name_in_header(clean_decl)
        if fnm and fpidx >= 0 and _matching_paren(clean_decl, fpidx) >= 0 and "=" not in clean_decl:
            return fnm
        return _extern_var_name(clean_decl)

    for _raw in src_text.splitlines():
        _s = _raw.strip()
        _mm = _MEMBER_MARKER_RE.search(_s)
        if _mm and _mm.group(1):
            _pre_member = _mm.group(1)
            continue
        _dm = re.match(r"#\s*define\s+([A-Za-z_]\w*)(?![ \t]*\()[ \t]+(.*)$", _s)
        if _dm:
            _pre_macro[_dm.group(1)] = re.sub(r"/\*.*$", "", _dm.group(2)).strip()
            continue
        _um = re.match(r"#\s*undef\s+([A-Za-z_]\w*)", _s)
        if _um:
            _pre_macro.pop(_um.group(1), None)
            continue
        if ";" in _s and not _s.startswith(("#", "//", "/*", "*")):
            for _part in _s.split(";"):
                _ps = _part.strip()
                if not _ps:
                    continue
                if _ps.startswith("extern "):
                    _ps_semi = _ps + ";"
                    _clean_s = _strip_comments_preserve(_ps_semi)
                    _sym = _extern_sym_name(_clean_s)
                    if _sym:
                        _esym = _expand_name(_sym, _pre_macro)
                        _exp = re.sub(r"[A-Za-z_]\w*", lambda m: _pre_macro.get(m.group(0), m.group(0)), _ps_semi)
                        _exp = re.sub(r"\bsigned\s+int\b", "int", _exp)
                        _sig = re.sub(r"\s+", " ", _strip_comments_preserve(_exp)).strip()
                        chosen_extern_sigs.setdefault(_esym, _sig)
                        if _pre_member is not None and _name_matches(_pre_member):
                            _target_extern_sigs.setdefault(_esym, _sig)
                elif (
                    "(" in _ps
                    and ")" in _ps
                    and "=" not in _ps
                    and "{" not in _ps
                    and "}" not in _ps
                    and not _ps.startswith(("typedef ", "struct ", "union ", "enum ", "return ", "if", "for", "while", "switch", "else", "case "))
                    and not _raw.startswith((" ", "\t"))
                ):
                    _ps_semi = _ps + ";"
                    _clean_s = _strip_comments_preserve(_ps_semi)
                    _fnm, _fpidx = _find_func_name_in_header(_clean_s)
                    if _fnm and _fpidx >= 0 and _matching_paren(_clean_s, _fpidx) >= 0:
                        _efn = _expand_name(_fnm, _pre_macro)
                        _exp = re.sub(r"[A-Za-z_]\w*", lambda m: _pre_macro.get(m.group(0), m.group(0)), _ps_semi)
                        _exp = re.sub(r"\bsigned\s+int\b", "int", _exp)
                        _sig = re.sub(r"\s+", " ", _strip_comments_preserve(_exp)).strip()
                        chosen_extern_sigs.setdefault(_efn, _sig)
                        if _pre_member is not None and _name_matches(_pre_member):
                            _target_extern_sigs.setdefault(_efn, _sig)
    chosen_extern_sigs.update(_target_extern_sigs)
    kept_extern_names = set()

    # Collect target member's raw tokens, #include headers, and #define *_H guards
    # (used when has_markers is True to scope headers, externs, and header-defined types).
    target_tokens = set()
    target_includes = []
    other_includes = []
    target_guards = set()
    if has_markers:
        _cur_m = None
        _t_lines = []
        for _raw in src_text.splitlines():
            _mm = _MEMBER_MARKER_RE.search(_raw)
            if _mm and _mm.group(1):
                _cur_m = _mm.group(1)
                continue
            _im = re.match(r'^\s*#\s*include\s+"([^"]+)"', _raw)
            if _cur_m is not None and _name_matches(_cur_m):
                _t_lines.append(_raw)
                if _im:
                    target_includes.append(_im.group(1))
                _gm = re.match(r"^\s*#\s*define\s+([A-Za-z_]\w*_H)\b", _raw)
                if _gm and not target_includes:
                    target_guards.add(_gm.group(1))
            elif _cur_m is not None and _im:
                other_includes.append(_im.group(1))
        _t_txt = "\n".join(_t_lines)
        target_tokens = set(re.findall(r"[A-Za-z_]\w*", _t_txt))
        # Expand target-local #define aliases into target_tokens too.
        for _k, _v in list(fwd.items()):
            if _k in target_tokens and re.fullmatch(r"[A-Za-z_]\w*", _v or ""):
                target_tokens.add(_v)
        # Expand types referenced by chosen extern declarations of symbols used in target
        # (so a deduped `extern ColdTblState coldtbl_ptr;` pulls `ColdTblState` into target_tokens).
        for _esym, _esig in chosen_extern_sigs.items():
            if _esym in target_tokens:
                target_tokens.update(re.findall(r"[A-Za-z_]\w*", _esig))
        # Also transitively expand nested struct/typedef tokens from any typedef block
        # whose defined name is in target_tokens.
        _tdef_blocks = [
            (_type_def_names(m.group(0)), set(re.findall(r"[A-Za-z_]\w*", m.group(0))))
            for m in re.finditer(r"typedef\s+(?:struct|union|enum)[^{;]*\{[^}]*\}\s*[A-Za-z_]\w*\s*;", src_text, flags=re.S)
        ]
        for _ in range(4):
            _before = len(target_tokens)
            for _dn, _dtoks in _tdef_blocks:
                if _dn & target_tokens:
                    target_tokens.update(_dtoks)
            if len(target_tokens) == _before:
                break
    header_type_names = (
        _collect_header_type_names(target_includes, include_dirs, defined_guards=target_guards)
        if target_includes
        else set()
    )
    dropped_header_type_names = (
        _collect_header_type_names(other_includes, include_dirs, defined_guards=("IJIM_TYPES_H",)) - header_type_names
        if other_includes
        else set()
    )
    dropped_local_type_names = set()

    out = []
    deferred_other_typedefs = []
    deferred_other_externs = []
    flushed_other_decls = False
    target_includes_seen = 0
    _PRIMITIVE_TYPEDEFS = {
        "u8", "s8", "u16", "s16", "u32", "s32", "u64", "s64", "f32", "f64",
        "uchar", "ushort", "uint", "ulong", "byte", "sbyte", "word", "dword",
        "qword", "longlong", "ulonglong", "undefined", "undefined1", "undefined2",
        "undefined3", "undefined4", "undefined8", "int3", "uint3", "pointer",
        "string", "code", "bool",
    }
    n = len(src_text)
    i = 0
    current_member = None
    target_found = False
    macro_state = {}
    seen_type_sigs = set()

    def _expanded_signature(text, state=None):
        _st = macro_state if state is None else state

        def _sub(m):
            return _st.get(m.group(0), m.group(0))
        expanded = re.sub(r"[A-Za-z_]\w*", _sub, text)
        expanded = re.sub(r"\bsigned\s+int\b", "int", expanded)
        return re.sub(r"\s+", " ", _strip_comments_preserve(expanded)).strip()

    def _scan_trivia(pos):
        nonlocal current_member
        start = pos
        while pos < n:
            c = src_text[pos]
            if c in " \t\r\n":
                pos += 1
                continue
            if c == "/" and pos + 1 < n and src_text[pos + 1] in "*/":
                nxt = _skip_c_comment(src_text, pos)
                segment = src_text[pos:nxt]
                mm = _MEMBER_MARKER_RE.search(segment)
                if mm and mm.group(1):
                    current_member = mm.group(1)
                pos = nxt
                continue
            break
        return src_text[start:pos], pos

    while i < n:
        trivia, i = _scan_trivia(i)
        # Once target function has been emitted and we cross into a following
        # member section, nothing after the target member is needed.
        if has_markers and target_found and current_member is not None and not _name_matches(current_member):
            break
        if i >= n:
            out.append(_filter_trivia(trivia, current_member))
            break
        # Preprocessor directive at top level: keep in place (logical line),
        # except member-scoped #include / *_H guard defines from non-target members.
        if src_text[i] == "#":
            j = i
            while j < n:
                nl = src_text.find("\n", j)
                if nl < 0:
                    j = n
                    break
                # continuation if backslash (ignoring trailing ws/\r) before newline
                k = nl - 1
                if k >= i and src_text[k] == "\r":
                    k -= 1
                if k >= i and src_text[k] == "\\":
                    j = nl + 1
                    continue
                j = nl + 1
                break
            directive = src_text[i:j]
            is_other_member = has_markers and current_member is not None and not _name_matches(current_member)
            _inc_m = re.match(r'^[ \t]*#[ \t]*include[ \t]+"([^"]+)"', directive)
            _grd_m = re.match(r"^[ \t]*#[ \t]*define[ \t]+([A-Za-z_]\w*_H)\b", directive)
            if is_other_member and (_inc_m or _grd_m):
                out.append(_filter_trivia(trivia, current_member))
                i = j
                continue
            out.append(_filter_trivia(trivia, current_member))
            out.append(directive)
            if _inc_m and _inc_m.group(1) in target_includes:
                target_includes_seen += 1
                if not flushed_other_decls and target_includes_seen >= len(target_includes):
                    if deferred_other_typedefs:
                        out.extend(deferred_other_typedefs)
                        deferred_other_typedefs.clear()
                    if deferred_other_externs:
                        out.extend(deferred_other_externs)
                        deferred_other_externs.clear()
                    flushed_other_decls = True
            dm = re.match(r"[ \t]*#[ \t]*define[ \t]+([A-Za-z_]\w*)(?![ \t]*\()", directive)
            if dm:
                rest = directive[dm.end():].strip()
                macro_state[dm.group(1)] = re.sub(r"/\*.*$", "", rest).strip()
            else:
                um = re.match(r"[ \t]*#[ \t]*undef[ \t]+([A-Za-z_]\w*)", directive)
                if um:
                    macro_state.pop(um.group(1), None)
            i = j
            continue

        # Scan one top-level item starting at i.
        item_start = i
        member_owner = current_member
        j = i
        brace_depth = 0
        paren_depth = 0
        brack_depth = 0
        first_brace = -1
        equals_at_top = False
        item_end = -1
        is_function = False
        func_name = None
        func_header_end = -1  # index of '{' for a function definition
        func_is_inline = False
        while j < n:
            c = src_text[j]
            if c in "\"'":
                j = _skip_c_literal(src_text, j)
                continue
            if c == "/" and j + 1 < n and src_text[j + 1] in "*/":
                j = _skip_c_comment(src_text, j)
                continue
            if c == "(":
                paren_depth += 1
            elif c == ")":
                paren_depth = max(0, paren_depth - 1)
            elif c == "[":
                brack_depth += 1
            elif c == "]":
                brack_depth = max(0, brack_depth - 1)
            elif c == "{":
                if brace_depth == 0 and paren_depth == 0 and first_brace < 0:
                    first_brace = j
                    header_clean = _strip_comments_preserve(src_text[item_start:j])
                    hs = header_clean.strip()
                    is_typedef = bool(re.match(r"typedef\b", hs))
                    is_tagged_open = bool(re.match(r"(struct|union|enum)\s+[A-Za-z_]\w*\s*$", hs)) or bool(re.match(r"(struct|union|enum)\s*\{", hs))
                    cand_name, paren_idx = _find_func_name_in_header(header_clean)
                    if (not equals_at_top and not is_typedef and not is_tagged_open and cand_name
                            and paren_idx >= 0):
                        # Ensure the '{' follows the closing ')' of the declarator
                        # (allow K&R declarations between ')' and '{').
                        close_idx = _matching_paren(header_clean, paren_idx)
                        if close_idx >= 0:
                            is_function = True
                            func_name = cand_name
                            func_header_end = j
                            func_is_inline = bool(re.search(r"\bstatic\b[^()]*\b(__inline__|inline)\b", header_clean)
                                                  or re.search(r"\b(__inline__|inline)\b", header_clean))
                            # find matching close brace of the body
                            d = 1
                            k = j + 1
                            while k < n and d > 0:
                                ck = src_text[k]
                                if ck in "\"'":
                                    k = _skip_c_literal(src_text, k)
                                    continue
                                if ck == "/" and k + 1 < n and src_text[k + 1] in "*/":
                                    k = _skip_c_comment(src_text, k)
                                    continue
                                if ck == "{":
                                    d += 1
                                elif ck == "}":
                                    d -= 1
                                k += 1
                            item_end = k  # just past matching '}'
                            break
                brace_depth += 1
            elif c == "}":
                brace_depth = max(0, brace_depth - 1)
            elif c == "=" and brace_depth == 0 and paren_depth == 0 and brack_depth == 0:
                nxt = src_text[j + 1] if j + 1 < n else ""
                prv = src_text[j - 1] if j > 0 else ""
                if nxt != "=" and prv not in ("=", ">", "<", "!", "+", "-", "*", "/", "%", "&", "|", "^", "~"):
                    equals_at_top = True
            elif c == ";" and brace_depth == 0 and paren_depth == 0 and brack_depth == 0:
                header_clean = _strip_comments_preserve(src_text[item_start:j])
                hs = header_clean.strip()
                # K&R header? "RET fn(a, b)" with bare-identifier params and
                # a following '{' after parameter declarations.
                cand_name, paren_idx = _find_func_name_in_header(header_clean)
                is_kr = False
                if cand_name and paren_idx >= 0 and not equals_at_top and not re.match(r"(typedef|extern)\b", hs):
                    close_idx = _matching_paren(header_clean, paren_idx)
                    if close_idx >= 0:
                        params = header_clean[paren_idx + 1:close_idx].strip()
                        if params and re.fullmatch(r"[A-Za-z_]\w*(?:\s*,\s*[A-Za-z_]\w*)*", params):
                            # look ahead over decls for a '{'
                            k = j + 1
                            ok = True
                            seen_any = False
                            while k < n:
                                while k < n and src_text[k] in " \t\r\n":
                                    k += 1
                                if k < n and src_text[k] == "/" and k + 1 < n and src_text[k + 1] in "*/":
                                    k = _skip_c_comment(src_text, k)
                                    continue
                                if k < n and src_text[k] == "{":
                                    is_kr = True
                                    break
                                # a parameter declaration ending at ';'
                                d2 = 0
                                advanced = False
                                while k < n:
                                    ck = src_text[k]
                                    if ck in "\"'":
                                        k = _skip_c_literal(src_text, k)
                                        continue
                                    if ck == "/" and k + 1 < n and src_text[k + 1] in "*/":
                                        k = _skip_c_comment(src_text, k)
                                        continue
                                    if ck == "{":
                                        d2 += 1
                                    elif ck == "}":
                                        d2 -= 1
                                    elif ck == ";" and d2 == 0:
                                        k += 1
                                        advanced = True
                                        seen_any = True
                                        break
                                    k += 1
                                if not advanced:
                                    ok = False
                                    break
                                if not seen_any:
                                    ok = False
                                    break
                            if not ok:
                                is_kr = False
                if is_kr:
                    # Treat the first ';' as part of a K&R definition header;
                    # continue scanning as declarations until '{' (body).
                    # Synthesize by rescanning: find body '{' from here.
                    k = j + 1
                    body_open = -1
                    while k < n:
                        ck = src_text[k]
                        if ck in "\"'":
                            k = _skip_c_literal(src_text, k)
                            continue
                        if ck == "/" and k + 1 < n and src_text[k + 1] in "*/":
                            k = _skip_c_comment(src_text, k)
                            continue
                        if ck == "{":
                            body_open = k
                            break
                        k += 1
                    if body_open >= 0:
                        d = 1
                        k = body_open + 1
                        while k < n and d > 0:
                            ck = src_text[k]
                            if ck in "\"'":
                                k = _skip_c_literal(src_text, k)
                                continue
                            if ck == "/" and k + 1 < n and src_text[k + 1] in "*/":
                                k = _skip_c_comment(src_text, k)
                                continue
                            if ck == "{":
                                d += 1
                            elif ck == "}":
                                d -= 1
                            k += 1
                        is_function = True
                        func_name = cand_name
                        func_header_end = body_open
                        func_is_inline = bool(re.search(r"\b(__inline__|inline)\b", header_clean))
                        item_end = k
                        break
                item_end = j + 1
                break
            j += 1
        if item_end < 0:
            # Unterminated tail: emit remaining verbatim (minus rodata if not target area).
            out.append(trivia)
            out.append(src_text[item_start:])
            break
        core = src_text[item_start:item_end]

        if is_function:
            owner_is_target = (member_owner is None) or _name_matches(member_owner)
            if has_markers and member_owner is not None:
                matches = _name_matches(member_owner)
            else:
                matches = _name_matches(func_name) or (func_is_inline and owner_is_target)
            if matches:
                target_found = True
            if matches:
                if not flushed_other_decls:
                    if deferred_other_typedefs:
                        out.extend(deferred_other_typedefs)
                        deferred_other_typedefs.clear()
                    if deferred_other_externs:
                        out.extend(deferred_other_externs)
                        deferred_other_externs.clear()
                    flushed_other_decls = True
                out.append(trivia)
                out.append(core)
            else:
                out.append(_filter_trivia(trivia, member_owner))
                # Drop non-target member's private static-inline helpers completely,
                # and only emit a stub prototype for a non-target function definition
                # if no prototype for it exists in chosen_extern_sigs / kept_extern_names.
                _efn_def = _expand_name(func_name, macro_state)
                _in_target_toks = (not has_markers) or (_efn_def in target_tokens) or (func_name in target_tokens)
                if not func_is_inline and _in_target_toks and _efn_def not in kept_extern_names and _efn_def not in chosen_extern_sigs:
                    header = src_text[item_start:func_header_end]
                    header_clean = _strip_comments_preserve(header)
                    _nm, pidx = _find_func_name_in_header(header_clean)
                    if pidx >= 0:
                        cidx = _matching_paren(header_clean, pidx)
                        if cidx >= 0 and header_clean[cidx + 1:].strip():
                            ocidx = _matching_paren(header, header.find("(", max(0, pidx - 2)))
                            if ocidx >= 0:
                                header = header[:ocidx + 1]
                    _stub_line = header.rstrip() + ";\n"
                    if has_markers and not flushed_other_decls:
                        deferred_other_externs.append(_stub_line)
                    else:
                        out.append(_stub_line)
                    if _efn_def:
                        kept_extern_names.add(_efn_def)
            i = item_end
            continue

        # Non-function top-level declaration.
        clean = _strip_comments_preserve(core).strip()
        keep_verbatim = True
        externified = None
        drop_item = False
        if re.match(r"typedef\b", clean):
            keep_verbatim = True
        elif re.match(r"(struct|union|enum)\b[^;]*\{", clean) and not equals_at_top and "(" not in clean.split("{")[0]:
            keep_verbatim = True
        elif re.match(r"extern\b", clean):
            # Unified extern VARIABLE + FUNCTION declaration resolution:
            # keep at most one declaration per symbol name (target member wins),
            # and skip non-target externs unreferenced by the target member.
            _sym = _extern_sym_name(clean)
            if _sym:
                _esym = _expand_name(_sym, macro_state)
                _is_other = member_owner is not None and not _name_matches(member_owner)
                _is_self_in_other = _name_matches(_esym) and _is_other
                _unreferenced_other = (
                    has_markers and _is_other
                    and (_esym not in target_tokens) and (_sym not in target_tokens)
                )
                _esig = _expanded_signature(core)
                _want = chosen_extern_sigs.get(_esym)
                if _is_self_in_other or _unreferenced_other or _esym in kept_extern_names or (_want is not None and _esig != _want):
                    drop_item = True
                else:
                    kept_extern_names.add(_esym)
            keep_verbatim = True
        elif clean == ";":
            keep_verbatim = True
        else:
            _nm, _pidx = _find_func_name_in_header(clean)
            is_prototype = bool(_nm and not equals_at_top and _pidx >= 0 and _matching_paren(clean, _pidx) >= 0
                               and not re.search(r"\[[^\]]*\]\s*(\(|=)", clean.split(_nm)[0] if _nm in clean else ""))
            # A prototype has ')' before any top-level '=' and no '[' declarator
            # before the name; variable definitions have '[' or '=' or no '('.
            if is_prototype and "(" in clean and "=" not in clean:
                _p_esym = _expand_name(_nm, macro_state)
                if _p_esym:
                    _is_self_in_other = (
                        _name_matches(_p_esym)
                        and member_owner is not None
                        and not _name_matches(member_owner)
                    )
                    _psig = _expanded_signature(core)
                    _want_p = chosen_extern_sigs.get(_p_esym)
                    if _is_self_in_other or _p_esym in kept_extern_names or (_want_p is not None and _psig != _want_p):
                        drop_item = True
                    else:
                        kept_extern_names.add(_p_esym)
                keep_verbatim = True
            else:
                # Variable definition (or fn-ptr variable etc.).
                owner_matches = _name_matches(member_owner) if member_owner else False
                if member_owner is not None:
                    if owner_matches:
                        keep_verbatim = True
                    else:
                        # Non-target member's variable definition: drop it
                        # (the target's own section declares what it uses;
                        # an externified copy could conflict in type).
                        drop_item = True
                elif has_markers:
                    externified = _externify_var_decl(core)
                else:
                    keep_verbatim = True
        # Dedup identical (post-macro-expansion) typedef / tagged-type
        # definitions: redefinitions are errors, unlike prototypes/externs.
        is_type_def = bool(re.match(r"typedef\b", clean)) or bool(
            re.match(r"(struct|union|enum)\b[^;]*\{", clean) and not equals_at_top)
        if is_type_def and externified is None:
            if has_markers and member_owner is not None and not _name_matches(member_owner):
                _tdn = _type_def_names(clean)
                _toks = set(re.findall(r"[A-Za-z_]\w*", clean)) - _tdn
                _poison = (dropped_header_type_names | dropped_local_type_names) - _PRIMITIVE_TYPEDEFS
                if (_tdn & header_type_names) or (_toks & _poison) or (other_includes and "{" in clean and not (_tdn & target_tokens)):
                    dropped_local_type_names.update(_tdn)
                    out.append(_filter_trivia(trivia, member_owner))
                    i = item_end
                    continue
                if not (_tdn & _PRIMITIVE_TYPEDEFS) and target_includes and target_includes_seen < len(target_includes):
                    sig = _expanded_signature(core)
                    if sig not in seen_type_sigs:
                        seen_type_sigs.add(sig)
                        deferred_other_typedefs.append(core + "\n")
                    out.append(_filter_trivia(trivia, member_owner))
                    i = item_end
                    continue
            sig = _expanded_signature(core)
            if sig in seen_type_sigs:
                out.append(_filter_trivia(trivia, member_owner))
                i = item_end
                continue
            seen_type_sigs.add(sig)
        if drop_item:
            out.append(_filter_trivia(trivia, member_owner))
            i = item_end
            continue
        if externified is not None:
            out.append(_filter_trivia(trivia, member_owner))
            out.append(externified + "\n")
        elif keep_verbatim:
            # Defer non-target extern/prototype declarations until right before
            # the target function body so all target #includes and typedefs are
            # already in scope (even if Member 0 got u8/s32 from a dropped header).
            if (
                has_markers
                and (target_includes or other_includes)
                and not flushed_other_decls
                and member_owner is not None
                and not _name_matches(member_owner)
                and (re.match(r"extern\b", clean) or (not is_type_def and clean != ";"))
            ):
                # Drop deferred declarations referencing types that only exist in
                # dropped (non-target) headers, when the declared symbol itself is
                # never referenced by the target (e.g. other members' static-inline
                # helper prototypes mentioning SEQ_INST_N64 from musyx_types.h while
                # target includes only f5_main_ext_types.h).
                _bad_types = (dropped_header_type_names - header_type_names) - target_tokens
                if _bad_types and (set(re.findall(r"[A-Za-z_]\w*", clean)) & _bad_types):
                    _dsym = _extern_sym_name(clean)
                    _desym = _expand_name(_dsym, macro_state) if _dsym else None
                    if _desym not in target_tokens and _dsym not in target_tokens:
                        out.append(_filter_trivia(trivia, member_owner))
                        i = item_end
                        continue
                out.append(_filter_trivia(trivia, member_owner))
                # If non-target extern uses a macro alias active in that member, expand it!
                _def_line = core
                if macro_state:
                    _def_line = re.sub(r"[A-Za-z_]\w*", lambda m: macro_state.get(m.group(0), m.group(0)), core)
                deferred_other_externs.append(_def_line + "\n")
                i = item_end
                continue
            # @rodata directives are member-scoped: keep only the target
            # member's (they typically sit at the top of its text).
            out.append(_filter_trivia(trivia, member_owner))
            out.append(core)
        i = item_end

    if not target_found:
        raise ValueError(f"slice_c_for_func: target function {target_fn!r} not found")
    return "".join(out)


def _materialize_only_func(c_path, only_func, include_dirs=()):
    """Write sliced copy of c_path for only_func; return temp path (caller removes)."""
    sliced = slice_c_for_func(open(c_path, "r").read(), only_func, include_dirs=include_dirs)
    fd, tmp_path = tempfile.mkstemp(prefix="onlyfunc_", suffix=".c")
    try:
        with os.fdopen(fd, "w") as f:
            f.write(sliced)
    except Exception:
        try:
            os.unlink(tmp_path)
        except OSError:
            pass
        raise
    return tmp_path


def compile_c_to_obj(
    c_path: str,
    o_path: str,
    include_dirs=(),
    defines=(),
    opt_flag: str = "-O2",
    mips_isa: str = "-mips2",
    use_v3fz: bool = False,
    flt_at: bool = False,
    section_name: str = ".text",
    keep_s_path: str = None,
    rodata_meta_path: str = None,
):
    """Legacy entry point preserved 100% compatible for objdiff_fold.py & Makefile."""
    rodata_fp = _load_rodata_fp_for_source(c_path, rodata_meta_path=rodata_meta_path)
    cc1 = V3FZ_CC1 if (use_v3fz and os.path.exists(V3FZ_CC1)) else SN64_CC1
    env = _tool_env()
    if use_v3fz:
        env["SN_ZEROFRAME"] = "1"

    with tempfile.TemporaryDirectory(prefix="sn64_") as tmpd:
        i_path = os.path.join(tmpd, "in.i")
        raw_s_path = os.path.join(tmpd, "raw.s")
        norm_s_path = keep_s_path or os.path.join(tmpd, "norm.s")

        cpp_cmd = ["cpp", "-P", "-undef", "-D__GNUC__=2", "-D_MIPS_SZINT=32", "-D_MIPS_SZLONG=32", "-D_MIPS_SZPTR=32"]
        for inc in include_dirs:
            cpp_cmd.extend(["-I", inc])
        for d in defines:
            cpp_cmd.append(f"-D{d}")
        cpp_cmd.extend([c_path, "-o", i_path])

        r_cpp = subprocess.run(cpp_cmd, capture_output=True, text=True)
        if r_cpp.returncode != 0:
            return False, f"cpp failed:\n{r_cpp.stderr}"

        cc1_cmd = [cc1, "-quiet", "-G", "0", opt_flag, "-fno-exceptions", mips_isa, i_path, "-o", raw_s_path]
        r_cc1 = subprocess.run(cc1_cmd, capture_output=True, text=True, env=env)
        if r_cc1.returncode != 0 or not os.path.exists(raw_s_path):
            return False, f"cc1 failed:\n{r_cc1.stderr}"

        asm_txt = fixup_sn64_asm(open(raw_s_path, "r").read(), section_name=section_name, flt_at=flt_at, rodata_fp=rodata_fp)
        open(norm_s_path, "w").write(asm_txt)

        gas_cmd = [GAS, "-EB", "-march=vr4300", "-mtune=vr4300", "-mabi=32", "-G", "0"]
        for inc in include_dirs:
            gas_cmd.extend(["-I", inc])
        gas_cmd.extend(["-o", o_path, norm_s_path])
        r_gas = subprocess.run(gas_cmd, capture_output=True, text=True, env=env)
        if r_gas.returncode != 0:
            return False, f"gas failed:\n{r_gas.stderr}"

        trim_elf32_be_text_section(o_path, section_name=section_name)

    return True, ""


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("input_c", nargs="?")
    ap.add_argument("-o", "--output", default=None)
    ap.add_argument("-I", action="append", default=[], dest="includes")
    ap.add_argument("-D", action="append", default=[], dest="defines")
    ap.add_argument("-O", default="2", dest="opt")
    ap.add_argument("--isa", default="-mips2")
    ap.add_argument("--v3fz", action="store_true")
    ap.add_argument("--flt-at", action="store_true")
    ap.add_argument("--profile", default=None)
    ap.add_argument("--section", default=".text")
    ap.add_argument("--save-s", default=None)
    ap.add_argument("--rodata-meta", default=None)
    ap.add_argument("--asm-rot", default=None)
    ap.add_argument("--trim-elf", default=None)
    ap.add_argument("--only-func", default=None, dest="only_func")
    ap.add_argument("--member-vma", default=None, dest="member_vma")
    args = ap.parse_args()

    if args.trim_elf:
        trim_elf32_be_text_section(args.trim_elf, section_name=args.section)
        return

    if not args.input_c or not args.output:
        ap.error("input_c and -o/--output are required unless --trim-elf is used")

    sliced_tmp_path = None
    effective_input = args.input_c
    if getattr(args, "only_func", None):
        try:
            sliced_tmp_path = _materialize_only_func(args.input_c, args.only_func, include_dirs=args.includes)
        except Exception as exc:
            sys.stderr.write(f"--only-func slicing failed: {exc}\n")
            sys.exit(1)
        effective_input = sliced_tmp_path

    asm_rot = None
    if args.asm_rot:
        parts = [int(p.strip()) for p in args.asm_rot.split(",") if p.strip()]
        if len(parts) != 4:
            ap.error("--asm-rot expects RUN_START,K,S,ROT")
        asm_rot = tuple(parts)

    if args.profile:
        ok, err = compile_c_with_profile(
            effective_input,
            args.output,
            profile=args.profile,
            include_dirs=args.includes,
            defines=args.defines,
            section_name=args.section,
            keep_s_path=args.save_s,
            rodata_meta_path=args.rodata_meta,
            asm_rot=asm_rot,
        )
    else:
        ok, err = compile_c_to_obj(
            effective_input,
            args.output,
            include_dirs=args.includes,
            defines=args.defines,
            opt_flag=f"-O{args.opt}",
            mips_isa=args.isa,
            use_v3fz=args.v3fz,
            flt_at=args.flt_at,
            section_name=args.section,
            keep_s_path=args.save_s,
            rodata_meta_path=args.rodata_meta,
        )
    if sliced_tmp_path:
        try:
            os.unlink(sliced_tmp_path)
        except OSError:
            pass
    if not ok:
        sys.stderr.write(err + "\n")
        sys.exit(1)


if __name__ == "__main__":
    main()
