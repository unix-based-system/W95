#include "../w95.h"
#include <assert.h>
#include <limits.h>
#include <stdlib.h>

/*========================================================================*/

static void layout_box_sizes(void){
    s_w95_layout_tree *box = w95_layout_create(W95_LAYOUT_HBOX);
    s_w95_layout_hint hint = {.x = {.preferred = 20, .policy = W95_SIZE_FIXED}};
    s_w95_rect bounds = {5, 6, 105, 50};
    uint64_t fixed = w95_layout_add_widget(box, (s_w95_cell){0}, hint);
    hint.x = (s_w95_dimension){.minimum = 5, .preferred = 10, .maximum = 30};
    uint64_t middle = w95_layout_add_widget(box, (s_w95_cell){0}, hint);
    uint64_t space = w95_layout_add_spacer(box, (s_w95_cell){0}, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING});
    w95_layout_spacing(box, 2, 0);
    w95_layout_margins(box, 3, 5, 4, 6);
    assert(box && fixed && middle && space && w95_layout_arrange(box, bounds));
    s_w95_rect a = w95_layout_geometry(box, fixed);
    s_w95_rect b = w95_layout_geometry(box, middle);
    s_w95_rect c = w95_layout_geometry(box, space);
    assert(a.x == 8 && a.y == 11 && a.w == 20 && a.h == 39);
    assert(b.x == 30 && b.w == 10 && c.x == 42 && c.w == 64);

    assert(w95_layout_set_visible(box, space, false));
    assert(w95_layout_arrange(box, bounds));
    assert(w95_layout_geometry(box, space).w == 0 && w95_layout_geometry(box, middle).w == 30);
    assert(w95_layout_set_visible(box, space, true));
    assert(w95_layout_remove(box, middle) && !w95_layout_remove(box, middle));
    assert(!w95_layout_set_hint(box, middle, hint));
    bounds.w = 17;
    assert(w95_layout_arrange(box, bounds));
    assert(w95_layout_geometry(box, fixed).w == 10);
    assert(w95_layout_geometry(box, space).w == 0);
    assert(w95_layout_remove(box, fixed) && w95_layout_remove(box, space));
    s_w95_layout_hint measured;
    assert(w95_layout_measure(box, &measured) && measured.x.minimum == 7 && measured.y.minimum == 11);
    assert(w95_layout_arrange(box, (s_w95_rect){0}));
    w95_layout_destroy(box);
}

/*========================================================================*/

static void layout_policies(void){
    s_w95_layout_tree *box = w95_layout_create(W95_LAYOUT_HBOX);
    uint64_t item = w95_layout_add_widget(box, (s_w95_cell){0}, (s_w95_layout_hint){0});
    const int minimum[] = {7, 7, 17, 17, 7, 7, 17, 7};
    const int preferred[] = {17, 17, 17, 17, 17, 17, 17, 7};
    const int maximum[] = {30, 30, 17, 30, 17, 30, 30, 30};

    for(int p = W95_SIZE_DEFAULT; p <= W95_SIZE_IGNORED; ++p){
        s_w95_layout_hint hint = {.x = {7, 17, 30, (e_w95_size_policy)p}};
        s_w95_layout_hint measured;
        assert(w95_layout_set_hint(box, item, hint));
        assert(w95_layout_measure(box, &measured));
        assert(measured.x.minimum == minimum[p] && measured.x.preferred == preferred[p] && measured.x.maximum == maximum[p]);
        assert(w95_layout_arrange(box, (s_w95_rect){0, 0, 60, 10}));
        assert(w95_layout_geometry(box, item).w == maximum[p]);
    }

    assert(!w95_layout_set_hint(box, item, (s_w95_layout_hint){.x = {.minimum = 60, .maximum = 20}}));
    w95_layout_destroy(box);
}

/*========================================================================*/

static void layout_grid(void){
    s_w95_layout_tree *grid = w95_layout_create(W95_LAYOUT_GRID);
    s_w95_dimension stretch = {0};
    assert(w95_layout_grid_size(grid, 3, 3));
    assert(w95_layout_track(grid, false, 0, (s_w95_dimension){.preferred = 10, .policy = W95_SIZE_FIXED}, 0));
    assert(w95_layout_track(grid, false, 1, stretch, 1));
    assert(w95_layout_track(grid, false, 2, stretch, 2));
    w95_layout_spacing(grid, 2, 4);
    uint64_t span = w95_layout_add_widget(grid, (s_w95_cell){.column = 1, .column_span = 2, .row_span = 2}, (s_w95_layout_hint){0});
    uint64_t right = w95_layout_add_widget(grid, (s_w95_cell){.row = 2, .column = 2}, (s_w95_layout_hint){0});
    assert(span && right && !w95_layout_add_widget(grid, (s_w95_cell){.row = 1, .column = 2}, (s_w95_layout_hint){0}));
    assert(!w95_layout_move(grid, right, (s_w95_cell){.row = 1, .column = 2}));
    assert(!w95_layout_move(grid, right, (s_w95_cell){.row = INT_MAX}));
    assert(!w95_layout_grid_size(grid, INT_MAX, 0));
    assert(!w95_layout_track(grid, false, INT_MAX - 1, (s_w95_dimension){0}, 0));
    assert(!w95_layout_move(grid, right, (s_w95_cell){.column = INT_MAX - 1}));
    assert(w95_layout_arrange(grid, (s_w95_rect){0, 0, 104, 68}));
    s_w95_rect r = w95_layout_geometry(grid, right);
    assert(r.x == 44 && r.w == 60 && r.y == 48 && r.h == 20);
    assert(w95_layout_geometry(grid, span).w == 92 && w95_layout_geometry(grid, span).h == 44);
    assert(w95_layout_set_hint(grid, span, (s_w95_layout_hint){.x.preferred = 12, .y.preferred = 4}));
    assert(w95_layout_align(grid, span, W95_LAYOUT_END, W95_LAYOUT_CENTER));
    assert(w95_layout_arrange(grid, (s_w95_rect){0, 0, 104, 68}));
    assert(w95_layout_geometry(grid, span).x == 92 && w95_layout_geometry(grid, span).y == 20);
    assert(w95_layout_move(grid, right, (s_w95_cell){.row = 4, .column_span = 3}));
    assert(w95_layout_arrange(grid, (s_w95_rect){0, 0, 110, 97}));
    assert(w95_layout_geometry(grid, right).w == 110);
    w95_layout_destroy(grid);
}

/*========================================================================*/

static void layout_children(void){
    s_w95_layout_tree *grid = w95_layout_create(W95_LAYOUT_GRID);
    s_w95_layout_tree *box = w95_layout_create(W95_LAYOUT_VBOX);
    s_w95_cell cell = {.row_span = 3, .column_span = 2};
    s_w95_layout_hint hint = {.x = {.minimum = 30, .preferred = 60}, .y = {.preferred = 40, .policy = W95_SIZE_FIXED}};
    uint64_t leaf = w95_layout_add_widget(box, cell, hint);
    uint64_t pane = w95_layout_add_layout(grid, cell, box);
    assert(pane && leaf && !w95_layout_add_layout(box, cell, grid) && !w95_layout_add_layout(grid, cell, box));
    s_w95_layout_hint measured;
    assert(w95_layout_measure(grid, &measured));
    assert(measured.x.minimum == 30 && measured.x.preferred == 60 && measured.y.minimum == 40);

    hint.y.preferred = 80;
    assert(w95_layout_set_hint(box, leaf, hint));
    assert(w95_layout_measure(grid, &measured) && measured.y.minimum == 80);
    assert(w95_layout_arrange(grid, (s_w95_rect){0, 0, 150, 100}));
    assert(w95_layout_geometry(box, leaf).h == 80);
    assert(w95_layout_set_visible(grid, pane, false));
    assert(!w95_layout_visible(box, leaf) && w95_layout_geometry(box, leaf).w == 0);
    assert(w95_layout_set_visible(grid, pane, true));
    assert(w95_layout_remove(grid, pane));
    assert(w95_layout_has_item(box, leaf) && !w95_layout_has_item(grid, pane));
    assert(w95_layout_add_layout(grid, cell, box));
    w95_layout_destroy(box);
    assert(w95_layout_measure(grid, &measured) && measured.y.preferred == 0);

    s_w95_layout_tree *parent = grid;
    for(int i = 0; i < 80; ++i){
        s_w95_layout_tree *next = w95_layout_create(W95_LAYOUT_VBOX);
        assert(w95_layout_add_layout(parent, (s_w95_cell){0}, next));
        parent = next;
    }

    assert(w95_layout_add_widget(parent, cell, hint));
    assert(w95_layout_arrange(grid, (s_w95_rect){0, 0, 80, 90}));
    w95_layout_destroy(grid);
}

/*========================================================================*/

static void layout_extremes(void){
    s_w95_layout_tree *tree = w95_layout_create(W95_LAYOUT_GRID);
    uint64_t one = w95_layout_add_widget(tree, (s_w95_cell){0}, (s_w95_layout_hint){0});
    uint64_t two = w95_layout_add_widget(tree, (s_w95_cell){.column = 1}, (s_w95_layout_hint){0});
    assert(w95_layout_track(tree, false, 0, (s_w95_dimension){0}, UINT_MAX));
    assert(w95_layout_track(tree, false, 1, (s_w95_dimension){0}, UINT_MAX));
    assert(w95_layout_arrange(tree, (s_w95_rect){INT_MIN, INT_MAX - 5, INT_MAX, 100}));
    s_w95_rect a = w95_layout_geometry(tree, one);
    s_w95_rect b = w95_layout_geometry(tree, two);
    assert(a.x == INT_MIN && a.w + b.w == INT_MAX && b.x == a.x + a.w && a.h == 5);
    w95_layout_margins(tree, INT_MAX, INT_MAX, INT_MAX, INT_MAX);
    w95_layout_spacing(tree, INT_MAX, INT_MAX);
    s_w95_layout_hint measured;
    assert(w95_layout_measure(tree, &measured) && measured.x.minimum == INT_MAX);
    assert(w95_layout_arrange(tree, (s_w95_rect){-10, -5, 2, 3}));
    assert(w95_layout_geometry(tree, one).w == 0);
    w95_layout_destroy(tree);
}

typedef struct{
    int live;
    bool fail;
} s_layout_heap;

/*========================================================================*/

static void *layout_allocate(void *user, size_t size){
    s_layout_heap *heap = user;

    if(heap->fail){
        return NULL;
    }

    void *result = malloc(size);
    heap->live += result != NULL;

    return result;
}

/*========================================================================*/

static void layout_free(void *user, void *ptr){
    s_layout_heap *heap = user;
    assert(ptr && heap->live > 0);
    --heap->live;
    free(ptr);
}

/*========================================================================*/

static void layout_allocation(void){
    s_layout_heap heap = {0};
    s_w95_allocator allocator = {&heap, layout_allocate, layout_free};
    s_w95_layout_tree *tree = w95_layout_create_ex(W95_LAYOUT_GRID, &allocator);
    heap.fail = true;
    assert(!w95_layout_add_widget(tree, (s_w95_cell){0}, (s_w95_layout_hint){0}));
    heap.fail = false;
    assert(w95_layout_add_widget(tree, (s_w95_cell){0}, (s_w95_layout_hint){0}));
    heap.fail = true;
    assert(!w95_layout_arrange(tree, (s_w95_rect){0}));
    heap.fail = false;
    assert(w95_layout_arrange(tree, (s_w95_rect){0}));
    heap.fail = true;
    assert(w95_layout_arrange(tree, (s_w95_rect){0}));
    assert(!w95_layout_track(tree, false, 30, (s_w95_dimension){0}, 1));
    w95_layout_destroy(tree);
    assert(!heap.live);
}

/*========================================================================*/

static void layout_client_frames(void){
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    s_w95_rect previous = {0};

    for(int frame = 0; frame < 5; ++frame){
        int width = frame < 3 ? 250 : 400;
        w95_begin_frame(ctx, width, 180, NULL);
        assert(w95_layout_grid(ctx, 3));
        s_w95_layout_tree *tree = w95_layout_tree_current(ctx);
        w95_layout_spacing(tree, 2, 3);
        w95_layout_next_cell(ctx, (s_w95_cell){.column_span = 2});
        w95_label(ctx, "Device name");
        s_w95_rect title = w95_last_rect(ctx);
        w95_button(ctx, "Apply");
        s_w95_rect button = w95_last_rect(ctx);
        w95_layout_next_cell(ctx, (s_w95_cell){.row = 1, .column_span = 3});
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.y.policy = W95_SIZE_EXPANDING});
        assert(w95_panel_begin(ctx, "Options", 3));
        w95_label(ctx, frame >= 2 ? "A longer device name" : "Name");
        w95_end_container(ctx);
        s_w95_rect panel = w95_last_rect(ctx);
        w95_end_frame(ctx);
        assert(!w95_error(ctx));

        if(frame > 0){
            assert(title.w > 0 && title.x + title.w <= button.x);
            assert(panel.w == width && panel.h > 0 && panel.y >= title.y + title.h);

            if(frame == 3){
                assert(panel.w > previous.w);
            }
        }

        previous = panel;
    }

    w95_destroy(ctx);
}

/*========================================================================*/

static void layout_grid_changes(void){
    s_w95 *ctx = w95_create(NULL);

    //<----- expected positions are row-major indices in the three automatic columns.
    const struct{
        int explicit_index;
        s_w95_cell cell;
        int positions[4];
    } cases[] = {
        { 0, {.column_span = 2},                              {0, 2, 3, -1}},
        { 0, {.column_span = 2},                              {0, 2, 3,  4}},
        {-1, {0},                                             {0, 1, 2,  3}},
        { 1, {.column = 1, .row_span = 2, .column_span = 2},  {0, 1, 3,  6}},
        { 1, {.column = 1, .row_span = 2, .column_span = 2},  {0, 1, 3,  6}},
        { 1, {.row = 1, .row_span = 2, .column_span = 2},     {0, 3, 1,  2}},
        { 0, {.column = 2, .column_span = 2},                 {2, 0, 1,  3}}
    };

    assert(ctx);

    for(size_t frame = 0; frame < sizeof(cases) / sizeof(*cases); ++frame){
        w95_begin_frame(ctx, 240, 90, NULL);
        assert(w95_layout_grid(ctx, 3));
        s_w95_layout_tree *grid = w95_layout_tree_current(ctx);
        w95_layout_spacing(grid, 0, 0);

        for(int i = 0; i < 3; ++i){
            assert(w95_layout_track(grid, false, i, (s_w95_dimension){.preferred = 80, .policy = W95_SIZE_FIXED}, 0));
            assert(w95_layout_track(grid, true, i, (s_w95_dimension){.preferred = 30, .policy = W95_SIZE_FIXED}, 0));
        }

        for(int i = 0; i < 4 && cases[frame].positions[i] >= 0; ++i){
            int position = cases[frame].positions[i];

            if(i == cases[frame].explicit_index){
                w95_layout_next_cell(ctx, cases[frame].cell);
            }

            s_w95_rect slot = w95_layout_slot(ctx);
            assert(slot.x == position % 3 * 80 && slot.y == position / 3 * 30);
            assert(slot.w > 0 && slot.h > 0);
        }

        w95_end_frame(ctx);
        assert(!w95_error(ctx));
    }

    w95_begin_frame(ctx, 240, 90, NULL);
    assert(w95_layout_grid(ctx, 2));
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.minimum = 80, .x.maximum = 40});
    assert(!w95_layout_slot(ctx).w && w95_error(ctx));
    assert(w95_layout_slot(ctx).x == 0);
    w95_end_frame(ctx);
    w95_destroy(ctx);
}

/*========================================================================*/

static void layout_replaced_container(void){
    s_w95 *ctx = w95_create(NULL);
    s_w95_rect button = {0};
    assert(ctx);

    for(int frame = 0; frame < 4; ++frame){
        w95_begin_frame(ctx, 420, 200, NULL);

        if(frame == 1 || frame == 2){
            assert(w95_panel_begin(ctx, "Options", 0));
            w95_layout_spacer(ctx, (s_w95_layout_hint){.x.minimum = 240, .y.minimum = 130});
            w95_end_container(ctx);
        }else{
            w95_button(ctx, "Expand all");
            s_w95_rect rect = w95_last_rect(ctx);

            if(!frame){
                button = rect;
                assert(button.w < 240 && button.h == w95_style(ctx)->control_h);
            }else{
                assert(rect.w == button.w && rect.h == button.h);
            }
        }

        w95_end_frame(ctx);
        assert(!w95_error(ctx));
    }

    w95_destroy(ctx);
}

/*========================================================================*/

static void layout_deep_clients(void){
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    w95_begin_frame(ctx, 260, 100, NULL);

    for(int i = 0; i < 128; ++i){
        assert(w95_panel_begin(ctx, "child", 0));
    }

    w95_button(ctx, "Leaf");
    assert(w95_last_rect(ctx).w > 0);

    for(int i = 0; i < 128; ++i){
        w95_end_container(ctx);
    }

    w95_end_frame(ctx);
    assert(!w95_error(ctx));
    w95_destroy(ctx);
}

/*========================================================================*/

static void layout_clip_rect(void){
    s_w95 *ctx = w95_create(NULL);
    s_w95_scroll offset = {.y = 24};
    assert(ctx && !w95_clip_rect(NULL).w && !w95_clip_rect(ctx).w);
    w95_begin_frame(ctx, 120, 70, NULL);
    assert(w95_scroll_panel_begin(ctx, "scrolling", 0, 200, &offset));
    s_w95_rect canvas = w95_client_rect(ctx);
    s_w95_rect clip = w95_clip_rect(ctx);
    assert(canvas.y == clip.y - 24 && canvas.h == 200);
    assert(clip.x == 2 && clip.y == 2 && clip.w == 116 - w95_style(ctx)->scrollbar && clip.h == 66);

    assert(w95_push_clip(ctx, (s_w95_rect){0, 10, 52, 80}));
    s_w95_rect inner = w95_clip_rect(ctx);
    assert(inner.x == 2 && inner.y == 10 && inner.w == 50 && inner.h == 58);
    assert(w95_push_clip(ctx, (s_w95_rect){60, 10, 8, 8}));
    assert(!w95_clip_rect(ctx).w);
    w95_pop_clip(ctx);
    assert(w95_clip_rect(ctx).w == inner.w);
    w95_pop_clip(ctx);
    assert(w95_clip_rect(ctx).w == clip.w);
    w95_scroll_panel_end(ctx);
    assert(w95_clip_rect(ctx).w == 120 && w95_clip_rect(ctx).h == 70);
    w95_end_frame(ctx);
    assert(!w95_clip_rect(ctx).w && !w95_error(ctx));
    w95_destroy(ctx);
}

/*========================================================================*/

static void layout_scroll_contents(void){
    s_w95 *ctx = w95_create(NULL);
    s_w95_scroll offset = {0};
    assert(ctx);

    for(int frame = 0; frame < 6; ++frame){
        w95_begin_frame(ctx, 120, 70, NULL);
        assert(w95_scroll_panel_begin(ctx, "scrolling", 0, 0, &offset));
        s_w95_rect canvas = w95_client_rect(ctx);
        int count = frame < 3 ? 5 : 1;

        for(int i = 0; i < count; ++i){
            w95_button(ctx, "Row");
        }

        if(frame == 2){
            assert(canvas.h >= 5 * w95_style(ctx)->control_h);
            assert(canvas.w < 116);
        }else if(frame == 5){
            assert(canvas.h == 66 && canvas.w == 116);
        }

        w95_scroll_panel_end(ctx);
        w95_end_frame(ctx);
        assert(!w95_error(ctx));
    }

    w95_destroy(ctx);
}

/*========================================================================*/

static void layout_resized_input(void){
    s_w95 *ctx = w95_create(NULL);
    s_w95_rect target = {0};
    s_w95_rect original = {0};
    assert(ctx);

    for(int frame = 0; frame < 8; ++frame){
        int width = frame < 2 ? 200 : 420;
        s_w95_input input = {.time = (double)frame};
        s_w95_rect pointer = frame < 4 ? original : target;
        input.mx = pointer.x + pointer.w / 2;
        input.my = pointer.y + pointer.h / 2;
        input.pressed[W95_MOUSE_LEFT] = frame == 2 || frame == 4;
        input.down[W95_MOUSE_LEFT] = input.pressed[W95_MOUSE_LEFT];
        input.released[W95_MOUSE_LEFT] = frame == 3 || frame == 5;
        input.key[W95_KEY_TAB] = frame == 6;
        input.key[W95_KEY_ENTER] = frame == 7;
        w95_begin_frame(ctx, width, 80, &input);
        assert(w95_layout_box(ctx, W95_LAYOUT_HBOX));
        w95_layout_spacer(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING});
        bool first = w95_button(ctx, "First");
        target = w95_last_rect(ctx);
        bool second = w95_button(ctx, "Second");
        w95_end_frame(ctx);
        assert(!w95_error(ctx));

        if(frame == 1){
            original = target;
            assert(original.w > 0 && original.h > 0);
        }

        if(frame >= 2){
            assert(target.x > original.x + original.w && target.w == original.w);
        }

        assert(first == (frame == 5));
        assert(second == (frame == 7));
    }

    w95_destroy(ctx);
}

/*========================================================================*/

static void layout_check_paint(s_w95_draw_data draw, s_w95_rect slot){
    for(size_t c = 0; c < draw.command_count; ++c){
        const s_w95_command *cmd = &draw.commands[c];

        for(size_t i = 0; i < cmd->count; i += 3u){
            s_w95_vertex v = draw.vertices[draw.indices[cmd->first + i]];
            float left = v.x;
            float top = v.y;
            float right = left;
            float bottom = top;

            for(size_t j = 1; j < 3u; ++j){
                v = draw.vertices[draw.indices[cmd->first + i + j]];
                left = v.x < left ? v.x : left;
                top = v.y < top ? v.y : top;
                right = v.x > right ? v.x : right;
                bottom = v.y > bottom ? v.y : bottom;
            }

            left = left < cmd->clip.x ? cmd->clip.x : left;
            top = top < cmd->clip.y ? cmd->clip.y : top;
            right = right > cmd->clip.x + cmd->clip.w ? cmd->clip.x + cmd->clip.w : right;
            bottom = bottom > cmd->clip.y + cmd->clip.h ? cmd->clip.y + cmd->clip.h : bottom;

            if(left < right && top < bottom){
                assert(left >= slot.x && top >= slot.y && right <= slot.x + slot.w && bottom <= slot.y + slot.h);
            }
        }
    }
}

/*========================================================================*/

static void layout_clipped_controls(void){
    s_w95 *ctx = w95_create(NULL);
    s_w95_layout_tree *tree = w95_layout_create(W95_LAYOUT_GRID);
    s_w95_dimension one = {.preferred = 1, .policy = W95_SIZE_FIXED};
    uint64_t item = w95_layout_add_widget(tree, (s_w95_cell){0}, (s_w95_layout_hint){.x = one, .y = one});
    assert(ctx && item);

    for(int width = 0; width < 2; ++width){
        w95_layout_margins(tree, 24 - width, 10, 0, 0);

        for(int control = 0; control < 5; ++control){
            for(int edge = 0; edge < 2; ++edge){
                s_w95_input input = {.mx = 24 - width, .my = 12};
                input.pressed[0] = input.down[0] = !edge;
                input.released[0] = edge;
                w95_begin_frame(ctx, 24, 24, &input);
                assert(w95_layout_bind(ctx, tree) && w95_layout_select(ctx, tree, item));
                s_w95_rect slot = w95_layout_geometry(tree, item);
                assert(slot.w == width && slot.h == 1);

                switch(control){
                    case 0: {
                        bool checked = true;
                        assert(!w95_checkbox(ctx, "Enabled", &checked) && checked);
                        break;
                    }
                    case 1: {
                        int value = 0;
                        assert(!w95_radio(ctx, "Selected", &value, 0));
                        break;
                    }
                    case 2:
                        w95_separator(ctx);
                        break;
                    case 3:
                        if(w95_group_begin(ctx, "Options")){
                            w95_group_end(ctx);
                        }
                        break;
                    default: {
                        const s_w95_tab tabs[] = {{.label = "Details"}, {.label = "Settings"}};
                        int tab = 0;

                        if(w95_tabs_begin(ctx, "tabs", tabs, 2, &tab)){
                            w95_tabs_end(ctx);
                        }

                        assert(tab == 0);
                        break;
                    }
                }

                w95_end_frame(ctx);
                layout_check_paint(w95_draw_data(ctx), slot);
                assert(!w95_error(ctx));
            }
        }
    }

    w95_layout_destroy(tree);
    w95_destroy(ctx);
}

/*========================================================================*/

static void layout_region_lifetime(void){
    s_w95 *ctx = w95_create(NULL);
    s_w95_split_region left;
    s_w95_split_region right;
    int position = 24;
    assert(ctx);
    w95_begin_frame(ctx, 80, 50, NULL);
    w95_splitter(ctx, "panes", true, &position, 0, 0, &left, &right);
    assert(!w95_popup_client_begin(ctx, "closed", 0));
    assert(w95_split_region_begin(ctx, "left", left, 0));
    assert(!w95_split_region_begin(ctx, "wrong parent", right, 0));
    w95_end_container(ctx);
    assert(w95_split_region_begin(ctx, "right", right, 0));
    w95_end_container(ctx);
    w95_end_frame(ctx);
    w95_begin_frame(ctx, 80, 50, NULL);
    assert(!w95_split_region_begin(ctx, "expired", left, 0));
    assert(!w95_split_region_bounds(ctx, right).w);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));
    w95_destroy(ctx);
}

/*========================================================================*/

static void layout_bound_clients(void){
    s_w95 *ctx = w95_create(NULL);
    s_w95_layout_tree *root = w95_layout_create(W95_LAYOUT_GRID);
    s_w95_layout_tree *nested = w95_layout_create(W95_LAYOUT_VBOX);
    uint64_t item = w95_layout_add_widget(nested, (s_w95_cell){0}, (s_w95_layout_hint){0});
    assert(ctx && item && w95_layout_add_layout(root, (s_w95_cell){0}, nested));
    w95_begin_frame(ctx, 200, 80, NULL);
    assert(!w95_layout_select(ctx, nested, item));
    assert(w95_layout_bind(ctx, root));
    assert(w95_layout_select(ctx, nested, item));
    assert(w95_panel_begin(ctx, "nested client", 0));
    assert(!w95_layout_select(ctx, nested, item));
    w95_end_container(ctx);
    w95_end_frame(ctx);
    w95_begin_frame(ctx, 200, 80, NULL);
    assert(!w95_layout_select(ctx, nested, item));
    w95_end_frame(ctx);
    w95_destroy(ctx);
    w95_layout_destroy(root);
}

/*========================================================================*/

static void layout_window_minimum(void){
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);

    for(int frame = 0; frame < 4; ++frame){
        w95_begin_frame(ctx, 600, 400, NULL);
        unsigned flags = W95_WINDOW_TITLE | W95_WINDOW_BORDER | W95_WINDOW_RESIZE | W95_WINDOW_LAYOUT_MINIMUM;
        assert(w95_begin_window(ctx, "Measured dialog", (s_w95_rect){0, 0, 120, 80}, NULL, flags));
        assert(w95_layout_box(ctx, W95_LAYOUT_VBOX));
        assert(!w95_layout_grid(ctx, INT_MAX));
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.minimum = 220, .y.minimum = 100});
        w95_label(ctx, "Document");
        s_w95_rect client = w95_client_rect(ctx);
        w95_end_window(ctx);
        w95_end_frame(ctx);
        assert(!w95_error(ctx));

        if(frame == 0){
            assert(w95_layout_pending(ctx));
        }else if(frame >= 2){
            assert(client.w >= 220 && client.h >= 100);
            assert(!w95_layout_pending(ctx));
        }
    }

    w95_destroy(ctx);
}

/*========================================================================*/

void test_layout(void){
    layout_clipped_controls();
    layout_region_lifetime();
    layout_box_sizes();
    layout_policies();
    layout_grid();
    layout_children();
    layout_extremes();
    layout_allocation();
    layout_client_frames();
    layout_grid_changes();
    layout_replaced_container();
    layout_resized_input();
    layout_deep_clients();
    layout_window_minimum();
    layout_bound_clients();
    layout_clip_rect();
    layout_scroll_contents();
}
