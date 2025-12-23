# Compiler and flags
CC      := gcc
CFLAGS  := -Wall -Wextra -std=c11 -g -O2

# Project structure
SRC_DIR := src
OBJ_DIR := obj
BIN_DIR := bin
INC_DIRS := include $(SRC_DIR) hash/include

# Convert include directories into -I flags
CFLAGS  += $(addprefix -I,$(INC_DIRS))

# Collect all .c files in src and its subdirectories
SRCS := $(shell find $(SRC_DIR) -name '*.c')
OBJS := $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRCS))

# Output binary name
TARGET := $(BIN_DIR)/test

# Default rule
all: $(TARGET)

# Link
$(TARGET): $(OBJS)
	@mkdir -p $(BIN_DIR)
	$(CC) $(OBJS) -o $(TARGET)

# Compile .c → .o with automatic directory creation
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Clean
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

.PHONY: all clean

