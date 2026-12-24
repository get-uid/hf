
CC := gcc

CWARN_FLAGS := -Wall -Wextra -Werror -Wpedantic -Wconversion -Wshadow -Wstrict-prototypes
CFLAGS := $(CWARN_FLAGS) -std=c11 -g -O0

TEST_DIR := $(dir $(abspath $(lastword $(MAKEFILE_LIST))))
SRC_DIR := $(TEST_DIR)src
BIN_DIR := $(TEST_DIR)bin

TEST_SOURCES := $(wildcard $(SRC_DIR)/*.c)
TEST_NAMES := $(basename $(notdir $(TEST_SOURCES)))
TEST_BINS := $(addprefix $(BIN_DIR)/,$(TEST_NAMES))

.PHONY: all run clean $(TEST_NAMES)

# Build all tests
all: $(TEST_BINS)

# Create bin directory
$(BIN_DIR):
	@mkdir -p $(BIN_DIR)

# Compile individual tests
$(BIN_DIR)/%: $(SRC_DIR)/%.c | $(BIN_DIR)
	$(CC) $(CFLAGS) $< -o $@

# Run all tests
run: all
	@for test in $(TEST_BINS); do \
		echo "Running $$test"; \
		"$$test" || exit 1; \
	done

# Run an individual test
$(TEST_NAMES): %: $(BIN_DIR)/%
	@"$(BIN_DIR)/$*"

# Clean binaries
clean:
	rm -rf $(BIN_DIR)
