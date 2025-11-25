# Define the compiler
CXX = g++

# Define C++ standards and warnings
CXXFLAGS = -std=c++11 -Wall -Werror

# Define the name of the executable file that will be created
TARGET = lab13_debug

# Define the name of the source code file
SOURCE = lab13_solution.cpp

# Default target: compile the program
all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CXX) $(CXXFLAGS) $(SOURCE) -o $(TARGET)
	@echo "--- Compilation successful! ---"
	@echo "Run the program with: ./lab13_debug"

# Clean up the compiled files
clean:
	rm -f $(TARGET)
	@echo "Cleaned up executable: $(TARGET)"

.PHONY: all clean