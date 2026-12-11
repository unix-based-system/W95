#include "../w95.h"
#include "layout_fixture.h"
#include <assert.h>

typedef struct{
    int count;
    int current;
    int activated;
    int fetched;
    int first;
    int last;
    uint8_t bits[2];
    bool multi;
    bool clipped;
    bool changed;
    double time;
} s_icon_test;

/*========================================================================*/

static s_w95_icon view_item(int index, void *user){
    s_icon_test *t = user;
    assert(index >= 0 && index < t->count);

    if(!t->fetched){
        t->first = index;
    }

    ++t->fetched;
    t->last = index;

    return (s_w95_icon){.label = "Item"};
}

/*========================================================================*/

static void icon_frame(s_w95 *ctx, s_icon_test *t, s_w95_input input){
    input.time = t->time += 0.1;
    t->fetched = 0;
    w95_begin_frame(ctx, 200, 150, &input);

    if(t->clipped){
        assert(w95_push_clip(ctx, (s_w95_rect){54, 25, 16, 10}));
    }

    test_layout_fixture(ctx, (s_w95_rect){0, 0, 124, 80});
    t->changed = w95_icon_view(ctx, "files", t->count, 50, 20, &t->current, t->multi ? t->bits : NULL, &t->activated, view_item, t);

    if(t->clipped){
        w95_pop_clip(ctx);
    }

    w95_end_frame(ctx);
    assert(!w95_error(ctx));
}

/*========================================================================*/

static void test_icons(s_w95 *ctx){
    s_icon_test t = {.count = 10000000, .current = -1};
    icon_frame(ctx, &t, (s_w95_input){0});
    assert(t.fetched == 8 && t.first == 0 && t.last == 7 && t.activated == -1);
    t.clipped = true;
    icon_frame(ctx, &t, (s_w95_input){0});
    assert(t.fetched == 1 && t.first == 3);
    t.clipped = false;
    icon_frame(ctx, &t, (s_w95_input){.mx = 10, .my = 10, .pressed = {true}, .down = {true}});
    assert(t.current == 0 && t.changed && t.activated == -1);
    icon_frame(ctx, &t, (s_w95_input){.mx = 10, .my = 10, .released = {true}});
    icon_frame(ctx, &t, (s_w95_input){.mx = 10, .my = 10, .pressed = {true}, .down = {true}});
    assert(t.activated == 0);
    icon_frame(ctx, &t, (s_w95_input){.mx = 10, .my = 10, .released = {true}});
    assert(t.activated == -1);
    icon_frame(ctx, &t, (s_w95_input){.key = {[W95_KEY_END] = true}});
    assert(t.current == t.count - 1 && t.last == t.current && t.fetched <= 8);
    icon_frame(ctx, &t, (s_w95_input){.key = {[W95_KEY_ENTER] = true}});
    assert(t.activated == t.current);

    t.count = 10;
    t.multi = true;
    t.bits[1] = 0xa0;
    icon_frame(ctx, &t, (s_w95_input){.key = {[W95_KEY_HOME] = true}});
    assert(t.current == 0 && t.bits[0] == 1);
    icon_frame(ctx, &t, (s_w95_input){.ctrl = true, .key = {[W95_KEY_RIGHT] = true}});
    assert(t.current == 1 && t.bits[0] == 1);
    icon_frame(ctx, &t, (s_w95_input){.ctrl = true, .key = {[W95_KEY_SPACE] = true}});
    assert(t.bits[0] == 3);
    icon_frame(ctx, &t, (s_w95_input){.shift = true, .key = {[W95_KEY_DOWN] = true}});
    assert(t.current == 3 && t.bits[0] == 14);
    icon_frame(ctx, &t, (s_w95_input){.ctrl = true, .key = {[W95_KEY_A] = true}});
    assert(t.bits[0] == 255 && t.bits[1] == 0xa3);
    t.count = 0;
    icon_frame(ctx, &t, (s_w95_input){0});
    assert(t.current == -1 && t.activated == -1 && !t.fetched);
}

/*========================================================================*/

static s_w95_rect panel_frame(s_w95 *ctx, s_w95_scroll *outer, s_w95_scroll *inner, s_w95_input input){
    w95_begin_frame(ctx, 170, 140, &input);
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = 100, .policy = W95_SIZE_FIXED}});
    assert(w95_scroll_panel_begin(ctx, "outer", 300, 240, outer));
    s_w95_rect origin = w95_client_rect(ctx);
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 100, .policy = W95_SIZE_FIXED}, .y = {.preferred = 62, .policy = W95_SIZE_FIXED}});

    if(w95_scroll_panel_begin(ctx, "inner", 0, 120, inner)){
        w95_button(ctx, "Button");
        w95_scroll_panel_end(ctx);
    }

    w95_scroll_panel_end(ctx);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));

    return origin;
}

/*========================================================================*/

void test_views(void){
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    test_icons(ctx);
    s_w95_scroll inner = {0}, outer = {0};
    s_w95_rect first = panel_frame(ctx, &outer, &inner, (s_w95_input){0});
    s_w95_input wheel = {.mx = 10, .my = 10, .wheel_y = -4};
    panel_frame(ctx, &outer, &inner, wheel);
    assert(inner.y > 0 && outer.y == 0);
    panel_frame(ctx, &outer, &inner, wheel);
    assert(outer.y > 0);
    s_w95_rect next = panel_frame(ctx, &outer, &inner, (s_w95_input){0});
    assert(next.y == first.y - outer.y && next.x == first.x);
    wheel.shift = true;
    panel_frame(ctx, &outer, &inner, wheel);
    assert(outer.x > 0);

    w95_begin_frame(ctx, 170, 140, NULL);
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = 100, .policy = W95_SIZE_FIXED}});
    assert(w95_scroll_panel_begin(ctx, "outer", 1, 1, &outer));
    assert(!outer.x && !outer.y);
    w95_scroll_panel_end(ctx);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));
    w95_destroy(ctx);
}
