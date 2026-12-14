# ijim_v2 — Phase-1b EXEC CORE: standalone build (lane v2ExecCoreW1).
#
# This Makefile is the AUTHORITATIVE project file for the exec core until the
# root/src CMakeLists integration lands (see CMakeLists.txt TODO block in this
# directory — deviceLayerW1 owns those files, this lane must not edit them).
#
# Determinism law: `make test` runs EVERY suite TWICE in the same process
# conditions and byte-compares stdout+stderr, printing the sha256 of each
# run. Any suite whose two runs differ FAILS the build.
#
# Targets:
#   make            build runtime objects + all suite binaries (build/)
#   make test       build + run all suites x2 with sha comparison (green gate)
#   make extract    re-derive tests/exec_core/bodies from the pinned artifact
#   make selftests  normalize_zero_dest.py selftest (G8 census gate)
#   make clean

REPO     := ../..
SRC      := $(REPO)/src
TESTDIR  := $(REPO)/tests/exec_core
BUILD    := $(REPO)/src/exec_core/build
OBJ      := $(BUILD)/obj
RUNS     := build/runs

CC       ?= cc

# exec core runtime + the L2 substrate sources it legitimately reuses
# (read-only consumers; deviceLayer files are compiled, NEVER modified here).
CORE_C   := $(wildcard $(SRC)/exec_core/*.c)
DEPS_C   := $(SRC)/l2_substrate/mem.c $(SRC)/l2_substrate/tlb.c \
            $(SRC)/l2_substrate/clock.c $(SRC)/l2_substrate/threads.c \
            $(SRC)/l2_substrate/mesgq.c

BODY_C   := $(wildcard $(TESTDIR)/bodies/*.c)
SUITES   := mem ctx cp0 tlb funcs bodies sched arity fetchclass

CF       := -std=gnu11 -Wall -Wextra -Werror=implicit-function-declaration \
            -I$(SRC) -I$(SRC)/exec_core -I$(TESTDIR) -I$(TESTDIR)/bodies
# generated bodies: upstream text we do not own — stylistic warnings relaxed,
# semantic gates (implicit decl) kept STRICT.
BF       := $(CF) -Wno-unused-variable -Wno-unused-but-set-variable \
            -Wno-unused-parameter -Wno-unused-label -Wno-sign-compare \
            -Wno-unused-value -Wno-comment

CORE_O   := $(patsubst $(SRC)/exec_core/%.c,$(OBJ)/%.o,$(CORE_C)) \
            $(patsubst $(SRC)/l2_substrate/%.c,$(OBJ)/dep_%.o,$(DEPS_C))
BODY_O   := $(patsubst $(TESTDIR)/bodies/%.c,$(OBJ)/bodies_%.o,$(BODY_C))

ARITY_CF := $(CF) \
            '-DEC_FIX="$(TESTDIR)/fixtures"' \
            '-DEC_INC="-I$(SRC) -I$(SRC)/exec_core"' '-DEC_CC="$(CC)"'

.PHONY: all test clean extract selftests

all: $(addprefix $(OBJ)/test_ec_,$(SUITES))

$(OBJ):
	@mkdir -p $(OBJ)

$(OBJ)/%.o: $(SRC)/exec_core/%.c | $(OBJ)
	$(CC) $(CF) -c $< -o $@

$(OBJ)/dep_%.o: $(SRC)/l2_substrate/%.c | $(OBJ)
	$(CC) $(CF) -c $< -o $@

$(OBJ)/bodies_%.o: $(TESTDIR)/bodies/%.c | $(OBJ)
	$(CC) $(BF) -c $< -o $@

$(OBJ)/test_ec_%.o: $(TESTDIR)/test_ec_%.c | $(OBJ)
	$(CC) $(if $(filter arity,$*),$(ARITY_CF),$(CF)) -c $< -o $@

# default link: core runtime + substrate deps
$(OBJ)/test_ec_%: $(OBJ)/test_ec_%.o $(CORE_O)
	$(CC) $^ -o $@ -lm

# the bodies suite additionally links the extracted generated bodies + stubs
$(OBJ)/test_ec_bodies: $(BODY_O)

# ---- determinism twin runner ----------------------------------------------
test: all
	@fail=0; \
	for s in $(SUITES); do \
	  $(OBJ)/test_ec_$$s > $(BUILD)/$$s.run1.log 2> $(BUILD)/$$s.run1.err; rc1=$$?; \
	  $(OBJ)/test_ec_$$s > $(BUILD)/$$s.run2.log 2> $(BUILD)/$$s.run2.err; rc2=$$?; \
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

extract:
	python3 $(TESTDIR)/extract/ec_extract_bodies.py \
	  $(RUNS)/../recompRuns/out-ELF-forked/ijim_game.c $(TESTDIR)/bodies

selftests:
	python3 $(SRC)/exec_core/tools/normalize_zero_dest.py selftest \
	  $(RUNS)/../recompRuns/out-ELF-forked/ijim_game.c

clean:
	rm -rf $(BUILD)
