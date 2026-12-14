# ijim_v2 — RSP EMBEDDED EXECUTION LAYER: standalone build (lane v2RspExecW1).
#
# Per-component isolated-build precedent of src/exec_core/Makefile: this
# Makefile is the AUTHORITATIVE project file for rsp_exec. Mainline test-list
# wiring (root/tests CMakeLists) is a DELIBERATE FOLLOW-UP once the co-
# resident pifBootRomAdoptW1 lane lands its own CMake appends — this lane
# edits ZERO existing CMakeLists/Makefiles (collision fence).
#
# Determinism law: `make test` runs EVERY suite TWICE and byte-compares
# stdout+stderr, printing the sha256 of each run (same runner shape as
# src/exec_core/Makefile).

REPO     := ../..
SRC      := $(REPO)/src
TESTDIR  := $(REPO)/tests/rsp_exec
BUILD    := $(REPO)/src/rsp_exec/build
OBJ      := $(BUILD)/obj

# READ-ONLY fixture paths (campaign capture artifacts; the suites refuse by
# name — never silently green — when these are absent).
CAPS     ?= build/runs

CC       ?= cc

# rsp_exec runtime + the substrate/gate sources it legitimately reuses
# (read-only consumers; deviceLayer/exec_core files are NEVER modified here).
EXEC_C   := $(wildcard $(SRC)/rsp_exec/*.c)
DEPS_O   := $(OBJ)/l1dep_guest_image.o $(OBJ)/l1dep_rom_image.o \
            $(OBJ)/dep_mem.o $(OBJ)/dep_tlb.o $(OBJ)/dep_clock.o \
            $(OBJ)/dep_threads.o $(OBJ)/dep_mesgq.o $(OBJ)/dep_pi.o \
            $(OBJ)/dep_si.o $(OBJ)/dep_vi.o $(OBJ)/dep_ai.o \
            $(OBJ)/dep_rsp_intf.o $(OBJ)/dep_rdp_intf.o \
            $(OBJ)/gdep_ijim_devwin.o $(OBJ)/gtdep_gates.o

# Object set for every suite (defined BEFORE the rules that use it).
EXEC_O   := $(patsubst $(SRC)/rsp_exec/%.c,$(OBJ)/%.o,$(EXEC_C)) $(DEPS_O)

SUITES   := window mem ipu dpc census walk fail prov vec cov epoch2 dlstream dpfill capprov

CF       := -std=gnu11 -Wall -Wextra -Werror=implicit-function-declaration \
            -I$(SRC) -I$(SRC)/rsp_exec -I$(TESTDIR) \
            '-DIJIM_CAPS_DIR="$(CAPS)"' \
            '-DIJIM_RSPEXEC_SRC_DIR="$(SRC)/rsp_exec"'

.PHONY: all test plants clean

# RETENTION LAW for this Makefile (orchestrator pen 2026-11-21): suite objects are reached
# through a CHAINED implicit rule ($(OBJ)/test_rx_% <- $(OBJ)/test_rx_%.o <- $(TESTDIR)/*.c),
# so GNU make treats each .o as an intermediate and DELETES it once the binary links. The
# planted-formula battery then recompiles only engine sources into its own object dir and links
# against $(OBJ)/test_rx_vec.o, which no longer exists => every plant died at LINK-FAIL on a
# fresh `make test` -> `make plants` sequence, silently replacing five semantic catcher checks
# with five link errors (link failure is nonzero, so a naive rc check would still "pass").
# .SECONDARY forbids deleting intermediates without affecting compilation or output bytes.
.SECONDARY:

all: $(addprefix $(OBJ)/test_rx_,$(SUITES))

$(OBJ):
	@mkdir -p $(OBJ)

$(OBJ)/%.o: $(SRC)/rsp_exec/%.c | $(OBJ)
	$(CC) $(CF) -c $< -o $@

$(OBJ)/dep_%.o: $(SRC)/l2_substrate/%.c | $(OBJ)
	$(CC) $(CF) -c $< -o $@
$(OBJ)/l1dep_%.o: $(SRC)/l1_loader/%.c | $(OBJ)
	$(CC) $(CF) -c $< -o $@
$(OBJ)/gdep_%.o: $(SRC)/dev_window/%.c | $(OBJ)
	$(CC) $(CF) -c $< -o $@
$(OBJ)/gtdep_%.o: $(SRC)/gates/%.c | $(OBJ)
	$(CC) $(CF) -c $< -o $@

$(OBJ)/test_rx_%.o: $(TESTDIR)/test_rx_%.c | $(OBJ)
	$(CC) $(CF) -c $< -o $@

$(OBJ)/test_rx_%: $(OBJ)/test_rx_%.o $(EXEC_O)
	$(CC) $^ -o $@ -lm


# ---- determinism twin runner ----------------------------------------------
test: all
	@fail=0; \
	for s in $(SUITES); do \
	  $(OBJ)/test_rx_$$s > $(BUILD)/$$s.run1.log 2> $(BUILD)/$$s.run1.err; rc1=$$?; \
	  $(OBJ)/test_rx_$$s > $(BUILD)/$$s.run2.log 2> $(BUILD)/$$s.run2.err; rc2=$$?; \
	  a=$$(sha256sum $(BUILD)/$$s.run1.log | cut -d' ' -f1); \
	  b=$$(sha256sum $(BUILD)/$$s.run2.log | cut -d' ' -f1); \
	  n=$$(grep -c '^  ok:' $(BUILD)/$$s.run1.log); \
	  f=$$(grep -c '^  FAIL:' $(BUILD)/$$s.run1.log); \
	  if [ $$rc1 -ne 0 ] || [ $$rc2 -ne 0 ]; then \
	    echo "SUITE $$s: NONZERO EXIT rc=$$rc1/$$rc2"; fail=1; \
	  elif [ "$$a" != "$$b" ]; then \
	    echo "SUITE $$s: DETERMINISM-BREACH (shas differ)"; fail=1; \
	  elif [ $$f -ne 0 ]; then \
	    echo "SUITE $$s: FAILS $$f/$$((n+f))"; fail=1; \
	  else \
	    echo "SUITE $$s: GREEN $$n/$$n checks | sha256(outrun)=$$a"; \
	  fi; \
	done; \
	echo "sha256 of combined run1 outputs:"; \
	sha256sum $(BUILD)/*.run1.log | awk '{print $$1, $$2}'; \
	exit $$fail

# ---- planted-WRONG-FORMULA battery -----------------------------------------
# Each plant flips exactly ONE pinned formula inside the engine sources,
# behind #ifdef RX_VEC_PLANT_<name> (never defined in normal builds). For
# each plant the runner rebuilds ONLY the rsp_exec objects with the macro
# set (separate object dir; the mainline tree is never dirtied), links the
# data-driven vec suite, and DEMANDS (a) a nonzero exit and (b) a FAIL
# line naming the expected catcher case -- proving the oracle-pinned
# expectations actually CONSTRAIN that formula. Source-hygiene law: every
# plant named in PLANTS must literally exist as `#ifdef RX_VEC_PLANT_<p>`
# in the engine sources, so a declared-but-absent plant fails this build.
PLANTS := STRIDE_HILO ZEROFILL SILENTNOP MASKINV SEXT SIGPAIR LENSEL DRAMMASK
POBJ   := $(BUILD)/plants

# DL-decode plants (lane dlStreamDecodeW1): the CODE UNDER TEST is the
# decoder inside test_rx_dlstream.c, so these mutants compile the SUITE with
# the macro (engine objects stay mainline). Bodies are literal
# `#ifdef RX_DL_PLANT_<p>` in the suite source; hygiene check enforces it.
DL_PLANTS := OPMASK OPRSHIFT STRIDE SKIPTAG

# DP-effect-model plants (lane rdpWriteEvidenceS1 Phase B): the CODE UNDER
# TEST is the model + measurement planes inside test_rx_dpfill.c; same
# suite-side mutant pattern. Bodies are literal `#ifdef RX_DP_PLANT_<p>`.
DP_PLANTS := FILLSRC BASESEL BYTEORDER PIXSIZE8 STATESEL HALTMASK

# Fill-EXTENT-law plants (lane rdpFillExtentLawW1): mutants of the newly
# acquired fill rectangle geometry/clip/addressing laws inside
# test_rx_dpfill.c (wrong stride multiplier, wrong clip bound, off-by-one
# row count, exclusive right edge, memorypectangle-vs-fillrect operand
# confusion, word-parity half fixed-low, dropped yl|=3 quirk). Bodies are
# literal `#ifdef RX_DPEXT_PLANT_<p>`.
DPEXT_PLANTS := STRIDEMUL CLIPYNONE ROWONE COLSNOTINC OPMIX PARITYFIX NOQUIRK

# WITNESS-REGRADE plants (lane dpWitnessRegradeW1): mutants of the newly
# graded interlace-FIELD law, the scissor-yhi inclusive/exclusive bound, the
# corner-role inversion reading and the named-halt refusal discipline, all
# consumed against the ORGANIC WITNESS PLANE spans. Bodies are literal
# `#ifdef RX_DPW_PLANT_<p>`.
DPW_PLANTS := FIELDINV FIELDIGNORE CLIPBND SWEEPINV HWALK

plants: all
	@fail=0; \
	for p in $(PLANTS); do \
	  if ! grep -qs -e "ifdef RX_VEC_PLANT_$$p" -e "ifdef RX_EPOCH_PLANT_$$p" \
	       $(SRC)/rsp_exec/ijim_rspexec_vec.c $(SRC)/rsp_exec/ijim_rspexec_vecops.c \
	       $(SRC)/rsp_exec/ijim_rspexec_core.c; then \
	    echo "PLANT $$p: NOT-PRESENT-IN-SOURCE (declared plant has no body)"; fail=1; continue; \
	  fi; \
	  case $$p in \
	    STRIDE_HILO) frag="VMUDL"; psuite=vec;   pmacro=RX_VEC_PLANT;; \
	    ZEROFILL)    frag="VMADN"; psuite=vec;   pmacro=RX_VEC_PLANT;; \
	    SILENTNOP)   frag="VCH both polarity"; psuite=vec; pmacro=RX_VEC_PLANT;; \
	    MASKINV)     frag="VMRG";  psuite=vec;   pmacro=RX_VEC_PLANT;; \
	    SEXT)        frag="MFC2 sign-extend"; psuite=vec; pmacro=RX_VEC_PLANT;; \
	    SIGPAIR)     frag="0x43,0x47"; psuite=epoch2; pmacro=RX_EPOCH_PLANT;; \
	    LENSEL)      frag="ordered MMIO/DMA write stream"; psuite=epoch2; pmacro=RX_EPOCH_PLANT;; \
	    DRAMMASK)    frag="ordered MMIO/DMA write stream"; psuite=epoch2; pmacro=RX_EPOCH_PLANT;; \
	  esac; \
	  mkdir -p $(POBJ)/$$p; \
	  ok=1; \
	  for f in $(notdir $(basename $(EXEC_C))); do \
	    $(CC) $(CF) -D$${pmacro}_$$p -c $(SRC)/rsp_exec/$$f.c -o $(POBJ)/$$p/$$f.o || ok=0; \
	  done; \
	  [ $$ok -eq 1 ] || { echo "PLANT $$p: COMPILE-FAIL"; fail=1; continue; }; \
	  $(CC) $(POBJ)/$$p/*.o $(DEPS_O) $(OBJ)/test_rx_$$psuite.o -o $(POBJ)/$$p/test_rx_$$psuite -lm || { echo "PLANT $$p: LINK-FAIL"; fail=1; continue; }; \
	  $(POBJ)/$$p/test_rx_$$psuite > $(POBJ)/$$p/run.log 2>&1; rc=$$?; \
	  nf=$$(grep -c '^  FAIL:' $(POBJ)/$$p/run.log); \
	  if [ $$rc -eq 0 ]; then \
	    echo "PLANT $$p: SURVIVED (planted mutant ran GREEN -- expectations have no teeth)"; fail=1; \
	  elif ! grep -q "FAIL:.*$$frag" $(POBJ)/$$p/run.log; then \
	    echo "PLANT $$p: WRONG-CATCHER (nonzero rc but no FAIL naming '$$frag'; fails=$$nf)"; fail=1; \
	  else \
	    echo "PLANT $$p: CAUGHT by '$$frag' (fails=$$nf, rc=$$rc)"; \
	  fi; \
	done; \
	for p in $(DL_PLANTS); do \
	  if ! grep -qs "ifdef RX_DL_PLANT_$$p" $(TESTDIR)/test_rx_dlstream.c; then \
	    echo "PLANT DL_$$p: NOT-PRESENT-IN-SOURCE (declared plant has no body)"; fail=1; continue; \
	  fi; \
	  case $$p in \
	    OPMASK)   frag="decoded opcode NAME sequence";; \
	    OPRSHIFT) frag="G_SETSCISSOR x.lo/y.lo pins";; \
	    STRIDE)   frag="zero named refusals";; \
	    SKIPTAG)  frag="control-span refusal path LIVE";; \
	  esac; \
	  mkdir -p $(POBJ)/DL_$$p; \
	  $(CC) $(CF) -DRX_DL_PLANT_$$p -c $(TESTDIR)/test_rx_dlstream.c -o $(POBJ)/DL_$$p/test_rx_dlstream.o || { echo "PLANT DL_$$p: COMPILE-FAIL"; fail=1; continue; }; \
	  $(CC) $(POBJ)/DL_$$p/test_rx_dlstream.o $(EXEC_O) -o $(POBJ)/DL_$$p/test_rx_dlstream -lm || { echo "PLANT DL_$$p: LINK-FAIL"; fail=1; continue; }; \
	  $(POBJ)/DL_$$p/test_rx_dlstream > $(POBJ)/DL_$$p/run.log 2>&1; rc=$$?; \
	  nf=$$(grep -c '^  FAIL:' $(POBJ)/DL_$$p/run.log); \
	  if [ $$rc -eq 0 ]; then \
	    echo "PLANT DL_$$p: SURVIVED (planted mutant ran GREEN -- expectations have no teeth)"; fail=1; \
	  elif ! grep -q "FAIL:.*$$frag" $(POBJ)/DL_$$p/run.log; then \
	    echo "PLANT DL_$$p: WRONG-CATCHER (nonzero rc but no FAIL naming '$$frag'; fails=$$nf)"; fail=1; \
	  else \
	    echo "PLANT DL_$$p: CAUGHT by '$$frag' (fails=$$nf, rc=$$rc)"; \
	  fi; \
	done; \
	for p in $(DP_PLANTS); do \
	  if ! grep -qs "ifdef RX_DP_PLANT_$$p" $(TESTDIR)/test_rx_dpfill.c; then \
	    echo "PLANT DP_$$p: NOT-PRESENT-IN-SOURCE (declared plant has no body)"; fail=1; continue; \
	  fi; \
	  case $$p in \
	    FILLSRC)   frag="canonical state/effect trace";; \
	    BASESEL)   frag="canonical state/effect trace";; \
	    BYTEORDER) frag="VALUE PLANE";; \
	    PIXSIZE8)  frag="VALUE PLANE";; \
	    STATESEL)  frag="canonical state/effect trace";; \
	    HALTMASK)  frag="HALTS the model";; \
	  esac; \
	  mkdir -p $(POBJ)/DP_$$p; \
	  $(CC) $(CF) -DRX_DP_PLANT_$$p -c $(TESTDIR)/test_rx_dpfill.c -o $(POBJ)/DP_$$p/test_rx_dpfill.o || { echo "PLANT DP_$$p: COMPILE-FAIL"; fail=1; continue; }; \
	  $(CC) $(POBJ)/DP_$$p/test_rx_dpfill.o $(EXEC_O) -o $(POBJ)/DP_$$p/test_rx_dpfill -lm || { echo "PLANT DP_$$p: LINK-FAIL"; fail=1; continue; }; \
	  $(POBJ)/DP_$$p/test_rx_dpfill > $(POBJ)/DP_$$p/run.log 2>&1; rc=$$?; \
	  nf=$$(grep -c '^  FAIL:' $(POBJ)/DP_$$p/run.log); \
	  if [ $$rc -eq 0 ]; then \
	    echo "PLANT DP_$$p: SURVIVED (planted mutant ran GREEN -- expectations have no teeth)"; fail=1; \
	  elif ! grep -q "FAIL:.*$$frag" $(POBJ)/DP_$$p/run.log; then \
	    echo "PLANT DP_$$p: WRONG-CATCHER (nonzero rc but no FAIL naming '$$frag'; fails=$$nf)"; fail=1; \
	  else \
	    echo "PLANT DP_$$p: CAUGHT by '$$frag' (fails=$$nf, rc=$$rc)"; \
	  fi; \
	done; \
	for p in $(DPEXT_PLANTS); do \
	  if ! grep -qs "ifdef RX_DPEXT_PLANT_$$p" $(TESTDIR)/test_rx_dpfill.c; then \
	    echo "PLANT DPEXT_$$p: NOT-PRESENT-IN-SOURCE (declared plant has no body)"; fail=1; continue; \
	  fi; \
	  case $$p in \
	    STRIDEMUL)   frag="EXTENT PLANE";; \
	    CLIPYNONE)   frag="EXTENT PLANE";; \
	    ROWONE)      frag="EXTENT PLANE";; \
	    COLSNOTINC)  frag="EXTENT PLANE";; \
	    OPMIX)       frag="EXTENT PLANE";; \
	    PARITYFIX)   frag="SYNTH plane SY10";; \
	    NOQUIRK)     frag="SYNTH plane SY11";; \
	  esac; \
	  mkdir -p $(POBJ)/DPEXT_$$p; \
	  $(CC) $(CF) -DRX_DPEXT_PLANT_$$p -c $(TESTDIR)/test_rx_dpfill.c -o $(POBJ)/DPEXT_$$p/test_rx_dpfill.o || { echo "PLANT DPEXT_$$p: COMPILE-FAIL"; fail=1; continue; }; \
	  $(CC) $(POBJ)/DPEXT_$$p/test_rx_dpfill.o $(EXEC_O) -o $(POBJ)/DPEXT_$$p/test_rx_dpfill -lm || { echo "PLANT DPEXT_$$p: LINK-FAIL"; fail=1; continue; }; \
	  $(POBJ)/DPEXT_$$p/test_rx_dpfill > $(POBJ)/DPEXT_$$p/run.log 2>&1; rc=$$?; \
	  nf=$$(grep -c '^  FAIL:' $(POBJ)/DPEXT_$$p/run.log); \
	  if [ $$rc -eq 0 ]; then \
	    echo "PLANT DPEXT_$$p: SURVIVED (planted mutant ran GREEN -- expectations have no teeth)"; fail=1; \
	  elif ! grep -q "FAIL:.*$$frag" $(POBJ)/DPEXT_$$p/run.log; then \
	    echo "PLANT DPEXT_$$p: WRONG-CATCHER (nonzero rc but no FAIL naming '$$frag'; fails=$$nf)"; fail=1; \
	  else \
	    echo "PLANT DPEXT_$$p: CAUGHT by '$$frag' (fails=$$nf, rc=$$rc)"; \
	  fi; \
	done; \
	for p in $(DPW_PLANTS); do \
	  if ! grep -qs "ifdef RX_DPW_PLANT_$$p" $(TESTDIR)/test_rx_dpfill.c; then \
	    echo "PLANT DPW_$$p: NOT-PRESENT-IN-SOURCE (declared plant has no body)"; fail=1; continue; \
	  fi; \
	  case $$p in \
	    FIELDINV)    frag="SYNTH plane SY12";; \
	    FIELDIGNORE) frag="ORGANIC WITNESS PLANE";; \
	    CLIPBND)     frag="EXTENT PLANE";; \
	    SWEEPINV)    frag="ORGANIC WITNESS PLANE";; \
	    HWALK)       frag="ORGANIC WITNESS PLANE";; \
	  esac; \
	  mkdir -p $(POBJ)/DPW_$$p; \
	  $(CC) $(CF) -DRX_DPW_PLANT_$$p -c $(TESTDIR)/test_rx_dpfill.c -o $(POBJ)/DPW_$$p/test_rx_dpfill.o || { echo "PLANT DPW_$$p: COMPILE-FAIL"; fail=1; continue; }; \
	  $(CC) $(POBJ)/DPW_$$p/test_rx_dpfill.o $(EXEC_O) -o $(POBJ)/DPW_$$p/test_rx_dpfill -lm || { echo "PLANT DPW_$$p: LINK-FAIL"; fail=1; continue; }; \
	  $(POBJ)/DPW_$$p/test_rx_dpfill > $(POBJ)/DPW_$$p/run.log 2>&1; rc=$$?; \
	  nf=$$(grep -c '^  FAIL:' $(POBJ)/DPW_$$p/run.log); \
	  if [ $$rc -eq 0 ]; then \
	    echo "PLANT DPW_$$p: SURVIVED (planted mutant ran GREEN -- expectations have no teeth)"; fail=1; \
	  elif ! grep -q "FAIL:.*$$frag" $(POBJ)/DPW_$$p/run.log; then \
	    echo "PLANT DPW_$$p: WRONG-CATCHER (nonzero rc but no FAIL naming '$$frag'; fails=$$nf)"; fail=1; \
	  else \
	    echo "PLANT DPW_$$p: CAUGHT by '$$frag' (fails=$$nf, rc=$$rc)"; \
	  fi; \
	done; \
	exit $$fail

clean:
	rm -rf $(BUILD)

# ---- RAM-BRACKET memory-conform plants (lane dpMemoryConformW1) -------------
# Mutants of the 5b RAM-BRACKET grading inputs in test_rx_dpfill.c: each flips
# exactly ONE input of the memory-effect grade (field selection, frame
# attribution, window base, grid stride, coverage) and must turn its NAMED
# catcher RED. Separate append-only target; existing plants-target bytes
# untouched (.SECONDARY: above still governs; retention law honored).
DMC_PLANTS := FIELDINV FRAMEOFF BASESTRIDE BASESHIFT SLICESKIP

.PHONY: plants-dmc

plants-dmc: all
	@fail=0; \
	for p in $(DMC_PLANTS); do \
	  if ! grep -qs "ifdef RX_DMC_PLANT_$$p" $(TESTDIR)/test_rx_dpfill.c; then \
	    echo "PLANT DMC_$$p: NOT-PRESENT-IN-SOURCE (declared plant has no body)"; fail=1; continue; \
	  fi; \
	  case $$p in \
	    FIELDINV)    frag="RAMBRACKET PARITY PLANE";; \
	    FRAMEOFF)    frag="RAMBRACKET PARITY PLANE";; \
	    BASESTRIDE)  frag="RAMBRACKET INDEPENDENT-ORACLE EQUALITY";; \
	    BASESHIFT)   frag="RAMBRACKET INDEPENDENT-ORACLE EQUALITY";; \
	    SLICESKIP)   frag="RAMBRACKET BRACKET-COVERAGE";; \
	  esac; \
	  mkdir -p $(POBJ)/DMC_$$p; \
	  $(CC) $(CF) -DRX_DMC_PLANT_$$p -c $(TESTDIR)/test_rx_dpfill.c -o $(POBJ)/DMC_$$p/test_rx_dpfill.o || { echo "PLANT DMC_$$p: COMPILE-FAIL"; fail=1; continue; }; \
	  $(CC) $(POBJ)/DMC_$$p/test_rx_dpfill.o $(EXEC_O) -o $(POBJ)/DMC_$$p/test_rx_dpfill -lm || { echo "PLANT DMC_$$p: LINK-FAIL"; fail=1; continue; }; \
	  $(POBJ)/DMC_$$p/test_rx_dpfill > $(POBJ)/DMC_$$p/run.log 2>&1; rc=$$?; \
	  nf=$$(grep -c '^  FAIL:' $(POBJ)/DMC_$$p/run.log); \
	  if [ $$rc -eq 0 ]; then \
	    echo "PLANT DMC_$$p: SURVIVED (planted mutant ran GREEN -- expectations have no teeth)"; fail=1; \
	  elif ! grep -q "FAIL:.*$$frag" $(POBJ)/DMC_$$p/run.log; then \
	    echo "PLANT DMC_$$p: WRONG-CATCHER (nonzero rc but no FAIL naming '$$frag'; fails=$$nf)"; fail=1; \
	  else \
	    echo "PLANT DMC_$$p: CAUGHT by '$$frag' (fails=$$nf, rc=$$rc)"; \
	  fi; \
	done; \
	exit $$fail

# ---- capture-provenance instrument plants (lane capProvenanceCeilS1) -------
# The CODE UNDER TEST here is the CHECKER (tests/rsp_exec/test_rx_capprov.c),
# so these mutants are INPUTS, not #ifdef code edits: each plant builds a
# SHADOW copy of the consumed artifact (tests tree / docs tree / planes csv),
# proves the honest binary is GREEN on the unplanted shadow (CONTROL - a
# plant that merely poisons everything proves nothing), then DEMANDS nonzero
# rc AND a FAIL line naming the expected catcher (named-catcher law: link or
# env failures also exit nonzero). Registry row-count pins keep the
# NEVERROW/PAIRING plants single-catcher (planted edits preserve row counts).
# The capture-literal plant text is assembled from split halves at runtime
# (printf '%s%s/%s') so this Makefile never contains the joined pattern the
# scanner hunts (SELF-LAW, same discipline as the suite source).
CAPPROV_PLANTS := UNKROOT NEVERROW PAIRING PHRASE
CAPSHD         := $(BUILD)/capprov_shadows

.PHONY: plants-capprov

plants-capprov: $(OBJ)/test_rx_capprov
	@fail=0; \
	rm -rf $(CAPSHD); mkdir -p $(CAPSHD); \
	for p in $(CAPPROV_PLANTS); do \
	  shd=$(CAPSHD)/$$p; rm -rf $$shd; mkdir -p $$shd; \
	  case $$p in \
	    UNKROOT)  frag="CAPPROV-UNKNOWN-CAPTURE-ROOT"; \
	      cp -r $(REPO)/tests $${shd}/tests || { echo "PLANT CAPPROV_$$p: SHADOW-COPY-FAIL"; fail=1; continue; }; \
	      $(OBJ)/test_rx_capprov $${shd}/tests > $${shd}/control.log 2>&1; c=$$?; \
	      printf '#include <stdio.h>\n/* seed %s%s/%s/anchor.bin */\nint zz_capprov_plant=0;\n' "$(HOME)/.ijim_" "runs" "mysteryS1_runs" > $${shd}/tests/zz_capprov_plant.c;; \
	    NEVERROW) frag="CAPPROV-NEVER-PLANE-CLAIMED"; \
	      cp -r $(REPO)/docs $${shd}/docs || { echo "PLANT CAPPROV_$$p: SHADOW-COPY-FAIL"; fail=1; continue; }; \
	      $(OBJ)/test_rx_capprov $(REPO)/tests $${shd}/docs $${shd}/docs/CAPTURE_PROVENANCE.csv $${shd}/docs/CAPTURE_PROVENANCE_PLANES.csv > $${shd}/control.log 2>&1; c=$$?; \
	      sed 's/BODY-PROVENANCE-ANNOTATION,ALL-evidence-planes/BODY-PROVENANCE-ANNOTATION;APPEARANCE,ALL-evidence-planes/' $${shd}/docs/CAPTURE_PROVENANCE.csv > $${shd}/reg.tmp && mv $${shd}/reg.tmp $${shd}/docs/CAPTURE_PROVENANCE.csv;; \
	    PAIRING)  frag="CAPPROV-PLANE-DENIED"; \
	      cp -r $(REPO)/docs $${shd}/docs || { echo "PLANT CAPPROV_$$p: SHADOW-COPY-FAIL"; fail=1; continue; }; \
	      $(OBJ)/test_rx_capprov $(REPO)/tests $(REPO)/docs $(REPO)/docs/CAPTURE_PROVENANCE.csv $${shd}/docs/CAPTURE_PROVENANCE_PLANES.csv > $${shd}/control.log 2>&1; c=$$?; \
	      sed 's|^FRAMEBUFFER-VALUE,VALUE PLANE byte conformance,test_rx_dpfill,p4v2-rampre-pair,|FRAMEBUFFER-VALUE,VALUE PLANE byte conformance,test_rx_dpfill,di-dlspans-v3id,|' $${shd}/docs/CAPTURE_PROVENANCE_PLANES.csv > $${shd}/pl.tmp && mv $${shd}/pl.tmp $${shd}/docs/CAPTURE_PROVENANCE_PLANES.csv;; \
	    PHRASE)   frag="CAPPROV-BANNED-PHRASE"; \
	      cp -r $(REPO)/docs $${shd}/docs || { echo "PLANT CAPPROV_$$p: SHADOW-COPY-FAIL"; fail=1; continue; }; \
	      $(OBJ)/test_rx_capprov $(REPO)/tests $${shd}/docs $${shd}/docs/CAPTURE_PROVENANCE.csv $${shd}/docs/CAPTURE_PROVENANCE_PLANES.csv > $${shd}/control.log 2>&1; c=$$?; \
	      printf '## Plant\n\nThe framebuffer renders correctly under this planted device-effect claim.\n' > $${shd}/docs/zz_capprov_plant.md;; \
	  esac; \
	  if [ $$c -ne 0 ]; then \
	    echo "PLANT CAPPROV_$$p: CONTROL-RED (honest shadow already failing - plant cannot be adjudicated)"; fail=1; continue; \
	  fi; \
	  grep -q '^  ok: ' $${shd}/control.log || { echo "PLANT CAPPROV_$$p: CONTROL-EMPTY"; fail=1; continue; }; \
	  case $$p in \
	    PAIRING)  $(OBJ)/test_rx_capprov $(REPO)/tests $(REPO)/docs $(REPO)/docs/CAPTURE_PROVENANCE.csv $${shd}/docs/CAPTURE_PROVENANCE_PLANES.csv > $${shd}/run.log 2>&1; rc=$$?;; \
	    UNKROOT)  $(OBJ)/test_rx_capprov $${shd}/tests > $${shd}/run.log 2>&1; rc=$$?;; \
	    *)        $(OBJ)/test_rx_capprov $(REPO)/tests $${shd}/docs $${shd}/docs/CAPTURE_PROVENANCE.csv $${shd}/docs/CAPTURE_PROVENANCE_PLANES.csv > $${shd}/run.log 2>&1; rc=$$?;; \
	  esac; \
	  nf=$$(grep -c '^  FAIL:' $${shd}/run.log); \
	  if [ $$rc -eq 0 ]; then \
	    echo "PLANT CAPPROV_$$p: SURVIVED (planted bad input ran GREEN - the checker has no teeth)"; fail=1; \
	  elif ! grep -q "FAIL:.*$$frag" $${shd}/run.log; then \
	    echo "PLANT CAPPROV_$$p: WRONG-CATCHER (nonzero rc but no FAIL naming '$$frag'; fails=$$nf)"; fail=1; \
	  else \
	    echo "PLANT CAPPROV_$$p: CAUGHT by '$$frag' (fails=$$nf, rc=$$rc)"; \
	  fi; \
	done; \
	exit $$fail
