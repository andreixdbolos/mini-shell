# Mini Shell Makefile

CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -I./include
LDFLAGS =

# Directories
SRC_DIR = src
INCLUDE_DIR = include
OBJ_DIR = obj
BIN_DIR = bin
TEST_DIR = tests

# Files
SOURCES = $(SRC_DIR)/main.cpp $(SRC_DIR)/parser.cpp $(SRC_DIR)/executor.cpp $(SRC_DIR)/builtins.cpp $(SRC_DIR)/history.cpp
OBJECTS = $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SOURCES))
TARGET = $(BIN_DIR)/minishell

# Test files
TEST_SOURCES = $(TEST_DIR)/test_parser.cpp $(TEST_DIR)/test_executor.cpp
TEST_OBJECTS = $(patsubst $(TEST_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(TEST_SOURCES)) \
               $(OBJ_DIR)/parser.o $(OBJ_DIR)/executor.o $(OBJ_DIR)/builtins.o
TEST_TARGET = $(BIN_DIR)/test_minishell

# Default target
all: directories $(TARGET)

# Create necessary directories
directories:
	@mkdir -p $(OBJ_DIR) $(BIN_DIR)

# Main executable
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)
	@echo "Build successful: $(TARGET)"

# Object files
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Test targets
TEST_PARSER = $(BIN_DIR)/test_parser
TEST_EXECUTOR = $(BIN_DIR)/test_executor

tests: directories $(TEST_PARSER) $(TEST_EXECUTOR)
	@echo "Running parser tests..."
	@./$(TEST_PARSER)
	@echo ""
	@echo "Running executor tests..."
	@./$(TEST_EXECUTOR)

$(TEST_PARSER): $(OBJ_DIR)/test_parser.o $(OBJ_DIR)/parser.o $(OBJ_DIR)/executor.o $(OBJ_DIR)/builtins.o $(OBJ_DIR)/history.o
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

$(TEST_EXECUTOR): $(OBJ_DIR)/test_executor.o $(OBJ_DIR)/parser.o $(OBJ_DIR)/executor.o $(OBJ_DIR)/builtins.o $(OBJ_DIR)/history.o
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

$(OBJ_DIR)/test_%.o: $(TEST_DIR)/test_%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Run the shell
run: $(TARGET)
	./$(TARGET)

# Clean build artifacts
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

# Rebuild everything
rebuild: clean all

# Help target
help:
	@echo "Mini Shell Makefile targets:"
	@echo "  make all      - Build the mini shell"
	@echo "  make run      - Build and run the mini shell"
	@echo "  make tests    - Build unit tests (requires test implementation)"
	@echo "  make clean    - Remove build artifacts"
	@echo "  make rebuild  - Clean and build everything"

.PHONY: all directories tests run clean rebuild help
