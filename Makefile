CC = gcc
CXX = g++
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Iinclude
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -Iinclude
GTEST_LIBS ?= -lgtest -lgtest_main -pthread

BUILD_DIR = build
APP_OBJECTS = $(BUILD_DIR)/main.o $(BUILD_DIR)/solver.o $(BUILD_DIR)/decoder.o \
              $(BUILD_DIR)/file_handler.o $(BUILD_DIR)/report.o
TEST_OBJECTS = $(BUILD_DIR)/test_project.o $(BUILD_DIR)/solver.o \
               $(BUILD_DIR)/decoder.o $(BUILD_DIR)/file_handler.o $(BUILD_DIR)/report.o

.PHONY: all run test clean

all: circuit_analyzer

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/main.o: src/main.c include/solver.h include/decoder.h include/file_handler.h include/report.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/solver.o: src/solver.c include/solver.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/decoder.o: src/decoder.c include/decoder.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/file_handler.o: src/file_handler.c include/file_handler.h include/solver.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/report.o: src/report.c include/report.h include/solver.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/test_project.o: tests/test_project.cpp include/solver.h include/decoder.h include/file_handler.h include/report.h | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

circuit_analyzer: $(APP_OBJECTS)
	$(CC) $(APP_OBJECTS) -o $@

test_project: $(TEST_OBJECTS)
	$(CXX) $(TEST_OBJECTS) $(GTEST_LIBS) -o $@

run: circuit_analyzer
	./circuit_analyzer

test: test_project
	./test_project

clean:
	rm -rf $(BUILD_DIR) circuit_analyzer test_project
	rm -f data/circuit_history.txt data/latest_report.txt test_history.tmp test_report.tmp
