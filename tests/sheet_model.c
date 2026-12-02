#include "../w95.h"
#include <assert.h>
#include <float.h>
#include <limits.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

typedef struct{
    int live;
    int remaining;
} s_sheet_heap;

/*========================================================================*/

static void *sheet_test_allocate(void *user, size_t bytes){
    s_sheet_heap *heap = user;

    if(!heap->remaining){
        return NULL;
    }

    --heap->remaining;
    void *ptr = malloc(bytes);

    if(ptr){
        ++heap->live;
    }

    return ptr;
}

/*========================================================================*/

static void sheet_test_release(void *user, void *ptr){
    s_sheet_heap *heap = user;
    assert(ptr && heap->live > 0);
    --heap->live;
    free(ptr);
}

/*========================================================================*/

static void sheet_test_failure(void){
    for(int allowed = 0; allowed < 6; ++allowed){
        s_sheet_heap heap = {0, 100};
        s_w95_sheet *sheet = w95_sheet_create_ex(1, 3, &(s_w95_allocator){&heap, sheet_test_allocate, sheet_test_release});
        assert(sheet && w95_sheet_set(sheet, 0, 0, (s_w95_sheet_value){.type = W95_SHEET_TEXT, .text = "old"}));
        heap.remaining = allowed;
        s_w95_sheet_value values[] = {{.type = W95_SHEET_TEXT, .text = "new"}, {.type = W95_SHEET_TEXT, .text = "two"}, w95_sheet_get(sheet, 0, 0)};
        bool ok = w95_sheet_set_range(sheet, (s_w95_sheet_range){0, 0, 0, 2}, values, 3);

        if(ok){
            assert(!strcmp(w95_sheet_get(sheet, 0, 2).text, "old"));
        }else{
            assert(!strcmp(w95_sheet_get(sheet, 0, 0).text, "old"));
            assert(w95_sheet_get(sheet, 0, 1).type == W95_SHEET_EMPTY);
        }

        w95_sheet_destroy(sheet);
        assert(!heap.live);
    }
}

/*========================================================================*/

static void sheet_test_rule_index(void){
    s_sheet_heap heap = {0, 1000};
    s_w95_sheet *sheet = w95_sheet_create_ex(80, 3, &(s_w95_allocator){&heap, sheet_test_allocate, sheet_test_release});
    const s_w95_sheet_range all = {-1, -1, -1, -1};
    assert(sheet);

    for(int i = 0; i < 80; ++i){
        s_w95_sheet_range cell = {i, 1, i, 1};
        s_w95_sheet_style style = {.background = (s_w95_color)i + 1u};

        if(i == 32){
            heap.remaining = 1;
            assert(!w95_sheet_set_style(sheet, cell, &style));
            assert(w95_sheet_style(sheet, 31, 1).background == 32u);
            assert(!w95_sheet_style(sheet, 32, 1).background);
            heap.remaining = 1000;
        }

        assert(w95_sheet_set_style(sheet, cell, &style));
        assert(w95_sheet_set(sheet, i, 0, (s_w95_sheet_value){.type = W95_SHEET_INTEGER, .integer = i}));
    }

    const s_w95_sheet_range overlap = {10, 0, 35, 2};
    assert(w95_sheet_set_style(sheet, overlap, &(s_w95_sheet_style){.background = 900u}));
    assert(w95_sheet_style(sheet, 30, 1).background == 900u);
    assert(w95_sheet_set_style(sheet, overlap, NULL));
    assert(w95_sheet_style(sheet, 30, 1).background == 31u);
    assert(w95_sheet_set_access(sheet, all, W95_SHEET_READ_ONLY));
    assert(w95_sheet_set_access(sheet, (s_w95_sheet_range){10, -1, 21, -1}, W95_SHEET_HIDDEN));
    assert(w95_sheet_set_access(sheet, (s_w95_sheet_range){19, -1, 30, -1}, W95_SHEET_HIDDEN));
    assert(w95_sheet_set_access(sheet, (s_w95_sheet_range){-1, 2, -1, 2}, W95_SHEET_DISABLED));
    assert(w95_sheet_next_axis(sheet, true, 12, 1) == 31);
    assert(w95_sheet_next_axis(sheet, true, 29, -1) == 9);
    assert(w95_sheet_next_axis(sheet, false, 2, -1) == 2);
    assert(w95_sheet_access(sheet, 12, 2) == W95_SHEET_HIDDEN);
    assert(w95_sheet_access(sheet, -1, 2) == W95_SHEET_DISABLED);
    assert(w95_sheet_access(sheet, 4, -1) == W95_SHEET_READ_ONLY);
    bool sorted = false;

    for(int allowed = 0; allowed < 64 && !sorted; ++allowed){
        heap.remaining = allowed;
        sorted = w95_sheet_sort(sheet, 0, 0, 80, true);

        if(!sorted){
            assert(w95_sheet_get(sheet, 3, 0).integer == 3);
            assert(w95_sheet_style(sheet, 3, 1).background == 4u);
            assert(w95_sheet_next_axis(sheet, true, 12, 1) == 31);
        }
    }

    assert(sorted);
    heap.remaining = 1000;

    for(int i = 0; i < 80; ++i){
        assert(w95_sheet_style(sheet, i, 1).background == (s_w95_color)(80 - i));
        assert(w95_sheet_access(sheet, i, 1) == (i >= 49 && i <= 69 ? W95_SHEET_HIDDEN : W95_SHEET_READ_ONLY));
    }

    assert(w95_sheet_insert(sheet, true, 5, 3));
    assert(w95_sheet_insert(sheet, false, 1, 1));
    assert(w95_sheet_next_axis(sheet, true, 52, 1) == 73);
    assert(w95_sheet_style(sheet, 9, 2).background == 74u);
    assert(w95_sheet_access(sheet, 9, 3) == W95_SHEET_DISABLED);
    assert(w95_sheet_resize(sheet, 13, 3));
    assert(w95_sheet_resize(sheet, 80, 4));
    assert(w95_sheet_next_axis(sheet, true, 52, 1) == 52);
    assert(w95_sheet_style(sheet, 9, 2).background == 74u);
    assert(!w95_sheet_style(sheet, 52, 2).background);
    assert(w95_sheet_access(sheet, 9, 3) == W95_SHEET_READ_ONLY);
    w95_sheet_destroy(sheet);
    assert(!heap.live);
}

/*========================================================================*/

static void sheet_test_subnormals(void){
    double smallest = nextafter(0.0, 1.0);
    const double numbers[] = {smallest, -smallest, nextafter(DBL_MIN, 0.0), DBL_MIN};
    s_w95_sheet_value parsed;
    char buffer[96];

    for(size_t i = 0; i < sizeof(numbers) / sizeof(numbers[0]); ++i){
        const char *text = w95_sheet_format((s_w95_sheet_value){.type = W95_SHEET_NUMBER, .number = numbers[i]}, (s_w95_sheet_style){0}, buffer, sizeof(buffer));
        assert(w95_sheet_parse(text, W95_SHEET_NUMBER, &parsed) && parsed.number == numbers[i]);
        assert(w95_sheet_parse(text, W95_SHEET_EMPTY, &parsed) && parsed.type == W95_SHEET_NUMBER && parsed.number == numbers[i]);
    }

    assert(!w95_sheet_parse("1e99999", W95_SHEET_NUMBER, &parsed));
    assert(!w95_sheet_parse("1e-99999", W95_SHEET_NUMBER, &parsed));
}

/*========================================================================*/

static void sheet_test_sparse_batches(void){
    s_w95_sheet *sheet = w95_sheet_create(12, 8);
    int expected[12][8] = {{0}};
    s_w95_sheet_value values[32];
    assert(sheet);

    for(int pass = 0; pass < 24; ++pass){
        int first_row = pass % 5, first_col = pass % 4;
        size_t used = 0;

        for(int r = first_row; r < first_row + 8; ++r){
            for(int c = first_col; c < first_col + 4; ++c){
                int n = (r + 3 * c + pass) % 4 ? 1 + 100 * pass + 8 * r + c : 0;
                expected[r][c] = n;
                values[used++] = n ? (s_w95_sheet_value){.type = W95_SHEET_INTEGER, .integer = n} : (s_w95_sheet_value){0};
            }
        }

        assert(w95_sheet_set_range(sheet, (s_w95_sheet_range){first_row, first_col, first_row + 7, first_col + 3}, values, used));

        for(int r = 0; r < 12; ++r){
            for(int c = 0; c < 8; ++c){
                s_w95_sheet_value actual = w95_sheet_get(sheet, r, c);
                assert(actual.type == (expected[r][c] ? W95_SHEET_INTEGER : W95_SHEET_EMPTY));
                assert(actual.integer == expected[r][c]);
            }
        }
    }

    w95_sheet_destroy(sheet);
}

/*========================================================================*/

void test_sheet_model(void){
    sheet_test_failure();
    sheet_test_rule_index();
    sheet_test_subnormals();
    sheet_test_sparse_batches();
    assert(!w95_sheet_create(-1, 3));
    s_w95_sheet *sheet = w95_sheet_create(INT_MAX, 4);
    s_w95_sheet_range row = {7, -1, 7, -1};
    s_w95_sheet_range col = {-1, 1, -1, 1};
    s_w95_sheet_range cell = {7, 1, 7, 1};
    s_w95_sheet_range all = {-1, -1, -1, -1};
    s_w95_sheet_value value = {0};
    char buf[64];

    assert(sheet && !w95_sheet_insert(sheet, true, 0, 1));
    assert(w95_sheet_set_access(sheet, row, W95_SHEET_READ_ONLY));
    assert(w95_sheet_set_access(sheet, col, W95_SHEET_DISABLED));
    assert(w95_sheet_set_access(sheet, cell, W95_SHEET_HIDDEN));
    assert(w95_sheet_set_access(sheet, all, W95_SHEET_READ_ONLY));
    assert(w95_sheet_access(sheet, 7, 1) == W95_SHEET_HIDDEN);
    assert(w95_sheet_set_access(sheet, cell, W95_SHEET_EDITABLE));
    assert(w95_sheet_access(sheet, 7, 1) == W95_SHEET_DISABLED);
    assert(w95_sheet_set_access(sheet, (s_w95_sheet_range){8, -1, INT_MAX - 2, -1}, W95_SHEET_HIDDEN));
    assert(w95_sheet_next_axis(sheet, true, 9, 1) == INT_MAX - 1);
    assert(w95_sheet_next_axis(sheet, true, 9, -1) == 7);
    assert(w95_sheet_set_style(sheet, row, &(s_w95_sheet_style){.background = 123}));
    assert(w95_sheet_set_style(sheet, cell, &(s_w95_sheet_style){.background = 456, .metadata = sheet}));
    assert(w95_sheet_style(sheet, 7, 1).metadata == sheet);
    assert(w95_sheet_set_style(sheet, cell, NULL));
    assert(w95_sheet_style(sheet, 7, 1).background == 123);
    assert(w95_sheet_resize(sheet, 10, 4));
    assert(w95_sheet_set_axis(sheet, true, 7, (s_w95_sheet_axis){42, "apple"}));
    assert(w95_sheet_parse("0.125", W95_SHEET_EMPTY, &value) && value.type == W95_SHEET_NUMBER);
    assert(!strcmp(w95_sheet_format(value, (s_w95_sheet_style){.format = W95_SHEET_PERCENT, .precision = 1}, buf, sizeof(buf)), "12.5%"));
    assert(!strcmp(w95_sheet_format(value, (s_w95_sheet_style){.format = W95_SHEET_CURRENCY, .precision = 3}, buf, sizeof(buf)), "$0.125"));
    s_w95_sheet_value large = {.type = W95_SHEET_INTEGER, .integer = INT64_MAX};
    assert(!strcmp(w95_sheet_format(large, (s_w95_sheet_style){.format = W95_SHEET_DECIMAL, .precision = 2}, buf, sizeof(buf)), "9223372036854775807.00"));
    large.integer = INT64_MIN;
    assert(!strcmp(w95_sheet_format(large, (s_w95_sheet_style){.format = W95_SHEET_PERCENT, .precision = 1}, buf, sizeof(buf)), "-922337203685477580800.0%"));
    assert(!strcmp(w95_sheet_format(large, (s_w95_sheet_style){.format = W95_SHEET_CURRENCY}, buf, sizeof(buf)), "$-9223372036854775808"));
    large.integer = 0;
    assert(!strcmp(w95_sheet_format(large, (s_w95_sheet_style){.format = W95_SHEET_PERCENT, .precision = 1}, buf, sizeof(buf)), "0.0%"));
    char expanded[DBL_MAX_10_EXP + 32];
    large = (s_w95_sheet_value){.type = W95_SHEET_NUMBER, .number = DBL_MAX};
    const char *scaled = w95_sheet_format(large, (s_w95_sheet_style){.format = W95_SHEET_PERCENT, .precision = 3}, expanded, sizeof(expanded));
    assert(strlen(scaled) == (size_t)DBL_MAX_10_EXP + 8u && !strcmp(scaled + strlen(scaled) - 7u, "00.000%"));
    s_w95_sheet_style currency = {.format = W95_SHEET_CURRENCY};
    s_w95_sheet_style percent = {.format = W95_SHEET_PERCENT};
    s_w95_sheet_value parsed;
    assert(w95_sheet_parse_cell("$-9223372036854775808.000", W95_SHEET_INTEGER, currency, &parsed) && parsed.integer == INT64_MIN);
    assert(w95_sheet_parse_cell("922337203685477580700.00%", W95_SHEET_INTEGER, percent, &parsed) && parsed.integer == INT64_MAX);
    assert(!w95_sheet_parse_cell("922337203685477580800%", W95_SHEET_INTEGER, percent, &parsed));
    assert(!w95_sheet_parse_cell("900719925474099200.00000000001%", W95_SHEET_INTEGER, percent, &parsed));
    assert(!w95_sheet_parse_cell("$2.00001", W95_SHEET_INTEGER, currency, &parsed));
    assert(w95_sheet_parse_cell("12.5%", W95_SHEET_EMPTY, percent, &parsed) && parsed.type == W95_SHEET_NUMBER && parsed.number == 0.125);
    assert(w95_sheet_parse_cell("$0.5", W95_SHEET_EMPTY, currency, &parsed) && parsed.type == W95_SHEET_NUMBER && parsed.number == 0.5);
    assert(w95_sheet_parse_cell("$9007199254740993", W95_SHEET_EMPTY, currency, &parsed) && parsed.type == W95_SHEET_INTEGER && parsed.integer == INT64_C(9007199254740993));
    assert(w95_sheet_parse_cell("0.125", W95_SHEET_NUMBER, percent, &parsed) && parsed.number == 0.125);
    assert(w95_sheet_parse_cell(scaled, W95_SHEET_NUMBER, percent, &parsed) && parsed.number == DBL_MAX);
    assert(!w95_sheet_parse_cell("$1.2.3", W95_SHEET_EMPTY, currency, &parsed));
    assert(!w95_sheet_parse_cell("-%", W95_SHEET_NUMBER, percent, &parsed));
    assert(w95_sheet_parse_cell("12.5%", W95_SHEET_TEXT, percent, &parsed) && !strcmp(parsed.text, "12.5%"));
    assert(!w95_sheet_parse("12x", W95_SHEET_INTEGER, &value));
    assert(w95_sheet_set(sheet, 7, 1, value));
    assert(w95_sheet_insert(sheet, true, 1, 3));
    assert(w95_sheet_insert(sheet, false, 1, 2));
    assert(w95_sheet_get(sheet, 10, 3).number == 0.125);
    assert(w95_sheet_axis(sheet, true, 10).size == 42);
    assert(w95_sheet_style(sheet, 10, 3).background == 123);
    assert(w95_sheet_access(sheet, 10, 3) == W95_SHEET_DISABLED);
    assert(w95_sheet_remove(sheet, true, 0, 4));
    assert(w95_sheet_remove(sheet, false, 0, 2));
    assert(!strcmp(w95_sheet_axis(sheet, true, 6).label, "apple"));
    assert(w95_sheet_get(sheet, 6, 1).number == 0.125);
    assert(w95_sheet_clear(sheet, (s_w95_sheet_range){6, 1, 6, 1}));
    assert(w95_sheet_style(sheet, 6, 1).background == 123);
    assert(!w95_sheet_set(sheet, INT_MAX, 1, value));
    assert(w95_sheet_resize(sheet, 0, 0));
    assert(w95_sheet_resize(sheet, 12, 12));
    assert(w95_sheet_next_axis(sheet, true, 8, 1) == 8);
    assert(w95_sheet_axis(sheet, true, 6).label == NULL);
    assert(w95_sheet_access(sheet, 6, 1) == W95_SHEET_READ_ONLY);
    s_w95_sheet_range broad = {1, 0, 3, 0};
    s_w95_sheet_range narrow = {1, 0, 2, 0};
    assert(w95_sheet_set_style(sheet, broad, &(s_w95_sheet_style){.background = 10}));
    assert(w95_sheet_set_style(sheet, narrow, &(s_w95_sheet_style){.background = 20}));
    assert(w95_sheet_remove(sheet, true, 3, 1));
    assert(w95_sheet_style(sheet, 1, 0).background == 20);
    assert(w95_sheet_set_style(sheet, narrow, NULL));
    assert(w95_sheet_style(sheet, 1, 0).background == 0);
    w95_sheet_destroy(sheet);
}
