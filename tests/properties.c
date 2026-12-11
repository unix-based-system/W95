#include "../w95.h"
#include "layout_fixture.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>

typedef struct{
    int time;
    int duration;
    int width;
    int calls;
    int resets;
    bool seconds;
    bool expanded;
    bool flag;
    bool disabled;
    s_w95_property rows[32];
    double tick;
} s_property_test;

/*========================================================================*/

static bool property_editor(s_w95 *ctx, int index, bool reset, void *user){
    s_property_test *t = user;
    ++t->calls;

    if(index == 1){
        if(reset){
            ++t->resets;
            t->flag = false;
        }

        return w95_checkbox(ctx, "Enabled", &t->flag) || reset;
    }

    w95_label(ctx, "Read only");

    return false;
}

/*========================================================================*/

static void property_frame(s_w95 *ctx, s_property_test *t, s_w95_input input){
    input.time = t->tick += 0.21;
    t->calls = 0;
    t->rows[1].modified = t->flag;
    w95_begin_frame(ctx, 420, 286, &input);
    w95_set_disabled(ctx, t->disabled);
    test_layout_fixture(ctx, (s_w95_rect){8, 8, 144, 24});
    w95_time_field(ctx, "clock", &t->time, t->seconds);
    test_layout_fixture(ctx, (s_w95_rect){8, 40, 144, 24});
    w95_duration_field(ctx, "duration", &t->duration, INT_MIN, INT_MAX, t->seconds);
    test_layout_fixture(ctx, (s_w95_rect){8, 95, 330, 160});
    w95_property_inspector(ctx, "inspector", t->rows, 32, &t->width, property_editor, t);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));
}

/*========================================================================*/

static void property_click(s_w95 *ctx, s_property_test *t, int x, int y){
    property_frame(ctx, t, (s_w95_input){.mx = x, .my = y, .pressed = {true}, .down = {true}});
    property_frame(ctx, t, (s_w95_input){.mx = x, .my = y, .released = {true}});
}

/*========================================================================*/

static void property_type(s_w95 *ctx, s_property_test *t, const char *text){
    s_w95_input input = {0};
    snprintf(input.text, sizeof(input.text), "%s", text);
    property_frame(ctx, t, (s_w95_input){.ctrl = true, .key = {[W95_KEY_A] = true}});
    property_frame(ctx, t, input);
}

/*========================================================================*/

void test_properties(void){
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    s_property_test t = {.seconds = true, .expanded = true, .width = 112};
    t.rows[0] = (s_w95_property){.label = "Settings", .expanded = &t.expanded};

    for(size_t i = 1; i < sizeof(t.rows) / sizeof(t.rows[0]); ++i){
        t.rows[i].label = "Property";
    }

    property_frame(ctx, &t, (s_w95_input){0});
    assert(t.calls > 0 && t.calls < 8);
    property_click(ctx, &t, 144, 13);
    property_click(ctx, &t, 144, 13);
    assert(t.time == 2);
    property_type(ctx, &t, "23:59:58");
    assert(t.time == 86398);
    property_type(ctx, &t, "23:60:00");
    assert(t.time == 86398);
    property_frame(ctx, &t, (s_w95_input){.key = {[W95_KEY_ESCAPE] = true}});
    property_click(ctx, &t, 144, 13);
    property_click(ctx, &t, 144, 13);
    assert(t.time == 86399);
    t.seconds = false;
    property_frame(ctx, &t, (s_w95_input){0});
    property_type(ctx, &t, "07:03");
    assert(t.time == 7 * 3600 + 3 * 60 + 59);
    property_click(ctx, &t, 12, 21);
    property_frame(ctx, &t, (s_w95_input){.key = {[W95_KEY_UP] = true}});
    assert(t.time == 8 * 3600 + 3 * 60 + 59);
    t.seconds = true;
    property_click(ctx, &t, 20, 54);
    property_type(ctx, &t, "-49:01:02");
    assert(t.duration == -(49 * 3600 + 62));
    property_type(ctx, &t, "999999999999:12:34");
    assert(t.duration == -(49 * 3600 + 62));

    if(INT_MIN == -2147483647 - 1){
        property_type(ctx, &t, "-596523:14:08");
        assert(t.duration == INT_MIN);
        property_click(ctx, &t, 145, 58);
        assert(t.duration == INT_MIN);
    }

    property_click(ctx, &t, 141, 159);
    assert(t.flag && !t.resets);
    property_click(ctx, &t, 302, 159);
    assert(!t.flag && t.resets == 1);
    property_click(ctx, &t, 42, 135);
    assert(!t.expanded && !t.calls);
    property_frame(ctx, &t, (s_w95_input){.key = {[W95_KEY_RIGHT] = true}});
    assert(t.expanded && t.calls > 0);
    property_frame(ctx, &t, (s_w95_input){.mx = 124, .my = 108, .down = {true}, .pressed = {true}});
    property_frame(ctx, &t, (s_w95_input){.mx = 154, .my = 108, .released = {true}});
    assert(t.width == 142);
    t.disabled = true;
    property_click(ctx, &t, 32, 135);
    property_click(ctx, &t, 144, 13);
    assert(t.expanded && t.time == 8 * 3600 + 3 * 60 + 59);
    w95_destroy(ctx);
}
