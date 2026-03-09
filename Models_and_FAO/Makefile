# Makefile for a Gurobi project

# Gurobi directory
GUROBI_HOME = /opt/gurobi952/linux64

# Compiler
CC = g++

# Compiler flags
CFLAGS = -std=c++11 -m64 -g

# Include directory
INCLUDE = -I$(GUROBI_HOME)/include

# Library directory
LIB = -L$(GUROBI_HOME)/lib

# Gurobi library
GUROBI_LIB = -lgurobi_c++ -lgurobi95

# Target executable
TARGET = my_gurobi_project

# Source files
SRCS = $(wildcard *.cpp)

# Object files
OBJS = $(SRCS:.cpp=.o)

# Default target
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(INCLUDE) -o $@ $^ $(LIB) $(GUROBI_LIB)

%.o: %.cpp
	$(CC) $(CFLAGS) $(INCLUDE) -c $<

clean:
	rm -f $(TARGET) $(OBJS)

.PHONY: all clean

