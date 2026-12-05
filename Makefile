CC ?= gcc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -Werror -O2
SOURCES := $(wildcard src/*.c)
MAIN := build/ev_privacy
.PHONY: all test sanitize clean
all: $(MAIN)
$(MAIN): $(SOURCES) $(wildcard src/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SOURCES) -o $@
test:
	python3 tests/run_tests.py
sanitize:
	SANITIZE=1 python3 tests/run_tests.py
clean:
	rm -rf build build-tests
