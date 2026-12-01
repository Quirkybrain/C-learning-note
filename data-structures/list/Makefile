CC ?= cc
CPPFLAGS += -Iinclude
CFLAGS ?= -std=gnu11 -Wall -Wextra -Werror -g
BUILD_DIR := build
SOURCES := src/list.c src/slist.c
TESTS := $(BUILD_DIR)/test_list $(BUILD_DIR)/test_ownership $(BUILD_DIR)/test_create $(BUILD_DIR)/test_types $(BUILD_DIR)/test_generic
HEADERS := $(wildcard include/*.h src/*.h)

.PHONY: test clean

test: $(TESTS)
	@set -e; for test in $(abspath $(TESTS)); do "$$test"; done

$(BUILD_DIR)/%: test/%.c $(SOURCES) $(HEADERS) | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) $< $(SOURCES) $(LDFLAGS) $(LDLIBS) -o $@

$(BUILD_DIR):
	mkdir -p $@

clean:
	rm -rf $(BUILD_DIR)
