#include "../w95.h"
#include "layout_fixture.h"
#include <assert.h>

typedef struct{
    s_w95_tree_node nodes[7];
    int selected;
    int size;
    s_w95_rect first;
    s_w95_rect second;
    double time;
    bool horizontal_bar;
    bool disabled;
    bool tree_changed;
    bool split_changed;
} s_navigation_test;

/*========================================================================*/

static void navigation_frame(s_w95 *ctx, s_navigation_test *t, s_w95_input input){
    t->time += 0.21;
    input.time = t->time;
    w95_begin_frame(ctx, 220, 220, &input);
    w95_set_disabled(ctx, t->disabled);
    test_layout_fixture(ctx, (s_w95_rect){0, 0, 120, 60});
    t->tree_changed = w95_tree(ctx, "tree", t->nodes, 7, &t->selected);
    test_layout_fixture(ctx, (s_w95_rect){10, 80, 120, 100});
    s_w95_split_region first;
    s_w95_split_region second;
    t->split_changed = w95_splitter(ctx, "split", !t->horizontal_bar, &t->size, 20, 35, &first, &second);
    t->first = w95_split_region_bounds(ctx, first);
    t->second = w95_split_region_bounds(ctx, second);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));
}

/*========================================================================*/

static void navigation_key(s_w95 *ctx, s_navigation_test *t, int key){
    s_w95_input input = {0};
    input.key[key] = true;
    navigation_frame(ctx, t, input);
}

/*========================================================================*/

static void navigation_click(s_w95 *ctx, s_navigation_test *t, int x, int y){
    navigation_frame(ctx, t, (s_w95_input){.mx = x, .my = y, .pressed = {true}, .down = {true}});
    navigation_frame(ctx, t, (s_w95_input){.mx = x, .my = y, .released = {true}});
}

/*========================================================================*/

static void test_tree_gaps(void){
    s_w95 *ctx = w95_create(NULL);
    s_navigation_test t = {
        .nodes = {{"One", 0, false}, {"Child", 1, true}, {"Nested", 2, false}, {"Two", 0, false},
                  {"Child", 1, false}, {"Three", 0, false}, {"Child", 1, false}},
        .size = 50, .selected = 4
    };
    assert(ctx);
    navigation_frame(ctx, &t, (s_w95_input){0});
    assert(t.selected == 3 && t.tree_changed);
    navigation_click(ctx, &t, 45, 28);
    assert(t.selected == 3);
    navigation_key(ctx, &t, W95_KEY_DOWN);
    assert(t.selected == 5);
    navigation_key(ctx, &t, W95_KEY_RIGHT);
    navigation_key(ctx, &t, W95_KEY_END);
    assert(t.selected == 6 && t.nodes[5].expanded);

    //<----- source records are mutable between frames, including a formerly hidden subtree.
    t.nodes[0].expanded = true;
    t.nodes[5].expanded = false;
    navigation_frame(ctx, &t, (s_w95_input){0});
    assert(t.selected == 5);
    navigation_key(ctx, &t, W95_KEY_UP);
    assert(t.selected == 3);
    navigation_key(ctx, &t, W95_KEY_UP);
    assert(t.selected == 2);
    navigation_key(ctx, &t, W95_KEY_LEFT);
    assert(t.selected == 1);
    w95_destroy(ctx);
}

/*========================================================================*/

void test_navigation(void){
    test_tree_gaps();

    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    s_navigation_test t = {
        .nodes = {{"Root", 0, true}, {"Folder", 1, false}, {"File", 2, false}, {"Other", 1, false},
                  {"Second root", 0, false}, {"Third root", 0, false}, {"Last", 0, false}},
        .size = 50, .selected = -1
    };

    navigation_frame(ctx, &t, (s_w95_input){0});
    assert(t.selected == -1 && t.first.w == 50 && t.second.x == 65 && t.second.w == 65);
    navigation_click(ctx, &t, 45, 28);
    assert(t.selected == 1 && !t.nodes[1].expanded);
    navigation_key(ctx, &t, W95_KEY_RIGHT);
    assert(t.nodes[1].expanded && t.selected == 1 && t.tree_changed);
    navigation_key(ctx, &t, W95_KEY_RIGHT);
    assert(t.selected == 2);
    navigation_key(ctx, &t, W95_KEY_LEFT);
    assert(t.selected == 1);
    navigation_key(ctx, &t, W95_KEY_LEFT);
    assert(!t.nodes[1].expanded);
    navigation_key(ctx, &t, W95_KEY_DOWN);
    assert(t.selected == 3);
    navigation_key(ctx, &t, W95_KEY_END);
    assert(t.selected == 6);
    navigation_key(ctx, &t, W95_KEY_HOME);
    assert(t.selected == 0);
    navigation_click(ctx, &t, 7, 11);
    assert(!t.nodes[0].expanded && t.selected == 0);
    navigation_key(ctx, &t, W95_KEY_DOWN);
    assert(t.selected == 4);
    t.selected = 2;
    navigation_frame(ctx, &t, (s_w95_input){0});
    assert(t.selected == 0 && t.tree_changed);
    t.disabled = true;
    navigation_click(ctx, &t, 7, 11);
    assert(!t.nodes[0].expanded);
    t.disabled = false;
    navigation_frame(ctx, &t, (s_w95_input){.mx = 63, .my = 90, .pressed = {true}, .down = {true}});
    assert(t.size == 50);
    navigation_frame(ctx, &t, (s_w95_input){.mx = 76, .my = 90, .down = {true}});
    assert(t.size == 63 && t.split_changed);
    navigation_frame(ctx, &t, (s_w95_input){.mx = 200, .my = 90, .released = {true}});
    assert(t.size == 80 && t.second.w == 35);
    navigation_key(ctx, &t, W95_KEY_HOME);
    assert(t.first.w == 20);
    t.horizontal_bar = true;
    navigation_key(ctx, &t, W95_KEY_END);
    assert(t.size == 60 && t.first.h == 60 && t.second.y == 145 && t.second.h == 35);

    int none = 3, size = 100;
    w95_begin_frame(ctx, 128, 128, NULL);
    assert(w95_tree(ctx, "empty", NULL, 0, &none) && none == -1);
    test_layout_fixture(ctx, (s_w95_rect){4, 8, 3, 10});
    s_w95_split_region first;
    s_w95_split_region second;
    assert(w95_splitter(ctx, "tiny", true, &size, 20, 40, &first, &second));
    t.first = w95_split_region_bounds(ctx, first);
    t.second = w95_split_region_bounds(ctx, second);
    assert(!size && !t.first.w && !t.second.w && t.second.x == 7);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));
    w95_destroy(ctx);
}
