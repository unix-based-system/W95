#define W95_IMPLEMENTATION
#include "../w95.h"
#include "layout_fixture.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

/*========================================================================*/

static void test_transitions(s_w95 *ctx){
    s_w95_transition t = {0};
    w95_begin_frame(ctx, 600, 460, &(s_w95_input){.time = 1});
    assert(w95_transition(ctx, &t, 0, 2, W95_EASE_IN) == 0 && !t.running);
    assert(w95_transition(ctx, &t, 8, 2, W95_EASE_IN) == 0 && t.running);
    w95_end_frame(ctx);
    w95_begin_frame(ctx, 600, 460, &(s_w95_input){.time = 2});
    assert(w95_transition(ctx, &t, 4, 1, W95_EASE_LINEAR) == 2 && t.running);
    w95_end_frame(ctx);
    w95_begin_frame(ctx, 600, 460, &(s_w95_input){.time = 2.5});
    assert(w95_transition(ctx, &t, 4, 1, W95_EASE_LINEAR) == 3 && t.running);
    assert(w95_push_int(ctx, W95_STYLE_REDUCE_MOTION, 1));
    assert(w95_transition(ctx, &t, 4, 1, W95_EASE_LINEAR) == 4 && !t.running);
    assert(w95_style_pop(ctx));
    assert(w95_transition_color(0, UINT32_MAX, .5) == 0x7f7f7f7fu);
    w95_end_frame(ctx);
}

/*========================================================================*/

static bool validate_step(int at, void *user){
    assert(at == 0 || at == 2);

    return *(const bool *)user;
}

/*========================================================================*/

static void test_wizard(s_w95 *ctx){
    const s_w95_wizard_step steps[] = {
        {.title = "Device", .validate = validate_step},
        {.title = "Hidden", .hidden = true},
        {.title = "Setup", .optional = true, .validate = validate_step},
        {.title = "Review"}
    };
    bool valid = false;
    int at = 1;
    assert(w95_wizard_move(steps, 4, &at, W95_WIZARD_NEXT, &valid) == W95_WIZARD_INVALID && at == 0);
    assert(w95_wizard_move(steps, 4, &at, W95_WIZARD_SKIP, &valid) == W95_WIZARD_INVALID);
    valid = true;
    assert(w95_wizard_move(steps, 4, &at, W95_WIZARD_NEXT, &valid) == W95_WIZARD_NEXT && at == 2);
    assert(w95_wizard_move(steps, 4, &at, W95_WIZARD_BACK, &valid) == W95_WIZARD_BACK && at == 0);
    assert(w95_wizard_move(steps, 4, &at, W95_WIZARD_NEXT, &valid) == W95_WIZARD_NEXT && at == 2);
    valid = false;
    assert(w95_wizard_move(steps, 4, &at, W95_WIZARD_SKIP, &valid) == W95_WIZARD_SKIP && at == 3);
    assert(w95_wizard_move(steps, 4, &at, W95_WIZARD_NEXT, &valid) == W95_WIZARD_FINISH);
    assert(w95_wizard_move(steps, 4, &at, W95_WIZARD_CANCEL, &valid) == W95_WIZARD_CANCEL);

    for(int i = 0; i < 3; ++i){
        w95_begin_frame(ctx, 640, 480, NULL);
        assert(w95_wizard(ctx, "Device", steps, 4, &at, &valid) == W95_WIZARD_IDLE);
        w95_end_frame(ctx);
        assert(!w95_error(ctx));
    }
}

/*========================================================================*/

static void test_modern(s_w95 *ctx){
    int selected = 0;
    int current = 0;
    int notice = -1;
    s_w95_notice messages[] = {{"One", 2, false}, {"Two", 0, true}};
    const char *names[] = {"One", "Two"};
    s_w95_check_item items[] = {{.label = "Blue"}, {.label = "Green"}};

    for(int theme = 0; theme < W95_THEME_CUSTOM; ++theme){
        assert(w95_theme_apply(ctx, theme));

        for(int frame = 0; frame < 4; ++frame){
            w95_begin_frame(ctx, 640, 480, &(s_w95_input){.time = frame});
            assert(w95_push_clip(ctx, (s_w95_rect){0, 0, 500, 300}));
            w95_segments(ctx, "switch", names, 2, &selected, false);
            w95_metric_card(ctx, "Pulse", "2 Hz", "Measured");
            w95_skeleton(ctx, .5f);
            w95_multi_combo(ctx, "Filters", items, 2, &current);
            w95_notification_center(ctx, "Notifications", messages, 2, &notice);
            w95_pop_clip(ctx);
            assert(w95_toasts(ctx, messages, 2, 1) == (frame < 2));
            w95_end_frame(ctx);
            assert(!w95_error(ctx));
            assert(w95_draw_data(ctx).vertex_count);
        }
    }

    assert(w95_theme_apply(ctx, W95_THEME_CLASSIC));
}

/*========================================================================*/

static void curve_changed(int index, s_w95_knot before, s_w95_knot after, void *user){
    assert(index == 1);
    assert(before.point.x != after.point.x || before.point.y != after.point.y);
    ++*(int *)user;
}

/*========================================================================*/

static void test_curves(s_w95 *ctx){
    int edits = 0;
    s_w95_knot knots[] = {
        {.point = {0, 0}, .outgoing = 1},
        {.point = {1, 1}, .incoming = 0},
        {.point = {2, 2}}
    };
    s_w95_curve c = {.knots = knots, .count = 3, .selected = -1, .changed = curve_changed, .user = &edits};
    assert(w95_curve_valid(&c));
    assert(w95_curve_eval(&c, .5) == .5 && w95_curve_eval(&c, 3) == 2);
    c.interpolation = W95_CURVE_STEP;
    assert(w95_curve_eval(&c, .5) == 0 && w95_curve_eval(&c, 1) == 1);
    c.interpolation = W95_CURVE_BEZIER;
    assert(w95_curve_eval(&c, .5) == .875);
    c.interpolation = W95_CURVE_HERMITE;
    assert(fabs(w95_curve_eval(&c, .5) - .625) < 1e-12);
    c.interpolation = W95_CURVE_SPLINE;
    assert(fabs(w95_curve_eval(&c, .5) - .5) < 1e-12);
    c.interpolation = W95_CURVE_HERMITE;
    knots[0].outgoing = 20;
    c.increasing = true;
    double previous = 0;

    for(int i = 0; i <= 200; ++i){
        double y = w95_curve_eval(&c, .01 * i);
        assert(y >= previous && y <= 2);
        previous = y;
    }

    c.snap = (s_w95_point){.25, .25};
    c.y_limits = (s_w95_range){0, 1.75};
    assert(w95_curve_edit(&c, 1, (s_w95_knot){.point = {1.33, 3}}));
    assert(knots[1].point.x == 1.25 && knots[1].point.y == 1.75 && edits == 1);
    knots[1].lock_x = true;
    c.read_only = true;
    assert(!w95_curve_edit(&c, 1, (s_w95_knot){.point = {.5, 1}}));
    c.read_only = false;
    assert(w95_curve_edit(&c, 1, (s_w95_knot){.point = {.5, 1}}));
    assert(knots[1].point.x == 1.25 && knots[1].point.y == 1 && edits == 2);
    c.interpolation = W95_CURVE_LINEAR;
    int x = 0;
    int y = 0;

    for(int i = 0; i < 6; ++i){
        s_w95_input input = {.mx = x, .my = y + (i >= 3 ? 36 : 0), .pressed = {i == 2}, .down = {i == 2 || i == 3}, .released = {i == 4}};
        w95_begin_frame(ctx, 600, 400, &input);
        test_layout_fixture(ctx, (s_w95_rect){0, 0, 600, 400});
        assert(w95_plot_begin(ctx, "Curve", W95_PLOT_NO_LEGEND));
        s_w95_axis axis = {.range = {0, 2}, .flags = W95_AXIS_MANUAL};
        w95_plot_axis(ctx, false, 0, axis);
        w95_plot_axis(ctx, true, 0, axis);
        assert(w95_plot_curve(ctx, (s_w95_series){.label = "C"}, &c));
        w95_plot_end(ctx);

        if(i == 1){
            double px, py;
            assert(w95_plot_pixels(ctx, knots[1].point, &px, &py));
            x = (int)round(px);
            y = (int)round(py);
        }

        w95_end_frame(ctx);
        assert(!w95_error(ctx));
    }

    assert(c.selected == 1 && knots[1].point.x == 1.25 && knots[1].point.y < 1 && edits == 3);
    knots[1].point.x = 0;
    assert(!w95_curve_valid(&c) && isnan(w95_curve_eval(&c, NAN)));
}

/*========================================================================*/

static unsigned submit_timeline(s_w95 *ctx, s_w95_timeline *view, s_w95_time_track *tracks, s_w95_input input){
    w95_begin_frame(ctx, 700, 400, &input);
    test_layout_fixture(ctx, (s_w95_rect){0, 0, 600, 240});
    unsigned result = w95_timeline(ctx, "Motion", view, tracks, 2);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));

    return result;
}

/*========================================================================*/

static void test_timeline(s_w95 *ctx){
    uint64_t ids[4];
    s_w95_selection selection = {.ids = ids, .capacity = 4};
    s_w95_timeline view = {.visible = {0, 10}, .range = {2, 5}, .snap = .5, .hierarchy = true, .header_width = 100, .selection = &selection};
    s_w95_time_item items[] = {
        {.id = 4, .start = 1, .end = 3, .kind = W95_TIMELINE_CLIP},
        {.id = 5, .start = 5, .kind = W95_TIMELINE_KEY}
    };
    s_w95_time_track tracks[] = {
        {.label = "Root", .items = items, .count = 2, .ordered = true},
        {.label = "Child", .depth = 1}
    };
    int y = w95_control_height(ctx) * 3 / 2;
    assert(!submit_timeline(ctx, &view, tracks, (s_w95_input){0}));
    unsigned action = submit_timeline(ctx, &view, tracks, (s_w95_input){.mx = 200, .my = y, .pressed = {true}, .down = {true}});
    assert(action & W95_TIMELINE_SELECTION);
    assert(view.selected == 4 && w95_selection_has(&selection, 4));
    action = submit_timeline(ctx, &view, tracks, (s_w95_input){.mx = 250, .my = y, .released = {true}});
    assert((action & W95_TIMELINE_EDIT) && items[0].start == 2 && items[0].end == 4);
    view.read_only = true;
    submit_timeline(ctx, &view, tracks, (s_w95_input){.mx = 250, .my = y, .pressed = {true}, .down = {true}});
    action = submit_timeline(ctx, &view, tracks, (s_w95_input){.mx = 200, .my = y, .released = {true}});
    assert(!(action & W95_TIMELINE_EDIT) && items[0].start == 2);
    submit_timeline(ctx, &view, tracks, (s_w95_input){.mx = 350, .my = y, .ctrl = true, .pressed = {true}, .down = {true}});
    submit_timeline(ctx, &view, tracks, (s_w95_input){.mx = 350, .my = y, .released = {true}});
    assert(selection.count == 2);
    action = submit_timeline(ctx, &view, tracks, (s_w95_input){.mx = 350, .my = y, .wheel_y = 1, .ctrl = true});
    assert((action & W95_TIMELINE_VIEW) && view.visible.min > 0 && view.visible.max < 10);
    view.playing = true;
    view.loop = true;
    view.playhead = 4.5;
    assert(w95_timeline_advance(&view, 7) && view.playhead == 2.5);
    assert(w95_timeline_advance(&view, -1) && view.playhead == 4.5);
    assert(!w95_timeline_advance(&view, NAN));
}

/*========================================================================*/

static void test_diff_samples(void){
    const char *samples[] = {"", "a", "a\n", "\n\n", "a\nb\n", "b\nc\nd\n", "b\nd", "a\n\nc\n", "b\nc\nc\n", "c\na\nb\n"};
    s_w95_code *output = w95_code_create("", NULL);
    int count = (int)(sizeof(samples) / sizeof(*samples));

    for(int a = 0; a < count; ++a){
        for(int b = 0; b < count; ++b){
            for(int c = -1; c < count; ++c){
                s_w95_diff *diff = w95_diff_create(samples[a], samples[b], c < 0 ? NULL : samples[c], NULL);
                assert(diff);
                assert((w95_diff_count(diff) == 0) == (a == b));

                for(int side = 0; side < 2; ++side){
                    for(int i = 0; i < w95_diff_count(diff); ++i){
                        assert(w95_diff_resolve(diff, i, side ? W95_DIFF_RIGHT : W95_DIFF_LEFT));
                    }

                    assert(w95_diff_apply(diff, output));
                    assert(!strcmp(w95_code_text(output), samples[side ? b : a]));
                }

                w95_diff_destroy(diff);
            }
        }
    }

    w95_code_destroy(output);
}

typedef struct{
    int live;
    int until;
} s_test_allocator;

/*========================================================================*/

static void *test_diff_alloc(void *user, size_t bytes){
    s_test_allocator *a = user;

    if(!--a->until){
        return NULL;
    }

    void *p = malloc(bytes);
    a->live += p != NULL;

    return p;
}

/*========================================================================*/

static void test_diff_free(void *user, void *ptr){
    s_test_allocator *a = user;
    a->live -= ptr != NULL;
    free(ptr);
}

/*========================================================================*/

static void test_diff(s_w95 *ctx){
    test_diff_samples();
    const char *base = "alpha\nb\nc\nd\ne\nf\ng\nh\ni\nj\n";
    const char *left = "Alpha\nb\nc\nd\ne\nf\ng\nh\nÍ\nj\n";
    const char *right = "alpha\nb\nC\nd\ne\nf\ng\nh\nï\nj\n";

    for(int i = 1; i < 32; ++i){
        s_test_allocator state = {.until = i};
        s_w95_allocator a = {&state, test_diff_alloc, test_diff_free};
        s_w95_diff *trial = w95_diff_create(left, right, base, &a);
        w95_diff_destroy(trial);
        assert(!state.live);
    }

    s_w95_diff *diff = w95_diff_create(left, right, base, NULL);
    s_w95_code *out = w95_code_create("old", NULL);
    assert(diff && out && w95_diff_count(diff) == 3);
    s_w95_hunk hunk;
    assert(w95_diff_hunk(diff, 0, &hunk) && hunk.choice == W95_DIFF_LEFT && !hunk.conflict);
    assert(w95_diff_hunk(diff, 1, &hunk) && hunk.choice == W95_DIFF_RIGHT && !hunk.conflict);
    assert(w95_diff_hunk(diff, 2, &hunk) && hunk.choice == W95_DIFF_PENDING && hunk.conflict);
    assert(!w95_diff_apply(diff, out) && !strcmp(w95_code_text(out), "old"));
    int current = 2;

    for(unsigned flags = 0; flags < 8; ++flags){
        w95_begin_frame(ctx, 600, 400, NULL);
        assert(!w95_diff_view(ctx, "compare", diff, flags, &current));
        w95_end_frame(ctx);
        assert(!w95_error(ctx));
    }

    assert(w95_diff_resolve(diff, 2, W95_DIFF_RIGHT));
    assert(w95_diff_apply(diff, out));
    assert(!strcmp(w95_code_text(out), "Alpha\nb\nC\nd\ne\nf\ng\nh\nï\nj\n"));
    assert(w95_code_undo(out) && !strcmp(w95_code_text(out), "old"));
    w95_diff_destroy(diff);
    w95_code_destroy(out);
}

/*========================================================================*/

static bool test_console_export(double timestamp, s_w95_log_entry entry, void *user){
    int *count = user;
    ++*count;
    assert(timestamp == *count + 1);
    assert(entry.text && *entry.text && !strchr(entry.text, '\x1b'));

    return true;
}

/*========================================================================*/

static void test_console_paint(s_w95 *ctx, s_w95_rect line, double timestamp, s_w95_log_entry entry, bool selected, bool focused, void *user){
    (void)selected;
    (void)focused;
    assert(line.w && timestamp == 2 && entry.level == W95_LOG_WARNING && !strcmp(entry.text, "Hello"));
    assert(w95_clip_rect(ctx).w <= line.w);
    ++*(int *)user;
}

/*========================================================================*/

static void test_console(s_w95 *ctx){
    for(int i = 1; i < 7; ++i){
        s_test_allocator state = {.until = i};
        s_w95_allocator a = {&state, test_diff_alloc, test_diff_free};
        s_w95_console *trial = w95_console_create(10, 64, 4, &a);
        w95_console_destroy(trial);
        assert(!state.live);
    }

    s_w95_console *c = w95_console_create(2, 32, 4, NULL);
    assert(c);
    assert(!w95_console_append(c, NAN, W95_LOG_INFO, ""));
    assert(!w95_console_append(c, 1, W95_LOG_INFO, "\xff"));
    assert(!w95_console_append(c, 1, W95_LOG_INFO, "bad\nline"));
    assert(!w95_console_append(c, 1, W95_LOG_INFO, "01234567890123456789012345678901"));
    assert(w95_console_append(c, 1, W95_LOG_INFO, "old"));
    assert(w95_console_append(c, 2, W95_LOG_WARNING, "\x1b[1;31mHello\x1b[0m"));
    assert(w95_console_append(c, 3, W95_LOG_INFO, "new"));
    assert(w95_console_count(c) == 2);
    int count = 0;
    assert(w95_console_export(c, test_console_export, &count) && count == 2);
    w95_begin_frame(ctx, 600, 400, NULL);
    count = 0;
    w95_console_view(ctx, "Device", c, (s_w95_log_filter){.levels = W95_LOG_ALL, .search = "hello"}, test_console_paint, &count);
    w95_end_frame(ctx);
    assert(count == 1 && !w95_error(ctx));

    for(int i = 0; i < 9; ++i){
        s_w95_input input = {.mx = 10, .my = 10, .pressed = {i == 2}, .down = {i == 2}, .released = {i == 3}};

        if(i == 4){
            memcpy(input.text, "test", 5);
        }else if(i == 5 || i == 8){
            input.key[W95_KEY_ENTER] = true;
        }else if(i == 7){
            input.ctrl = input.key[W95_KEY_UP] = true;
        }

        w95_begin_frame(ctx, 600, 400, &input);
        const char *cmd = w95_console_prompt(ctx, "console", c, NULL, 0);

        if(i == 5 || i == 8){
            assert(cmd && !strcmp(cmd, "test"));
        }else{
            assert(!cmd);
        }

        w95_console_view(ctx, "Device", c, (s_w95_log_filter){.levels = W95_LOG_ALL}, NULL, NULL);
        w95_end_frame(ctx);
        assert(!w95_error(ctx));
    }

    w95_console_clear(c);
    assert(!w95_console_count(c));
    w95_console_destroy(c);
}

/*========================================================================*/

static bool test_files(void *user, int directory, s_w95_file_listing *listing){
    (void)user;
    static const char *const names[] = {"z.png", "a.txt", "subfolder", "b.PNG"};
    static const int dirs[] = {-1, -1, 1, -1};

    if(directory == 0){
        *listing = (s_w95_file_listing){.names = names, .directories = dirs, .count = 4, .parent = -1, .location = "Root"};

        return true;
    }

    return directory == 1;
}

/*========================================================================*/

static void test_assets(s_w95 *ctx){
    static const char *const extensions[] = {"All", ".png"};
    s_w95_assets view = {.selected = 3, .revision = 1, .extensions = extensions, .extension_count = 2, .type = 1, .order = W95_ASSET_ASCENDING};

    for(int i = 0; i < 4; ++i){
        view.mode = i;
        w95_begin_frame(ctx, 600, 400, NULL);
        assert(w95_asset_browser(ctx, "Device", &view, test_files, NULL));
        assert(view.source && view.selected == 3 && w95_asset_selected(&view, 3));
        assert(w95_asset_source(&view, 0) == 3 && w95_asset_source(&view, 1) == 2 && w95_asset_source(&view, 2) == 0);
        assert(w95_asset_source(&view, 3) == -1);
        w95_end_frame(ctx);
        assert(!w95_error(ctx));
    }

    view.order = W95_ASSET_DESCENDING;
    memcpy(view.query, ".png", 5);
    w95_begin_frame(ctx, 600, 400, NULL);
    assert(w95_asset_browser(ctx, "Device", &view, test_files, NULL));
    assert(w95_asset_source(&view, 0) == 0 && w95_asset_source(&view, 1) == 3 && w95_asset_source(&view, 2) == -1);
    assert(w95_asset_selected(&view, 3));
    w95_end_frame(ctx);
    view.directory = 1;
    w95_begin_frame(ctx, 600, 400, NULL);
    assert(w95_asset_browser(ctx, "Device", &view, test_files, NULL));
    assert(!w95_asset_selected(&view, 3) && view.selected == -1);
    w95_end_frame(ctx);
    view.directory = 2;
    w95_begin_frame(ctx, 600, 400, NULL);
    assert(!w95_asset_browser(ctx, "Device", &view, test_files, NULL));
    w95_end_frame(ctx);
    w95_assets_free(&view);
    assert(!view.index);
}

/*========================================================================*/

static bool demo_row_begin(s_w95 *ctx, const char *label){
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING, .y = {.preferred = w95_control_height(ctx), .policy = W95_SIZE_FIXED}});

    if(!w95_panel_begin(ctx, label, 0)){
        return false;
    }

    w95_layout_box(ctx, W95_LAYOUT_HBOX);

    return true;
}

#include "../demos/demo_studio.h"

/*========================================================================*/

static void test_showcase(s_w95 *ctx){
    for(int theme = 0; theme < W95_THEME_CUSTOM; ++theme){
        assert(w95_theme_apply(ctx, theme));

        for(int page = 0; page < 7; ++page){
            demo_studio_state.page = page;

            for(int i = 0; i < 6; ++i){
                w95_begin_frame(ctx, 800, 500, &(s_w95_input){.time = i * .1});
                demo_studio(ctx);
                w95_end_frame(ctx);
                assert(!w95_error(ctx));
                assert(w95_draw_data(ctx).vertex_count);
            }
        }
    }

    demo_studio_destroy();
}

/*========================================================================*/

static void test_log_tail(s_w95 *ctx, s_w95_rect line, double timestamp, s_w95_log_entry entry, bool selected, bool focused, void *user){
    (void)ctx;
    (void)line;
    (void)entry;
    (void)selected;
    (void)focused;
    *(int *)user = (int)timestamp;
}

/*========================================================================*/

static void test_edges(s_w95 *ctx){
    assert(w95_theme_apply(ctx, W95_THEME_CLASSIC));
    s_w95_console *console = w95_console_create(100, 64, 4, NULL);
    assert(console);

    for(int i = 0; i < 100; ++i){
        assert(w95_console_append(console, i, W95_LOG_INFO, "sensor"));
    }

    for(int height = 400; height >= 100; height -= 100){
        int last = -1;
        w95_begin_frame(ctx, 600, 400, NULL);
        test_layout_fixture(ctx, (s_w95_rect){0, 0, 600, height});
        w95_console_view(ctx, "Tail", console, (s_w95_log_filter){.levels = W95_LOG_ALL, .follow = true}, test_log_tail, &last);
        w95_end_frame(ctx);
        assert(!w95_error(ctx) && last == 99);
    }

    w95_console_destroy(console);
    const char *names[] = {"One", "Two"};
    int selected = 0;

    for(int i = 0; i < 6; ++i){
        s_w95_input input = {.mx = 420, .my = 10, .pressed = {i == 2}, .down = {i == 2}, .released = {i == 3}};
        input.key[W95_KEY_LEFT] = i == 5;
        w95_begin_frame(ctx, 600, 400, &input);
        w95_segments(ctx, "Choice", names, 2, &selected, false);
        w95_end_frame(ctx);
        assert(!w95_error(ctx));
        assert(selected == (i == 3 || i == 4));
    }

    s_w95_check_item items[] = {{.label = "Blue"}, {.label = "Green"}};
    int current = 0;

    for(int i = 0; i < 8; ++i){
        s_w95_input input = {.mx = 420, .my = 10, .pressed = {i == 2}, .down = {i == 2}, .released = {i == 3}};
        input.key[W95_KEY_DOWN] = i == 5;
        input.key[W95_KEY_SPACE] = i == 6;
        input.key[W95_KEY_ENTER] = i == 7;
        w95_begin_frame(ctx, 600, 400, &input);
        w95_multi_combo(ctx, "Options", items, 2, &current);
        w95_end_frame(ctx);
        assert(!w95_error(ctx));
    }

    assert(current == 1 && items[1].check && !items[0].check);
}

/*========================================================================*/

int main(void){
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    test_transitions(ctx);
    test_wizard(ctx);
    test_modern(ctx);
    test_curves(ctx);
    test_timeline(ctx);
    test_diff(ctx);
    test_console(ctx);
    test_assets(ctx);
    test_showcase(ctx);
    test_edges(ctx);
    w95_destroy(ctx);
    puts("studio tests passed");

    return 0;
}
