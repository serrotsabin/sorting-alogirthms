# Compiler and flags
CXX = g++
CXXFLAGS = -Wall -std=c++14 -O3 -Icommon
OMPFLAGS = -fopenmp

# Common source
COMMON_SRCS = common/common.cpp

# All targets
all: bss bsp mss msp qss qsp reference

# Serial executables
bss: bubbleSort/bss.cpp $(COMMON_SRCS)
	$(CXX) $(CXXFLAGS) -o $@ $^

mss: mergeSort/mss.cpp $(COMMON_SRCS)
	$(CXX) $(CXXFLAGS) -o $@ $^

qss: quickSort/qss.cpp $(COMMON_SRCS)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Parallel executables
bsp: bubbleSort/bsp.cpp $(COMMON_SRCS)
	$(CXX) $(CXXFLAGS) $(OMPFLAGS) -o $@ $^

msp: mergeSort/msp.cpp $(COMMON_SRCS)
	$(CXX) $(CXXFLAGS) $(OMPFLAGS) -o $@ $^

qsp: quickSort/qsp.cpp $(COMMON_SRCS)
	$(CXX) $(CXXFLAGS) $(OMPFLAGS) -o $@ $^

# Reference STL sort
reference: reference.cpp $(COMMON_SRCS)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Run small test for all
test:
	./bss 100 42
	./bsp 100 42
	./mss 100 42
	./msp 100 42
	./qss 100 42
	./qsp 100 42
	./reference 100 42

# Clean
clean:
	rm -f bss bsp mss msp qss qsp reference

.PHONY: all test clean

.PHONY: benchmark benchmark-ht

benchmark: all
	./run_all.sh

benchmark-ht: all
	./run_all.sh --ht
