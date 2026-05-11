# Compiler and flags
CC = mpicc
CFLAGS = -Wall -O0 -Iincludes -g3
LDFLAGS =

# Directories and files
SRC = ./src/main.c
BIN_DIR = ./bin
TARGET = $(BIN_DIR)/main
TEST_TARGET = $(BIN_DIR)/main_test

# Default target to build the program
all: $(TARGET)

# Ensure the bin directory exists
$(BIN_DIR):
	mkdir -p $(BIN_DIR)

# Rule to compile the source file into the executable
$(TARGET): $(SRC) | $(BIN_DIR)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $(TARGET) $(SRC)

# Rule to compile the program with TEST_MODE defined
test: $(SRC) | $(BIN_DIR)
	$(CC) $(CFLAGS) $(LDFLAGS) -DTEST_MODE -o $(TEST_TARGET) $(SRC)

# Clean up build files
clean:
	rm -rf $(BIN_DIR)

# Phony targets
.PHONY: all clean test
