CC = g++
BIN_DIR = bin
CFLAGS = -g
SRC_DIR = src
INCLUDE_DIR = include
TEST_DIR = tests


# default goal
all: clean setup tests output

tests: test_menu

test_menu: $(TEST_DIR)/test_menu.cpp $(SRC_DIR)/state.cpp $(SRC_DIR)/state.cpp
	$(CC) $(CFLAGS) -I $(INCLUDE_DIR) -o $(BIN_DIR)/test_menu $(SRC_DIR)/state.cpp $(SRC_DIR)/menu-context.cpp $(TEST_DIR)/test_menu.cpp

output: $(BIN_DIR)/test_menu
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes $(BIN_DIR)/test_menu

clean:
	rm -rf $(BIN_DIR)

setup:
	mkdir -p $(BIN_DIR)

.PHONY: clean