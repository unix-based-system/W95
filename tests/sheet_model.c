#include "../w95.h"
#include <assert.h>
#include <float.h>
#include <limits.h>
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

void test_sheet_model(void){
    sheet_test_failure();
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
