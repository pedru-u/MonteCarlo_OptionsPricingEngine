CXX := clang++
CXXFLAGS := -std=c++20 -Wall -Wextra -Wpedantic -g

TARGET := build/option_pricer
SOURCE := src/main.cpp

.PHONY: all run release clean

all: $(TARGET)

release: build/option_pricer_release

build/option_pricer_release: $(SOURCE) Makefile
	mkdir -p build
	$(CXX) $(CXXFLAGS) -O2 $(SOURCE) -o $@

$(TARGET): $(SOURCE) Makefile
	mkdir -p build
	$(CXX) $(CXXFLAGS) $(SOURCE) -o $@

run: $(TARGET)
	mkdir -p runs
	script -q runs/run-$$(date + %Y%m%d-%H%M%S).txt ./$(TARGET)

clean:
	rm -rf build
