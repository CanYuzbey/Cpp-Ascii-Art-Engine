# Compiler
CXX := g++

# Compiler flags
# Include lib directory for stb_image.h
CXXFLAGS := -std=c++17 -Wall -Wextra -O3 -Iinclude -Ilib -static

# Directories
SRC_DIR := src
OBJ_DIR := obj
BIN_DIR := .

# Source files
SRCS := $(wildcard $(SRC_DIR)/*.cpp)

# Object files
OBJS := $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SRCS))

# Executable name
TARGET := $(BIN_DIR)/ascii_engine

# Rules
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c -o $@ $<

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

clean:
	rm -rf $(OBJ_DIR) $(TARGET) *.exe

.PHONY: all clean
