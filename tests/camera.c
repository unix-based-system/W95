#define W95_IMPLEMENTATION
#include "../w95.h"
#include "layout_fixture.h"

#ifndef W95_NO_SCENE3
static const s_w95_rect camera_bounds = {20, 10, 640, 360};

/*========================================================================*/

static void camera_round_trip(const s_w95_projection3 *p, s_w95_point3 a){
    s_w95_point3 pixel, b;
    assert(w95_view3_project(p, a, &pixel));
    assert(w95_view3_unproject(p, pixel, &b));
    assert(fabs(a.x - b.x) < 1e-10 && fabs(a.y - b.y) < 1e-10 && fabs(a.z - b.z) < 1e-10);
}

/*========================================================================*/

static void camera_projection(void){
    s_w95_view3 view = w95_view3_default();
    s_w95_projection3 p;
    const s_w95_point3 sample = {0.5, -0.5, 0.2};
    s_w95_point3 near, far, pixel;

    for(int perspective = 0; perspective <= 1; ++perspective){
        view.perspective = perspective != 0;

        for(int mode = W95_VIEW3_ISOMETRIC; mode <= W95_VIEW3_BOTTOM; ++mode){
            w95_view3_preset(&view, (e_w95_view3_preset)mode);
            assert(w95_view3_prepare(&p, &view, camera_bounds));
            camera_round_trip(&p, sample);
            camera_round_trip(&p, (s_w95_point3){-1.0, 0.0, 1.0});
        }

        w95_view3_preset(&view, W95_VIEW3_XY);
        assert(w95_view3_prepare(&p, &view, camera_bounds));
        assert(w95_view3_project(&p, (s_w95_point3){1, 0, 1}, &near));
        assert(w95_view3_project(&p, (s_w95_point3){1, 0, -1}, &far));
        assert(near.z > far.z && (perspective ? near.x > far.x : near.x == far.x));
        view.near_clip = view.distance;
        assert(w95_view3_prepare(&p, &view, camera_bounds));
        assert(!w95_view3_project(&p, (s_w95_point3){1, 0, 1}, &near));
        camera_round_trip(&p, (s_w95_point3){0});
        view.near_clip = 0.02;
        view.far_clip = view.distance;
        assert(w95_view3_prepare(&p, &view, camera_bounds));
        assert(!w95_view3_project(&p, (s_w95_point3){1, 0, -1}, &far));
        assert(!w95_view3_unproject(&p, far, &pixel));
        view.far_clip = 100;
    }

    view.use_target = true;
    view.target = sample;
    w95_view3_orbit(&view, 0.4, -1.7);
    assert(w95_view3_prepare(&p, &view, camera_bounds));
    assert(w95_view3_project(&p, sample, &pixel));
    assert(pixel.x == 340 && pixel.y == 190);
    assert(!w95_view3_project(&p, (s_w95_point3){.x = INFINITY}, &pixel));
    assert(!w95_view3_unproject(&p, (s_w95_point3){0}, &pixel));
    assert(!w95_view3_prepare(&p, &view, (s_w95_rect){0}));
    view.fov = INFINITY;
    assert(!w95_view3_prepare(&p, &view, camera_bounds));
    view.fov = 0.5;
    view.rotation = (s_w95_quat3){0};
    assert(!w95_view3_prepare(&p, &view, camera_bounds));
}

/*========================================================================*/

static double camera_cube(double x, void *user){
    (void)user;

    return x * x * x;
}

/*========================================================================*/

static double camera_root(double x, void *user){
    (void)user;

    return cbrt(x);
}

/*========================================================================*/

static void camera_scales(void){
    s_w95_view3 view = w95_view3_default();
    s_w95_projection3 p;
    s_w95_point3 a, b;
    w95_view3_preset(&view, W95_VIEW3_TOP);
    view.axes[0].range = (s_w95_range){-4, 4};
    assert(w95_view3_prepare(&p, &view, camera_bounds));
    assert(w95_view3_project(&p, (s_w95_point3){1, 1, 0}, &a));
    assert(fabs(a.x - 340 - (190 - a.y)) < 1e-10);
    view.equal = false;
    assert(w95_view3_prepare(&p, &view, camera_bounds));
    assert(w95_view3_project(&p, (s_w95_point3){1, 1, 0}, &a));
    assert(fabs((a.x - 340) * 4 - (190 - a.y)) < 1e-10);
    view.aspect[0] = 2;
    view.axes[0] = (s_w95_axis){.flags = W95_AXIS_INVERT, .range = {1, 1000}, .scale = W95_SCALE_LOG};
    view.axes[1].scale = W95_SCALE_SYMLOG;
    view.axes[2] = (s_w95_axis){.range = {-1, 1}, .scale = W95_SCALE_CUSTOM, .forward = camera_cube, .inverse = camera_root};
    assert(w95_view3_prepare(&p, &view, camera_bounds));
    assert(!w95_view3_project(&p, (s_w95_point3){-1, 1, 1}, &a));
    assert(w95_view3_project(&p, (s_w95_point3){1, 0, 0}, &a));
    assert(w95_view3_project(&p, (s_w95_point3){1000, 0, 0}, &b));
    assert(a.x > b.x);
    camera_round_trip(&p, (s_w95_point3){100, -0.2, 0.75});
    view.axes[0].range.min = -1;
    assert(!w95_view3_prepare(&p, &view, camera_bounds));

    char text[64];
    w95_axis_format(&(s_w95_axis){.flags = W95_AXIS_ENGINEERING, .precision = 2}, (s_w95_range){0, 1}, 0.000123, text, sizeof(text));
    assert(!strcmp(text, "123.00e-06"));
    w95_axis_format(&(s_w95_axis){.flags = W95_AXIS_ENGINEERING, .precision = 2}, (s_w95_range){0, 1}, 999999, text, sizeof(text));
    assert(!strcmp(text, "1.00e+06"));
}

/*========================================================================*/

static void camera_fit(void){
    const s_w95_point3 tiny[] = {{-1e-100, 1e-100, 0}, {1e-100, 1e-100, 0}, {NAN, INFINITY, 0}};
    const s_w95_point3 huge[] = {{1e15, -DBL_MAX, 0}, {1e15 + 1, DBL_MAX, 2}};
    s_w95_view3 view = w95_view3_default();
    s_w95_projection3 p;
    s_w95_point3 a, b;
    w95_view3_preset(&view, W95_VIEW3_TOP);
    assert(!w95_view3_fit(&view, NULL, 0));
    assert(!w95_view3_fit(&view, tiny + 2, 1));
    assert(w95_view3_fit(&view, tiny, 3));
    assert(w95_view3_prepare(&p, &view, camera_bounds));
    assert(w95_view3_project(&p, tiny[0], &a) && w95_view3_project(&p, tiny[1], &b));
    assert(b.x - a.x > 200);
    view.equal = false;
    assert(w95_view3_fit(&view, huge, 2));
    assert(w95_view3_prepare(&p, &view, camera_bounds));
    assert(w95_view3_project(&p, huge[0], &a) && w95_view3_project(&p, huge[1], &b));
    assert(b.x - a.x > 100 && a.y - b.y > 100);
    assert(w95_view3_fit(&view, tiny, 1));
    view.axes[0] = (s_w95_axis){.flags = W95_AXIS_LOCK, .range = {3, 5}};
    view.axes[1] = (s_w95_axis){.flags = W95_AXIS_LOCK_MIN, .range = {-7, 7}, .max_span = 10};
    assert(w95_view3_fit(&view, tiny, 2));
    assert(view.axes[0].range.min == 3 && view.axes[0].range.max == 5 && view.axes[1].range.min == -7);
    view.axes[2].range = (s_w95_range){0};
    assert(!w95_view3_prepare(&p, &view, camera_bounds));
}

/*========================================================================*/

static bool camera_frame(s_w95 *ctx, s_w95_view3 *view, s_w95_input input){
    w95_begin_frame(ctx, 800, 500, &input);
    test_layout_fixture(ctx, camera_bounds);
    s_w95_viewport viewport = w95_viewport(ctx, "camera", true);
    bool changed = w95_view3_input(view, ctx, viewport);
    s_w95_projection3 p;
    assert(w95_view3_prepare(&p, view, viewport.bounds));
    w95_view3_axes(ctx, &p);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));

    return changed;
}

/*========================================================================*/

static void camera_navigation(void){
    s_w95 *ctx = w95_create(NULL);
    s_w95_view3 view = w95_view3_default(), other = view;
    s_w95_projection3 p;
    s_w95_point3 point, pixel;
    assert(ctx && w95_view3_prepare(&p, &view, camera_bounds));
    assert(w95_view3_unproject(&p, (s_w95_point3){260, 100, -view.distance}, &point));
    assert(camera_frame(ctx, &view, (s_w95_input){.mx = 260, .my = 100, .wheel_y = 2}));
    assert(w95_view3_prepare(&p, &view, camera_bounds));
    assert(w95_view3_project(&p, point, &pixel));
    assert(fabs(pixel.x - 260) < 1e-10 && fabs(pixel.y - 100) < 1e-10);
    assert(other.zoom == 1 && view.zoom > 1);
    view.flags = W95_VIEW3_NO_INPUT;
    assert(!camera_frame(ctx, &view, (s_w95_input){.mx = 260, .my = 100, .wheel_y = 1}));
    view.flags = 0;
    w95_view3_reset(&view);
    assert(!camera_frame(ctx, &view, (s_w95_input){.mx = 200, .my = 100, .pressed = {true}, .down = {true}, .time = 1}));
    assert(camera_frame(ctx, &view, (s_w95_input){.mx = 236, .my = 136, .down = {true}, .shift = true}));
    assert(view.pan.x == 0.1 && view.pan.y == 0.1);
    assert(camera_frame(ctx, &view, (s_w95_input){.mx = 410, .my = 200, .released = {true}}));
    assert(view.rotation.x != other.rotation.x);
    assert(w95_view3_turn(&view, view.home, 0.5));
    assert(w95_view3_turn(&view, view.home, 1));
    assert(!w95_view3_turn(&view, (s_w95_quat3){0}, 0.9));
    assert(!camera_frame(ctx, &view, (s_w95_input){.mx = 200, .my = 100, .pressed = {true}, .released = {true}, .time = 2}));
    assert(camera_frame(ctx, &view, (s_w95_input){.mx = 200, .my = 100, .pressed = {true}, .released = {true}, .time = 2.2}));
    assert(view.rotation.x == view.home.x && view.pan.x == 0);

    const double ticks[] = {-0.75, 0.0, 0.6};
    const char *names[] = {"Low", "Mid", "High"};
    view.axes[0].ticks = ticks;
    view.axes[0].tick_labels = names;
    view.axes[0].tick_count = 3;
    view.tick_step[1] = 0.2;
    view.minor_ticks[1] = 2;
    view.indicator = true;
    assert(camera_frame(ctx, &view, (s_w95_input){.mx = 643, .my = 360, .pressed = {true}, .released = {true}, .time = 3}));
    assert(view.rotation.w == 1);
    assert(w95_draw_data(ctx).vertex_count > 100);
    size_t vertices = w95_draw_data(ctx).vertex_count;
    assert(!camera_frame(ctx, &view, (s_w95_input){0}));
    assert(w95_draw_data(ctx).vertex_count == vertices);
    view.hidden_axes = 7u;
    view.box = view.indicator = false;
    assert(!camera_frame(ctx, &view, (s_w95_input){0}));
    assert(!w95_draw_data(ctx).vertex_count);

    for(int i = 0; i < 2048; ++i){
        s_w95_input input = {.mx = i % 638 + 20, .my = i % 358 + 10, .pressed = {i == 0}, .down = {true}};
        w95_begin_frame(ctx, 800, 500, &input);
        w95_view3_input(&view, ctx, (s_w95_viewport){.bounds = camera_bounds, .action = {.pressed = i == 0, .held = true}});
        w95_end_frame(ctx);
    }

    s_w95_quat3 q = view.rotation;
    assert(fabs(q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w - 1) < 1e-12);
    w95_destroy(ctx);
}

/*========================================================================*/

static bool camera_input(s_w95 *ctx, s_w95_view3 *view, s_w95_input input, bool takes_wheel){
    w95_begin_frame(ctx, 800, 500, &input);
    test_layout_fixture(ctx, camera_bounds);
    s_w95_viewport viewport = w95_view3_viewport(ctx, "bindings", view);
    assert(viewport.wheel == (takes_wheel ? input.wheel_y : 0));
    assert(w95_input(ctx)->wheel_y == (takes_wheel ? 0 : input.wheel_y));
    bool changed = w95_view3_input(view, ctx, viewport);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));

    return changed;
}

/*========================================================================*/

static void camera_bindings(void){
    s_w95 *ctx = w95_create(NULL);
    s_w95_view3 view = w95_view3_default();
    view.rotate_button = W95_MOUSE_RIGHT;
    view.pan_mod = 0;
    view.pan_sensitivity = 2;
    view.rotate_sensitivity = 0.5;
    view.zoom_sensitivity = 2;
    view.wheel_mod = W95_PLOT_CTRL;
    view.perspective = true;
    w95_view3_preset(&view, W95_VIEW3_TOP);
    s_w95_input press = {.mx = 340, .my = 190, .time = 1};
    press.pressed[W95_MOUSE_RIGHT] = press.down[W95_MOUSE_RIGHT] = true;
    s_w95_input move = {.mx = 394, .my = 190};
    move.down[W95_MOUSE_RIGHT] = true;
    s_w95_input release = {.mx = 394, .my = 190};
    release.released[W95_MOUSE_RIGHT] = true;
    assert(!camera_input(ctx, &view, press, false));
    assert(camera_input(ctx, &view, move, false));
    assert(!camera_input(ctx, &view, release, false));
    double angle = 2 * acos(view.rotation.w);
    assert(fabs(angle - 0.5 * asin(1.0 / 3.0)) < 1e-12);
    assert(view.pan.x == 0 && view.pan.y == 0);
    view.flags = W95_VIEW3_NO_ROTATE;
    assert(!camera_input(ctx, &view, press, false));
    assert(!camera_input(ctx, &view, move, false));
    assert(!camera_input(ctx, &view, release, false));
    assert(!camera_input(ctx, &view, (s_w95_input){.mx = 300, .my = 150, .time = 2, .pressed = {true}, .down = {true}}, false));
    assert(camera_input(ctx, &view, (s_w95_input){.mx = 318, .my = 186, .released = {true}}, false));
    assert(view.pan.x == 0.1 && view.pan.y == 0.2);

    s_w95_projection3 p;
    s_w95_point3 a, b;
    assert(w95_view3_prepare(&p, &view, camera_bounds));
    assert(w95_view3_unproject(&p, (s_w95_point3){345, 160, 1.0 / view.distance}, &a));
    s_w95_input middle = {.mx = 345, .my = 160, .time = 3};
    middle.down[W95_MOUSE_MIDDLE] = middle.pressed[W95_MOUSE_MIDDLE] = true;
    view.flags = W95_VIEW3_NO_WHEEL;
    assert(!camera_input(ctx, &view, middle, false));
    middle.down[W95_MOUSE_MIDDLE] = middle.pressed[W95_MOUSE_MIDDLE] = false;
    middle.released[W95_MOUSE_MIDDLE] = true;
    middle.my -= 30;
    assert(camera_input(ctx, &view, middle, false));
    assert(fabs(view.zoom - 1.15 * 1.15) < 1e-12);
    assert(w95_view3_prepare(&p, &view, camera_bounds));
    assert(w95_view3_project(&p, a, &b));
    assert(fabs(b.x - 345) < 1e-9 && fabs(b.y - 160) < 1e-9);
    s_w95_input wheel = {.mx = 345, .my = 160, .wheel_y = -1, .ctrl = true};
    assert(!camera_input(ctx, &view, wheel, false));
    view.flags = 0;
    wheel.ctrl = false;
    assert(!camera_input(ctx, &view, wheel, false));
    wheel.ctrl = true;
    assert(camera_input(ctx, &view, wheel, true));
    assert(fabs(view.zoom - 1.0) < 1e-12);
    assert(fabs(view.pan.x - 0.1) < 1e-12 && fabs(view.pan.y - 0.2) < 1e-12);

    view.flags = W95_VIEW3_NO_RESET;
    s_w95_input click = {.mx = 300, .my = 150, .time = 4, .pressed = {true}, .released = {true}};
    assert(!camera_input(ctx, &view, click, false));
    click.time += 0.2;
    assert(!camera_input(ctx, &view, click, false));
    assert(fabs(view.pan.x - 0.1) < 1e-12);
    view.flags = W95_VIEW3_NO_PAN;
    s_w95_point prior = view.pan;
    assert(camera_input(ctx, &view, wheel, true));
    assert(view.pan.x == prior.x && view.pan.y == prior.y);
    view.flags = W95_VIEW3_NO_ZOOM;
    assert(!camera_input(ctx, &view, wheel, false));

    view.flags = 0;
    view.pan_button = W95_MOUSE_COUNT;
    view.rotate_button = W95_MOUSE_COUNT;
    view.zoom_button = W95_MOUSE_COUNT;
    assert(!camera_input(ctx, &view, press, false));
    assert(!camera_input(ctx, &view, move, false));
    assert(!camera_input(ctx, &view, release, false));
    w95_destroy(ctx);
}

/*========================================================================*/

static void camera_solid(s_w95_solid3 solid, size_t vertices, size_t faces){
    size_t count = 0, triangles = 0;
    assert(w95_revolve3(solid, NULL, NULL, 0, NULL, 0, &count, &triangles));
    assert(vertices == count && faces == triangles);
    s_w95_point3 *points = calloc(count, sizeof(*points));
    s_w95_point3 *normals = calloc(count, sizeof(*normals));
    uint32_t *indices = calloc(3 * triangles, sizeof(*indices));
    assert(points && normals && indices);
    assert(!w95_revolve3(solid, points, normals, count - 1, indices, triangles, &count, &triangles));
    assert(!w95_revolve3(solid, points, normals, count, indices, triangles - 1, &count, &triangles));
    assert(w95_revolve3(solid, points, NULL, count, indices, triangles, &count, &triangles));
    assert(w95_revolve3(solid, points, normals, count, indices, triangles, &count, &triangles));

    for(size_t i = 0; i < count; ++i){
        assert(fabs(w95_distance3((s_w95_point3){0}, normals[i], NULL) - 1) < 1e-12);

        if(solid.kind == W95_SOLID_SPHERE){
            assert(fabs(w95_distance3(solid.a, points[i], NULL) - solid.radius) < 1e-12);
        }
    }

    for(size_t i = 0; i < triangles; ++i){
        const uint32_t *face = &indices[3 * i];
        assert(face[0] < count && face[1] < count && face[2] < count);
        s_w95_point3 u, v;
        w95_distance3(points[face[0]], points[face[1]], &u);
        w95_distance3(points[face[0]], points[face[2]], &v);
        s_w95_point3 normal = {u.y * v.z - u.z * v.y, u.z * v.x - u.x * v.z, u.x * v.y - u.y * v.x};

        for(int k = 0; k < 3; ++k){
            s_w95_point3 n = normals[face[k]];
            assert(n.x * normal.x + n.y * normal.y + n.z * normal.z > 0);
        }
    }

    free(points);
    free(normals);
    free(indices);
}

/*========================================================================*/

static void camera_solids(void){
    s_w95_solid3 solid = {.a = {1, 2, 3}, .radius = 3, .slices = 7, .stacks = 2};
    camera_solid(solid, 9, 14);
    solid.slices = 256;
    solid.stacks = 257;
    camera_solid(solid, 65538, 131072);
    solid.kind = W95_SOLID_FRUSTUM;
    solid.slices = 12;
    solid.b = (s_w95_point3){1, 5, 3};
    camera_solid(solid, 37, 24);
    solid.top_radius = 3;
    camera_solid(solid, 50, 48);
    solid.b = (s_w95_point3){7, -4, 1};
    solid.top_radius = 5;
    camera_solid(solid, 50, 48);
    solid.kind = W95_SOLID_DISC;
    camera_solid(solid, 13, 12);

    size_t count, faces;
    solid.b = solid.a;
    assert(!w95_revolve3(solid, NULL, NULL, 0, NULL, 0, &count, &faces));
    solid.kind = W95_SOLID_SPHERE;
    solid.stacks = SIZE_MAX;
    assert(!w95_revolve3(solid, NULL, NULL, 0, NULL, 0, &count, &faces));
    solid.stacks = 2;
    solid.radius = INFINITY;
    assert(!w95_revolve3(solid, NULL, NULL, 0, NULL, 0, &count, &faces));
}

/*========================================================================*/

static void camera_measurements(void){
    s_w95_point3 a = {1e15, -10, 1}, b = {1e15 + 3, -10, 5}, delta;
    assert(w95_distance3(a, b, &delta) == 5);
    assert(delta.x == 3 && delta.y == 0 && delta.z == 4);
    assert(fabs(w95_angle3((s_w95_point3){DBL_MAX, 0, 0}, (s_w95_point3){0, DBL_MIN, 0}) - acos(0.0)) < 1e-14);
    assert(isnan(w95_angle3((s_w95_point3){0}, a)));
}
#endif

/*========================================================================*/

int main(void){
#ifndef W95_NO_SCENE3
    camera_projection();
    camera_scales();
    camera_fit();
    camera_navigation();
    camera_bindings();
    camera_measurements();
    camera_solids();
#endif

    return 0;
}
