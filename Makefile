
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -O2

SRC_COMMON = function.cpp front_end_functions.cpp helper_functions.cpp

all: vector list

vector: main.cpp $(SRC_COMMON)
	$(CXX) $(CXXFLAGS) main.cpp $(SRC_COMMON) -o program_vector

list: list_check.cpp $(SRC_COMMON)
	$(CXX) $(CXXFLAGS) list_check.cpp $(SRC_COMMON) -o program_list

run_vector: vector
	./program_vector

run_list: list
	./program_list

clean:
	rm -f program_vector program_list
