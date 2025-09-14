CLEANUP = rm -f
MKDIR = mkdir -p
TARGET_EXTENSION=out

.PHONY: clean
.PHONY: test
.PHONY: all

LIBNAME = libromb

SRC = src/
UNITTEST = test/unit/
# Unit-testing framework
UNITY = $(UNITTEST)unity/

BUILD = build/
BUILDD = build/depends/
BUILDO = build/objs/
BUILDR = build/results/
BUILDPATHS = $(BUILD) $(BUILDD) $(BUILDO) $(BUILDR)

TESTSRC = $(wildcard $(UNITTEST)*.c)

COMPILE=gcc -c
LINK=gcc
DEPEND=gcc -MM -MG -MF
CFLAGS=-I. -I$(UNITY) -I$(SRC) -DTEST

RESULTS = $(patsubst $(UNITTEST)Test%.c,$(BUILDR)Test%.txt,$(TESTSRC) )

PASSED = `grep -s PASS $(BUILDR)*.txt`
FAIL = `grep -s FAIL $(BUILDR)*.txt`
IGNORE = `grep -s IGNORE $(BUILDR)*.txt`

# Unit testing builds

# TODO: Make library
# all: $(BUILDPATHS)
# 	$(CC) $(CFLAGS) -o 
#
test: $(BUILDPATHS) $(RESULTS)
	@echo "-----------------------\nIGNORES:\n-----------------------"
	@echo "$(IGNORE)"
	@echo "-----------------------\nFAILURES:\n-----------------------"
	@echo "$(FAIL)"
	@echo "-----------------------\nPASSED:\n-----------------------"
	@echo "$(PASSED)"
	@echo "\nDONE"

# Directories

$(BUILDR)%.txt: $(BUILD)%.$(TARGET_EXTENSION)
	-./$< > $@ 2>&1

$(BUILD)Test%.$(TARGET_EXTENSION): $(BUILDO)Test%.o $(BUILDO)%.o $(BUILDO)unity.o #$(BUILDD)Test%.d
	$(LINK) -o $@ $^

$(BUILDO)%.o:: $(UNITTEST)%.c
	$(COMPILE) $(CFLAGS) $< -o $@

$(BUILDO)%.o:: $(SRC)%.c
	$(COMPILE) $(CFLAGS) $< -o $@

$(BUILDO)%.o:: $(UNITY)%.c $(UNITY)%.h
	$(COMPILE) $(CFLAGS) $< -o $@

$(BUILDD)%.d:: $(UNITTEST)%.c
	$(DEPEND) $@ $<

$(BUILD):
	$(MKDIR) $(BUILD)

$(BUILDD):
	$(MKDIR) $(BUILDD)

$(BUILDO):
	$(MKDIR) $(BUILDO)

$(BUILDR):
	$(MKDIR) $(BUILDR)

clean:
	$(CLEANUP) $(BUILDO)*.o
	$(CLEANUP) $(BUILD)*.$(TARGET_EXTENSION)
	$(CLEANUP) $(BUILDR)*.txt

.PRECIOUS: $(BUILD)Test%.$(TARGET_EXTENSION)
.PRECIOUS: $(BUILDD)%.d
.PRECIOUS: $(BUILDO)%.o
.PRECIOUS: $(BUILDR)%.txt
