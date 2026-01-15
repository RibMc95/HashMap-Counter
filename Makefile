# Makefile for HashMap Word Counter
CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O3 -march=native -flto

TARGET = word_counter
SRC    = HMText.cpp
OBJ    = $(SRC:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Rebuild when headers change
HMText.o: HashMap.h ProtoHashMap.h

## Run with optional K (top-k) and RUNS (iterations)
run: $(TARGET)
	./$(TARGET) $(K) $(RUNS)

clean:
	$(RM) $(OBJ) $(TARGET) $(TARGET).exe

.PHONY: all clean run