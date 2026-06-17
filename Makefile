CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11

SRC_DIR = src
BUILD_DIR = build
TARGET = pong

SRC = $(SRC_DIR)/pong.c
BIN = $(BUILD_DIR)/$(TARGET)

.PHONY: all run clean format check-format

all: $(BIN)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BIN): $(SRC) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(SRC) -o $(BIN)

run: all
	./$(BIN)

format:
	clang-format -i $(SRC)

check-format:
	clang-format --dry-run --Werror $(SRC)

clean:
	rm -rf $(BUILD_DIR)