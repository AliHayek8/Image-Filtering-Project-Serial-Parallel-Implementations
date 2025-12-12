CXX=g++
CXXFLAGS=-O2 -std=c++11
LDFLAGS=-lpthread

all: apply_filter papply_filter

apply_filter: apply_filter.cpp
	$(CXX) $(CXXFLAGS) apply_filter.cpp -o apply_filter

papply_filter: papply_filter.cpp
	$(CXX) $(CXXFLAGS) papply_filter.cpp -o papply_filter $(LDFLAGS)

clean:
	rm -f apply_filter papply_filter *.o
