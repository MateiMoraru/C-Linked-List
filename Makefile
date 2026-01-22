GCC = gcc
FLAGS = -Iheaders -Wall -Wextra -Wshadow -Wconversion -pedantic -g -O0

SRC_DIR = src
BUILD_DIR = bin

all: $(BUILD_DIR)
	@$(GCC) $(SRC_DIR)/*.c $(FLAGS) -o $(BUILD_DIR)/main
	@echo "Builded successfully into $(BUILD_DIR)/main"
	@echo

run: all
	@echo "Running main"
	@echo
	@echo
	@./$(BUILD_DIR)/main
	@echo "Executed main"