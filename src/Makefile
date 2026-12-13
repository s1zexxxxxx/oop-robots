CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -MMD -MP

TARGET = game.exe
SOURCES = $(wildcard *.cpp)
OBJECTS = $(SOURCES:.cpp=.o)
DEPENDENCIES = $(SOURCES:.cpp=.d)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(OBJECTS) -o $(TARGET)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	$(TARGET)

clean:
	del /Q *.o *.d $(TARGET) 2>nul

-include $(DEPENDENCIES)

.PHONY: all run clean
