# Compiler and flags
CXX = g++
CXXFLAGS = -Wall -std=c++17 -g -O2
LDFLAGS = -lgdi32 # Link with gdi32 Library

# Source files
SRCS = .\src\win32_platform.cpp 

# Object files (derived from source files)
OBJS = $(SRCS:.cpp=.o)

# Executable name
TARGET = .\bin\Pong.exe

# Default target: builds the executable
all: $(TARGET)

# Rule to link object files into the executable
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(TARGET) $(LDFLAGS)

# Rule to compile each .cpp file into a .o object file
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean up compiled files
clean:
	rm -f $(OBJS) $(TARGET)