CC := gcc

SRCD := src
TSTD := tests
BLDD := build
BIND := bin

INCD := -I include
LIBD := -L /opt/homebrew/lib

ALL_SRCF := $(shell find $(SRCD) -type f -name '*.c')
ALL_OBJF := $(patsubst $(SRCD)/%,$(BLDD)/%,$(ALL_SRCF:.c=.o))
TEST_APP_OBJ := $(filter-out $(BLDD)/hw6.o,$(ALL_OBJF))

TEST_SRC := $(shell find $(TSTD) -type f -name '*.c')
TEST_OBJ := $(patsubst $(TSTD)/%,$(BLDD)/%,$(TEST_SRC:.c=.o))

EXEC := hw6
TEST := unit_tests

CFLAGS := -Wall -Wextra -std=gnu11 -g
LIBS := -lm
TEST_LIB := -lcriterion

# Mac fix for criterion
export CPATH=/opt/homebrew/include
export LIBRARY_PATH=/opt/homebrew/lib

all: setup $(BIND)/$(EXEC) $(BIND)/$(TEST)

setup:
	@mkdir -p $(BIND)
	@mkdir -p $(BLDD)
	@mkdir -p $(TSTD).in
	@mkdir -p $(TSTD).out

# build main executable
$(BIND)/$(EXEC): $(ALL_OBJF)
	$(CC) $(ALL_OBJF) -o $@ $(LIBS)

# build test executable (IMPORTANT: order matters)
$(BIND)/$(TEST): $(TEST_APP_OBJ) $(TEST_OBJ)
	$(CC) $(TEST_OBJ) $(TEST_APP_OBJ) $(TEST_LIB) $(LIBD) -o $@ $(LIBS)

# compile src
$(BLDD)/%.o: $(SRCD)/%.c
	$(CC) $(CFLAGS) $(INCD) -c -o $@ $<

# compile tests
$(BLDD)/%.o: $(TSTD)/%.c
	$(CC) $(CFLAGS) $(INCD) -c -o $@ $<

# run tests with output
test: setup $(BIND)/$(EXEC) $(BIND)/$(TEST)
	@rm -rf $(TSTD).in $(TSTD).out
	@mkdir -p $(TSTD).in $(TSTD).out
	@echo "Running tests..."
	@$(BIND)/$(TEST) --verbose

# debug test (VERY useful)
test-debug:
	@$(BIND)/$(TEST) --verbose --debug

clean:
	rm -rf $(BLDD) $(BIND) $(TSTD).in $(TSTD).out

.PHONY: all clean setup test test-debug