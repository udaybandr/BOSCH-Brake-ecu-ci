# Brake ECU demo build.  Usage:
#   make VARIANT=BASIC|PREMIUM            build library + host ECU image
#   make test VARIANT=...                 build and run unit tests (JUnit XML in build/<variant>/)
#   make coverage VARIANT=...             tests with gcov instrumentation (build/<variant>-cov)
#   make clean
VARIANT  ?= BASIC
CC       ?= gcc
SUFFIX   ?=
BUILD    := build/$(VARIANT)$(SUFFIX)
OPT      ?= -O2
CFLAGS   := $(OPT) -std=c99 -Wall -Wextra -Werror -pedantic -Iinclude -DVARIANT_$(VARIANT)
# Reproducible builds: no absolute paths in the output
REPRO    ?= 1
ifeq ($(REPRO),1)
CFLAGS   += -ffile-prefix-map=$(CURDIR)=.
endif
CFLAGS   += $(EXTRA_CFLAGS)
SRCS     := src/sensor.c src/brake_ctrl.c src/esp.c
OBJS     := $(patsubst src/%.c,$(BUILD)/%.o,$(SRCS))

.PHONY: all test coverage clean
all: $(BUILD)/brake_ecu $(BUILD)/run_tests

$(BUILD)/%.o: src/%.c include/brake.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/libbrake.a: $(OBJS)
	ar rcsD $@ $^

$(BUILD)/brake_ecu: src/main.c $(BUILD)/libbrake.a
	$(CC) $(CFLAGS) $< $(BUILD)/libbrake.a -o $@

$(BUILD)/run_tests: tests/test_brake.c $(BUILD)/libbrake.a
	$(CC) $(CFLAGS) $< $(BUILD)/libbrake.a -o $@

test: $(BUILD)/run_tests
	./$(BUILD)/run_tests $(BUILD)/test-results.xml

coverage:
	$(MAKE) test VARIANT=$(VARIANT) SUFFIX=-cov REPRO=0 OPT="-O0 -g --coverage"

$(BUILD):
	mkdir -p $@

clean:
	rm -rf build
