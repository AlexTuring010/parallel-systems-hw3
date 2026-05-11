# Compiler and flags
CC = mpicc
CFLAGS = -Wall -O0 -Iincludes -g3
LDFLAGS = 

# Directories and files
SRC1 = ./src/game_of_life.c
SRC2 = ./src/game_of_life3.c
BIN_DIR = ./bin
TARGET1 = $(BIN_DIR)/game_of_life
TARGET2 = $(BIN_DIR)/game_of_life3

# Default target to build both programs
all: $(BIN_DIR) $(TARGET1) $(TARGET2)

# Rule to create the bin directory
$(BIN_DIR):
	mkdir -p $(BIN_DIR)

# Rule to compile game_of_life.c into the executable
$(TARGET1): $(SRC1)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $(TARGET1) $(SRC1)

# Rule to compile game_of_life2.c into the executable
$(TARGET2): $(SRC2)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $(TARGET2) $(SRC2) -fopenmp

# Rule for print_grid target
print_grid: $(BIN_DIR)
	$(CC) $(CFLAGS) $(LDFLAGS) -DPRINT_GRID -o $(TARGET1) $(SRC1)
	$(CC) $(CFLAGS) $(LDFLAGS) -DPRINT_GRID -o $(TARGET2) $(SRC2) -fopenmp
	
# Clean up build files
clean:
	rm -rf $(BIN_DIR)/*

# Phony targets
.PHONY: all clean
