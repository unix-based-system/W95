#define W95_IMPLEMENTATION
#include "../w95.h"
#include "layout_fixture.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef struct{
    int measured[W95_SKIN_COUNT];
    int drawn[W95_SKIN_COUNT];
    s_w95_skin_item last[W95_SKIN_COUNT];
    s_w95_id button_id;
    bool replace;
} s_skin_probe;

/*========================================================================*/

static void skin_measure(const s_w95_skin_item *item, s_w95_pair *size, void *user){
    s_skin_probe *probe = user;
    assert(item->id && item->style);
    assert(item->bounds.w == size->x && item->bounds.h == size->y);
    ++probe->measured[item->kind];

    switch(item->kind){
        case W95_SKIN_BUTTON:
            probe->button_id = item->id;
            *size = (s_w95_pair){145, 39};
            break;
        case W95_SKIN_TAB:
            *size = (s_w95_pair){91, 33};
            break;
        case W95_SKIN_TREE:
            size->y = 29;
            break;
        case W95_SKIN_INPUT:
            if(item->masked){
                assert(!item->text && !item->text_bytes);
            }

            size->y = 32;
            break;
        case W95_SKIN_SPLITTER:
            size->x = 13;
            break;
        default:
            break;
    }
}

/*========================================================================*/

static bool skin_draw(s_w95 *ctx, const s_w95_skin_item *item, void *user){
    s_skin_probe *probe = user;
    s_w95_rect clip = w95_clip_rect(ctx);
    assert(item->id && item->style == w95_style(ctx));
    assert(item->clip.x == clip.x && item->clip.y == clip.y && item->clip.w == clip.w && item->clip.h == clip.h);
    assert(clip.x >= item->bounds.x && clip.y >= item->bounds.y);
    assert(clip.x + clip.w <= item->bounds.x + item->bounds.w && clip.y + clip.h <= item->bounds.y + item->bounds.h);
    ++probe->drawn[item->kind];
    probe->last[item->kind] = *item;

    if(item->kind == W95_SKIN_BUTTON){
        assert(item->id == probe->button_id);
    }

    if(item->masked){
        assert(item->kind == W95_SKIN_INPUT && !item->text && !item->text_bytes && !item->selected);
    }

    if(probe->replace){
        //<----- deliberately oversized paint must be scissored to both the control and the parent.
        w95_fill(ctx, (s_w95_rect){0, 0, 1024, 1024}, 0x13459affu);
    }

    return probe->replace;
}

/*========================================================================*/

static void skin_interaction(void){
    s_w95 *ctx = w95_create(NULL);
    s_skin_probe probe = {.replace = true};
    s_w95_skin skin = {.draw = skin_draw, .measure = skin_measure, .user = &probe};
    s_w95_id id = 0;
    assert(ctx);

    for(int frame = 0; frame < 6; ++frame){
        assert(w95_theme_apply(ctx, frame < 2 ? W95_THEME_CLASSIC : W95_THEME_MODERN_LIGHT));
        s_w95_input input = {.time = frame * .1, .mx = 87, .my = 16};
        input.pressed[0] = input.down[0] = frame == 1 || frame == 4;
        input.released[0] = frame == 2 || frame == 5;
        input.key[W95_KEY_SPACE] = frame == 3;
        w95_begin_frame(ctx, 360, 140, &input);
        assert(w95_layout_grid(ctx, 2));
        assert(w95_push_skin(ctx, W95_SKIN_BUTTON, skin));
        assert(w95_push_clip(ctx, (s_w95_rect){10, 5, 95, 50}));
        w95_set_disabled(ctx, frame >= 4);
        bool clicked = w95_button(ctx, "Start##run");
        s_w95_rect r = w95_last_rect(ctx);
        assert(r.w == 145 && r.h == 39);
        assert(clicked == (frame == 2 || frame == 3));
        s_w95_skin_item *item = &probe.last[W95_SKIN_BUTTON];
        assert(probe.drawn[W95_SKIN_BUTTON] == frame + 1);
        assert(probe.measured[W95_SKIN_BUTTON] == frame + 1);
        assert(item->text_bytes == 5 && !memcmp(item->text, "Start", 5));
        assert(item->action.disabled == (frame >= 4));
        assert(item->action.pressed == (frame == 1));
        assert(item->action.released == (frame == 2));
        assert(item->action.hovered == (frame < 4));
        assert(item->action.clicked == clicked);
        assert(!frame || item->id == id);
        id = item->id;
        assert(w95_last_widget_id(ctx) == id);
        w95_set_disabled(ctx, false);
        w95_pop_clip(ctx);
        assert(w95_style_pop(ctx));
        w95_button(ctx, "Neighbor");
        s_w95_rect neighbor = w95_last_rect(ctx);
        assert(neighbor.x >= r.x + r.w && !w95_style(ctx)->skin[W95_SKIN_BUTTON].draw);
        w95_end_frame(ctx);
        s_w95_draw_data draw = w95_draw_data(ctx);
        assert(!w95_error(ctx) && draw.command_count >= 2);
        assert(draw.commands[0].clip.x == 10 && draw.commands[0].clip.w == 95 && draw.commands[0].clip.h == 34);
        assert(draw.commands[0].count == 6);
    }

    w95_destroy(ctx);
}

/*========================================================================*/

static void skin_catalog(void){
    static const e_w95_skin_kind kinds[] = {
        W95_SKIN_BUTTON, W95_SKIN_TOGGLE, W95_SKIN_CHECKBOX, W95_SKIN_RADIO, W95_SKIN_SLIDER,
        W95_SKIN_PROGRESS, W95_SKIN_SCROLLBAR, W95_SKIN_TAB, W95_SKIN_COMBO, W95_SKIN_GROUP,
        W95_SKIN_TREE, W95_SKIN_SEPARATOR
    };
    const char *items[] = {"One", "Two"};
    s_w95_tab tabs[] = {{"One", 0, NULL}, {"Two", 0, NULL}};
    s_w95_tree_node nodes[] = {{"Root", 0, true}, {"Part", 1, false}};
    s_w95_image icons[] = {{.texture = 42, .width = 16, .height = 16, .u1 = 1, .v1 = 1}, {.texture = 43, .width = 16, .height = 16, .u1 = 1, .v1 = 1}};
    s_w95 *ctx = w95_create(NULL);
    bool active = true;
    int tab = 1;
    int choice = 1;
    int tri = 2;
    int scroll = 8;
    float low = 2;
    float high = 8;
    assert(ctx);

    for(int theme = 0; theme < W95_THEME_CUSTOM; ++theme){
        s_skin_probe probe = {0};
        assert(w95_theme_apply(ctx, theme));
        s_w95_style *style = w95_style(ctx);

        for(size_t i = 0; i < sizeof(kinds) / sizeof(*kinds); ++i){
            style->skin[kinds[i]] = (s_w95_skin){.draw = skin_draw, .measure = skin_measure, .user = &probe};
        }

        w95_begin_frame(ctx, 650, 540, NULL);
        test_layout_fixture(ctx, (s_w95_rect){10, 10, 200, 39});
        w95_image_button(ctx, "Icon", icons[0]);
        test_layout_fixture(ctx, (s_w95_rect){10, 55, 200, 30});
        w95_toggle(ctx, "Toggle", &active);
        test_layout_fixture(ctx, (s_w95_rect){10, 90, 200, 30});
        w95_check3(ctx, "Choice", &tri);
        test_layout_fixture(ctx, (s_w95_rect){10, 125, 200, 30});
        w95_radio(ctx, "Radio", &choice, 1);
        test_layout_fixture(ctx, (s_w95_rect){10, 160, 200, 30});
        w95_progress(ctx, .5f);
        test_layout_fixture(ctx, (s_w95_rect){10, 195, 200, 22});
        w95_scrollbar(ctx, "Scroll", false, &scroll, 100, 25);
        test_layout_fixture(ctx, (s_w95_rect){10, 220, 200, 32});
        w95_bitmap_combo(ctx, "Select", items, icons, 2, &choice);
        test_layout_fixture(ctx, (s_w95_rect){10, 260, 200, 30});
        w95_separator(ctx);
        assert(w95_push_pair(ctx, W95_STYLE_SLIDER_HANDLE, (s_w95_pair){17, 21}));
        test_layout_fixture(ctx, (s_w95_rect){10, 300, 200, 30});
        w95_slider(ctx, "Slider", &low, 0, 10);
        assert(!probe.last[W95_SKIN_SLIDER].range && probe.last[W95_SKIN_SLIDER].secondary.w == 183);
        test_layout_fixture(ctx, (s_w95_rect){10, 335, 200, 30});
        w95_range_slider(ctx, "Range", &low, &high, 0, 10);
        assert(w95_style_pop(ctx));
        test_layout_fixture(ctx, (s_w95_rect){250, 10, 290, 130});
        assert(w95_group_begin(ctx, "Group"));
        w95_label(ctx, "Sample");
        w95_group_end(ctx);
        test_layout_fixture(ctx, (s_w95_rect){250, 150, 290, 130});
        assert(w95_tabs_begin(ctx, "Tabs", tabs, 2, &tab));
        w95_label(ctx, "Sample");
        w95_tabs_end(ctx);
        test_layout_fixture(ctx, (s_w95_rect){250, 290, 290, 130});
        w95_bitmap_tree(ctx, "Tree", nodes, icons, 2, &choice);
        w95_end_frame(ctx);
        assert(!w95_error(ctx));

        for(size_t i = 0; i < sizeof(kinds) / sizeof(*kinds); ++i){
            assert(probe.measured[kinds[i]] && probe.drawn[kinds[i]]);
            style->skin[kinds[i]] = (s_w95_skin){0};
        }

        const s_w95_skin_item *last = probe.last;
        assert(last[W95_SKIN_BUTTON].image.texture == 42 && last[W95_SKIN_COMBO].image.texture == 43);
        assert(last[W95_SKIN_CHECKBOX].value == 2 && last[W95_SKIN_RADIO].selected && last[W95_SKIN_TOGGLE].selected);
        assert(last[W95_SKIN_PROGRESS].read_only && last[W95_SKIN_PROGRESS].value == .5);
        assert(last[W95_SKIN_SCROLLBAR].maximum == 75 && last[W95_SKIN_SCROLLBAR].part.w > 0);
        assert(last[W95_SKIN_GROUP].part.h > 0);
        assert(last[W95_SKIN_TAB].bounds.w == 91 && last[W95_SKIN_TAB].bounds.h >= 33);
        assert(probe.measured[W95_SKIN_TAB] == 2 && probe.drawn[W95_SKIN_TAB] == 2);
        assert(probe.drawn[W95_SKIN_TREE] == 2 && last[W95_SKIN_TREE].bounds.h == 29);
        assert(last[W95_SKIN_TREE].image.texture == 43 && last[W95_SKIN_TREE].selected);
        assert(last[W95_SKIN_TREE].secondary.x == 252 + 2 + style->tree_indent + 13);
        assert(probe.drawn[W95_SKIN_SLIDER] == 2 && last[W95_SKIN_SLIDER].range && last[W95_SKIN_SLIDER].high == 8);
        assert(last[W95_SKIN_SLIDER].part.w == 17 && last[W95_SKIN_SLIDER].part.h == 21);
        assert(last[W95_SKIN_SLIDER].part.x < last[W95_SKIN_SLIDER].secondary.x);
        assert(!!(last[W95_SKIN_CHECKBOX].part.w > style->check_size) == (style->check_mode == W95_CHECK_SWITCH));
        assert(active && tab == 1 && choice == 1 && tri == 2 && scroll == 8 && low == 2 && high == 8);
    }

    w95_destroy(ctx);
}

/*========================================================================*/

static void skin_containers(void){
    s_w95 *ctx = w95_create(NULL);
    s_skin_probe probe = {.replace = true};
    s_w95_skin skin = {.draw = skin_draw, .measure = skin_measure, .user = &probe};
    char password[16] = "pass";
    char plain[32] = "two##words";
    int first_size = 82;
    assert(ctx && w95_theme_apply(ctx, W95_THEME_MODERN_DARK));
    s_w95_style *style = w95_style(ctx);
    style->skin[W95_SKIN_PANEL] = style->skin[W95_SKIN_INPUT] = style->skin[W95_SKIN_SPLITTER] = skin;
    style->paragraph_gap = 11;
    style->splitter_size = 9;

    for(int frame = 0; frame < 3; ++frame){
        s_w95_input input = {.time = frame * .1, .mx = 28, .my = 55};
        input.down[0] = input.pressed[0] = frame == 0;
        input.released[0] = frame == 1;

        if(frame == 2){
            strcpy(input.text, "x");
        }

        w95_begin_frame(ctx, 420, 400, &input);
        w95_edit(ctx, "Editable", plain, sizeof(plain), false);
        assert(w95_last_rect(ctx).h == 32);
        assert(probe.last[W95_SKIN_INPUT].text_bytes == strlen(plain));
        bool changed = w95_password(ctx, "Password", password, sizeof(password));
        assert(probe.last[W95_SKIN_INPUT].masked && changed == (frame == 2));
        w95_label(ctx, "First\nSecond");
        assert(w95_last_rect(ctx).h == 2 * (w95_font_line(ctx) + 1) + 11);
        test_layout_fixture(ctx, (s_w95_rect){12, 144, 280, 66});
        assert(w95_panel_begin(ctx, "Panel", 6));
        assert(probe.last[W95_SKIN_PANEL].part.w == 268);
        w95_label(ctx, "Inside");
        w95_end_container(ctx);
        s_w95_split_region first;
        s_w95_split_region second;
        test_layout_fixture(ctx, (s_w95_rect){12, 220, 280, 96});
        assert(!w95_splitter(ctx, "Split", true, &first_size, 30, 30, &first, &second));
        assert(w95_split_region_bounds(ctx, second).x == 12 + first_size + 13);
        assert(probe.last[W95_SKIN_SPLITTER].bounds.w == 13 && probe.last[W95_SKIN_SPLITTER].vertical);
        assert(w95_push_skin(ctx, W95_SKIN_SPLITTER, (s_w95_skin){0}));
        test_layout_fixture(ctx, (s_w95_rect){12, 320, 280, 50});
        w95_splitter(ctx, "Default", true, &first_size, 30, 30, &first, &second);
        assert(w95_split_region_bounds(ctx, second).x == 12 + first_size + 9);
        assert(w95_style_pop(ctx));
        w95_end_frame(ctx);
        assert(!w95_error(ctx));
    }

    assert(strlen(password) == 5 && strchr(password, 'x'));
    assert(probe.drawn[W95_SKIN_INPUT] == 6 && probe.measured[W95_SKIN_INPUT] == 6);
    assert(probe.drawn[W95_SKIN_PANEL] == 3 && probe.measured[W95_SKIN_PANEL] == 3);
    assert(probe.drawn[W95_SKIN_SPLITTER] == 3 && probe.measured[W95_SKIN_SPLITTER] == 3);
    w95_destroy(ctx);
}

/*========================================================================*/

int main(void){
    skin_interaction();
    skin_catalog();
    skin_containers();
    puts("Control skin measurement, input, clipping and stock renderer fallback passed.");

    return 0;
}
