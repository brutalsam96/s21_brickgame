#include <stdio.h>
#include <stdlib.h>
#include "./check.h"
#include "../brick_game/tetris/constants.h"
#include "../brick_game/tetris/tetromino.h"

START_TEST(test_figures_init) {
    for (int i = 0; i < 7; i++) {
        ck_assert_int_ge(FIGURES[i].color, 1);
        ck_assert_int_le(FIGURES[i].color, 7);
        int nonzero = 0;
        for (int r = 0; r < 4; r++)
            for (int c = 0; c < 4; c++)
                if (FIGURES[i].max_shape[r][c]) nonzero = 1;
        ck_assert(nonzero);
    }
}
END_TEST

START_TEST(test_shape_color_range) {
    for (int i = 0; i < 7; i++) {
        ck_assert_int_ge(FIGURES[i].color, 1);
        ck_assert_int_le(FIGURES[i].color, 7);
    }
}
END_TEST

START_TEST(test_I_shape_layout) {
    // I: first row all 1s
    for (int c = 0; c < 4; c++) ck_assert_int_eq(FIGURES[0].max_shape[0][c], 1);
}
END_TEST

START_TEST(test_O_shape_layout) {
    // O: 2x2 block top-left
    ck_assert_int_eq(FIGURES[1].max_shape[0][0], 1);
    ck_assert_int_eq(FIGURES[1].max_shape[0][1], 1);
    ck_assert_int_eq(FIGURES[1].max_shape[1][0], 1);
    ck_assert_int_eq(FIGURES[1].max_shape[1][1], 1);
}
END_TEST

Suite *tetromino_suite(void) {
    Suite *s = suite_create("Tetromino");
    TCase *tc_core = tcase_create("Core");
    tcase_add_test(tc_core, test_figures_init);
    tcase_add_test(tc_core, test_shape_color_range);
    tcase_add_test(tc_core, test_I_shape_layout);
    tcase_add_test(tc_core, test_O_shape_layout);
    suite_add_tcase(s, tc_core);
    return s;
}

int main(void) {
    int number_failed = 0;
    Suite *s = tetromino_suite();
    SRunner *sr = srunner_create(s);
    srunner_run_all(sr, CK_NORMAL);
    number_failed = srunner_ntests_failed(sr);
    srunner_free(sr);
    return (number_failed == 0) ? 0 : 1;
}
