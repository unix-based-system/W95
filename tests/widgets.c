#include "../w95.h"
#include "layout_fixture.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>

typedef struct{
    char text[32];
    char clipboard[64];
    char notes[24];
    int choice;
    int list_row;
    int frame;
    int cells;
    int first;
    int tab;
    bool checked;
    bool close_tab;
    bool masked;
    s_w95_column columns[3];
    s_w95_table_state table;
} s_widget_test;

static const char *const widget_items[] = {"aa", "bb", "cc", "dd", "ee", "ff", "gg", "hh", "ii", "jj", "kk", "ll"};

/*========================================================================*/

static const char *widget_paste(void *user){
    const s_widget_test *t = user;

    return t->clipboard;
}

/*========================================================================*/

static void widget_copy(void *user, const char *text){
    s_widget_test *t = user;
    snprintf(t->clipboard, sizeof(t->clipboard), "%s", text);
}

/*========================================================================*/

static void widget_cell(s_w95 *ctx, int row, int column, void *user){
    s_widget_test *t = user;
    (void)column;
    ++t->cells;

    if(row < t->first){
        t->first = row;
    }

    w95_label(ctx, "cell");
}

/*========================================================================*/

static void widget_stack(s_w95 *ctx, int row, int column, void *user){
    int *remaining = user;
    s_w95_rect area = w95_client_rect(ctx);
    int top = area.y;
    assert(!row && !column && *remaining > 0);

    while(*remaining > 0){
        w95_label(ctx, "Line");
        s_w95_rect line = w95_last_rect(ctx);
        assert(line.y >= top && line.h > 0 && line.y + line.h <= area.y + area.h);
        top = line.y + line.h;
        --*remaining;
    }
}

/*========================================================================*/

static void test_cell_growth(void){
    s_w95 *ctx = w95_create(NULL);
    s_w95_column column = {"Value", W95_COL_FIXED, 140, 0};
    assert(ctx);

    for(int frame = 0; frame < 8; ++frame){
        int remaining = frame % 2 ? frame + 1 : 1;
        w95_begin_frame(ctx, 200, 320, NULL);
        w95_table(ctx, "Readings", &column, 1, 1, 280, 0, NULL, widget_stack, &remaining);
        w95_end_frame(ctx);
        assert(!w95_error(ctx) && !remaining);
    }

    w95_destroy(ctx);
}

/*========================================================================*/

static void widget_frame(s_w95 *ctx, s_widget_test *t, s_w95_input input){
    t->cells = 0;
    t->first = INT_MAX;
    input.time = ++t->frame / 60.0;
    w95_begin_frame(ctx, 640, 480, &input);
    test_layout_fixture(ctx, (s_w95_rect){10, 10, 200, 26});
    if(t->masked){
        w95_password(ctx, "name", t->text, sizeof(t->text));
    }else{
        w95_edit(ctx, "name", t->text, sizeof(t->text), false);
    }
    test_layout_fixture(ctx, (s_w95_rect){10, 40, 200, 26});
    w95_checkbox(ctx, "enabled", &t->checked);
    test_layout_fixture(ctx, (s_w95_rect){10, 74, 200, 26});
    w95_combo(ctx, "choice", widget_items, 12, &t->choice);
    test_layout_fixture(ctx, (s_w95_rect){220, 10, 140, 100});
    w95_listbox(ctx, "list", widget_items, 12, &t->list_row);
    test_layout_fixture(ctx, (s_w95_rect){370, 10, 200, 92});
    w95_edit(ctx, "notes", t->notes, sizeof(t->notes), true);
    test_layout_fixture(ctx, (s_w95_rect){220, 130, 200, 120});
    s_w95_tab tabs[] = {{"One", 65, NULL}, {"Two", 65, &t->close_tab}};

    w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = 120, .policy = W95_SIZE_FIXED}});
    if(w95_tabs_begin(ctx, "tabs", tabs, 2, &t->tab)){
        w95_label(ctx, tabs[t->tab].label);
        w95_tabs_end(ctx);
    }

    test_layout_fixture(ctx, (s_w95_rect){10, 280, 300, 160});
    unsigned flags = W95_TABLE_FIXED_HEADER | W95_TABLE_HEADER | W95_TABLE_SORT | W95_TABLE_RESIZE | W95_TABLE_SELECT_ROW | W95_TABLE_ROW_HEADER;
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = 160, .policy = W95_SIZE_FIXED}});
    w95_table(ctx, "directory", t->columns, 3, 1000000, 18, flags, &t->table, widget_cell, t);
    w95_end_frame(ctx);

    assert(!w95_error(ctx));
    assert(t->cells > 8 && t->cells < 40);
}

/*========================================================================*/

static void widget_click(s_w95 *ctx, s_widget_test *t, int x, int y){
    widget_frame(ctx, t, (s_w95_input){.mx = x, .my = y, .pressed = {true}, .down = {true}});
    widget_frame(ctx, t, (s_w95_input){.mx = x, .my = y, .released = {true}});
}

/*========================================================================*/

static void test_password_render(void){
    s_w95 *a = w95_create(NULL);
    s_w95 *b = w95_create(NULL);
    char first[] = "aéW";
    char second[] = "iii";
    assert(a && b);
    w95_begin_frame(a, 220, 60, NULL);
    w95_password(a, "secret", first, sizeof(first));
    w95_end_frame(a);
    w95_begin_frame(b, 220, 60, NULL);
    w95_password(b, "secret", second, sizeof(second));
    w95_end_frame(b);
    s_w95_draw_data x = w95_draw_data(a);
    s_w95_draw_data y = w95_draw_data(b);
    assert(x.vertex_count && x.vertex_count == y.vertex_count);
    assert(!memcmp(x.vertices, y.vertices, x.vertex_count * sizeof(*x.vertices)));
    w95_destroy(a);
    w95_destroy(b);
}

/*========================================================================*/

static void test_tab_overflow(void){
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    w95_begin_frame(ctx, 100, 60, NULL);
    w95_text(ctx, 0, 0, "P", w95_style(ctx)->text);
    w95_end_frame(ctx);
    s_w95_draw_data plain = w95_draw_data(ctx);
    assert(plain.vertex_count == 4);
    s_w95_vertex initial = plain.vertices[0];

    const s_w95_tab tabs[] = {{"One", 42, NULL}, {"Projections", 0, NULL}};
    int selected = 0;

    for(int frame = 0; frame < 3; ++frame){
        s_w95_input input = {.mx = 50, .my = 10, .pressed = {frame == 1}, .down = {frame == 1}, .released = {frame == 2}};
        w95_begin_frame(ctx, 100, 60, &input);
        assert(w95_tabs_begin(ctx, "pages", tabs, 2, &selected));
        w95_tabs_end(ctx);
        w95_end_frame(ctx);
        assert(!w95_error(ctx));

        //<----- the cropped tab should show the start of its label and remain clickable.
        s_w95_draw_data draw = w95_draw_data(ctx);
        bool found = false;

        for(size_t i = 0; i < draw.vertex_count; ++i){
            const s_w95_vertex *v = &draw.vertices[i];

            if(v->u == initial.u && v->v == initial.v && v->x == tabs[0].width + 4 + initial.x){
                found = true;
                break;
            }
        }

        assert(found);
    }

    assert(selected == 1);
    w95_destroy(ctx);
}

/*========================================================================*/

static void test_value_label(void){
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    int glyph = w95_text_width(ctx, "€");
    const s_w95_rect cells[] = {{10, 4, 90, 30}, {10, 4, glyph + 2, 30}, {10, 4, 90, 15}, {10, 4, glyph - 1, 10}};
    const int scales[] = {2, 1, 1, 1};
    s_w95_vertex unscaled[4];
    w95_begin_frame(ctx, 120, 60, NULL);
    w95_text(ctx, 0, 0, "€", 0x116622ffu);
    w95_end_frame(ctx);
    s_w95_draw_data plain = w95_draw_data(ctx);
    assert(plain.vertex_count == 4);
    memcpy(unscaled, plain.vertices, sizeof(unscaled));

    for(size_t i = 0; i < sizeof(cells) / sizeof(cells[0]); ++i){
        s_w95_rect cell = cells[i];
        int scale = scales[i];
        w95_begin_frame(ctx, 120, 60, NULL);
        test_layout_fixture(ctx, cell);
        w95_value_label(ctx, "€\nunused", W95_RIGHT, 0x116622ffu, 2);
        w95_end_frame(ctx);

        s_w95_draw_data data = w95_draw_data(ctx);
        assert(!w95_error(ctx) && data.command_count == 1 && data.vertex_count == 8);
        assert(data.commands[0].texture == W95_FONT_TEXTURE && data.commands[0].clip.w == cell.w);
        const s_w95_vertex *v = data.vertices;
        int x = cell.x + cell.w - glyph * scale - 1;
        int y = cell.y + (cell.h - W95_FONT_LINE * scale) / 2;

        for(int j = 0; j < 4; ++j){
            assert(v[j].x == x + unscaled[j].x * scale && v[j].y == y + unscaled[j].y * scale);
            assert(v[j + 4].x == v[j].x + 1 && v[j + 4].y == v[j].y);
            assert(v[j].u == unscaled[j].u && v[j].v == unscaled[j].v);
        }

        assert(v[0].r == 0x11 && v[0].g == 0x66 && v[0].b == 0x22);
    }

    w95_destroy(ctx);
}

/*========================================================================*/

static void test_status_light_colors(void){
    static const struct{
        e_w95_light light;
        s_w95_color lens;
    } cases[] = {
        {W95_LIGHT_GREEN, 0x21ce48ffu}, {W95_LIGHT_BLUE, 0x307bffffu}, {W95_LIGHT_RED, 0xe43935ffu},
        {W95_LIGHT_ORANGE, 0xff8c20ffu}, {W95_LIGHT_YELLOW, 0xffda28ffu},
        {W95_LIGHT_INDIGO, 0x5538b5ffu}, {W95_LIGHT_VIOLET, 0xb852ebffu}
    };

    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    const s_w95_style *style = w95_style(ctx);

    for(size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); ++i){
        size_t shadows[2] = {0};

        for(int lit = 0; lit <= 1; ++lit){
            w95_begin_frame(ctx, 48, 48, NULL);
            w95_status_light(ctx, "", cases[i].light, lit != 0);
            w95_end_frame(ctx);
            s_w95_draw_data draw = w95_draw_data(ctx);
            assert(!w95_error(ctx) && draw.vertex_count);
            bool found_lens = false;

            for(size_t j = 0; j < draw.vertex_count; ++j){
                const s_w95_vertex *v = &draw.vertices[j];
                s_w95_color color = W95_RGBA(v->r, v->g, v->b, v->a);
                found_lens |= color == cases[i].lens;
                shadows[lit] += color == style->shadow;
                assert(lit || color == style->shadow || color == style->light);
            }

            assert(found_lens == (lit != 0));
        }

        assert(shadows[0] > shadows[1]);
    }

    w95_destroy(ctx);
}

/*========================================================================*/

static bool widget_multi_frame(s_w95 *ctx, uint8_t bits[2], int count, s_w95_input input, bool disabled){
    w95_begin_frame(ctx, 200, 320, &input);
    w95_set_disabled(ctx, disabled);
    test_layout_fixture(ctx, (s_w95_rect){0, 0, 160, 300});
    bool changed = w95_listbox_multi(ctx, "programs", widget_items, count, bits);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));

    return changed;
}

/*========================================================================*/

static bool widget_multi_click(s_w95 *ctx, uint8_t bits[2], int row, bool ctrl, bool shift){
    s_w95_input in = {.mx = 10, .my = 3 + row * w95_style(ctx)->row_h, .ctrl = ctrl, .shift = shift, .pressed = {true}, .down = {true}};
    widget_multi_frame(ctx, bits, 12, in, false);
    in.pressed[0] = in.down[0] = false;
    in.released[0] = true;

    return widget_multi_frame(ctx, bits, 12, in, false);
}

/*========================================================================*/

static void test_multiselect(void){
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    uint8_t bits[2] = {0, 0xa0};
    assert(widget_multi_click(ctx, bits, 1, false, false));
    assert(!widget_multi_click(ctx, bits, 1, false, false));
    assert(widget_multi_click(ctx, bits, 6, true, false));
    assert(bits[0] == 0x42 && bits[1] == 0xa0);
    assert(widget_multi_click(ctx, bits, 9, true, true));
    assert(bits[0] == 0xc2 && bits[1] == 0xa3);
    assert(widget_multi_click(ctx, bits, 8, false, true));
    assert(bits[0] == 0xc0 && bits[1] == 0xa1);
    assert(!widget_multi_frame(ctx, bits, 12, (s_w95_input){.ctrl = true, .key = {[W95_KEY_END] = true}}, false));
    assert(widget_multi_frame(ctx, bits, 12, (s_w95_input){.ctrl = true, .key = {[W95_KEY_SPACE] = true}}, false));
    assert(bits[1] == 0xa9);
    assert(widget_multi_frame(ctx, bits, 12, (s_w95_input){.ctrl = true, .key = {[W95_KEY_A] = true}}, false));
    assert(bits[0] == 0xff && bits[1] == 0xaf);
    assert(!widget_multi_frame(ctx, bits, 4, (s_w95_input){.key = {[W95_KEY_HOME] = true}}, true));
    assert(!widget_multi_frame(ctx, NULL, 0, (s_w95_input){0}, false));
    w95_destroy(ctx);
}

/*========================================================================*/

static void test_cell_control(s_w95 *ctx, int row, int column, void *user){
    if(!row && !column){
        w95_checkbox(ctx, "Enabled", user);
    }
}

/*========================================================================*/

static void test_table_focus(void){
    s_w95 *ctx = w95_create(NULL);
    s_w95_column columns[] = {{"One", W95_COL_FIXED, 100, 0}, {"Two", W95_COL_WEIGHT, 1, 0}};
    s_w95_table_state state = {0, 0, -1, false};
    unsigned flags = W95_TABLE_HEADER | W95_TABLE_FIXED_HEADER | W95_TABLE_SELECT_CELL | W95_TABLE_SORT;
    bool checked = false;
    assert(ctx);

    for(int frame = 0; frame < 5; ++frame){
        s_w95_input input = {.key = {[W95_KEY_DOWN] = frame > 0 && frame != 3}};
        w95_begin_frame(ctx, 420, 270, &input);

        if(!frame || frame == 3){
            w95_focus_next(ctx);
        }else if(frame == 2){
            w95_set_next_focusable(ctx, false);
        }else if(frame == 4){
            assert(w95_push_clip(ctx, (s_w95_rect){0}));
        }

        test_layout_fixture(ctx, (s_w95_rect){0, 10, 400, 150});
        assert(!w95_table(ctx, "Grid", columns, 2, 100, 24, flags, &state, test_cell_control, &checked));
        s_w95_id grid = w95_last_widget_id(ctx);

        if(frame == 4){
            w95_pop_clip(ctx);
        }

        w95_end_frame(ctx);

        assert(!w95_error(ctx) && !checked && state.sort_column == -1);
        assert(w95_widget_is_focused(ctx, grid) == (frame < 2 || frame == 3));
        assert(state.selected_column == 0 && state.selected_row == (frame > 0));
    }

    w95_destroy(ctx);
}

/*========================================================================*/

static void test_radio_focus(void){
    s_w95 *ctx = w95_create(NULL);
    int choice = 1;
    int other = 0;
    s_w95_input frames[] = {
        {0},
        {.key = {[W95_KEY_RIGHT] = true}},
        {.key = {[W95_KEY_DOWN] = true}},
        {.key = {[W95_KEY_LEFT] = true}},
        {.key = {[W95_KEY_UP] = true}}
    };
    assert(ctx);

    for(size_t frame = 0; frame < sizeof(frames) / sizeof(frames[0]); ++frame){
        w95_begin_frame(ctx, 360, 260, &frames[frame]);

        if(!frame){
            w95_focus_next(ctx);
        }

        bool first = w95_radio(ctx, "One", &choice, 1);
        s_w95_id one = w95_last_widget_id(ctx);
        w95_set_disabled(ctx, true);
        assert(!w95_radio(ctx, "Disabled", &choice, 2));
        w95_set_disabled(ctx, false);
        assert(!w95_radio(ctx, "Different group", &other, 1));
        bool last = w95_radio(ctx, "Three", &choice, 3);
        s_w95_id three = w95_last_widget_id(ctx);
        w95_end_frame(ctx);

        assert(!w95_error(ctx) && other == 0);
        assert(w95_widget_is_focused(ctx, (frame % 2) ? three : one));
        assert(choice == ((frame % 2) ? 3 : 1));
        assert(first == (frame && !(frame % 2)) && last == (frame % 2 != 0));
    }

    w95_destroy(ctx);
}

/*========================================================================*/

static void test_editor_focus(void){
    s_w95 *ctx = w95_create(NULL);
    char first[16] = "abcdef";
    char second[16] = "";
    s_w95_input frames[] = {
        {.mx = 14, .my = 20, .pressed = {true}, .down = {true}},
        {.mx = 400, .my = 76, .released = {true}},
        {.text = "a"},
        {.key = {[W95_KEY_ENTER] = true}},
        {.key = {[W95_KEY_TAB] = true}},
        {.text = "b"},
        {.key = {[W95_KEY_ENTER] = true}}
    };
    assert(ctx);

    for(size_t frame = 0; frame < sizeof(frames) / sizeof(frames[0]); ++frame){
        w95_begin_frame(ctx, 360, 260, &frames[frame]);
        test_layout_fixture(ctx, (s_w95_rect){10, 10, 200, 46});
        w95_edit(ctx, "Text", first, sizeof(first), true);
        s_w95_id notes = w95_last_widget_id(ctx);
        test_layout_fixture(ctx, (s_w95_rect){10, 64, 200, 26});
        w95_edit(ctx, "Text", second, sizeof(second), false);
        s_w95_id name = w95_last_widget_id(ctx);
        test_layout_fixture(ctx, (s_w95_rect){10, 96, 100, 26});
        bool accepted = w95_button_ex(ctx, "OK", W95_BUTTON_DEFAULT);
        w95_end_frame(ctx);

        assert(!w95_error(ctx) && notes && name && notes != name);
        assert(w95_focused_widget(ctx) == (frame < 4 ? notes : name));
        assert(w95_mouse_capture(ctx) == (frame ? 0u : notes));
        assert(accepted == (frame == 6));
    }

    assert(!strcmp(first, "a\n") && !strcmp(second, "b"));
    w95_destroy(ctx);
}

/*========================================================================*/

void test_widgets(void){
    test_table_focus();
    test_radio_focus();
    test_editor_focus();
    test_cell_growth();
    test_multiselect();
    test_password_render();
    test_tab_overflow();
    test_value_label();
    test_status_light_colors();
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);

    s_widget_test t = {
        .text = "αbç", .list_row = -1, .close_tab = true,
        .columns = {{"Name", W95_COL_FIXED, 90, 0}, {"Weight", W95_COL_WEIGHT, 1, 0}, {"N", W95_COL_WEIGHT, 2, 0}},
        .table = {-1, -1, -1, false}
    };
    w95_set_platform(ctx, (s_w95_platform){&t, widget_paste, widget_copy});
    widget_frame(ctx, &t, (s_w95_input){0});
    widget_click(ctx, &t, 16, 20);
    widget_frame(ctx, &t, (s_w95_input){.ctrl = true, .key = {[W95_KEY_A] = true}});
    widget_frame(ctx, &t, (s_w95_input){.ctrl = true, .key = {[W95_KEY_C] = true}});
    assert(!strcmp(t.clipboard, "αbç"));
    widget_frame(ctx, &t, (s_w95_input){.text = "Hello, é"});
    widget_frame(ctx, &t, (s_w95_input){.key = {[W95_KEY_BACKSPACE] = true}});
    assert(!strcmp(t.text, "Hello, "));
    widget_frame(ctx, &t, (s_w95_input){.ctrl = true, .key = {[W95_KEY_V] = true}});
    assert(!strcmp(t.text, "Hello, αbç"));

    t.masked = true;
    widget_frame(ctx, &t, (s_w95_input){.ctrl = true, .key = {[W95_KEY_A] = true}});
    widget_frame(ctx, &t, (s_w95_input){.ctrl = true, .key = {[W95_KEY_C] = true}});
    widget_frame(ctx, &t, (s_w95_input){.ctrl = true, .key = {[W95_KEY_X] = true}});
    assert(!strcmp(t.text, "Hello, αbç") && !strcmp(t.clipboard, "αbç"));
    widget_frame(ctx, &t, (s_w95_input){.ctrl = true, .key = {[W95_KEY_V] = true}});
    assert(!strcmp(t.text, "αbç"));
    t.masked = false;

    widget_click(ctx, &t, 18, 53);
    assert(t.checked);
    widget_click(ctx, &t, 95, 87);
    widget_frame(ctx, &t, (s_w95_input){.key = {[W95_KEY_DOWN] = true}});
    widget_frame(ctx, &t, (s_w95_input){.key = {[W95_KEY_DOWN] = true}});
    widget_frame(ctx, &t, (s_w95_input){.key = {[W95_KEY_ENTER] = true}});
    assert(t.choice == 2);
    widget_click(ctx, &t, 95, 87);
    widget_frame(ctx, &t, (s_w95_input){.key = {[W95_KEY_DOWN] = true}});
    widget_frame(ctx, &t, (s_w95_input){.key = {[W95_KEY_ESCAPE] = true}});
    assert(t.choice == 2);
    widget_click(ctx, &t, 240, 38);
    assert(t.list_row == 1);
    widget_frame(ctx, &t, (s_w95_input){.key = {[W95_KEY_END] = true}});
    assert(t.list_row == 11);

    widget_click(ctx, &t, 386, 20);
    widget_frame(ctx, &t, (s_w95_input){.text = "a"});
    widget_frame(ctx, &t, (s_w95_input){.key = {[W95_KEY_ENTER] = true}});
    widget_frame(ctx, &t, (s_w95_input){.text = "b"});
    assert(!strcmp(t.notes, "a\nb"));
    widget_click(ctx, &t, 300, 145);
    assert(t.tab == 1);
    widget_click(ctx, &t, 345, 145);
    assert(!t.close_tab && t.tab == 0);

    widget_click(ctx, &t, 95, 288);
    assert(t.table.sort_column == 0 && !t.table.descending);
    widget_click(ctx, &t, 95, 288);
    assert(t.table.descending);
    widget_click(ctx, &t, 107, 316);
    assert(t.table.selected_row == 0 && t.table.selected_column == 0);
    widget_frame(ctx, &t, (s_w95_input){.mx = 105, .my = 335, .wheel_y = -90});
    assert(t.first == 270);
    widget_frame(ctx, &t, (s_w95_input){.key = {[W95_KEY_END] = true}});
    assert(t.table.selected_row == 999999 && t.first > 999980);

    //<----- let the layout cache release cells that scrolled off screen before sampling.
    widget_frame(ctx, &t, (s_w95_input){0});
    widget_frame(ctx, &t, (s_w95_input){0});
    size_t bytes = w95_memory_used(ctx);

    for(int i = 0; i < 60; ++i){
        widget_frame(ctx, &t, (s_w95_input){0});
    }

    assert(bytes == w95_memory_used(ctx));
    w95_destroy(ctx);
}
