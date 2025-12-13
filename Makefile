project = bmpImageProcessor
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Isrc
SRC_DIR = src

SRCS = $(SRC_DIR)/main.cpp \
    $(SRC_DIR)/BMP.cpp 

OBJS = $(SRCS:.cpp=.o)

.PHONY: all clean

all: $(project)

$(project): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(project)