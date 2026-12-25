#define W95_IMPLEMENTATION
#include "../w95.h"
#include "../demos/demo_symbols.h"
#include "layout_fixture.h"

typedef struct{
    int calls[W95_SKIN_COUNT];
    s_w95_rect close;
    int cells;
} s_type_fixture;

/*========================================================================*/

static void test_type_roles(void){
    s_w95 *ctx = w95_create(NULL);
    s_w95 *other = w95_create(NULL);
    assert(ctx && other);
    int baseline = w95_text_width(ctx, "1234");
    s_w95_style custom = *w95_style(ctx);
    custom.type[W95_TYPE_UI] = (s_w95_typeface){.spacing = 2, .line_height = 21};
    custom.type[W95_TYPE_TITLE] = (s_w95_typeface){.size = 20, .line_height = 30};
    custom.type[W95_TYPE_HEADING] = (s_w95_typeface){.size = 24};
    assert(w95_style_push(ctx, &custom));
    assert(w95_font_line(ctx) == 21 && w95_font_metrics(ctx).baseline == 15);
    assert(w95_text_width(ctx, "1234") == baseline + 8);
    assert(w95_type_line(ctx, W95_TYPE_TITLE) == 30 && w95_type_line(ctx, W95_TYPE_HEADING) == 24);
    assert(w95_type_line(other, W95_TYPE_TITLE) == W95_FONT_LINE);
    assert(!w95_type_line(NULL, W95_TYPE_UI) && !w95_type_line(ctx, W95_TYPE_COUNT));
    assert(w95_type_set(ctx, W95_TYPE_COUNT) == W95_TYPE_COUNT);

    e_w95_type_role saved = w95_type_set(ctx, W95_TYPE_HEADING);
    assert(saved == W95_TYPE_UI && w95_font_size(ctx) == 24);
    assert(w95_font_push(ctx, W95_FONT_CURRENT, 42));
    assert(w95_font_size(ctx) == 42 && w95_type_line(ctx, W95_TYPE_TITLE) == 42);
    assert(w95_theme_push(ctx, W95_THEME_CLASSIC));
    assert(w95_font_size(ctx) == 42);
    w95_font_pop(ctx);
    assert(w95_font_size(ctx) == W95_FONT_LINE && w95_style_pop(ctx));
    assert(w95_font_size(ctx) == 24 && w95_type_set(ctx, saved) == W95_TYPE_HEADING);
    assert(w95_style_pop(ctx));
    assert(w95_font_line(ctx) == W95_FONT_LINE && w95_text_width(ctx, "1234") == baseline);

    size_t before = w95_memory_used(ctx);

    for(int i = 0; i < 128; ++i){
        assert(w95_style_push(ctx, &custom));

        for(int role = 0; role < W95_TYPE_COUNT; ++role){
            e_w95_type_role r = (e_w95_type_role)role;
            w95_type_set(ctx, r);
            assert(w95_font_line(ctx) == w95_type_line(ctx, r));
        }

        w95_type_set(ctx, W95_TYPE_UI);
        assert(w95_style_pop(ctx));
    }

    assert(before == w95_memory_used(ctx));
    w95_destroy(other);
    w95_destroy(ctx);
}

/*========================================================================*/

static void test_type_icons(void){
    s_w95 *ctx = w95_create(NULL);
    s_w95_font font = w95_font_load_memory(ctx, demo_symbols, sizeof(demo_symbols), "Icons", 0, W95_FONT_BORROW);
    assert(font != W95_FONT_INVALID);
    s_w95_style style = *w95_style(ctx);
    style.type[W95_TYPE_ICON] = (s_w95_typeface){.font = font, .size = 27};
    style.icon = 0x1352aeffu;
    style.icon_gap = 11;
    style.icon_side = W95_ICON_AFTER;
    assert(w95_style_apply(ctx, &style));
    s_w95_content icon = w95_content((s_w95_image){0});
    icon.glyph = "\xee\x80\x80";
    icon.scale = W95_ICON_NATIVE;
    s_w95_rect glyph = w95_measure_content(ctx, NULL, icon);
    s_w95_rect pair = w95_measure_content(ctx, "Info", icon);
    assert(glyph.h == w95_type_line(ctx, W95_TYPE_ICON) && glyph.w > 0);
    assert(pair.w == glyph.w + style.icon_gap + w95_text_width(ctx, "Info"));
    assert(w95_font_current(ctx) == W95_FONT_EMBEDDED);
    w95_begin_frame(ctx, 300, 120, NULL);
    w95_draw_content(ctx, (s_w95_rect){12, 12, 200, 64}, "Info", icon);
    w95_end_frame(ctx);
    s_w95_draw_data draw = w95_draw_data(ctx);
    bool tinted = false;

    for(size_t i = 0; i < draw.vertex_count; ++i){
        const s_w95_vertex *v = draw.vertices + i;

        if(W95_RGBA(v->r, v->g, v->b, v->a) == style.icon){
            tinted = true;
            assert(v->x > 110);
        }
    }

    assert(tinted && w95_font_stats(ctx).rasterizations);
    assert(w95_font_remove(ctx, font));
    w95_type_set(ctx, W95_TYPE_ICON);
    assert(w95_font_current(ctx) == W95_FONT_EMBEDDED);
    w95_destroy(ctx);
}

/*========================================================================*/

static void measure_title(const s_w95_skin_item *item, s_w95_pair *size, void *user){
    (void)user;
    assert(item->kind == W95_SKIN_TITLE && item->style);
    size->y = 42;
}

/*========================================================================*/

static bool paint_chrome(s_w95 *ctx, const s_w95_skin_item *item, void *user){
    s_type_fixture *test = user;
    ++test->calls[item->kind];
    assert(item->style == w95_style(ctx) && item->bounds.h > 0);

    if(item->kind == W95_SKIN_WINDOW_BUTTON && item->value == 0){
        test->close = item->bounds;
    }

    if(item->kind == W95_SKIN_TITLE){
        assert(item->bounds.h == 42 && item->part.w < item->bounds.w && item->id);
        assert(w95_font_line(ctx) == 33);
    }else if(item->kind == W95_SKIN_MENU || item->kind == W95_SKIN_MENU_ITEM){
        assert(w95_font_line(ctx) == 24);
    }else if(item->kind == W95_SKIN_TABLE_HEADER){
        assert(w95_font_line(ctx) == 25);
    }else if(item->kind == W95_SKIN_TOOLTIP){
        assert(w95_font_line(ctx) == 27 && item->bounds.h == 39);
    }

    w95_fill(ctx, item->bounds, item->style->accent);

    return true;
}

/*========================================================================*/

static void inspect_cell(s_w95 *ctx, int row, int col, void *user){
    s_type_fixture *test = user;
    assert(row == 0 && col == 0 && w95_font_line(ctx) == 25);
    s_w95_rect r = w95_client_rect(ctx);
    assert(r.w == 74 && r.h >= 25);
    ++test->cells;
}

/*========================================================================*/

static void test_type_controls(void){
    s_type_fixture test = {0};
    s_w95 *ctx = w95_create(NULL);
    s_w95_style style = *w95_style(ctx);
    style.type[W95_TYPE_MENU].line_height = 24;
    style.type[W95_TYPE_TITLE].line_height = 33;
    style.type[W95_TYPE_TABLE].line_height = 25;
    style.type[W95_TYPE_TOOLTIP].line_height = 27;
    style.type[W95_TYPE_CODE] = (s_w95_typeface){.size = 30, .line_height = 34, .spacing = 2};
    style.cell_padding = (s_w95_pair){8, 4};
    style.tooltip_padding = (s_w95_pair){9, 6};
    const e_w95_skin_kind slots[] = {
        W95_SKIN_WINDOW, W95_SKIN_TITLE, W95_SKIN_WINDOW_BUTTON, W95_SKIN_MENU,
        W95_SKIN_MENU_ITEM, W95_SKIN_TABLE_HEADER, W95_SKIN_TOOLTIP
    };

    for(size_t i = 0; i < sizeof(slots) / sizeof(*slots); ++i){
        style.skin[slots[i]] = (s_w95_skin){.draw = paint_chrome, .user = &test};
    }

    style.skin[W95_SKIN_TITLE].measure = measure_title;
    assert(w95_style_apply(ctx, &style));
    s_w95_code *code = w95_code_create("int x;", NULL);
    s_w95_sheet *sheet = w95_sheet_create(3, 5);
    s_w95_sheet_view view = {0};
    s_w95_column column = {"Title", W95_COL_FIXED, 90, 0};
    const s_w95_menu menu = {.label = "&Menu", .command = 1};
    bool open = true;
    assert(code && sheet);

    for(int i = 0; i < 3; ++i){
        s_w95_input input = {.mx = test.close.x + 2, .my = test.close.y + 2, .time = 3 + i};
        input.pressed[W95_MOUSE_LEFT] = input.down[W95_MOUSE_LEFT] = i == 1;
        input.released[W95_MOUSE_LEFT] = i == 2;
        w95_begin_frame(ctx, 840, 620, &input);
        test_layout_fixture(ctx, (s_w95_rect){0, 0, 400, 36});
        w95_menu_bar(ctx, &menu, 1);
        assert(w95_font_line(ctx) == W95_FONT_LINE);
        test_layout_fixture(ctx, (s_w95_rect){0, 40, 390, 125});
        w95_table(ctx, "Data", &column, 1, 1, 0, W95_TABLE_HEADER, NULL, inspect_cell, &test);
        test_layout_fixture(ctx, (s_w95_rect){0, 170, 390, 160});
        w95_sheet_view(ctx, "Sheet", sheet, &view, NULL);
        assert(w95_font_line(ctx) == W95_FONT_LINE);
        test_layout_fixture(ctx, (s_w95_rect){0, 340, 390, 250});
        w95_code_editor(ctx, "Source", code, NULL);
        assert(code->cell_w == 18 && code->cell_h == 34 && w95_font_line(ctx) == W95_FONT_LINE);

        if(w95_begin_window(ctx, "Inspector", (s_w95_rect){420, 20, 350, 240}, &open, W95_WINDOW_DEFAULT)){
            assert(w95_window_client(ctx).y == 20 + style.window_border + 43);
            w95_end_window(ctx);
        }

        assert(w95_font_line(ctx) == W95_FONT_LINE);

        if(i == 0){
            ctx->last_hovered = true;
            ctx->hover_since = 1;
            w95_tooltip(ctx, "Units");
            assert(w95_font_line(ctx) == W95_FONT_LINE);
        }

        w95_end_frame(ctx);
        assert(!w95_error(ctx));
    }

    for(size_t i = 0; i < sizeof(slots) / sizeof(*slots); ++i){
        assert(test.calls[slots[i]]);
    }

    assert(!open && test.cells == 3);
    w95_sheet_destroy(sheet);
    w95_code_destroy(code);
    w95_destroy(ctx);
}

/*========================================================================*/

static void test_style_spacing(void){
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    s_w95_style *style = w95_style(ctx);
    style->minimum_size = (s_w95_pair){56, 38};
    s_w95_layout_hint small = {
        .x = {.preferred = 6, .maximum = 6, .policy = W95_SIZE_FIXED},
        .y = {.preferred = 4, .maximum = 4, .policy = W95_SIZE_FIXED}
    };

    for(int kind = W95_LAYOUT_GRID; kind <= W95_LAYOUT_VBOX; ++kind){
        for(int pass = 0; pass < 2; ++pass){
            style->spacing = 3 + pass;
            style->grid_spacing = (s_w95_pair){15 + pass, 11 + pass};
            w95_begin_frame(ctx, 600, 300, NULL);

            if(kind == W95_LAYOUT_GRID){
                assert(w95_layout_grid(ctx, 2));
            }else{
                assert(w95_layout_box(ctx, (e_w95_layout_kind)kind));
            }

            w95_layout_spacer(ctx, small);
            s_w95_rect spacer = w95_last_rect(ctx);
            assert(spacer.w == 6 && spacer.h == 4);
            w95_layout_spacer(ctx, small);
            w95_layout_spacer(ctx, small);
            w95_layout_spacer(ctx, small);
            s_w95_layout_hint measured;
            assert(w95_layout_measure(w95_layout_tree_current(ctx), &measured));

            if(kind == W95_LAYOUT_GRID){
                assert(measured.x.preferred == 12 + style->grid_spacing.x);
                assert(measured.y.preferred == 8 + style->grid_spacing.y);
            }else if(kind == W95_LAYOUT_HBOX){
                assert(measured.x.preferred == 24 + 3 * style->spacing);
            }else{
                assert(measured.y.preferred == 16 + 3 * style->spacing);
            }

            w95_end_frame(ctx);
            assert(!w95_error(ctx));
        }
    }

    w95_begin_frame(ctx, 600, 300, NULL);
    w95_button(ctx, "X");
    s_w95_rect button = w95_last_rect(ctx);
    assert(button.w >= style->minimum_size.x && button.h >= style->minimum_size.y);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));
    w95_destroy(ctx);
}

typedef struct{
    int commands;
    int selected;
    s_w95_rect bounds;
} s_popup_fixture;

/*========================================================================*/

static bool inspect_popup(s_w95 *ctx, const s_w95_skin_item *item, void *user){
    (void)ctx;
    s_popup_fixture *test = user;

    if(item->kind == W95_SKIN_MENU_ITEM){
        if(item->value > 0){
            ++test->commands;

            if(item->selected){
                test->selected = (int)item->value;
            }
        }
    }else{
        test->bounds = item->bounds;
    }

    return false;
}

/*========================================================================*/

static void test_menu_reveal(void){
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    s_popup_fixture pop = {0};
    s_w95_style *style = w95_style(ctx);
    style->skin[W95_SKIN_MENU_ITEM] = (s_w95_skin){.draw = inspect_popup, .user = &pop};
    style->popup_padding = (s_w95_pair){6, 12};
    style->menu_padding = (s_w95_pair){8, 4};
    const s_w95_menu entries[] = {
        {.label = "First", .command = 1}, {.flags = W95_MENU_SEPARATOR},
        {.label = "Second", .command = 2}, {.label = "Third", .command = 3}
    };
    const s_w95_menu menu = {.label = "&View", .children = entries, .count = 4};

    //<----- moving the highlight should keep earlier rows visible when the entire menu fits.
    for(int i = 0; i < 3; ++i){
        s_w95_input input = {.alt = !i, .key = {[W95_KEY_V] = !i, [W95_KEY_DOWN] = i > 0}};
        pop = (s_popup_fixture){0};
        w95_begin_frame(ctx, 320, 220, &input);
        w95_menu_bar(ctx, &menu, 1);
        w95_end_frame(ctx);
        assert(!w95_error(ctx) && pop.commands == 3 && pop.selected == i + 1);
    }

    w95_destroy(ctx);
}

/*========================================================================*/

static void test_popup_padding(void){
    const char *names[] = {"Local"};
    const int ids[] = {7};
    const s_w95_breadcrumb path = {.label = "Root", .siblings = names, .sibling_ids = ids, .sibling_count = 1};

    for(int kind = 0; kind < 2; ++kind){
        s_w95 *ctx = w95_create(NULL);
        assert(ctx);
        s_popup_fixture pop = {0};
        s_w95_style *style = w95_style(ctx);
        style->skin[W95_SKIN_POPUP] = (s_w95_skin){.draw = inspect_popup, .user = &pop};
        style->popup_padding = (s_w95_pair){52, 14};
        int selected = -1;
        char text[24] = "";
        int arrow = kind ? 2 + w95_text_width(ctx, path.label) + 2 * style->padding + style->scrollbar / 2 : 240 - style->scrollbar / 2;

        for(int i = 0; i < 4; ++i){
            s_w95_input input = {.mx = arrow, .my = 10};

            if(i >= 2){
                assert(pop.bounds.h == style->row_h + 2 * style->popup_padding.y);
                assert(pop.bounds.w >= w95_text_width(ctx, names[0]) + 2 * style->popup_padding.x);
                input.mx = pop.bounds.x + pop.bounds.w / 2;
                input.my = pop.bounds.y + pop.bounds.h / 2;
            }

            input.pressed[0] = input.down[0] = !(i & 1);
            input.released[0] = (i & 1) != 0;
            w95_begin_frame(ctx, 340, 220, &input);
            test_layout_fixture(ctx, (s_w95_rect){0, 0, 240, 24});

            if(kind){
                selected = w95_breadcrumb_bar(ctx, "Path", &path, 1);
            }else{
                w95_edit_combo(ctx, "Locations", text, sizeof(text), names, 1, &selected, true);
            }

            w95_end_frame(ctx);
            assert(!w95_error(ctx));
        }

        assert(selected == (kind ? ids[0] : 0));
        w95_destroy(ctx);
    }
}

/*========================================================================*/

static void test_tooltip_padding(void){
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    s_popup_fixture pop = {0};
    s_w95_style *style = w95_style(ctx);
    style->skin[W95_SKIN_TOOLTIP] = (s_w95_skin){.draw = inspect_popup, .user = &pop};
    style->tooltip_padding = (s_w95_pair){15, 12};
    s_w95_content text = {.align = W95_LEFT, .valign = W95_TOP, .text_color = 0x1265abffu};

    for(int i = 0; i < 2; ++i){
        s_w95_input input = {.mx = 10, .my = 10, .time = 3 + i};
        w95_begin_frame(ctx, 320, 200, &input);
        w95_button(ctx, "Hover");
        w95_content_tooltip(ctx, "Left", text);
        w95_end_frame(ctx);
        assert(!w95_error(ctx));
    }

    s_w95_draw_data draw = w95_draw_data(ctx);
    bool drawn = false;

    for(size_t i = 0; i < draw.vertex_count; ++i){
        const s_w95_vertex *v = draw.vertices + i;

        if(W95_RGBA(v->r, v->g, v->b, v->a) == text.text_color){
            assert(v->x >= pop.bounds.x + style->tooltip_padding.x);
            assert(v->y >= pop.bounds.y + style->tooltip_padding.y);
            drawn = true;
        }
    }

    assert(drawn);
    w95_destroy(ctx);
}

/*========================================================================*/

int main(void){
    test_type_roles();
    test_type_icons();
    test_type_controls();
    test_style_spacing();
    test_menu_reveal();
    test_popup_padding();
    test_tooltip_padding();

    return 0;
}
