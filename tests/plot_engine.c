#include "../w95.h"
#include "layout_fixture.h"
#include <assert.h>
#include <float.h>
#include <math.h>
#include <string.h>

typedef struct{
    s_w95_point point;
    int fit_calls;
    int draws;
    bool valid;
    double x;
    double y;
    s_w95_point inverse;
} s_probe;

/*========================================================================*/

static void probe_item(s_w95 *ctx, const s_w95_series *series, const void *payload, bool fit){
    s_probe *probe = *(s_probe *const *)payload;
    assert(!strcmp(series->label, "trace"));

    if(fit){
        ++probe->fit_calls;
        w95_plot_fit_point(ctx, (s_w95_point){NAN, 100000});
        w95_plot_fit_point(ctx, (s_w95_point){INFINITY, 3});
        w95_plot_fit_point(ctx, probe->point);
    }else{
        ++probe->draws;
        probe->valid = w95_plot_pixels(ctx, probe->point, &probe->x, &probe->y);

        if(probe->valid){
            assert(w95_plot_coords(ctx, probe->x, probe->y, &probe->inverse));
        }
    }
}

/*========================================================================*/

static s_w95_rect probe_frame(s_w95 *ctx, s_probe *probe, s_w95_axis x, s_w95_axis y, s_w95_input input, int width, int height){
    w95_begin_frame(ctx, width, height, &input);
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = width, .policy = W95_SIZE_FIXED}, .y = {.preferred = height, .policy = W95_SIZE_FIXED}});
    assert(w95_plot_begin(ctx, "Scope", W95_PLOT_NO_LEGEND));
    w95_plot_axis(ctx, false, 0, x);
    w95_plot_axis(ctx, true, 0, y);
    char label[16] = "trace";
    assert(w95_plot_register(ctx, (s_w95_series){.label = label}, probe_item, &probe, sizeof(probe)));
    strcpy(label, "overwritten");
    w95_plot_end(ctx);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));

    return w95_plot_area(ctx);
}

/*========================================================================*/

static double cube(double v, void *user){
    (void)user;
    return v * v * v;
}

/*========================================================================*/

static double cube_root(double v, void *user){
    (void)user;
    return cbrt(v);
}

/*========================================================================*/

static void test_plot_math(s_w95 *ctx){
    s_probe probe = {.point = {2, 0.25}};
    s_w95_axis linear = {.flags = W95_AXIS_MANUAL, .range = {-4, 4}};
    s_w95_axis custom = {.scale = W95_SCALE_CUSTOM, .forward = cube, .inverse = cube_root, .flags = W95_AXIS_MANUAL, .range = {-4, 4}};
    s_w95_axis log_axis = {.scale = W95_SCALE_LOG, .range = {0.125, 16}, .flags = W95_AXIS_MANUAL | W95_AXIS_INVERT};
    s_w95_axis symlog = {.scale = W95_SCALE_SYMLOG, .range = {-10, 10}, .flags = W95_AXIS_MANUAL};
    s_w95_rect area = probe_frame(ctx, &probe, custom, log_axis, (s_w95_input){0}, 600, 400);
    assert(probe.valid && !probe.fit_calls);
    assert(fabs(probe.inverse.x - 2.0) < 1e-12 && fabs(probe.inverse.y - 0.25) < 1e-12);
    assert(probe.y < area.y + area.h / 2);
    probe.point.x = -2;
    probe_frame(ctx, &probe, symlog, linear, (s_w95_input){0}, 220, 100);
    assert(probe.valid && fabs(probe.inverse.x + 2.0) < 1e-12);
    probe_frame(ctx, &probe, log_axis, linear, (s_w95_input){0}, 40, 40);
    assert(!probe.valid);

    probe.point = (s_w95_point){1e-260, 17};
    probe_frame(ctx, &probe, (s_w95_axis){0}, (s_w95_axis){0}, (s_w95_input){0}, 400, 250);
    s_w95_range x = w95_plot_range(ctx, false, 0), y = w95_plot_range(ctx, true, 0);
    assert(x.min < probe.point.x && x.max > probe.point.x);
    assert(y.min > 10 && y.max < 20 && probe.fit_calls == 1);
    probe.point = (s_w95_point){-1e308, 1700000000.000001};
    linear.range = (s_w95_range){-DBL_MAX, DBL_MAX};
    s_w95_axis time = {.flags = W95_AXIS_MANUAL, .scale = W95_SCALE_TIME, .range = {1700000000.0, 1700000000.000006}};
    probe_frame(ctx, &probe, linear, time, (s_w95_input){0}, 480, 260);
    assert(probe.valid && fabs(probe.inverse.x / probe.point.x - 1) < 1e-14 && probe.inverse.y == probe.point.y);

    double ticks[16];
    size_t n = w95_plot_ticks((s_w95_axis){0}, (s_w95_range){0, 10}, 5, ticks, 16);
    assert(n == 6 && ticks[1] == 2 && ticks[5] == 10);
    n = w95_plot_ticks(log_axis, (s_w95_range){1, 1000}, 5, ticks, 16);
    assert(n == 4 && ticks[1] == 10 && ticks[2] == 100);
    n = w95_plot_ticks(custom, (s_w95_range){-2, 2}, 5, ticks, 16);
    assert(n > 1 && ticks[0] < 0 && ticks[n - 1] > 0);
    n = w95_plot_ticks((s_w95_axis){.tick_count = 4}, (s_w95_range){0.5, 2.5}, 4, ticks, 16);
    assert(n == 2 && ticks[0] == 1 && ticks[1] == 2);
}

/*========================================================================*/

static void test_plot_navigation(s_w95 *ctx){
    s_probe probe = {.point = {0.5, 0.5}};
    s_w95_axis x = {.range = {0, 10}, .flags = W95_AXIS_MANUAL};
    s_w95_axis y = {.range = {0, 10}, .flags = W95_AXIS_MANUAL | W95_AXIS_LOCK};
    s_w95_rect area = probe_frame(ctx, &probe, x, y, (s_w95_input){0}, 400, 220);
    int mx = area.x + area.w / 2, my = area.y + area.h / 2;
    s_w95_input wheel = {.mx = mx, .my = my, .wheel_y = 1, .ctrl = true};
    probe_frame(ctx, &probe, x, y, wheel, 400, 220);
    s_w95_range zoom = w95_plot_range(ctx, false, 0);
    assert(fabs(zoom.max - zoom.min - 8) < 1e-12);
    assert(w95_plot_range(ctx, true, 0).min == 0 && w95_plot_range(ctx, true, 0).max == 10);
    s_w95_input drag = {.mx = mx, .my = my, .time = 2.0, .shift = true, .down = {true}, .pressed = {true}};
    probe_frame(ctx, &probe, x, y, drag, 400, 220);
    drag.mx += 55;
    drag.my += 25;
    drag.down[0] = drag.pressed[0] = false;
    drag.released[0] = true;
    probe_frame(ctx, &probe, x, y, drag, 400, 220);
    s_w95_point a, b;
    assert(w95_plot_selection(ctx, &a, &b));
    assert(b.x > a.x && b.x - a.x < 8);

    drag = (s_w95_input){.mx = mx, .my = my, .time = 3.0, .shift = true, .down = {true}, .pressed = {true}};
    probe_frame(ctx, &probe, x, y, drag, 400, 220);
    drag.pressed[0] = false;
    drag.mx += 60;
    drag.key[W95_KEY_ESCAPE] = true;
    probe_frame(ctx, &probe, x, y, drag, 400, 220);
    drag.key[W95_KEY_ESCAPE] = false;
    drag.down[0] = false;
    drag.released[0] = true;
    probe_frame(ctx, &probe, x, y, drag, 400, 220);
    assert(w95_plot_range(ctx, false, 0).min == a.x && w95_plot_range(ctx, false, 0).max == b.x);

    s_w95_plot_bindings *bindings = w95_plot_bindings(ctx);
    bindings->pan_button = W95_MOUSE_MIDDLE;
    drag = (s_w95_input){.mx = mx, .my = my, .down = {[W95_MOUSE_MIDDLE] = true}, .pressed = {[W95_MOUSE_MIDDLE] = true}};
    probe_frame(ctx, &probe, x, y, drag, 400, 220);
    drag.pressed[W95_MOUSE_MIDDLE] = false;
    drag.mx = mx + 35;
    probe_frame(ctx, &probe, x, y, drag, 400, 220);
    assert(w95_plot_range(ctx, false, 0).min < a.x);
    bindings->pan_button = W95_MOUSE_LEFT;
}

typedef struct{
    s_w95_id id;
    s_w95_range x;
    unsigned flags;
} s_focus_plot;

/*========================================================================*/

static void plot_pair_frame(s_w95 *ctx, s_focus_plot pair[2], s_w95_input input){
    const double points[] = {2, 4};
    w95_begin_frame(ctx, 600, 240, &input);

    for(int i = 0; i < 2; ++i){
        test_layout_fixture(ctx, (s_w95_rect){300 * i, 0, 300, 240});
        assert(w95_plot_begin(ctx, "Scope", W95_PLOT_NO_LEGEND | pair[i].flags));
        pair[i].id = w95_plot_id(ctx);
        w95_plot_axis(ctx, false, 0, (s_w95_axis){.flags = W95_AXIS_MANUAL, .range = {0, 10}});
        assert(w95_plot_series(ctx, W95_LINE, (s_w95_series){.label = "trace"}, w95_xy(points, points, 2), (s_w95_plot_options){0}));
        w95_plot_end(ctx);
        pair[i].x = w95_plot_range(ctx, false, 0);
    }

    w95_end_frame(ctx);
    assert(!w95_error(ctx));
    assert(pair[0].id && pair[1].id && pair[0].id != pair[1].id);
}

/*========================================================================*/

static void test_plot_focus(void){
    s_w95 *ctx = w95_create(NULL);
    s_focus_plot pair[2] = {0};
    assert(ctx);
    plot_pair_frame(ctx, pair, (s_w95_input){0});
    plot_pair_frame(ctx, pair, (s_w95_input){.key[W95_KEY_TAB] = true});
    assert(w95_focused_widget(ctx) == pair[0].id);
    plot_pair_frame(ctx, pair, (s_w95_input){.mx = 480, .my = 120, .key[W95_KEY_PAGE_UP] = true});
    assert(fabs(pair[0].x.max - pair[0].x.min - 8) < 1e-10 && pair[1].x.max == 10);
    plot_pair_frame(ctx, pair, (s_w95_input){.ctrl = true, .key[W95_KEY_F] = true});
    assert(fabs(pair[0].x.max - 9) < 1e-10);
    plot_pair_frame(ctx, pair, (s_w95_input){.key[W95_KEY_F] = true});
    assert(pair[0].x.max < 5 && pair[1].x.max == 10);
    plot_pair_frame(ctx, pair, (s_w95_input){.key[W95_KEY_TAB] = true});
    assert(w95_focused_widget(ctx) == pair[1].id);
    plot_pair_frame(ctx, pair, (s_w95_input){.key[W95_KEY_RIGHT] = true});
    assert(fabs(pair[1].x.min - 1) < 1e-10);

    //<----- a plot menu owns tab, wheel and keyboard input until dismissed.
    s_w95_range left = pair[0].x;
    plot_pair_frame(ctx, pair, (s_w95_input){.mx = 410, .my = 70, .pressed[W95_MOUSE_RIGHT] = true});
    assert(w95_wants_keyboard(ctx) && !w95_widget_is_focused(ctx, pair[1].id));
    plot_pair_frame(ctx, pair, (s_w95_input){.key[W95_KEY_TAB] = true});
    assert(w95_focused_widget(ctx) && !w95_widget_is_focused(ctx, pair[0].id) && !w95_widget_is_focused(ctx, pair[1].id));
    plot_pair_frame(ctx, pair, (s_w95_input){.mx = 150, .my = 100, .wheel_y = 1, .key[W95_KEY_RIGHT] = true});
    assert(fabs(pair[1].x.min - 1) < 1e-10 && pair[0].x.min == left.min && pair[0].x.max == left.max);
    plot_pair_frame(ctx, pair, (s_w95_input){.key[W95_KEY_ESCAPE] = true});
    assert(w95_widget_is_focused(ctx, pair[1].id));

    //<----- drag across the other plot. its wheel and keys must not change its range.
    plot_pair_frame(ctx, pair, (s_w95_input){.mx = 160, .my = 100, .pressed = {true}, .down = {true}, .time = 10});
    assert(w95_mouse_capture(ctx) == pair[0].id);
    plot_pair_frame(ctx, pair, (s_w95_input){.mx = 440, .my = 100, .down = {true}, .wheel_y = 1, .key[W95_KEY_LEFT] = true});
    assert(fabs(pair[1].x.min - 1) < 1e-10 && pair[0].x.min < 0);
    double before = pair[0].x.min;
    plot_pair_frame(ctx, pair, (s_w95_input){.unfocused = true, .mx = 460, .my = 100, .down = {true}});
    assert(!w95_mouse_capture(ctx) && !w95_wants_keyboard(ctx) && pair[0].x.min == before);
    plot_pair_frame(ctx, pair, (s_w95_input){.mx = 500, .my = 100, .released = {true}});
    assert(pair[0].x.min == before);
    pair[0].flags = W95_PLOT_NO_INPUT;
    pair[1].flags = W95_PLOT_NO_NAVIGATION;
    plot_pair_frame(ctx, pair, (s_w95_input){.key[W95_KEY_RIGHT] = true});
    assert(!w95_focused_widget(ctx) && pair[0].x.min == before && fabs(pair[1].x.min - 1) < 1e-10);
    w95_destroy(ctx);
}

/*========================================================================*/

static void test_plot_controls(s_w95 *ctx){
    const double xs[] = {1, 3, 50}, ys[] = {1, 3, 90};
    s_w95_axis x = {.range = {0, 4}, .flags = W95_AXIS_MANUAL | W95_AXIS_LOCK_MIN};
    s_w95_axis y = {.flags = W95_AXIS_RANGE_FIT};
    s_w95_point pick = {0};

    for(int frame = 0; frame < 6; ++frame){
        s_w95_input input = {0};
        unsigned flags = W95_PLOT_NO_LEGEND | W95_PLOT_NEAREST;

        if(frame){
            double px, py;
            assert(w95_plot_pixels(ctx, (s_w95_point){1, 1}, &px, &py));
            input.mx = (int)lround(px);
            input.my = (int)lround(py);
        }

        if(frame == 4 || frame == 5){
            input.wheel_y = 1;
            input.ctrl = true;
            flags |= frame == 5 ? W95_PLOT_NO_INPUT : 0;
        }

        w95_begin_frame(ctx, 450, 280, &input);
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 450, .policy = W95_SIZE_FIXED}, .y = {.preferred = 280, .policy = W95_SIZE_FIXED}});
        assert(w95_plot_begin(ctx, "Control scope", flags));
        w95_plot_axis(ctx, false, 0, x);
        w95_plot_axis(ctx, true, 0, y);
        assert(w95_plot_series(ctx, W95_LINE, (s_w95_series){.label = "Samples", .key = "sensor"}, w95_xy(xs, ys, 3), (s_w95_plot_options){0}));

        if(frame == 2){
            assert(w95_plot_set_visible(ctx, "sensor", false));
        }else if(frame == 3){
            assert(!w95_plot_is_visible(ctx, "sensor"));
            assert(w95_plot_set_visible(ctx, "sensor", true));
        }

        assert(w95_plot_is_visible(ctx, "sensor") == (frame != 2));
        w95_plot_end(ctx);
        w95_end_frame(ctx);
        assert(!w95_error(ctx));
        assert(w95_plot_range(ctx, true, 0).max < 4);

        if(frame == 1){
            const char *name = NULL;
            assert(w95_plot_pick(ctx, &pick, &name) && !strcmp(name, "Samples"));
            assert(pick.x == 1 && pick.y == 1);
        }else if(frame == 2){
            assert(!w95_plot_pick(ctx, NULL, NULL));
        }

        s_w95_range xr = w95_plot_range(ctx, false, 0);

        if(frame >= 4){
            assert(fabs(xr.min) < 1e-10 && fabs(xr.max - 3.4) < 0.01);
        }
    }
}

/*========================================================================*/

static void test_drag_tools(s_w95 *ctx){
    for(int kind = W95_DRAG_POINT; kind <= W95_DRAG_RECT; ++kind){
        s_w95_point a = {2, 4}, b = {7, 6};
        s_w95_point start = kind == W95_DRAG_RECT ? b : a;
        s_w95_point released = {0};
        double px = 0, py = 0;
        s_w95_input input = {0};

        for(int frame = 0; frame < 5; ++frame){
            if(frame == 1){
                input = (s_w95_input){.mx = (int)round(px), .my = (int)round(py), .time = 20 + kind, .down = {true}, .pressed = {true}};
            }else if(frame == 2){
                input.mx += 24;
                input.my -= 18;
                input.pressed[0] = false;
            }else if(frame == 3){
                input.down[0] = false;
                input.released[0] = true;
            }else if(frame == 4){
                released = a;
                input = (s_w95_input){.key[W95_KEY_RIGHT] = true, .key[W95_KEY_UP] = true};
            }

            w95_begin_frame(ctx, 400, 240, &input);
            w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 390, .policy = W95_SIZE_FIXED}, .y = {.preferred = 230, .policy = W95_SIZE_FIXED}});
            assert(w95_plot_begin(ctx, "Drag test", W95_PLOT_NO_LEGEND));
            s_w95_axis axis = {.range = {0, 10}, .flags = W95_AXIS_MANUAL};
            w95_plot_axis(ctx, false, 0, axis);
            w95_plot_axis(ctx, true, 0, axis);
            w95_plot_drag(ctx, "Handle", kind, &a, kind == W95_DRAG_RECT ? &b : NULL, W95_RGBA(27, 72, 8, 255));
            w95_plot_end(ctx);
            s_w95_range viewport = w95_plot_range(ctx, false, 0);
            assert(viewport.min == 0 && viewport.max == 10);

            if(frame == 0){
                assert(w95_plot_pixels(ctx, start, &px, &py));
            }

            w95_end_frame(ctx);
            assert(!w95_error(ctx));
        }

        assert(kind == W95_DRAG_Y ? a.x == released.x : a.x > released.x);
        assert(kind == W95_DRAG_X ? a.y == released.y : a.y > released.y);

        if(kind == W95_DRAG_RECT){
            assert(released.x == 2 && released.y == 4 && b.x > 7 && b.y > 6);
        }else{
            assert(kind == W95_DRAG_Y ? released.x == 2 : released.x > 2);
            assert(kind == W95_DRAG_X ? released.y == 4 : released.y > 4);
        }
    }
}

/*========================================================================*/

void test_plot_engine(void){
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    test_plot_math(ctx);
    test_plot_navigation(ctx);
    test_plot_focus();
    test_drag_tools(ctx);
    test_plot_controls(ctx);
    w95_destroy(ctx);
}
