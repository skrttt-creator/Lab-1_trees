CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -O2 -Iinclude -Isrc -Itests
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
ifeq ($(OS),Windows_NT)
	-cmd /c "del /f /q src\main.o src\MenuUI.o tests\Tests.o $(TARGET) $(TARGET).exe benchmark_results.csv benchmark_charts.png 2>nul"
else
	rm -f $(OBJS) $(TARGET) $(TARGET).exe benchmark_results.csv benchmark_charts.png
endif

.PHONY: all run clean
