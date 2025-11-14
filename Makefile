CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra #-O2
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

all: dirs $(BIN_VECTOR) $(BIN_LIST)

dirs:
	mkdir -p $(OBJ_DIR) $(BIN_DIR)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

$(BIN_VECTOR): $(COMMON_OBJS) $(MAIN_VECTOR)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(COMMON_OBJS) $(MAIN_VECTOR) -o $(BIN_VECTOR)

$(BIN_LIST): $(COMMON_OBJS) $(MAIN_LIST)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(COMMON_OBJS) $(MAIN_LIST) -o $(BIN_LIST)

run_vector: dirs $(BIN_VECTOR)
	@echo "Paleidziama vector versija..."
	@./$(BIN_VECTOR)

run_list: dirs $(BIN_LIST)
	@echo "Paleidziama list versija..."
	@./$(BIN_LIST)

#kompiliavimo optimizavimas
program_O0: $(MAIN_VECTOR) $(COMMON_SRCS)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -O0 $^ -o $@

program_O1: $(MAIN_VECTOR) $(COMMON_SRCS)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -O1 $^ -o $@

program_O2: $(MAIN_VECTOR) $(COMMON_SRCS)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -O2 $^ -o $@

program_O3: $(MAIN_VECTOR) $(COMMON_SRCS)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -O3 $^ -o $@

clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR) program_O0 program_O1 program_O2 program_O3

.PHONY: all clean run_vector run_list dirs
