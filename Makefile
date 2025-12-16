# Author: Савков Дмитрий 25.Б81-мм
# Contact: st140851@student.spbu.ru
# Description: Build rules for the LabWork1 project (main app + GoogleTest runner).

CXX = g++

# -Isrc to point to include header files from src/
CXXFLAGS = -Wall -g -std=c++17 -Isrc
TEST_LIBS = -lgtest -lgtest_main -pthread

CORE_SRCS = src/BMP.cpp src/ImageProcessor.cpp
CORE_OBJS = $(CORE_SRCS:.cpp=.o)

MAIN_SRC = src/main.cpp
MAIN_OBJ = src/main.o

TEST_SRC = tests/Images.cpp tests/BMP.cpp tests/ImageProcessor.cpp
TEST_OBJ = $(TEST_SRC:.cpp=.o)

APP_NAME = bmpImageProcessor
TEST_NAME = run_tests

all: $(APP_NAME) $(TEST_NAME)

$(APP_NAME): $(CORE_OBJS) $(MAIN_OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(TEST_NAME): $(CORE_OBJS) $(TEST_OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(TEST_LIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f src/*.o tests/*.o $(APP_NAME) $(TEST_NAME)