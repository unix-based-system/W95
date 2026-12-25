#include "../w95.h"
#include "layout_fixture.h"
#include <assert.h>
#include <string.h>

typedef struct{
    s_w95_id id[4];
    int pressed[4];
    int disabled;
    int hidden;
    int offset;
} s_focus_form;

/*========================================================================*/

static void focus_form(s_w95 *ctx, s_focus_form *form, s_w95_input input){
    const int order[] = {2, -1, 2, 0};

    w95_begin_frame(ctx, 420, 230, &input);

    for(int i = 0; i < 4; ++i){
        if(form->hidden == i){
            continue;
        }

        char key[] = {'a' + i, 0};
        assert(w95_push_id(ctx, key));
        test_layout_fixture(ctx, (s_w95_rect){form->offset + 6, 8 + 36 * i, 150, 25});
        w95_set_disabled(ctx, form->disabled == i);
        w95_set_next_tab_order(ctx, order[i]);
        w95_set_next_focusable(ctx, i != 3);

        if(i == 2){
            w95_set_next_mnemonic(ctx, W95_KEY_P);
        }

        form->pressed[i] += w95_button(ctx, "Print");
        s_w95_id id = w95_last_widget_id(ctx);
        assert(id && (!form->id[i] || form->id[i] == id));
        form->id[i] = id;
        w95_pop_id(ctx);
    }

    w95_set_disabled(ctx, false);
    assert(w95_push_clip(ctx, (s_w95_rect){0, 0, 0, 0}));
    assert(!w95_interact(ctx, w95_id(ctx, "hidden"), (s_w95_rect){0, 0, 80, 20}, true).focused);
    w95_pop_clip(ctx);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));
}

/*========================================================================*/

static void focus_controls(void){
    s_w95 *ctx = w95_create(NULL);
    s_w95 *other = w95_create(NULL);
    s_focus_form form = {.hidden = -1, .disabled = -1};
    const s_w95_input idle = {0};
    const s_w95_input tab = {.key = {[W95_KEY_TAB] = true}};
    const s_w95_input back = {.shift = true, .key = {[W95_KEY_TAB] = true}};
    assert(ctx && other);
    focus_form(ctx, &form, idle);
    focus_form(other, &form, idle);
    assert(form.id[0] != form.id[1] && !w95_set_widget_focus(ctx, form.id[3]));
    focus_form(ctx, &form, tab);
    assert(w95_focus_gained(ctx, form.id[1]) && !w95_focused_widget(other));
    form.offset = 15;
    focus_form(ctx, &form, tab);
    assert(w95_focus_lost(ctx, form.id[1]) && w95_focus_gained(ctx, form.id[0]));
    focus_form(ctx, &form, back);
    assert(w95_widget_is_focused(ctx, form.id[1]));
    focus_form(ctx, &form, back);
    assert(w95_widget_is_focused(ctx, form.id[2]));
    w95_set_keyboard_navigation(ctx, false);
    focus_form(ctx, &form, tab);
    assert(w95_widget_is_focused(ctx, form.id[2]) && !w95_focus_gained(ctx, form.id[2]));
    w95_set_keyboard_navigation(ctx, true);
    form.disabled = 1;
    focus_form(ctx, &form, tab);
    assert(w95_widget_is_focused(ctx, form.id[0]));
    form.hidden = 0;
    focus_form(ctx, &form, idle);
    assert(w95_focus_lost(ctx, form.id[0]) && !w95_wants_keyboard(ctx));
    assert(!w95_set_widget_focus(ctx, form.id[1]) && !w95_set_widget_focus(ctx, form.id[0]));
    focus_form(ctx, &form, (s_w95_input){.alt = true, .key = {[W95_KEY_P] = true}});
    assert(w95_widget_is_focused(ctx, form.id[2]) && form.pressed[2] == 1);
    w95_clear_focus(ctx);
    assert(!w95_focused_widget(ctx) && w95_restore_focus(ctx));
    assert(w95_widget_is_focused(ctx, form.id[2]));
    form.disabled = 2;
    focus_form(ctx, &form, (s_w95_input){.key = {[W95_KEY_SPACE] = true}});
    assert(!w95_focused_widget(ctx) && form.pressed[2] == 1);
    w95_request_focus(ctx, form.id[0]);
    assert(w95_layout_pending(ctx));
    form.hidden = -1;
    focus_form(ctx, &form, idle);
    assert(w95_focus_gained(ctx, form.id[0]));
    focus_form(ctx, &form, (s_w95_input){.mx = 28, .my = 120, .pressed = {true}, .released = {true}});
    assert(form.pressed[3] == 1 && w95_widget_is_focused(ctx, form.id[0]));
    assert(!w95_wants_keyboard(other) && !w95_mouse_capture(other));
    w95_destroy(other);
    w95_destroy(ctx);
}

typedef struct{
    bool open[4];
    s_w95_id field[4];
    char text[4][32];
    int accept;
    int cancel;
    bool popup;
    s_w95_id choice;
} s_focus_desktop;

static const char *const focus_titles[] = {"View##a", "View##b", "Outer", "Inner"};

/*========================================================================*/

static void focus_windows(s_w95 *ctx, s_focus_desktop *desk, s_w95_input input){
    w95_begin_frame(ctx, 540, 330, &input);

    for(int i = 0; i < 4; ++i){
        unsigned flags = W95_WINDOW_DEFAULT | (i >= 2 ? W95_WINDOW_MODAL : 0u);
        s_w95_rect r = {10 + 85 * i, 10 + 20 * i, 235, 190};

        if(w95_begin_window(ctx, focus_titles[i], r, &desk->open[i], flags)){
            test_layout_fixture(ctx, (s_w95_rect){0, 0, 175, 26});
            w95_edit(ctx, "Name", desk->text[i], sizeof(desk->text[i]), false);
            desk->field[i] = w95_last_widget_id(ctx);
            test_layout_fixture(ctx, (s_w95_rect){0, 44, 80, 26});
            desk->accept += w95_button_ex(ctx, "OK", W95_BUTTON_DEFAULT);
            test_layout_fixture(ctx, (s_w95_rect){90, 44, 80, 26});
            desk->cancel += w95_button_ex(ctx, "Cancel", W95_BUTTON_CANCEL);

            if(i == 0){
                s_w95_id id = w95_id(ctx, "Palette");

                if(desk->popup){
                    w95_popup_open(ctx, id);
                    desk->popup = false;
                }

                s_w95_rect popup;

                if(w95_popup_begin(ctx, id, (s_w95_rect){120, 10, 100, 25}, 165, 100, &popup)){
                    desk->choice = w95_id(ctx, "Entry");
                    w95_interact(ctx, desk->choice, popup, true);
                    w95_popup_end(ctx);
                }
            }

            w95_end_window(ctx);
        }
    }

    w95_end_frame(ctx);
    assert(!w95_error(ctx));
}

/*========================================================================*/

static void focus_hierarchy(void){
    s_w95 *ctx = w95_create(NULL);
    s_focus_desktop desk = {.open = {true, true}};
    const s_w95_input idle = {0};
    const s_w95_input cycle = {.ctrl = true, .key = {[W95_KEY_F6] = true}};
    const s_w95_input enter = {.key = {[W95_KEY_ENTER] = true}};
    const s_w95_input escape = {.key = {[W95_KEY_ESCAPE] = true}};
    assert(ctx);
    focus_windows(ctx, &desk, idle);
    assert(w95_focused_window(ctx) == w95_window_id(focus_titles[1]));
    assert(desk.field[0] && desk.field[1] && desk.field[0] != desk.field[1]);
    assert(w95_set_widget_focus(ctx, desk.field[1]));
    assert(w95_set_widget_focus(ctx, desk.field[0]));
    assert(w95_window_is_active(ctx, focus_titles[0]));
    assert(w95_restore_focus(ctx) && w95_widget_is_focused(ctx, desk.field[1]));
    assert(w95_window_is_active(ctx, focus_titles[1]));
    focus_windows(ctx, &desk, (s_w95_input){.text = "b"});
    focus_windows(ctx, &desk, (s_w95_input){.mx = 42, .my = 48, .pressed = {true}, .down = {true}, .text = "a"});
    assert(w95_window_focus_gained(ctx, focus_titles[0]) && w95_window_focus_lost(ctx, focus_titles[1]));
    assert(!strcmp(desk.text[0], "a") && !strcmp(desk.text[1], "b"));
    assert(w95_mouse_capture(ctx) == desk.field[0]);
    focus_windows(ctx, &desk, (s_w95_input){.mx = 310, .my = 75, .down = {true}, .key = {[W95_KEY_F6] = true}, .ctrl = true});
    assert(w95_mouse_capture(ctx) == desk.field[0] && w95_window_is_active(ctx, focus_titles[0]));
    focus_windows(ctx, &desk, (s_w95_input){.mx = 610, .my = 330, .released = {true}});
    assert(!w95_mouse_capture(ctx) && w95_wants_mouse(ctx));
    focus_windows(ctx, &desk, cycle);
    assert(w95_widget_is_focused(ctx, desk.field[1]));
    focus_windows(ctx, &desk, (s_w95_input){.ctrl = true, .shift = true, .key = {[W95_KEY_F6] = true}});
    assert(w95_widget_is_focused(ctx, desk.field[0]));
    desk.popup = true;
    focus_windows(ctx, &desk, idle);
    assert(!w95_set_widget_focus(ctx, desk.field[1]) && !w95_set_window_focus(ctx, focus_titles[1]));
    focus_windows(ctx, &desk, (s_w95_input){.key = {[W95_KEY_TAB] = true}});
    assert(w95_widget_is_focused(ctx, desk.choice));
    focus_windows(ctx, &desk, escape);
    assert(!desk.cancel && w95_widget_is_focused(ctx, desk.field[0]));
    desk.open[2] = true;
    focus_windows(ctx, &desk, enter);
    assert(w95_window_is_active(ctx, "Outer"));
    assert(w95_set_widget_focus(ctx, desk.field[2]));
    focus_windows(ctx, &desk, idle);
    desk.open[3] = true;
    focus_windows(ctx, &desk, idle);
    assert(w95_set_widget_focus(ctx, desk.field[3]));
    assert(!w95_set_widget_focus(ctx, desk.field[2]) && !w95_set_window_focus(ctx, focus_titles[0]));
    focus_windows(ctx, &desk, (s_w95_input){.mx = 42, .my = 48, .pressed = {true}, .released = {true}});
    focus_windows(ctx, &desk, cycle);
    assert(w95_widget_is_focused(ctx, desk.field[3]) && w95_window_is_active(ctx, "Inner"));
    focus_windows(ctx, &desk, (s_w95_input){.text = "inner"});
    assert(!strcmp(desk.text[3], "inner") && !desk.text[2][0]);
    int accepted = desk.accept;
    focus_windows(ctx, &desk, enter);
    focus_windows(ctx, &desk, escape);
    assert(desk.accept == accepted + 1 && desk.cancel == 1);
    desk.open[3] = false;
    focus_windows(ctx, &desk, idle);
    assert(w95_widget_is_focused(ctx, desk.field[2]) && w95_window_is_active(ctx, "Outer"));
    desk.open[2] = false;
    focus_windows(ctx, &desk, idle);
    assert(w95_widget_is_focused(ctx, desk.field[0]));
    desk.open[0] = false;
    focus_windows(ctx, &desk, idle);
    assert(w95_widget_is_focused(ctx, desk.field[1]) && !w95_set_window_focus(ctx, focus_titles[0]));
    assert(w95_set_window_focus(ctx, NULL));
    focus_windows(ctx, &desk, idle);
    assert(!w95_focused_widget(ctx) && !w95_focused_window(ctx));
    assert(w95_set_window_focus(ctx, focus_titles[1]));
    focus_windows(ctx, &desk, (s_w95_input){.mx = 115, .my = 40, .down = {true}, .pressed = {true}});
    assert(w95_mouse_capture(ctx));
    focus_windows(ctx, &desk, (s_w95_input){.unfocused = true, .released = {true}, .text = "ignored", .key = {[W95_KEY_ENTER] = true}});
    assert(!w95_mouse_capture(ctx) && !w95_wants_keyboard(ctx) && !w95_wants_mouse(ctx));
    assert(!w95_focused_window(ctx) && !w95_focused_widget(ctx) && desk.accept == accepted + 1);
    focus_windows(ctx, &desk, idle);
    assert(w95_window_focus_gained(ctx, focus_titles[1]) && !strcmp(desk.text[1], "b"));
    w95_destroy(ctx);
}

/*========================================================================*/

static void focus_pages(void){
    s_w95 *ctx = w95_create(NULL);
    bool closed = false;
    const s_w95_tab tabs[] = {{"One", 70, NULL}, {"Closed", 70, &closed}, {"Three", 70, NULL}};
    int page = 0;
    char text[3][16] = {0};
    s_w95_id field[3] = {0};
    const s_w95_input frames[] = {
        {0},
        {.text = "one"},
        {0},
        {.key = {[W95_KEY_TAB] = true}},
        {.text = "three"},
        {0},
        {.key = {[W95_KEY_TAB] = true}, .shift = true},
        {.key = {[W95_KEY_RIGHT] = true}},
        {.key = {[W95_KEY_HOME] = true}},
        {.key = {[W95_KEY_END] = true}}
    };
    assert(ctx);

    for(size_t i = 0; i < sizeof(frames) / sizeof(frames[0]); ++i){
        w95_begin_frame(ctx, 410, 250, &frames[i]);

        if(i == 2 || i == 5){
            page = i == 2 ? 2 : 0;
        }

        assert(w95_tabs_begin(ctx, "Pages", tabs, 3, &page));
        s_w95_id strip = w95_last_widget_id(ctx);
        assert(w95_group_begin(ctx, "Settings"));
        assert(w95_layout_grid(ctx, 2));

        if(i == 0){
            w95_focus_next(ctx);
        }

        w95_edit(ctx, "Value", text[page], sizeof(text[page]), false);
        field[page] = w95_last_widget_id(ctx);
        w95_group_end(ctx);
        w95_tabs_end(ctx);
        w95_end_frame(ctx);
        assert(!w95_error(ctx));
        assert(w95_widget_is_focused(ctx, i == 2 || i >= 6 ? strip : field[page]));
    }

    assert(page == 2 && !strcmp(text[0], "one") && !strcmp(text[2], "three"));
    w95_destroy(ctx);
}

/*========================================================================*/

static void focus_scroll(void){
    s_w95 *ctx = w95_create(NULL);
    s_w95_scroll outer = {0};
    s_w95_scroll inner = {0};
    s_w95_id target = 0;
    assert(ctx);

    for(int frame = 0; frame < 3; ++frame){
        w95_begin_frame(ctx, 380, 240, NULL);
        test_layout_fixture(ctx, (s_w95_rect){5, 5, 340, 170});
        assert(w95_scroll_panel_begin(ctx, "Outer", 0, 700, &outer));
        test_layout_fixture(ctx, (s_w95_rect){10, 440, 230, 130});
        assert(w95_scroll_panel_begin(ctx, "Inner", 0, 550, &inner));
        test_layout_fixture(ctx, (s_w95_rect){5, 400, 155, 22});
        assert(!w95_button(ctx, "Distant"));
        target = w95_last_widget_id(ctx);
        s_w95_rect r = w95_last_rect(ctx);

        if(frame == 2){
            assert(w95_contains(w95_clip_rect(ctx), r.x + 1, r.y + 1));
        }

        w95_scroll_panel_end(ctx);
        w95_scroll_panel_end(ctx);
        w95_end_frame(ctx);
        assert(!w95_error(ctx));

        if(!frame){
            assert(!outer.y && !inner.y);
            w95_request_focus(ctx, target);
        }else{
            assert(w95_widget_is_focused(ctx, target) && outer.y > 0 && inner.y > 0);
        }
    }

    w95_destroy(ctx);
}

/*========================================================================*/

static void focus_commands(void){
    static const s_w95_menu actions[] = {{.label = "&Run", .command = 42}};
    static const s_w95_menu menus[] = {{.label = "&File", .children = actions, .count = 1}};
    const s_w95_input frames[] = {
        {0},
        {.key = {[W95_KEY_F10] = true}},
        {.key = {[W95_KEY_R] = true}, .text = "r"},
        {.key = {[W95_KEY_F10] = true}, .shift = true},
        {.key = {[W95_KEY_ENTER] = true}},
        {.key = {[W95_KEY_S] = true}, .ctrl = true},
        {.key = {[W95_KEY_C] = true}, .ctrl = true},
        {.mx = 10, .my = 82, .pressed = {true}, .down = {true}, .text = "2"},
        {.mx = 10, .my = 82, .released = {true}}
    };
    s_w95 *ctx = w95_create(NULL);
    char text[2][24] = {0};
    s_w95_id fields[2] = {0};
    assert(ctx);

    for(size_t frame = 0; frame < sizeof(frames) / sizeof(frames[0]); ++frame){
        w95_begin_frame(ctx, 360, 250, &frames[frame]);
        test_layout_fixture(ctx, (s_w95_rect){0, 0, 340, 24});
        assert(w95_menu_bar(ctx, menus, 1) == (frame == 2 ? 42 : 0));
        s_w95_shortcut save = {.key = W95_KEY_S, .ctrl = true, .assigned = true};
        assert(w95_accelerator(ctx, save) == (frame == 5));
        assert(!w95_accelerator(ctx, save));
        assert(!w95_accelerator(ctx, (s_w95_shortcut){.key = W95_KEY_C, .ctrl = true, .assigned = true}));

        if(!frame){
            w95_focus_next(ctx);
        }

        for(int i = 0; i < 2; ++i){
            test_layout_fixture(ctx, (s_w95_rect){4, 36 + i * 36, 200, 26});
            w95_edit(ctx, "Value", text[i], sizeof(text[i]), false);
            fields[i] = w95_last_widget_id(ctx);
            int command = w95_context_menu(ctx, "Menu", w95_last_rect(ctx), actions, 1);
            assert(command == (!i && frame == 4 ? 42 : 0));
        }

        w95_end_frame(ctx);
        assert(!w95_error(ctx) && fields[0] != fields[1]);
        assert(!text[0][0]);

        if(frame == 1 || frame == 3){
            assert(!w95_focused_widget(ctx) && w95_wants_keyboard(ctx));
        }else{
            assert(w95_widget_is_focused(ctx, fields[frame >= 7]));
        }
    }

    assert(!strcmp(text[1], "2"));
    w95_destroy(ctx);
}

/*========================================================================*/

static void focus_transfer(void){
    s_w95 *ctx = w95_create(NULL);
    char first[16] = {0};
    char second[16] = {0};
    assert(ctx);

    w95_begin_frame(ctx, 360, 250, &(s_w95_input){.text = "a"});
    w95_focus_next(ctx);
    w95_edit(ctx, "First", first, sizeof(first), false);
    w95_focus_next(ctx);
    w95_edit(ctx, "Second", second, sizeof(second), false);
    s_w95_id target = w95_last_widget_id(ctx);
    w95_end_frame(ctx);
    assert(!w95_error(ctx) && w95_widget_is_focused(ctx, target));
    assert(!strcmp(first, "a") && !second[0]);
    w95_destroy(ctx);
}

/*========================================================================*/

static void focus_combo(void){
    static const char *const options[] = {"One", "Two"};
    const s_w95_input frames[] = {
        {0},
        {.key = {[W95_KEY_ENTER] = true}},
        {.key = {[W95_KEY_DOWN] = true}},
        {.key = {[W95_KEY_TAB] = true}},
        {.key = {[W95_KEY_TAB] = true}, .shift = true},
        {.key = {[W95_KEY_DOWN] = true}, .alt = true},
        {.key = {[W95_KEY_TAB] = true}, .shift = true}
    };
    s_w95 *ctx = w95_create(NULL);
    int selected = 0;
    assert(ctx);

    for(size_t frame = 0; frame < sizeof(frames) / sizeof(frames[0]); ++frame){
        w95_begin_frame(ctx, 360, 250, &frames[frame]);
        test_layout_fixture(ctx, (s_w95_rect){4, 4, 160, 26});
        assert(!w95_button(ctx, "Previous"));
        s_w95_id previous = w95_last_widget_id(ctx);
        test_layout_fixture(ctx, (s_w95_rect){4, 40, 160, 26});

        if(!frame){
            w95_focus_next(ctx);
        }

        assert(!w95_combo(ctx, "Choices", options, 2, &selected));
        s_w95_id combo = w95_last_widget_id(ctx);
        test_layout_fixture(ctx, (s_w95_rect){4, 76, 160, 26});
        assert(!w95_button(ctx, "Next"));
        s_w95_id next = w95_last_widget_id(ctx);
        w95_end_frame(ctx);
        assert(!w95_error(ctx) && selected == 0);

        if(frame == 1 || frame == 2 || frame == 5){
            assert(w95_popup_is_open(ctx, combo));
        }else{
            assert(!w95_popup_is_open(ctx, combo));
            assert(w95_widget_is_focused(ctx, frame == 6 ? previous : frame == 3 ? next : combo));
        }
    }

    w95_destroy(ctx);
}

/*========================================================================*/

static void focus_capture(void){
    s_w95 *ctx = w95_create(NULL);
    s_w95_rect box = {5, 5, 140, 50};
    const s_w95_input frames[] = {
        {.mx = 20, .my = 15, .down = {true}, .pressed = {true}},
        {.mx = 15, .my = 20, .down = {true}, .pressed = {[W95_MOUSE_RIGHT] = true}},
        {.mx = 20, .my = 15, .unfocused = true, .released = {true}},
        {.mx = 20, .my = 15, .released = {true}},
        {.mx = 20, .my = 15, .down = {true}, .pressed = {true}},
        {.mx = 20, .my = 15, .down = {true}},
        {.mx = 20, .my = 15, .released = {true}},
        {.mx = 20, .my = 15, .pressed = {true}, .released = {true}}
    };
    assert(ctx);

    for(size_t i = 0; i < sizeof(frames) / sizeof(frames[0]); ++i){
        w95_begin_frame(ctx, 280, 200, &frames[i]);
        s_w95_id first = w95_id(ctx, "Overlay");
        s_w95_id second = w95_id(ctx, "Overlay");
        w95_set_disabled(ctx, i == 5);
        s_w95_action a = w95_interact(ctx, first, box, true);
        w95_set_disabled(ctx, false);
        s_w95_action b = w95_interact(ctx, second, box, true);
        w95_end_frame(ctx);
        assert(!w95_error(ctx) && first != second);
        assert(w95_mouse_capture(ctx) == (i < 2 || i == 4 ? first : 0));
        assert(a.clicked == (i == 7) && a.released == (i == 7));
        assert(!b.clicked && !b.pressed && !b.held && !b.released && !b.focused);

        if(i == 2){
            assert(w95_focus_lost(ctx, first) && !w95_wants_mouse(ctx));
        }else if(i == 3){
            assert(w95_focus_gained(ctx, first) && a.focused);
        }
    }

    w95_destroy(ctx);
}

/*========================================================================*/

void test_focus_management(void){
    focus_transfer();
    focus_combo();
    focus_commands();
    focus_capture();
    focus_controls();
    focus_hierarchy();
    focus_pages();
    focus_scroll();
}
