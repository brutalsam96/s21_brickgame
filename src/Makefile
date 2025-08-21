CC = gcc
CFLAGS = -Wall -I./ -I./brick_game/tetris
LDFLAGS = -lncurses
BUILD_DIR = build
SRC_DIR = ./brick_game/tetris
INC_DIR = ./brick_game/tetris
TEST_DIR = ./test

GAME_OBJS = $(BUILD_DIR)/fsm.o $(BUILD_DIR)/tetromino.o
LIB = $(BUILD_DIR)/libgame.a
UI = $(BUILD_DIR)/game_ui

UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
	CHECK_LIBS = $(shell pkg-config --libs check 2>/dev/null || echo "-lcheck")
	CHECK_CFLAGS = $(shell pkg-config --cflags check 2>/dev/null)
else
	CHECK_LIBS = $(shell pkg-config --libs check 2>/dev/null || echo "-lcheck -lsubunit -lm -lpthread -lrt")
	CHECK_CFLAGS = $(shell pkg-config --cflags check 2>/dev/null)
endif

# Coverage settings
GCOVFLAGS = --coverage
COV_INFO = $(BUILD_DIR)/coverage.info
COV_REPORT_DIR = $(BUILD_DIR)/coverage
COV_EXCLUDES = '*/test/*' '*/usr/*' '*/include/*' '*/main.c' '$(BUILD_DIR)/*'

.PHONY: all clean test gcov run_tests gcov_report

all: $(LIB) $(UI)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/fsm.o: $(SRC_DIR)/fsm.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/tetromino.o: $(SRC_DIR)/tetromino.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(LIB): $(GAME_OBJS)
	ar rcs $@ $^

$(UI): ./gui/cli/main.c $(LIB)
	$(CC) $(CFLAGS) $< -L$(BUILD_DIR) -lgame -o $@ $(LDFLAGS)

# Tests
TEST_FSM = $(BUILD_DIR)/test_fsm
TEST_TETROMINO = $(BUILD_DIR)/test_tetromino

$(TEST_FSM): $(TEST_DIR)/test_fsm.c $(GAME_OBJS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CHECK_CFLAGS) $^ -o $@ $(CHECK_LIBS) $(LDFLAGS)

$(TEST_TETROMINO): $(TEST_DIR)/test_tetromino.c $(BUILD_DIR)/tetromino.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CHECK_CFLAGS) $^ -o $@ $(CHECK_LIBS) $(LDFLAGS)

test: $(TEST_FSM) $(TEST_TETROMINO)
	$(TEST_FSM)
	$(TEST_TETROMINO)

run_tests: test

# Simple gcov text output
gcov:
	$(MAKE) clean
	$(MAKE) CFLAGS="$(CFLAGS) $(GCOVFLAGS)" LDFLAGS="$(LDFLAGS) $(GCOVFLAGS)" test
	gcov -o $(BUILD_DIR) $(SRC_DIR)/*.c

# HTML coverage report with lcov/genhtml
gcov_report: clean
	$(MAKE) CFLAGS="$(CFLAGS) $(GCOVFLAGS)" LDFLAGS="$(LDFLAGS) $(GCOVFLAGS)" run_tests
	lcov --capture --directory $(BUILD_DIR) --output-file $(COV_INFO)
	lcov --remove $(COV_INFO) $(COV_EXCLUDES) --output-file $(COV_INFO) --ignore-errors unused
	genhtml $(COV_INFO) --output-directory $(COV_REPORT_DIR)
	@echo "✅ Coverage report generated at: $(COV_REPORT_DIR)/index.html"
	@xdg-open $(COV_REPORT_DIR)/index.html || open $(COV_REPORT_DIR)/index.html || true

clean:
	rm -rf $(BUILD_DIR) *.gcov
