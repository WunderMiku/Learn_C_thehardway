C = g++
CXXFLAGS = -Wall -g -std=c++11
CFLAGS = -Wall -g
OBJS = ex3.cpp ex1.cpp
TARGET = $(OBJS:.cpp=)

all: $(TARGET)

$(TARGET): % : %.cpp
	$C $(CXXFLAGS) -o $@ $^

.PHONY: clean

clean:
	rm -f $(TARGET)
