CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -Iinclude -Isrc -Itests
TARGET = lab1
SRCS = src/main.cpp src/MenuUI.cpp tests/Tests.cpp
OBJS = $(SRCS:.cpp=.o)
HEADERS = $(wildcard include/*.hpp) src/MenuUI.hpp tests/Tests.hpp

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET) $(TARGET).exe benchmark_results.csv benchmark_charts.png

.PHONY: all run clean