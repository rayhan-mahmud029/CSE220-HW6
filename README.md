# CSE220 HW6 
- Name: Rezwan Mahmud
- Student ID: 117681350

## What This Program Does
This program reads a text file and writes a new output file.
It replaces words based on command line options.

Supported options:
- `-s` search text (required)
- `-r` replacement text (required)
- `-l start,end` line range (optional)
- `-w` wildcard mode (optional)

## Build and Test
Normal build:
```bash
make
```

Run tests:
```bash
make test
```

Clean build files:
```bash
make clean
```

## Makefile Changes 
These were the key fixes made to make testing work correctly:

1. Test binary link fix
- `bin/unit_tests` should not link `build/hw6.o`.
- Reason: `build/hw6.o` has the app `main()`, which can conflict with Criterion test runner startup.
- Fix used: `TEST_APP_OBJ := $(filter-out $(BLDD)/hw6.o,$(ALL_OBJF))`
- Then `$(BIND)/$(TEST)` links with `$(TEST_APP_OBJ)` instead of all objects.

2. `test` target dependency fix
- `make test` now depends on `setup`, `bin/hw6`, and `bin/unit_tests`.
- Reason: from a clean state, tests must compile before they run.
- This prevents `No such file or directory` errors when test binaries are missing.

## Code Behavior Notes
The program checks and returns specific error in order(dsc):
- missing required arguments
- duplicate flags
- missing input file
- unwritable output file
- mising `-s`, `-r` arguments
- invalid `-l` values
- invalid wildcard format


Wildcard rules used:
- wildcard must contain exactly one `*`
- `*` must be at the start or end only

## Edge Cases Documented
- If `-l` is not given, replacement runs on the whole file.
- If search text does not appear, output remains unchanged for those lines.
- In wildcard mode, matching is done on alphanumeric word tokens.

## Test Notes
- Tests are Criterion tests in `tests/unit_tests.c`.
- No printf-only test style is used for test validation.
- Output-based tests compare generated output with expected files in `tests.out.exp`.

