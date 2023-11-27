CC = g++
BIN_DIR = bin
CFLAGS = -g
SRC_DIR = src
INCLUDE_DIR = include
TEST_DIR = tests

# default goal (`make` cmd)
all: clean setup test_menu_graph output_menu_graph

# test_menu_context: $(TEST_DIR)/test-menu-context.cpp $(SRC_DIR)/state.cpp $(SRC_DIR)/state.cpp
# 	$(CC) $(CFLAGS) -I $(INCLUDE_DIR) -o $(BIN_DIR)/test_menu $(SRC_DIR)/state.cpp $(SRC_DIR)/menu-context.cpp $(TEST_DIR)/test-menu-context.cpp

# output_menu_context: $(BIN_DIR)/test_menu
# 	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes $(BIN_DIR)/test_menu

test_menu_graph: $(TEST_DIR)/test-menu-graph.cpp $(SRC_DIR)/state-node.cpp $(SRC_DIR)/menu-graph.cpp
	$(CC) $(CFLAGS) -I $(INCLUDE_DIR) -o $(BIN_DIR)/test-menu-graph $(SRC_DIR)/state-node.cpp $(SRC_DIR)/menu-graph.cpp $(TEST_DIR)/test-menu-graph.cpp

output_menu_graph:
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes $(BIN_DIR)/test-menu-graph

clean:
	rm -rf $(BIN_DIR)

setup:
	mkdir -p $(BIN_DIR)

.PHONY: clean