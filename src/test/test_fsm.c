#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#include "../brick_game/tetris/constants.h"
#include "../brick_game/tetris/fsm.h"
#include "./check.h"

static void reset_game_area(void) {
  for (int x = 0; x < GAME_AREA_WIDTH; x++)
    for (int y = 0; y < GAME_AREA_HEIGHT; y++) GAME_AREA[x][y] = 0;
}

START_TEST(test_rotate_shape_basic) {
  Shape_t shape = (Shape_t){
      0, 0, 1, {{1, 0, 0, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}};
  rotate_shape(&shape);
  ck_assert_int_eq(shape.max_shape[0][0], 1);
  ck_assert_int_eq(shape.max_shape[0][1], 1);
  ck_assert_int_eq(shape.max_shape[1][0], 1);
  ck_assert_int_eq(shape.max_shape[1][1], 0);
  ck_assert_int_eq(shape.max_shape[2][0], 1);
  ck_assert_int_eq(shape.max_shape[2][1], 0);
}
END_TEST

static void make_unique_path(char *buf, size_t size) {
  int pid = getpid();
  snprintf(buf, size, "/tmp/tetris_score_%d_%ld.txt", pid, (long)time(NULL));
}

START_TEST(test_high_score_load_missing_file_sets_zero) {
  char path[256];
  make_unique_path(path, sizeof(path));
  remove(path);
  setenv("TETRIS_SCORE_FILE", path, 1);
  high_score = 1234;
  load_high_score();
  ck_assert_int_eq(high_score, 0);
}
END_TEST

START_TEST(test_high_score_save_and_load_roundtrip) {
  char path[256];
  make_unique_path(path, sizeof(path));
  remove(path);
  setenv("TETRIS_SCORE_FILE", path, 1);
  high_score = 777;
  save_high_score();
  high_score = 0;
  load_high_score();
  ck_assert_int_eq(high_score, 777);
  remove(path);
}
END_TEST

START_TEST(test_high_score_updates_during_lock) {
  char path[256];
  make_unique_path(path, sizeof(path));
  remove(path);
  setenv("TETRIS_SCORE_FILE", path, 1);
  reset_game_area();
  score = 0;
  high_score = 0;
  for (int x = 4; x < GAME_AREA_WIDTH; x++) GAME_AREA[x][0] = 1;
  current_shape = (Shape_t){
      .x = 0,
      .y = 0,
      .color = 1,
      .max_shape = {{1, 1, 1, 1}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}};
  lock_tetromino();
  ck_assert_int_ge(score, 100);
  ck_assert_int_eq(high_score, score);
  int persisted = -1;
  FILE *f = fopen(path, "r");
  ck_assert_ptr_nonnull(f);
  ck_assert_int_eq(fscanf(f, "%d", &persisted), 1);
  fclose(f);
  ck_assert_int_eq(persisted, high_score);
  remove(path);
}
END_TEST

START_TEST(test_level_recalculation_and_cap) {
  score = 0;
  level = 1;
  recalc_level();
  ck_assert_int_eq(level, 1);
  score = 599;
  recalc_level();
  ck_assert_int_eq(level, 2);
  score = 600;
  recalc_level();
  ck_assert_int_eq(level, 3);
  score = 5400;
  recalc_level();
  ck_assert_int_eq(level, 10);
  score = 100000;
  recalc_level();
  ck_assert_int_eq(level, 10);
}
END_TEST

START_TEST(test_rotate_shape_O_no_change) {
  Shape_t shape = (Shape_t){
      0, 0, 2, {{1, 1, 0, 0}, {1, 1, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}};
  int before[4][4];
  memcpy(before, shape.max_shape, sizeof(before));
  rotate_shape(&shape);
  ck_assert_int_eq(memcmp(before, shape.max_shape, sizeof(before)), 0);
}
END_TEST

START_TEST(test_lock_tetromino_and_clear) {
  reset_game_area();
  current_shape = (Shape_t){
      0, 0, 2, {{1, 1, 1, 1}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}};
  lock_tetromino();
  for (int i = 0; i < 4; i++) {
    ck_assert_int_eq(GAME_AREA[i][0], 2);
  }
}
END_TEST

START_TEST(test_clear_full_lines_single) {
  reset_game_area();
  for (int x = 0; x < GAME_AREA_WIDTH; x++) GAME_AREA[x][0] = 1;
  int lines = clear_full_lines();
  ck_assert_int_eq(lines, 1);
  for (int x = 0; x < GAME_AREA_WIDTH; x++)
    ck_assert_int_eq(GAME_AREA[x][0], 0);
}
END_TEST

START_TEST(test_clear_full_lines_double) {
  reset_game_area();
  for (int x = 0; x < GAME_AREA_WIDTH; x++) {
    GAME_AREA[x][0] = 1;
    GAME_AREA[x][1] = 1;
  }
  int lines = clear_full_lines();
  ck_assert_int_eq(lines, 2);
  for (int x = 0; x < GAME_AREA_WIDTH; x++) {
    ck_assert_int_eq(GAME_AREA[x][0], 0);
    ck_assert_int_eq(GAME_AREA[x][1], 0);
  }
}
END_TEST

START_TEST(test_spawn_new_tetromino) {
  spawn_new_tetromino();
  ck_assert_int_ge(current_shape.x, 0);
  ck_assert_int_ge(current_shape.y, 0);
  ck_assert_int_ge(current_shape.color, 1);
  ck_assert_int_le(current_shape.color, 7);
}
END_TEST

START_TEST(test_check_collision_bounds_left) {
  Shape_t s = {
      .x = -1,
      .y = 0,
      .color = 1,
      .max_shape = {{1, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}};
  ck_assert(check_collision(s));
}
END_TEST

START_TEST(test_check_collision_bounds_right) {
  Shape_t s = {
      .x = GAME_AREA_WIDTH,
      .y = 0,
      .color = 1,
      .max_shape = {{1, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}};
  ck_assert(check_collision(s));
}
END_TEST

START_TEST(test_check_collision_overlap) {
  reset_game_area();
  GAME_AREA[5][5] = 1;
  Shape_t s = {
      .x = 5,
      .y = 5,
      .color = 3,
      .max_shape = {{1, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}};
  ck_assert(check_collision(s));
}
END_TEST

START_TEST(test_manage_left_right_and_bounds) {
  reset_game_area();
  GAME_STATE = STATE_PLAYING;
  current_shape = (Shape_t){
      .x = 1,
      .y = 0,
      .color = 1,
      .max_shape = {{1, 0, 0, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}};
  manage_state(Left);
  ck_assert_int_eq(current_shape.x, 0);
  manage_state(Left);  // would go to -1, should be blocked
  ck_assert_int_eq(current_shape.x, 0);
  manage_state(Right);
  ck_assert_int_eq(current_shape.x, 1);
}
END_TEST

START_TEST(test_manage_down_moves) {
  reset_game_area();
  GAME_STATE = STATE_PLAYING;
  score = 0;
  level = 1;
  current_shape = (Shape_t){
      .x = 0,
      .y = 0,
      .color = 1,
      .max_shape = {{1, 0, 0, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}};
  int y0 = current_shape.y;
  manage_state(Down);
  ck_assert_int_eq(current_shape.y, y0 + 1);
}
END_TEST

START_TEST(test_manage_action_rotate) {
  reset_game_area();
  GAME_STATE = STATE_PLAYING;
  current_shape = (Shape_t){
      .x = 0,
      .y = 0,
      .color = 1,
      .max_shape = {{1, 0, 0, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}};
  Shape_t before = current_shape;
  manage_state(Action);
  ck_assert(memcmp(before.max_shape, current_shape.max_shape,
                   sizeof(before.max_shape)) != 0);
}
END_TEST

START_TEST(test_pause_toggle_and_terminate) {
  GAME_STATE = STATE_PLAYING;
  manage_state(Pause);
  ck_assert_int_eq(GAME_STATE, STATE_PAUSE);
  manage_state(Pause);
  ck_assert_int_eq(GAME_STATE, STATE_PLAYING);
  manage_state(Terminate);
  ck_assert_int_eq(GAME_STATE, STATE_EXIT);
}
END_TEST

START_TEST(test_menu_enter) {
  GAME_STATE = STATE_MENU;
  menu_logic('\n');
  ck_assert_int_eq(GAME_STATE, STATE_PLAYING);
}
END_TEST

START_TEST(test_menu_exit) {
  GAME_STATE = STATE_MENU;
  menu_logic('q');
  ck_assert_int_eq(GAME_STATE, STATE_EXIT);
}
END_TEST

Suite *fsm_suite(void) {
  Suite *s = suite_create("FSM");
  TCase *tc_core = tcase_create("Core");
  tcase_add_test(tc_core, test_rotate_shape_basic);
  tcase_add_test(tc_core, test_rotate_shape_O_no_change);
  tcase_add_test(tc_core, test_lock_tetromino_and_clear);
  tcase_add_test(tc_core, test_clear_full_lines_single);
  tcase_add_test(tc_core, test_clear_full_lines_double);
  tcase_add_test(tc_core, test_spawn_new_tetromino);
  tcase_add_test(tc_core, test_check_collision_bounds_left);
  tcase_add_test(tc_core, test_check_collision_bounds_right);
  tcase_add_test(tc_core, test_check_collision_overlap);
  tcase_add_test(tc_core, test_manage_left_right_and_bounds);
  tcase_add_test(tc_core, test_manage_down_moves);
  tcase_add_test(tc_core, test_manage_action_rotate);
  tcase_add_test(tc_core, test_pause_toggle_and_terminate);
  tcase_add_test(tc_core, test_menu_enter);
  tcase_add_test(tc_core, test_menu_exit);
  // Level progression checks
  tcase_add_loop_test(tc_core, test_manage_down_moves, 0, 1);
  tcase_add_test(tc_core, test_high_score_load_missing_file_sets_zero);
  tcase_add_test(tc_core, test_high_score_save_and_load_roundtrip);
  tcase_add_test(tc_core, test_high_score_updates_during_lock);
  tcase_add_test(tc_core, test_level_recalculation_and_cap);
  tcase_add_loop_test(tc_core, test_clear_full_lines_single, 0, 1);
  suite_add_tcase(s, tc_core);
  return s;
}

int main(void) {
  int number_failed = 0;
  Suite *s = fsm_suite();
  SRunner *sr = srunner_create(s);
  srunner_run_all(sr, CK_NORMAL);
  number_failed = srunner_ntests_failed(sr);
  srunner_free(sr);
  return (number_failed == 0) ? 0 : 1;
}
