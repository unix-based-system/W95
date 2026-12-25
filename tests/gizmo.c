#define W95_IMPLEMENTATION
#include "../w95.h"
#include "layout_fixture.h"

#ifndef W95_NO_SCENE3
static const s_w95_rect slot = {12, 14, 510, 325};

/*========================================================================*/

static void check_direction(const s_w95_view3 *view, s_w95_point3 target){
    s_w95_projection3 p;
    assert(w95_view3_prepare(&p, view, slot));
    const double d[] = {target.x, target.y, target.z};
    double length = w95_distance3((s_w95_point3){0}, target, NULL);

    for(int i = 0; i < 3; ++i){
        double toward_eye = p.rotation[2][i] * (p.extent[i] < 0 ? -1 : 1);
        assert(fabs(toward_eye - d[i] / length) < 1e-10);
    }
}

/*========================================================================*/

static void orientations(void){
    s_w95_gizmo3 g = w95_gizmo3_default();
    s_w95_view3 view = w95_view3_default();
    g.duration = 0;
    assert(!w95_gizmo3_orient(&view, &g, (s_w95_point3){0}, 0));
    assert(!w95_gizmo3_orient(&view, &g, (s_w95_point3){NAN, 1, 0}, 0));
    assert(!w95_gizmo3_orient(&view, &g, (s_w95_point3){0, 0, 1}, INFINITY));

    for(unsigned flags = 0; flags < 8; ++flags){
        for(int i = 0; i < 3; ++i){
            view.axes[i].flags = flags & (1u << i) ? W95_AXIS_INVERT : 0;
        }

        for(int up = -3; up <= 3; ++up){
            if(!up){
                continue;
            }

            g.up_axis = up;

            for(int j = 0; j < 27; ++j){
                if(j == 13){
                    continue;
                }

                s_w95_point3 d = {j % 3 - 1, j / 3 % 3 - 1, j / 9 - 1};
                assert(w95_gizmo3_orient(&view, &g, d, 0));
                check_direction(&view, d);
                s_w95_projection3 p;
                int axis = abs(up) - 1;
                assert(w95_view3_prepare(&p, &view, slot));
                assert(fabs(p.rotation[0][axis]) < 1e-10);
                assert(p.rotation[1][axis] * up * p.extent[axis] >= -1e-10);
            }
        }
    }
}

/*========================================================================*/

static e_w95_gizmo3_action standalone(s_w95 *ctx, s_w95_view3 *view, s_w95_gizmo3 *g, s_w95_input input){
    w95_begin_frame(ctx, 600, 400, &input);
    test_layout_fixture(ctx, slot);
    e_w95_gizmo3_action action = w95_gizmo3(ctx, "Rotate", view, g);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));

    return action;
}

/*========================================================================*/

static void clicks(s_w95 *ctx){
    s_w95_view3 view = w95_view3_default();
    s_w95_gizmo3 g = w95_gizmo3_default();
    g.duration = 0;
    g.controls = W95_GIZMO3_CONTROLS;
    g.negative = true;
    g.size = 144;
    g.corner = W95_GIZMO3_BOTTOM_RIGHT;
    standalone(ctx, &view, &g, (s_w95_input){0});
    assert(g.dial.w == g.size && g.bounds.x + g.bounds.w == slot.x + slot.w - g.margin);
    size_t vertices = w95_draw_data(ctx).vertex_count;
    assert(vertices > 64);
    standalone(ctx, &view, &g, (s_w95_input){0});
    assert(w95_draw_data(ctx).vertex_count == vertices);

    for(int i = 0; i < 27; ++i){
        if(i == 13){
            continue;
        }

        s_w95_point3 d = {i % 3 - 1, i / 3 % 3 - 1, i / 9 - 1};
        s_w95_point3 face = d.x ? (s_w95_point3){d.x, 0, 0} : d.y ? (s_w95_point3){0, d.y, 0} : d;
        assert(w95_gizmo3_orient(&view, &g, face, 0));
        s_w95_projection3 p;
        assert(w95_view3_prepare(&p, &view, slot));
        int x = g.dial.x + g.dial.w / 2 + (int)round(g.size * 0.23 * (p.rotation[0][0] * d.x + p.rotation[0][1] * d.y + p.rotation[0][2] * d.z));
        int y = g.dial.y + g.dial.h / 2 - (int)round(g.size * 0.23 * (p.rotation[1][0] * d.x + p.rotation[1][1] * d.y + p.rotation[1][2] * d.z));
        s_w95_input click = {.mx = x, .my = y, .pressed = {true}, .released = {true}, .time = 10 + i};
        assert(standalone(ctx, &view, &g, click) == W95_GIZMO3_ORIENT);
        assert(g.direction.x == d.x && g.direction.y == d.y && g.direction.z == d.z);
        check_direction(&view, d);
    }

    view.zoom = 3;
    g.saved = view.rotation;

    for(int i = 0; i < 7; ++i){
        int x = g.bounds.x + g.bounds.w / 2 + (i - 3) * g.button_size;
        int y = g.bounds.y + g.bounds.h - g.button_size / 2;
        s_w95_input click = {.mx = x, .my = y, .pressed = {true}, .released = {true}, .time = 50 + i};
        assert(standalone(ctx, &view, &g, click) == (1u << i));
    }

    assert(view.zoom == 1 && view.perspective && view.planes == 0 && view.hidden_axes == 7u);
    check_direction(&view, (s_w95_point3){1, 1, 1});
    int x = g.triad.x + g.triad.w / 2;
    int y = g.triad.y + g.triad.h / 2;
    s_w95_input click = {.mx = x + g.triad.w / 2 - 11, .my = y, .pressed = {true}, .released = {true}, .time = 59};
    w95_view3_preset(&view, W95_VIEW3_TOP);
    assert(standalone(ctx, &view, &g, click) == W95_GIZMO3_ORIENT);
    check_direction(&view, (s_w95_point3){1, 0, 0});
    w95_view3_preset(&view, W95_VIEW3_TOP);
    click.mx = x - g.triad.w / 2 + 11;
    click.time = 60;
    assert(standalone(ctx, &view, &g, click) == W95_GIZMO3_ORIENT);
    check_direction(&view, (s_w95_point3){-1, 0, 0});
    view.flags = W95_VIEW3_NO_ROTATE;
    click.time = 61;
    assert(standalone(ctx, &view, &g, click) == W95_GIZMO3_NONE);
    g.opacity = 0;
    click.time = 62;
    click.key[W95_KEY_PAGE_UP] = true;
    standalone(ctx, &view, &g, click);
    assert(!g.bounds.w && !w95_mouse_capture(ctx) && !w95_focused_widget(ctx));
    assert(view.zoom == 1 && !w95_draw_data(ctx).vertex_count);
}

/*========================================================================*/

static void animation(s_w95 *ctx){
    s_w95_view3 view = w95_view3_default();
    s_w95_gizmo3 g = w95_gizmo3_default();
    w95_view3_preset(&view, W95_VIEW3_TOP);
    s_w95_point3 right = {1, 0, 0};
    g.duration = 2;
    g.linear = true;
    assert(w95_gizmo3_orient(&view, &g, right, 100));

    for(int i = 0; i <= 20; ++i){
        standalone(ctx, &view, &g, (s_w95_input){.time = 100.0 + i / 10.0});
        double angle = i * 1.5707963267948966 / 20;
        s_w95_view3 expected = w95_view3_default();
        w95_view3_preset(&expected, W95_VIEW3_TOP);
        assert(w95_view3_turn(&expected, g.goal, angle / 1.5707963267948966));
        assert(fabs(view.rotation.x - expected.rotation.x) < 1e-12);
    }

    assert(!g.animating);
    check_direction(&view, right);
    g.linear = false;
    assert(w95_gizmo3_orient(&view, &g, (s_w95_point3){0, 1, 0}, 103));
    standalone(ctx, &view, &g, (s_w95_input){.time = 103.5});
    s_w95_quat3 after_one = view.rotation;
    assert(g.animating);
    w95_view3_preset(&view, W95_VIEW3_RIGHT);
    assert(w95_gizmo3_orient(&view, &g, (s_w95_point3){0, 1, 0}, 105));
    standalone(ctx, &view, &g, (s_w95_input){.time = 105.2});
    standalone(ctx, &view, &g, (s_w95_input){.time = 105.5});
    assert(fabs(view.rotation.z - after_one.z) < 1e-12);
    w95_view3_preset(&view, W95_VIEW3_LEFT);
    standalone(ctx, &view, &g, (s_w95_input){.time = 106.5});
    assert(!g.animating);
    check_direction(&view, (s_w95_point3){-1, 0, 0});
}

/*========================================================================*/

static void plot_frame(s_w95 *ctx, s_w95_scene3 *scene, s_w95_input input, unsigned flags){
    static const s_w95_point3 points[] = {{-1, -1, 0}, {1, -1, 0}, {1, 1, 0}, {-1, 1, 0}};
    s_w95_object3 object = {.series = {.label = "Sheet"}, .data = {.kind = W95_3D_QUADS, .points = points, .count = 4}};
    w95_begin_frame(ctx, 600, 400, &input);
    test_layout_fixture(ctx, slot);
    assert(w95_plot_begin(ctx, "Inspection", W95_PLOT_NO_LEGEND | flags));
    assert(w95_plot_scene3(ctx, scene, &object, 1));
    w95_plot_end(ctx);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));
}

/*========================================================================*/

static void plot_capture(s_w95 *ctx){
    s_w95_view3 view = w95_view3_default();
    s_w95_gizmo3 g = w95_gizmo3_default();
    s_w95_scene3 scene = {.view = &view, .gizmo = &g};
    g.duration = 0;
    w95_view3_preset(&view, W95_VIEW3_TOP);
    plot_frame(ctx, &scene, (s_w95_input){0}, 0);
    assert(g.dial.w == g.size);
    int x = g.dial.x + g.size / 2 + g.size / 4;
    int y = g.dial.y + g.size / 2;
    s_w95_input click = {.mx = x, .my = y, .pressed = {true}, .down = {true}, .time = 400};
    plot_frame(ctx, &scene, click, W95_PLOT_NO_INPUT);
    assert(!g.action && !g.captured);
    check_direction(&view, (s_w95_point3){0, 0, 1});
    click.time += 1;
    plot_frame(ctx, &scene, click, 0);
    assert(g.action == W95_GIZMO3_ORIENT && g.captured && w95_mouse_capture(ctx));
    assert(w95_focused_widget(ctx));
    s_w95_point3 expected = {1, 0, 1};
    check_direction(&view, expected);
    int mx = scene.area.x + scene.area.w / 2;
    int my = scene.area.y + scene.area.h / 2;
    plot_frame(ctx, &scene, (s_w95_input){.mx = mx, .my = my, .down = {true}, .time = 402}, 0);
    check_direction(&view, expected);
    plot_frame(ctx, &scene, (s_w95_input){.mx = mx, .my = my, .released = {true}, .time = 403}, 0);
    check_direction(&view, expected);
    assert(!w95_mouse_capture(ctx) && !g.captured && !scene.selected.valid);
    g.duration = 1;
    assert(w95_gizmo3_orient(&view, &g, (s_w95_point3){0, 1, 0}, 404));
    plot_frame(ctx, &scene, (s_w95_input){.mx = mx, .my = my, .wheel_y = 1, .time = 404.5}, 0);
    assert(!g.animating && view.zoom > 1);
    check_direction(&view, expected);
}

/*========================================================================*/

static void model_controls(s_w95 *ctx){
    s_w95_gizmo3 g = w95_gizmo3_default();
    s_w95_view3 camera = w95_view3_default();
    s_w95_model3 model = {.scene = {.view = &camera, .gizmo = &g}, .selected_id = 42};
    s_w95_point3 point = {0.5, 0.25, 0};
    s_w95_object3 dot = {.id = 42, .series = {.label = "Dot"}, .data = {.kind = W95_3D_SCATTER, .points = &point, .count = 1}};
    g.controls = W95_GIZMO3_AXES | W95_GIZMO3_GRID;
    g.corner = W95_GIZMO3_CENTER;

    for(int frame = 0; frame < 5; ++frame){
        int x = g.bounds.x + g.bounds.w / 2 + (frame == 4 ? 1 : -1) * g.button_size / 2;
        int y = g.bounds.y + g.bounds.h - g.button_size / 2;
        s_w95_input input = {.mx = x, .my = y, .pressed = {frame > 0}, .released = {frame > 0}, .time = 500 + frame};
        w95_begin_frame(ctx, 600, 400, &input);
        test_layout_fixture(ctx, slot);
        w95_set_disabled(ctx, frame == 1);
        assert(w95_push_clip(ctx, frame == 2 ? (s_w95_rect){12, 14, 50, 50} : slot));
        assert(w95_model_viewer(ctx, "Fixture", &model, &dot, 1));
        w95_pop_clip(ctx);
        w95_end_frame(ctx);
        assert(!w95_error(ctx));
        assert(model.selected_id == 42 && !model.changed);
        assert(model.axes == (frame >= 3) && model.grid == (frame == 4));
        assert(g.action == (frame == 4 ? W95_GIZMO3_GRID : frame == 3 ? W95_GIZMO3_AXES : W95_GIZMO3_NONE));
    }
}
#endif

/*========================================================================*/

int main(void){
#ifndef W95_NO_SCENE3
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    orientations();
    clicks(ctx);
    animation(ctx);
    plot_capture(ctx);
    model_controls(ctx);
    w95_destroy(ctx);
    puts("Navigation cube directions, transitions, controls and plot routing passed.");
#endif

    return 0;
}
