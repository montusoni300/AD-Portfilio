CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra
PROJECTS = 01-bank-management/bank 02-student-records/students 03-tic-tac-toe/tictactoe \
           04-data-structures/data_structures 05-sorting-benchmark/sorting 06-library-management/library

all: $(PROJECTS)

%: %.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

clean:
	rm -f $(PROJECTS)
