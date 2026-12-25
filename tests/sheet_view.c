#include "../w95.h"
#include "layout_fixture.h"
#include <assert.h>
#include <limits.h>
#include <string.h>

typedef struct{
    s_w95 *ctx;
    s_w95_sheet *sheet;
    s_w95_sheet_view view;
    s_w95_sheet_config config;
    s_w95_rect first;
    s_w95_rect third;
    int first_scrolling;
    int painted;
    double time;
    double frame_step;
    bool checkbox;
    bool checked;
    bool disabled;
    bool cancel_first;
    bool cancelled;
} s_sheet_probe;

/*========================================================================*/

static bool sheet_probe_cell(s_w95 *ctx, s_w95_sheet *sheet, int row, int column, bool selected, void *user){
    s_sheet_probe *p = user;
    (void)sheet;
    (void)selected;
    ++p->painted;

    if(row == 0 && column == 0){
        p->first = w95_client_rect(ctx);
    }

    if(row == 2 && column == 2){
        p->third = w95_client_rect(ctx);

        if(p->checkbox){
            w95_checkbox(ctx, "Enabled", &p->checked);
            return true;
        }
    }

    if(row > 0 && row < p->first_scrolling){
        p->first_scrolling = row;
    }

    return false;
}

/*========================================================================*/

static void sheet_probe_frame(s_sheet_probe *p, s_w95_input input){
    p->time += p->frame_step > 0.0 ? p->frame_step : 0.6;
    input.time = p->time;
    p->painted = 0;
    p->first = p->third = (s_w95_rect){0};
    p->first_scrolling = INT_MAX;
    w95_begin_frame(p->ctx, 480, 260, &input);
    w95_set_disabled(p->ctx, p->disabled);

    if(p->cancel_first){
        test_layout_fixture(p->ctx, (s_w95_rect){2, 242, 90, 18});
        p->cancelled = w95_button_ex(p->ctx, "Cancel", W95_BUTTON_CANCEL);
    }

    test_layout_fixture(p->ctx, (s_w95_rect){2, 2, 470, 240});
    w95_sheet_view(p->ctx, "ledger", p->sheet, &p->view, &p->config);
    w95_end_frame(p->ctx);
    assert(!w95_error(p->ctx));
    assert(p->painted > 0 && p->painted < 120);
}

/*========================================================================*/

static void sheet_probe_click(s_sheet_probe *p, int x, int y, bool ctrl){
    sheet_probe_frame(p, (s_w95_input){.mx = x, .my = y, .pressed = {true}, .down = {true}, .ctrl = ctrl});
    sheet_probe_frame(p, (s_w95_input){.mx = x, .my = y, .released = {true}, .ctrl = ctrl});
}

/*========================================================================*/

static void test_sheet_controls_and_headers(void){
    s_sheet_probe p = {.ctx = w95_create(NULL), .sheet = w95_sheet_create(40, 20), .checkbox = true};
    p.config = (s_w95_sheet_config){.row_height = 22, .column_width = 64, .frozen_rows = 1, .frozen_columns = 1, .draw = sheet_probe_cell, .user = &p};
    assert(p.ctx && p.sheet);
    sheet_probe_frame(&p, (s_w95_input){0});
    int x = p.third.x + 8;
    int y = p.third.y + 8;
    int fixed_x = p.first.x;
    int fixed_y = p.first.y;

    sheet_probe_click(&p, x, y, false);
    assert(p.checked && p.view.row == 2 && p.view.column == 2);
    p.disabled = true;
    sheet_probe_click(&p, x, y, false);
    sheet_probe_click(&p, fixed_x + 8, fixed_y + 8, false);
    assert(p.checked && p.view.row == 2 && p.view.column == 2);
    p.disabled = false;
    assert(w95_sheet_set_access(p.sheet, (s_w95_sheet_range){2, 2, 2, 2}, W95_SHEET_READ_ONLY));
    sheet_probe_click(&p, x, y, false);
    assert(p.checked);

    int edge = p.third.x + p.third.w - 1;
    sheet_probe_frame(&p, (s_w95_input){.mx = edge, .my = 10, .pressed = {true}, .down = {true}});
    sheet_probe_frame(&p, (s_w95_input){.mx = edge + 19, .my = 10, .down = {true}});
    sheet_probe_frame(&p, (s_w95_input){.mx = edge + 19, .my = 10, .released = {true}});
    assert(w95_sheet_axis(p.sheet, false, 2).size == 83 && p.third.w == 83);

    edge = p.third.y + p.third.h - 1;
    sheet_probe_frame(&p, (s_w95_input){.mx = 10, .my = edge, .pressed = {true}, .down = {true}});
    sheet_probe_frame(&p, (s_w95_input){.mx = 10, .my = edge + 18, .down = {true}});
    sheet_probe_frame(&p, (s_w95_input){.mx = 10, .my = edge + 18, .released = {true}});
    assert(w95_sheet_axis(p.sheet, true, 2).size == 40 && p.third.h == 40);

    const char *caption = "This value is wider than the default heading";
    assert(w95_sheet_set(p.sheet, 2, 2, (s_w95_sheet_value){.type = W95_SHEET_TEXT, .text = caption}));
    assert(w95_sheet_set(p.sheet, 2, 3, (s_w95_sheet_value){.type = W95_SHEET_TEXT, .text = "first\nsecond\nthird"}));
    p.frame_step = 0.07;
    edge = p.third.x + p.third.w - 1;
    sheet_probe_click(&p, edge, 10, false);
    sheet_probe_click(&p, edge, 10, false);
    assert(w95_sheet_axis(p.sheet, false, 2).size >= w95_text_width(p.ctx, caption));

    edge = p.third.y + p.third.h - 1;
    sheet_probe_click(&p, 10, edge, false);
    sheet_probe_click(&p, 10, edge, false);
    assert(w95_sheet_axis(p.sheet, true, 2).size >= 3 * W95_FONT_LINE);
    sheet_probe_frame(&p, (s_w95_input){.mx = x, .my = y, .wheel_x = -2, .wheel_y = -2});
    assert(p.first.x == fixed_x && p.first.y == fixed_y);
    assert(p.view.first_column > 2 && p.first_scrolling > 2);
    w95_sheet_destroy(p.sheet);
    w95_destroy(p.ctx);
}

/*========================================================================*/

static void test_sheet_capture(void){
    s_sheet_probe p = {.ctx = w95_create(NULL), .sheet = w95_sheet_create(40, 20)};
    p.config = (s_w95_sheet_config){.row_height = 22, .column_width = 64, .draw = sheet_probe_cell, .user = &p};
    assert(p.ctx && p.sheet);
    sheet_probe_frame(&p, (s_w95_input){0});
    int x = p.first.x + 8;
    int y = p.first.y + 8;
    sheet_probe_frame(&p, (s_w95_input){.mx = x, .my = y, .pressed = {true}, .down = {true}});
    s_w95_id grid = w95_focused_widget(p.ctx);
    assert(grid && w95_mouse_capture(p.ctx) == grid);
    sheet_probe_frame(&p, (s_w95_input){.mx = 600, .my = 400, .down = {true}});
    assert(w95_mouse_capture(p.ctx) == grid && w95_sheet_selected(&p.view, 2, 2));
    int row = p.view.row;
    int column = p.view.column;
    sheet_probe_frame(&p, (s_w95_input){.mx = x, .my = y, .unfocused = true, .down = {true}, .key = {[W95_KEY_HOME] = true}});
    assert(!w95_mouse_capture(p.ctx) && !w95_wants_keyboard(p.ctx));
    sheet_probe_frame(&p, (s_w95_input){.mx = x, .my = y, .released = {true}});
    assert(p.view.row == row && p.view.column == column);
    sheet_probe_frame(&p, (s_w95_input){.key = {[W95_KEY_F2] = true}});
    assert(p.view.editing && w95_focused_widget(p.ctx) != grid);
    assert(w95_sheet_set_access(p.sheet, (s_w95_sheet_range){row, column, row, column}, W95_SHEET_READ_ONLY));
    sheet_probe_frame(&p, (s_w95_input){.text = "bad"});
    assert(!p.view.editing && w95_widget_is_focused(p.ctx, grid));
    sheet_probe_frame(&p, (s_w95_input){.key = {[W95_KEY_ENTER] = true}});
    assert(w95_sheet_get(p.sheet, row, column).type == W95_SHEET_EMPTY);
    w95_sheet_destroy(p.sheet);
    w95_destroy(p.ctx);
}

/*========================================================================*/

static void test_sheet_focus(void){
    s_sheet_probe p = {.ctx = w95_create(NULL), .sheet = w95_sheet_create(40, 20), .frame_step = 0.06, .checkbox = true, .cancel_first = true};
    p.config = (s_w95_sheet_config){.row_height = 22, .column_width = 64, .draw = sheet_probe_cell, .user = &p};
    assert(p.ctx && p.sheet);
    sheet_probe_frame(&p, (s_w95_input){0});
    s_w95_id grid = w95_last_widget_id(p.ctx);
    assert(grid);
    w95_request_focus(p.ctx, grid);
    sheet_probe_frame(&p, (s_w95_input){0});
    assert(w95_widget_is_focused(p.ctx, grid));
    int x = p.first.x + 8;
    int y = p.first.y + 8;
    sheet_probe_click(&p, x, y, false);
    sheet_probe_click(&p, x, y, false);
    assert(p.view.editing && w95_focused_widget(p.ctx) != grid);
    assert(w95_widget_is_focused(p.ctx, w95_last_widget_id(p.ctx)));
    sheet_probe_frame(&p, (s_w95_input){.text = "first"});
    sheet_probe_frame(&p, (s_w95_input){.key = {[W95_KEY_ENTER] = true}});
    assert(w95_widget_is_focused(p.ctx, grid) && !p.view.editing);
    s_w95_sheet_value value = w95_sheet_get(p.sheet, 0, 0);
    assert(value.type == W95_SHEET_TEXT && !strcmp(value.text, "first"));
    sheet_probe_frame(&p, (s_w95_input){.key = {[W95_KEY_F2] = true}});
    assert(p.view.editing);
    sheet_probe_frame(&p, (s_w95_input){.key = {[W95_KEY_ESCAPE] = true}});
    assert(!p.view.editing && !p.cancelled && w95_widget_is_focused(p.ctx, grid));
    sheet_probe_frame(&p, (s_w95_input){.key = {[W95_KEY_ESCAPE] = true}});
    assert(p.cancelled);
    sheet_probe_click(&p, p.third.x + 8, p.third.y + 8, false);
    assert(p.checked && !w95_widget_is_focused(p.ctx, grid));
    sheet_probe_frame(&p, (s_w95_input){.key = {[W95_KEY_SPACE] = true}});
    assert(!p.checked && p.view.row == 2 && p.view.column == 2);
    w95_sheet_destroy(p.sheet);
    w95_destroy(p.ctx);
}

/*========================================================================*/

static void test_sheet_sort(void){
    s_w95_sheet *sheet = w95_sheet_create(7, 3);
    int keys[] = {7, 1, 7, 2, 8};
    int tag = 42;

    assert(sheet);

    for(int i = 0; i < 5; ++i){
        assert(w95_sheet_set(sheet, i + 1, 0, (s_w95_sheet_value){.type = W95_SHEET_INTEGER, .integer = keys[i]}));
        assert(w95_sheet_set(sheet, i + 1, 1, (s_w95_sheet_value){.type = W95_SHEET_INTEGER, .integer = i + 1}));
    }

    assert(w95_sheet_set_style(sheet, (s_w95_sheet_range){0, 1, 3, 2}, &(s_w95_sheet_style){.metadata = &tag, .image = {.texture = 42}}));
    assert(w95_sheet_set_access(sheet, (s_w95_sheet_range){2, -1, 5, -1}, W95_SHEET_DISABLED));
    assert(w95_sheet_set_axis(sheet, true, 4, (s_w95_sheet_axis){.label = "four", .size = 90}));
    assert(w95_sheet_sort(sheet, 0, 1, 5, false));
    int order[] = {0, 2, 4, 1, 3, 5};

    for(int i = 0; i < 6; ++i){
        assert(w95_sheet_get(sheet, i, 1).integer == order[i]);
        s_w95_sheet_style style = w95_sheet_style(sheet, i, 2);
        assert(style.metadata == (order[i] <= 3 ? &tag : NULL));
        assert(style.image.texture == (order[i] <= 3 ? 42u : 0u));
        assert(w95_sheet_access(sheet, i, 1) == (order[i] >= 2 ? W95_SHEET_DISABLED : W95_SHEET_EDITABLE));
    }

    assert(!strcmp(w95_sheet_axis(sheet, true, 2).label, "four"));
    assert(w95_sheet_sort(sheet, 0, 0, 7, true));
    assert(w95_sheet_get(sheet, 0, 0).integer == 8);
    assert(w95_sheet_get(sheet, 6, 0).type == W95_SHEET_EMPTY);
    s_w95_sheet_value large[] = {
        {.type = W95_SHEET_INTEGER, .integer = INT64_MAX},
        {.type = W95_SHEET_INTEGER, .integer = INT64_C(9007199254740993)},
        {.type = W95_SHEET_NUMBER, .number = 0x1p63},
        {.type = W95_SHEET_NUMBER, .number = 0x1p53}
    };
    assert(w95_sheet_set_range(sheet, (s_w95_sheet_range){0, 0, 3, 0}, large, 4));
    assert(w95_sheet_sort(sheet, 0, 0, 4, false));
    assert(w95_sheet_get(sheet, 0, 0).number == 0x1p53);
    assert(w95_sheet_get(sheet, 1, 0).integer == INT64_C(9007199254740993));
    assert(w95_sheet_get(sheet, 2, 0).integer == INT64_MAX);
    assert(w95_sheet_get(sheet, 3, 0).number == 0x1p63);
    w95_sheet_destroy(sheet);
}

/*========================================================================*/

static void test_table_after_sheet(void){
    s_w95 *ctx = w95_create(NULL);
    s_w95_sheet *sheet = w95_sheet_create(4, 3);
    s_w95_sheet_view view = {0};
    s_w95_table_state list = {-1, -1, -1, false};
    s_w95_column columns[] = {{"ID", W95_COL_FIXED, 72, 0}, {"Value", W95_COL_WEIGHT, 1, 0}};
    s_w95_input frames[] = {
        {.mx = 84, .my = 34, .pressed = {true}, .down = {true}},
        {.mx = 84, .my = 34, .released = {true}},
        {.mx = 32, .my = 146, .pressed = {true}, .down = {true}},
        {.mx = 32, .my = 146, .released = {true}},
        {.key = {[W95_KEY_DOWN] = true}},
        {.key = {[W95_KEY_RIGHT] = true}}
    };

    assert(ctx && sheet);

    for(size_t i = 0; i < sizeof(frames) / sizeof(frames[0]); ++i){
        w95_begin_frame(ctx, 420, 270, &frames[i]);
        test_layout_fixture(ctx, (s_w95_rect){0, 0, 400, 100});
        w95_sheet_view(ctx, "sheet", sheet, &view, NULL);
        test_layout_fixture(ctx, (s_w95_rect){0, 110, 400, 150});
        w95_table(ctx, "ordinary", columns, 2, 1000000, 20, W95_TABLE_HEADER | W95_TABLE_FIXED_HEADER | W95_TABLE_SELECT_CELL, &list, NULL, NULL);
        w95_end_frame(ctx);
    }

    assert(view.range_count == 1 && view.row == 0 && view.column == 0);
    assert(list.selected_row == 1 && list.selected_column == 1);
    w95_sheet_destroy(sheet);
    w95_destroy(ctx);
}

/*========================================================================*/

void test_sheet_view(void){
    s_sheet_probe p = {.ctx = w95_create(NULL), .sheet = w95_sheet_create(1000000, 200)};
    p.config = (s_w95_sheet_config){.row_height = 22, .column_width = 64, .frozen_rows = 1, .frozen_columns = 1, .draw = sheet_probe_cell, .user = &p};
    assert(p.ctx && p.sheet);
    sheet_probe_frame(&p, (s_w95_input){0});
    assert(p.first.w && p.third.w);
    int x0 = p.first.x + 8, y0 = p.first.y + 8;
    int x2 = p.third.x + 8, y2 = p.third.y + 8;
    sheet_probe_frame(&p, (s_w95_input){.mx = x0, .my = y0, .pressed = {true}, .down = {true}});
    sheet_probe_frame(&p, (s_w95_input){.mx = x2, .my = y2, .down = {true}});
    sheet_probe_frame(&p, (s_w95_input){.mx = x2, .my = y2, .released = {true}});
    assert(p.view.range_count == 1 && w95_sheet_selected(&p.view, 1, 1));
    assert(!w95_sheet_selected(&p.view, 3, 1));
    sheet_probe_click(&p, x2 + 64, y2, true);
    assert(p.view.range_count == 2 && w95_sheet_selected(&p.view, 2, 3));
    sheet_probe_click(&p, 8, y2, false);
    assert(w95_sheet_selected(&p.view, 2, 199) && !w95_sheet_selected(&p.view, 1, 0));
    sheet_probe_click(&p, x2, 9, false);
    assert(w95_sheet_selected(&p.view, 999999, 2) && !w95_sheet_selected(&p.view, 0, 3));
    sheet_probe_click(&p, 8, 9, false);
    assert(w95_sheet_selected(&p.view, 999999, 199));
    sheet_probe_frame(&p, (s_w95_input){.mx = x2, .my = y2, .wheel_y = -10});
    sheet_probe_frame(&p, (s_w95_input){0});
    assert(p.first.w && p.first_scrolling > 2);
    w95_sheet_destroy(p.sheet);
    w95_destroy(p.ctx);
    test_sheet_controls_and_headers();
    test_sheet_capture();
    test_sheet_focus();
    test_sheet_sort();
    test_table_after_sheet();
}
