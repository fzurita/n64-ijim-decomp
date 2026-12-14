#!/usr/bin/env python3
"""fullRomExecS1: emit gen/recomp/registry_table.{c,h} from symbols.csv.

Registers EVERY emitted body at its guest vram through ijim_entry_registry_
populate's caller table (exec-core segment-canonicalized map). Deterministic:
rows sorted by vram (symbols.csv order preserved). Usage: gen_registry.py
<symbols.csv> <outdir>
"""
import csv, sys

csvpath, outdir = sys.argv[1], sys.argv[2].rstrip("/")
rows = list(csv.DictReader(open(csvpath)))

with open(outdir + "/registry_table.h", "w") as f:
    f.write("""#ifndef IJIM_V2_GEN_REGISTRY_TABLE_H
#define IJIM_V2_GEN_REGISTRY_TABLE_H
#include "entry/ijim_entry_registry.h"
extern const ijim_entry_body_t ijim_all_bodies[];
extern const unsigned ijim_all_bodies_count;
#endif
""")

with open(outdir + "/registry_table.c", "w") as f:
    f.write('#include "recomp.h"\n#include "funcs.h"\n#include "registry_table.h"\n\n')
    f.write("const ijim_entry_body_t ijim_all_bodies[] = {\n")
    for r in rows:
        f.write('    { 0x%08Xu, "%s", %s },\n' % (int(r["vram"], 16), r["name"], r["name"]))
    f.write("};\n")
    f.write("const unsigned ijim_all_bodies_count = sizeof(ijim_all_bodies)/sizeof(ijim_all_bodies[0]);\n")
print("OK registry_rows=%d" % len(rows))
