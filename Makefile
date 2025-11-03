CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -O2
INCLUDES = -IInclude

SRC_DIR = src
OBJ_DIR = obj
BIN_DIR = bin

BIN_VECTOR = $(BIN_DIR)/program_vector
BIN_LIST   = $(BIN_DIR)/program_list

COMMON_SRCS = $(filter-out $(SRC_DIR)/main.cpp $(SRC_DIR)/list_check.cpp, $(wildcard $(SRC_DIR)/*.cpp))
COMMON_OBJS = $(COMMON_SRCS:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)

MAIN_VECTOR = $(SRC_DIR)/main.cpp
MAIN_LIST   = $(SRC_DIR)/list_check.cpp

# Default target
all: dirs $(BIN_VECTOR) $(BIN_LIST)

dirs:
	mkdir -p $(OBJ_DIR) $(BIN_DIR)

# Compile each .cpp file into .o object files
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Link (Vector version)
$(BIN_VECTOR): $(COMMON_OBJS) $(MAIN_VECTOR)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(COMMON_OBJS) $(MAIN_VECTOR) -o $(BIN_VECTOR)

# Link (List version)
$(BIN_LIST): $(COMMON_OBJS) $(MAIN_LIST)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(COMMON_OBJS) $(MAIN_LIST) -o $(BIN_LIST)

# Run vector version
run_vector: $(BIN_VECTOR)
	@echo "Paleidziama vector versija..."
	@./$(BIN_VECTOR)

# Run list version
run_list: $(BIN_LIST)
	@echo "Paleidziama list versija..."
	@./$(BIN_LIST)

# Clean all build files
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

.PHONY: all clean run_vector run_list dirs
