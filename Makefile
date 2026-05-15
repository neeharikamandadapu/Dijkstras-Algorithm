# Makefile for MatrixGraph Project

# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra

# Source files
SOURCES = MatrixGraph_mandadapu.cpp mandadapu_TestGraph.cpp
HEADERS = MatrixGraph_mandadapu.h Queue_mandadapu.hpp minmaxheap_mandadapu.hpp
OBJECTS = $(SOURCES:.cpp=.o)

# Executable name
EXECUTABLE = dijkstra

# Targets
all: $(EXECUTABLE)

$(EXECUTABLE): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(OBJECTS) -o $@

%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(EXECUTABLE)