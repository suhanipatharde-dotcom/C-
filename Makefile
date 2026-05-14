CC      = gcc
CXX     = g++
CFLAGS  = -Wall -Wextra -std=c11   -Iinclude
CXXFLAGS= -Wall -Wextra -std=c++17 -Iinclude

TARGET  = inventory_manager

SRCS_C  = src/inventory.c
SRCS_CXX= src/InventoryManager.cpp src/main.cpp

OBJS_C  = $(SRCS_C:.c=.o)
OBJS_CXX= $(SRCS_CXX:.cpp=.o)
OBJS    = $(OBJS_C) $(OBJS_CXX)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJS) $(TARGET) inventory.dat
