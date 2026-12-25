#define W95_IMPLEMENTATION
#include "../w95.h"
#include "../w95.h"

void test_layout(void);
void test_extended_controls(void);
void test_hierarchy(void);
void test_code_editor(void);
void test_arrangement(void);
void test_sheet_model(void);
void test_sheet_edit(void);
void test_sheet_view(void);
void test_windows(void);
void test_focus_management(void);
void test_widgets(void);
void test_navigation(void);
void test_value_controls(void);
void test_dialog_controls(void);
void test_views(void);
void test_editors(void);
void test_meters(void);
void test_file_dialog(void);
void test_properties(void);
void test_commands(void);
void test_logs(void);
void test_series(void);
void test_plot_engine(void);
void test_plot_charts(void);
void test_plot_fields(void);
void test_plot_spatial(void);
void test_plot_analysis(void);
void test_plot_layout(void);

typedef struct{
    size_t calls;
    size_t fail_at;
    size_t live;
} s_test_heap;

/*========================================================================*/

static void *test_alloc(void *user, size_t size){
    s_test_heap *heap = user;
    ++heap->calls;

    if(heap->fail_at && heap->calls >= heap->fail_at){
        return NULL;
    }

    void *ptr = malloc(size);

    if(ptr){
        ++heap->live;
    }

    return ptr;
}

/*========================================================================*/

static void test_free(void *user, void *ptr){
    s_test_heap *heap = user;
    assert(heap->live);
    --heap->live;
    free(ptr);
}

/*========================================================================*/

static void test_ids_and_layout(s_w95 *ctx){
    s_w95_id previous[3] = {0};

    for(int frame = 0; frame < 3; ++frame){
        w95_begin_frame(ctx, 200, 100, NULL);
        w95_layout_margins(w95_layout_tree_current(ctx), 10, 5, 20, 5);
        assert(w95_panel_begin(ctx, "Inspector", 4));
        assert(w95_layout_box(ctx, W95_LAYOUT_HBOX));
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 30, .policy = W95_SIZE_FIXED}, .y = {.preferred = 22, .policy = W95_SIZE_FIXED}});
        s_w95_rect r = w95_layout_slot(ctx);
        assert(r.x == 14 && r.y == 9 && r.w == 30);
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 40, .policy = W95_SIZE_FIXED}, .y = {.preferred = 18, .policy = W95_SIZE_FIXED}});
        r = w95_layout_slot(ctx);
        assert(r.x == 48 && r.y == 9 && r.w == 40);
        s_w95_id ids[3];
        ids[0] = w95_id(ctx, "Run");
        ids[1] = w95_id(ctx, "Run");
        assert(w95_push_id(ctx, "another row"));
        ids[2] = w95_id(ctx, "Run");
        w95_pop_id(ctx);
        assert(ids[0] && ids[0] != ids[1] && ids[1] != ids[2] && ids[2] != ids[0]);

        for(int i = 0; i < 3; ++i){
            int *value = w95_state(ctx, ids[i], sizeof(*value));
            assert(value && *value == frame);
            ++*value;

            if(frame){
                assert(ids[i] == previous[i]);
            }

            previous[i] = ids[i];
        }

        assert(w95_push_clip(ctx, (s_w95_rect){0, 0, 40, 30}));
        w95_fill(ctx, (s_w95_rect){0, 0, 10, 5}, 0xffffffffu);
        w95_fill(ctx, (s_w95_rect){9, 4, 20, 15}, 0xffffffffu);
        w95_triangle(ctx, 14, 8, 25, 25, 14, 25, 0xffffffffu);
        w95_pop_clip(ctx);
        w95_end_container(ctx);
        w95_end_frame(ctx);
        assert(!w95_error(ctx));
        s_w95_draw_data data = w95_draw_data(ctx);
        assert(data.command_count == 1 && data.vertex_count == 7 && data.index_count == 9);
        assert(data.commands[0].clip.x == 10 && data.commands[0].clip.y == 5);
        assert(data.commands[0].clip.w == 30 && data.commands[0].clip.h == 25);

        for(size_t i = 0; i < data.index_count; ++i){
            assert(data.indices[i] < data.vertex_count);
        }
    }
}

/*========================================================================*/

static void test_wrapped_height(s_w95 *ctx){
    w95_begin_frame(ctx, 300, 200, NULL);
    int width = w95_text_width(ctx, "three");
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = width, .policy = W95_SIZE_FIXED}});
    w95_label_ex(ctx, "one two three", W95_LEFT, w95_style(ctx)->text, 0u, true);
    assert(w95_last_rect(ctx).h == 3 * (W95_FONT_LINE + 1));
    width = w95_text_width(ctx, "W\tX");
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = width, .policy = W95_SIZE_FIXED}});
    w95_label_ex(ctx, "W\tX", W95_LEFT, w95_style(ctx)->text, 0u, true);
    assert(w95_last_rect(ctx).h == W95_FONT_LINE + 1);
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = width - 1, .policy = W95_SIZE_FIXED}});
    w95_label_ex(ctx, "W\tX", W95_LEFT, w95_style(ctx)->text, 0u, true);
    assert(w95_last_rect(ctx).h == 2 * (W95_FONT_LINE + 1));
    w95_end_frame(ctx);
    assert(!w95_error(ctx));
}

/*========================================================================*/

static void test_clipped_text(s_w95 *ctx){
    const char text[] = "WjWWWW\tWW\nA\0B";
    int width = w95_text_width(ctx, "W");
    w95_begin_frame(ctx, width, 3 * W95_FONT_LINE, NULL);
    w95_text_n(ctx, 0, 0, text, sizeof(text), W95_COLOR_INDIGO);
    w95_end_frame(ctx);
    s_w95_draw_data draw = w95_draw_data(ctx);

    //<----- the j starts at the clip edge but its ink extends left. the next line also remains visible.
    assert(draw.vertex_count == 12);
    assert(draw.vertices[4].x == width - 1 && draw.vertices[8].y >= W95_FONT_LINE);
    assert(w95_text_width_n(ctx, text, sizeof(text)) == w95_text_width(ctx, "WjWWWW\tWW"));

    //<----- a byte-counted slice can end inside the skipped tail, before the next newline.
    w95_begin_frame(ctx, width, 3 * W95_FONT_LINE, NULL);
    w95_text_n(ctx, 0, 0, text, 5, W95_COLOR_INDIGO);
    w95_end_frame(ctx);
    assert(w95_draw_data(ctx).vertex_count == 8 && !w95_error(ctx));
}

/*========================================================================*/

static void test_button_clipping(s_w95 *ctx){
    for(int narrow = 0; narrow < 2; ++narrow){
        w95_begin_frame(ctx, 200, 60, NULL);
        assert(w95_push_clip(ctx, (s_w95_rect){0, 0, 150, 40}));
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = narrow ? 9 : 80, .policy = W95_SIZE_FIXED}});
        w95_button(ctx, "W");
        s_w95_rect button = w95_last_rect(ctx);
        w95_pop_clip(ctx);
        w95_end_frame(ctx);
        assert(!w95_error(ctx));

        //<----- a fully visible caption shares the bevel's command. partial ink needs the inset scissor.
        s_w95_draw_data draw = w95_draw_data(ctx);
        assert(draw.command_count == (narrow ? 2u : 1u));
        assert(draw.commands[0].clip.w == 150);

        if(narrow){
            assert(draw.commands[1].clip.x == button.x + 3 && draw.commands[1].clip.w == button.w - 6);
            assert(draw.commands[1].count == 6);
        }
    }
}

/*========================================================================*/

static void test_label_clipping(void){
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    w95_begin_frame(ctx, 200, 80, NULL);
    assert(w95_push_clip(ctx, (s_w95_rect){0, 0, 120, 74}));
    w95_label(ctx, "One");
    w95_label(ctx, "Two");
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 3, .policy = W95_SIZE_FIXED}});
    w95_label(ctx, "W");
    s_w95_rect narrow = w95_last_rect(ctx);
    w95_pop_clip(ctx);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));

    //<----- adjacent labels share the parent clip until a glyph crosses its own edge.
    s_w95_draw_data draw = w95_draw_data(ctx);
    assert(draw.vertex_count == 28 && draw.command_count == 2);
    assert(draw.commands[0].clip.w == 120 && draw.commands[0].count == 36);
    assert(draw.commands[1].clip.x == narrow.x && draw.commands[1].clip.w == 3);
    assert(draw.commands[1].count == 6);
    w95_destroy(ctx);
}

/*========================================================================*/

static void test_clipped_edges(s_w95 *ctx){
    w95_begin_frame(ctx, 32, 32, NULL);
    assert(w95_push_clip(ctx, (s_w95_rect){5, 5, 8, 8}));
    w95_focus_ring(ctx, (s_w95_rect){INT_MAX - 1, INT_MAX - 1, 7, 7});
    w95_focus_ring(ctx, (s_w95_rect){-1, 6, INT_MAX, 3});
    w95_focus_ring(ctx, (s_w95_rect){6, -2, 3, INT_MAX});
    w95_outline(ctx, (s_w95_rect){10, 10, INT_MAX, INT_MAX}, W95_COLOR_INDIGO);
    w95_pop_clip(ctx);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));

    //<----- clipping skips the hidden prefix without moving the dots to the other pixel parity.
    s_w95_draw_data draw = w95_draw_data(ctx);
    assert(draw.vertex_count == (16 + 2) * 4);

    for(int i = 0; i < 16; ++i){
        const s_w95_vertex *v = &draw.vertices[i * 4];
        assert(v->x >= 5 && v->x < 13 && v->y >= 5 && v->y < 13);
        assert(((int)v->x & 1) == (i < 8) && !((int)v->y & 1));
    }
}

/*========================================================================*/

static void test_focus(s_w95 *ctx){
    s_w95_input input = {0};

    for(int step = 0; step < 6; ++step){
        input.key[W95_KEY_TAB] = step == 1 || step == 2 || step == 4;
        input.shift = step == 4;
        input.key[W95_KEY_ENTER] = step == 3 || step == 5;
        w95_begin_frame(ctx, 200, 100, &input);
        bool a = w95_button(ctx, "Start##one");
        w95_set_disabled(ctx, true);
        assert(!w95_button(ctx, "Start##disabled"));
        w95_set_disabled(ctx, false);
        bool b = w95_button(ctx, "Start##two");
        assert(a == (step == 5) && b == (step == 3));
        w95_end_frame(ctx);
        assert(!w95_error(ctx));
    }
}

/*========================================================================*/

static void allocation_plot(s_w95 *ctx){
    static const double samples[] = {-1, 2, 5, 7};
    const s_w95_series styles[] = {{.label = "Low", .order = 2}, {.label = "High", .order = 1}};
    s_w95_xy group[] = {w95_xy(NULL, samples, 4), w95_xy(NULL, samples, 3)};

    w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = 170, .policy = W95_SIZE_FIXED}});
    if(w95_subplots_begin(ctx, "Plot allocation", 1, 1, 2, NULL, NULL, W95_SUBPLOT_LEGEND)){
        if(w95_subplot_cell(ctx, 0, 0) && w95_plot_begin(ctx, "Samples", 0)){
            w95_plot_bar_groups(ctx, styles, group, 2, 0.75, true, false);
            w95_plot_histogram(ctx, (s_w95_series){.label = "Counts"}, w95_values(samples, 4), 4, (s_w95_range){-2, 8}, 0);
            w95_plot_end(ctx);
        }

        w95_subplots_end(ctx);
    }
}

/*========================================================================*/

static void test_allocation_failures(void){
    for(size_t fail_at = 1; fail_at < 64; ++fail_at){
        s_test_heap heap = {.fail_at = fail_at};
        s_w95_allocator allocator = {&heap, test_alloc, test_free};
        s_w95 *ctx = w95_create(&allocator);

        if(ctx){
            for(int pass = 0; pass < 4; ++pass){
                size_t before = heap.calls;
                w95_begin_frame(ctx, 320, 200, NULL);
                w95_button(ctx, "Button");
                s_w95_id id = w95_id(ctx, "value");

                if(id){
                    w95_state(ctx, id, 17);
                }

                allocation_plot(ctx);
                w95_end_frame(ctx);

                if(pass == 3){
                    assert(heap.calls == before);
                }

                if(pass && !heap.fail_at){
                    assert(!w95_error(ctx));
                }

                heap.fail_at = 0;
            }

            w95_destroy(ctx);
        }

        assert(heap.live == 0);
    }
}

/*========================================================================*/

int main(void){
    s_test_heap heap = {0};
    s_w95_allocator allocator = {&heap, test_alloc, test_free};
    s_w95 *ctx = w95_create(&allocator);
    assert(ctx);
    test_ids_and_layout(ctx);
    test_wrapped_height(ctx);
    test_clipped_text(ctx);
    test_button_clipping(ctx);
    test_label_clipping();
    test_clipped_edges(ctx);
    test_focus(ctx);
    assert(w95_text_width(ctx, "Wi") > w95_text_width(ctx, "ii"));
    assert(w95_text_width(ctx, "é") > 0);
    assert(w95_text_width(ctx, "\xf0\x9f\xa6\x89") == w95_text_width(ctx, "\xff"));
    w95_destroy(ctx);
    assert(heap.live == 0);
    test_allocation_failures();
    test_sheet_model();
    test_sheet_edit();
    test_sheet_view();
    test_windows();
    test_focus_management();
    test_widgets();
    test_navigation();
    test_value_controls();
    test_dialog_controls();
    test_views();
    test_editors();
    test_layout();
    test_extended_controls();
    test_hierarchy();
    test_code_editor();
    test_arrangement();
    test_meters();
    test_file_dialog();
    test_properties();
    test_commands();
    test_logs();
    test_series();
    test_plot_engine();
    test_plot_charts();
    test_plot_fields();
    test_plot_spatial();
    test_plot_analysis();
    test_plot_layout();
    puts("All core, window, widget and plotting tests passed.");

    return 0;
}
