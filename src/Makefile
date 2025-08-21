CC = gcc
CFLAGS = -Wall -I./ -I./brick_game/tetris
LDFLAGS = -lncurses
BUILD_DIR = build
SRC_DIR = ./brick_game/tetris
INC_DIR = ./brick_game/tetris
TEST_DIR = ./test

# Installation
PREFIX ?= ~
BINDIR = $(PREFIX)/bin
INSTALL_NAME ?= tetris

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

GCOVFLAGS = --coverage
COV_INFO = $(BUILD_DIR)/coverage.info
COV_REPORT_DIR = $(BUILD_DIR)/coverage
COV_EXCLUDES = '*/test/*' '*/usr/*' '*/include/*' '*/main.c' '$(BUILD_DIR)/*'

.PHONY: all install uninstall clean dvi dist test gcov run_tests gcov_report

all: $(LIB) $(UI)

install: all
	mkdir -p $(DESTDIR)$(BINDIR)
	cp $(UI) $(DESTDIR)$(BINDIR)/$(INSTALL_NAME)
	@echo "Installed $(INSTALL_NAME) to $(DESTDIR)$(BINDIR)"

uninstall:
	rm -f $(DESTDIR)$(BINDIR)/$(INSTALL_NAME)
	@echo "Uninstalled $(INSTALL_NAME) from $(DESTDIR)$(BINDIR)"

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

# Documentation
DOC_DIR = ./doc
DOC_TEX = $(DOC_DIR)/manual.tex
DOC_OUT = $(BUILD_DIR)/docs
DOC_DVI = $(DOC_OUT)/manual.dvi

$(DOC_OUT): | $(BUILD_DIR)
	mkdir -p $(DOC_OUT)

dvi: $(DOC_TEX) | $(DOC_OUT)
	@if command -v latex >/dev/null 2>&1; then \
		latex -output-directory=$(DOC_OUT) $(DOC_TEX) >/dev/null && \
		echo "Generated $(DOC_DVI)"; \
	else \
		echo "latex not found; skipping DVI build. See $(DOC_TEX)."; \
	fi

# Distribution archive
dist: | $(BUILD_DIR)
	mkdir -p $(BUILD_DIR)/dist
	tar -czf $(BUILD_DIR)/dist/brick_game_tetris.tar.gz -C .. src
	@echo "Created archive: $(BUILD_DIR)/dist/brick_game_tetris.tar.gz"

TEST_FSM = $(BUILD_DIR)/test_fsm
TEST_TETROMINO = $(BUILD_DIR)/test_tetromino

$(TEST_FSM): $(TEST_DIR)/test_fsm.c $(GAME_OBJS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CHECK_CFLAGS) $^ -o $@ $(CHECK_LIBS) $(LDFLAGS)

$(TEST_TETROMINO): $(TEST_DIR)/test_tetromino.c $(BUILD_DIR)/tetromino.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CHECK_CFLAGS) $^ -o $@ $(CHECK_LIBS) $(LDFLAGS)

test: clean $(TEST_FSM) $(TEST_TETROMINO)
	$(TEST_FSM)
	$(TEST_TETROMINO)

run_tests: test

gcov:
	$(MAKE) clean
	$(MAKE) CFLAGS="$(CFLAGS) $(GCOVFLAGS)" LDFLAGS="$(LDFLAGS) $(GCOVFLAGS)" test
	gcov -o $(BUILD_DIR) $(SRC_DIR)/*.c

gcov_report: clean
	$(MAKE) CFLAGS="$(CFLAGS) $(GCOVFLAGS)" LDFLAGS="$(LDFLAGS) $(GCOVFLAGS)" run_tests
	lcov --capture --directory $(BUILD_DIR) --output-file $(COV_INFO)
	lcov --remove $(COV_INFO) $(COV_EXCLUDES) --output-file $(COV_INFO) --ignore-errors unused
	genhtml $(COV_INFO) --output-directory $(COV_REPORT_DIR)
	@echo "✅ Coverage report generated at: $(COV_REPORT_DIR)/index.html"
	@xdg-open $(COV_REPORT_DIR)/index.html || open $(COV_REPORT_DIR)/index.html || true

google_style_apply:
	find . \( -name "*.c" -o -name "*.h" \) -type f -exec clang-format -i --style=Google {} +

google_style_check:
	find . \( -name "*.c" -o -name "*.h" \) -type f -exec clang-format -n --style=Google {} +


clean:
	rm -rf $(BUILD_DIR) *.gcov
