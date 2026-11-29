CC = gcc
CFLAGS = -Wall -Wextra -Werror -pedantic -std=c99 -g -Iinclude

SRC_DIR = src
BUILD_DIR = build
TARGET = abb_avl

SRCS = $(SRC_DIR)/main.c $(SRC_DIR)/no.c $(SRC_DIR)/fila.c $(SRC_DIR)/abb.c $(SRC_DIR)/avl.c
OBJS = $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SRCS))

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

valgrind: $(TARGET)
	valgrind --leak-check=full --show-leak-kinds=all ./$(TARGET)

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

.PHONY: all valgrind clean