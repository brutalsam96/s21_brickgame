CC = gcc
CFLAGS = -Wall -I././inc
LDFLAGS = -lncurses
BUILD_DIR = build
SRC_DIR = ./source
INC_DIR = ./inc

GAME_OBJS = $(BUILD_DIR)/fsm.o $(BUILD_DIR)/tetromino.o
LIB = $(BUILD_DIR)/libgame.a
UI = $(BUILD_DIR)/game_ui

all: $(LIB) $(UI)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/fsm.o: $(SRC_DIR)/fsm.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/tetromino.o: $(SRC_DIR)/tetromino.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(LIB): $(GAME_OBJS)
	ar rcs $@ $^

$(UI): ./main.c $(LIB)
	$(CC) $(CFLAGS) $< -L$(BUILD_DIR) -lgame -o $@ $(LDFLAGS)

clean:
	rm -rf $(BUILD_DIR)
