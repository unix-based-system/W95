#include "../w95.h"
#include "layout_fixture.h"
#include <assert.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

typedef struct{
    int live;
    bool fail;
} s_hierarchy_heap;

/*========================================================================*/

static void *hierarchy_alloc(void *user, size_t bytes){
    s_hierarchy_heap *heap = user;
    void *p = heap->fail ? NULL : malloc(bytes);
    heap->live += p != NULL;

    return p;
}

/*========================================================================*/

static void hierarchy_free(void *user, void *p){
    s_hierarchy_heap *heap = user;
    --heap->live;
    free(p);
}

/*========================================================================*/

static int hierarchy_compare(int left, int right, int column, void *user){
    int *keys = user;
    assert(column == 1);

    return keys[left] - keys[right];
}

/*========================================================================*/

static void hierarchy_model(void){
    s_hierarchy_heap heap = {0};
    s_w95_allocator a = {&heap, hierarchy_alloc, hierarchy_free};
    s_w95_tree_node nodes[] = {{"Root", 0, true}, {"B", 1, false}, {"A", 1, true}, {"Z", 2, false}, {"A", 1, true}, {"Last", 0, false}};
    int keys[] = {7, 0, 3, 5, 1, 2};
    assert(!w95_hierarchy_create(NULL, 1, NULL));
    assert(!w95_hierarchy_create(nodes + 1, 1, NULL));
    assert(!w95_hierarchy_create(nodes, -1, NULL));
    heap.fail = true;
    assert(!w95_hierarchy_create(nodes, 6, &a));
    heap.fail = false;

    for(int pass = 0; pass < 16; ++pass){
        s_w95_hierarchy *tree = w95_hierarchy_create(nodes, 6, &a);
        assert(tree && heap.live == 1);
        assert(w95_hierarchy_children(tree, -1) == 2 && w95_hierarchy_children(tree, 0) == 3);
        assert(w95_hierarchy_parent(tree, 3) == 2 && w95_hierarchy_parent(tree, 5) == -1);
        assert(w95_hierarchy_child(tree, 0, 0) == 1 && w95_hierarchy_child(tree, 0, 3) == -1);
        assert(!w95_hierarchy_expand(tree, 7, true) && !w95_hierarchy_expand(tree, 3, true));
        assert(w95_hierarchy_expand(tree, 0, false) && !w95_hierarchy_expanded(tree, 0));
        assert(w95_hierarchy_sort(tree, 0, false, NULL, NULL));
        assert(w95_hierarchy_child(tree, -1, 0) == 5 && w95_hierarchy_child(tree, 0, 0) == 2 && w95_hierarchy_child(tree, 0, 1) == 4);
        assert(w95_hierarchy_sort(tree, 1, true, hierarchy_compare, keys));
        assert(w95_hierarchy_child(tree, 0, 0) == 2 && w95_hierarchy_child(tree, 0, 1) == 4);
        assert(w95_hierarchy_sort(tree, -1, true, NULL, NULL));
        assert(w95_hierarchy_child(tree, 0, 0) == 1 && !w95_hierarchy_sort(tree, 2, false, NULL, NULL));
        assert(w95_hierarchy_set_label(tree, 0, "New") && !strcmp(w95_hierarchy_label(tree, 0), "New"));
        w95_hierarchy_destroy(tree);
        assert(!heap.live);
    }

    s_w95_hierarchy *empty = w95_hierarchy_create(NULL, 0, NULL);
    assert(empty && !w95_hierarchy_children(empty, -1));
    w95_hierarchy_destroy(empty);
}

typedef struct{
    int count;
    int fetched;
    int first;
    int last;
    int selected;
    int offsets;
    bool clipped;
} s_virtual_test;

/*========================================================================*/

static s_w95_icon virtual_item(int index, void *user){
    s_virtual_test *v = user;
    assert(index >= 0 && index < v->count);

    if(!v->fetched++){
        v->first = index;
    }

    v->last = index;

    return (s_w95_icon){.label = "item"};
}

/*========================================================================*/

static int64_t virtual_offset(int index, void *user){
    s_virtual_test *v = user;
    assert(index >= 0 && index <= v->count);
    ++v->offsets;

    return 17LL * index + 10LL * (index / 2);
}

/*========================================================================*/

static void virtual_frame(s_w95 *ctx, s_virtual_test *v, s_w95_input input){
    w95_begin_frame(ctx, 200, 150, &input);
    v->offsets = v->fetched = 0;

    if(v->clipped){
        assert(w95_push_clip(ctx, (s_w95_rect){12, 21, 12, 4}));
    }

    test_layout_fixture(ctx, (s_w95_rect){0, 0, 150, 70});
    w95_virtual_list(ctx, "records", v->count, 17, &v->selected, NULL, virtual_item, virtual_offset, v);

    if(v->clipped){
        w95_pop_clip(ctx);
    }

    w95_end_frame(ctx);
    assert(!w95_error(ctx));
}

/*========================================================================*/

static void virtual_interaction(s_w95 *ctx){
    s_virtual_test v = {.count = INT_MAX, .selected = -1};
    virtual_frame(ctx, &v, (s_w95_input){0});
    assert(v.first == 0 && v.fetched == 4 && v.offsets < 50);
    v.clipped = true;
    virtual_frame(ctx, &v, (s_w95_input){0});
    assert(v.first == 1 && v.fetched == 1);
    v.clipped = false;
    virtual_frame(ctx, &v, (s_w95_input){.mx = 10, .my = 25, .pressed = {true}, .down = {true}});
    assert(v.selected == 1);
    virtual_frame(ctx, &v, (s_w95_input){.mx = 10, .my = 25, .released = {true}});
    virtual_frame(ctx, &v, (s_w95_input){.key = {[W95_KEY_END] = true}});
    assert(v.selected == INT_MAX - 1 && v.last == v.selected && v.fetched <= 4 && v.offsets < 115);
    virtual_frame(ctx, &v, (s_w95_input){.key = {[W95_KEY_HOME] = true}});
    assert(!v.first && !v.selected);
    v.count = 0;
    virtual_frame(ctx, &v, (s_w95_input){0});
    assert(v.selected == -1 && !v.fetched);
}

typedef struct{
    s_w95_hierarchy *tree;
    s_w95_tree_view view;
    s_w95_column columns[2];
    uint8_t bits;
    int check;
    char text[96];
    unsigned flags[4];
    unsigned column_flags[2];
    int browser;
    int mode;
    int selected;
    s_w95_check_item items[4];
    double time;
} s_hierarchy_view_test;

/*========================================================================*/

static s_w95_item_cell hierarchy_cell(int node, int column, void *user){
    s_hierarchy_view_test *v = user;

    if(node == 2 && column == 1){
        return (s_w95_item_cell){.edit = v->text, .capacity = sizeof(v->text)};
    }
    if(node == 1 && column == 1){
        return (s_w95_item_cell){.check = &v->check};
    }

    return (s_w95_item_cell){0};
}

/*========================================================================*/

static void hierarchy_frame(s_w95 *ctx, s_hierarchy_view_test *v, s_w95_input input){
    input.time = v->time += 0.6;
    w95_begin_frame(ctx, 250, 140, &input);
    test_layout_fixture(ctx, (s_w95_rect){0, 0, 240, 106});

    if(!v->mode){
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = 106, .policy = W95_SIZE_FIXED}});
        w95_tree_table(ctx, "tree", v->tree, v->columns, 2, 20, &v->view);
    }else if(v->mode == 1){
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = 106, .policy = W95_SIZE_FIXED}});
        w95_checklist(ctx, "tasks", v->items, 4, &v->selected, &v->bits);
    }else{
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = 106, .policy = W95_SIZE_FIXED}});
        w95_column_view(ctx, "browser", v->tree, 67, &v->browser);
    }

    w95_end_frame(ctx);
    assert(!w95_error(ctx));
}

/*========================================================================*/

static void hierarchy_click(s_w95 *ctx, s_hierarchy_view_test *v, int x, int y, bool ctrl){
    hierarchy_frame(ctx, v, (s_w95_input){.mx = x, .my = y, .ctrl = ctrl, .pressed = {true}, .down = {true}});
    hierarchy_frame(ctx, v, (s_w95_input){.mx = x, .my = y, .ctrl = ctrl, .released = {true}});
}

/*========================================================================*/

static void hierarchy_interaction(s_w95 *ctx){
    s_w95_tree_node data[] = {{"Root", 0, true}, {"B", 1, false}, {"A", 1, false}, {"Locked", 1, false}};
    s_hierarchy_view_test v = {
        .columns = {{"Name", W95_COL_FIXED, 95, 0}, {"Value", W95_COL_WEIGHT, 1, 0}},
        .text = "draft", .view = {.node = -1, .cell = hierarchy_cell, .user = &v}, .flags = {0, 0, 0, W95_ITEM_DISABLED},
        .items = {{"One", 0, W95_ITEM_THREE_STATE}, {"Disabled", 0, W95_ITEM_DISABLED}, {"Three", 0, 0}, {"Read only", 0, W95_ITEM_READ_ONLY}},
        .selected = -1, .browser = -1
    };
    v.tree = w95_hierarchy_create(data, 4, NULL);
    v.view.selection = &v.bits;
    v.view.row_flags = v.flags;
    v.view.column_flags = v.column_flags;
    assert(v.tree);
    hierarchy_frame(ctx, &v, (s_w95_input){0});
    hierarchy_click(ctx, &v, 45, 50, false);
    assert(v.view.node == 1 && v.bits == 2);
    hierarchy_click(ctx, &v, 45, 70, true);
    assert(v.view.node == 2 && v.bits == 6);
    hierarchy_click(ctx, &v, 45, 90, false);
    assert(v.view.node == 2 && v.bits == 6);
    hierarchy_click(ctx, &v, 103, 50, false);
    assert(v.check == 1 && v.view.column == 1);
    v.column_flags[1] = W95_ITEM_READ_ONLY;
    hierarchy_frame(ctx, &v, (s_w95_input){.key = {[W95_KEY_SPACE] = true}});
    assert(v.check == 1);
    hierarchy_click(ctx, &v, 134, 70, false);
    hierarchy_frame(ctx, &v, (s_w95_input){.key = {[W95_KEY_F2] = true}});
    hierarchy_frame(ctx, &v, (s_w95_input){.text = "x"});
    assert(!strcmp(v.text, "draft"));
    v.column_flags[1] = 0;
    hierarchy_frame(ctx, &v, (s_w95_input){.key = {[W95_KEY_F2] = true}});
    hierarchy_frame(ctx, &v, (s_w95_input){.text = "new"});
    assert(!strcmp(v.text, "new"));
    v.flags[2] = W95_ITEM_READ_ONLY;
    hierarchy_frame(ctx, &v, (s_w95_input){.text = "x"});
    assert(!strcmp(v.text, "new"));
    hierarchy_click(ctx, &v, 32, 9, false);
    assert(w95_hierarchy_child(v.tree, 0, 0) == 2);
    hierarchy_click(ctx, &v, 8, 30, false);
    assert(!w95_hierarchy_expanded(v.tree, 0));
    hierarchy_frame(ctx, &v, (s_w95_input){.key = {[W95_KEY_RIGHT] = true}});
    assert(w95_hierarchy_expanded(v.tree, 0));
    hierarchy_frame(ctx, &v, (s_w95_input){.key = {[W95_KEY_RIGHT] = true}});
    assert(v.view.node == 2);

    v.mode = 1;
    v.bits = 0;
    hierarchy_click(ctx, &v, 7, 8, false);
    assert(v.items[0].check == 1 && v.selected == 0 && v.bits == 1);
    hierarchy_frame(ctx, &v, (s_w95_input){.key = {[W95_KEY_SPACE] = true}});
    assert(v.items[0].check == 2);
    hierarchy_frame(ctx, &v, (s_w95_input){.key = {[W95_KEY_DOWN] = true}});
    assert(v.selected == 2 && v.bits == 4);
    hierarchy_frame(ctx, &v, (s_w95_input){.ctrl = true, .key = {[W95_KEY_A] = true}});
    assert(v.bits == 13);

    v.mode = 2;
    hierarchy_click(ctx, &v, 15, 11, false);
    assert(v.browser == 0);
    hierarchy_click(ctx, &v, 79, 10, false);
    assert(v.browser == 2);
    hierarchy_frame(ctx, &v, (s_w95_input){.key = {[W95_KEY_LEFT] = true}});
    assert(v.browser == 0);
    hierarchy_frame(ctx, &v, (s_w95_input){.key = {[W95_KEY_RIGHT] = true}});
    assert(v.browser == 2);
    w95_hierarchy_destroy(v.tree);
}

/*========================================================================*/

typedef struct{
    int count;
    int fetched;
    int first;
    int last;
} s_hierarchy_large;

/*========================================================================*/

static s_w95_item_cell hierarchy_large_cell(int node, int column, void *user){
    s_hierarchy_large *source = user;
    assert(column == 0 && node >= 0 && node < source->count);

    if(!source->fetched++){
        source->first = node;
    }

    source->last = node;

    return (s_w95_item_cell){0};
}

/*========================================================================*/

static void hierarchy_large_view(s_w95 *ctx){
    s_hierarchy_large source = {.count = 160000};
    s_w95_tree_node *nodes = calloc((size_t)source.count, sizeof(*nodes));
    assert(nodes);
    char caption[4000];
    memset(caption, 'a', sizeof(caption) - 1u);
    caption[sizeof(caption) - 1u] = 0;

    for(int i = 0; i < source.count; ++i){
        nodes[i] = (s_w95_tree_node){caption, i, true};
    }

    s_w95_hierarchy *tree = w95_hierarchy_create(nodes, source.count, NULL);
    assert(tree);
    free(nodes);
    s_w95_column col = {.title = "node", .mode = W95_COL_WEIGHT, .size = 1};
    s_w95_tree_view view = {.node = source.count - 1, .cell = hierarchy_large_cell, .user = &source};

    for(int pass = 0; pass < 3; ++pass){
        source.fetched = 0;
        w95_begin_frame(ctx, 200, 150, NULL);
        test_layout_fixture(ctx, (s_w95_rect){0, 0, 180, 103});
        w95_tree_table(ctx, "large", tree, &col, 1, 20, &view);
        w95_end_frame(ctx);
        assert(!w95_error(ctx) && source.fetched <= 5 && source.last == source.count - 1);
    }

    assert(w95_hierarchy_expand(tree, 0, false));
    source.fetched = 0;
    w95_begin_frame(ctx, 200, 150, NULL);
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = 103, .policy = W95_SIZE_FIXED}});
    w95_tree_table(ctx, "large", tree, &col, 1, 20, &view);
    w95_end_frame(ctx);
    assert(view.node == 0 && source.fetched == 1);
    w95_hierarchy_destroy(tree);
}

/*========================================================================*/

void test_hierarchy(void){
    hierarchy_model();
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    virtual_interaction(ctx);
    hierarchy_interaction(ctx);
    hierarchy_large_view(ctx);
    w95_destroy(ctx);
}
