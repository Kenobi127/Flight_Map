CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -Iinclude

TARGET = flightMap.exe

SOURCES = src/main.cpp src/flightMap.cpp src/type.cpp

OBJECTS = $(SOURCES:src/%.cpp=build/%.o)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(OBJECTS) -o $(TARGET)

build:
	mkdir build

build/%.o: src/%.cpp | build
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	del /Q build\*.o build\*.exe 2>NUL