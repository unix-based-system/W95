#define W95_IMPLEMENTATION
#include "../w95.h"
#include "layout_fixture.h"
#include <math.h>
#include <stdio.h>

enum{
    SIDE = 161,
    CENTER = SIDE / 2,
    PIXELS = SIDE * SIDE
};

static uint8_t rgba[PIXELS * 4];
static double depth[PIXELS];
static uint32_t ids[PIXELS];
static s_w95_raster3 raster = {SIDE, SIDE, rgba, depth, ids};
static const s_w95_point3 square[] = {{-1, -1, 0}, {1, -1, 0}, {1, 1, 0}, {-1, 1, 0}};
static const s_w95_point3 triangle[] = {{-1, -1, 0.5}, {1, -1, 0.5}, {0, 1, 0.5}};
static const s_w95_point3 origin[] = {{0, 0, 0}};
static const uint32_t indices[] = {0, 1, 2, 0, 2, 3};

/*========================================================================*/

static void test_geometry(s_w95 *ctx, s_w95_scene3 *scene){
    const double values[] = {0, 1, 0.5};
    s_w95_color_scale scale = {.range = {0, 1}, .map = w95_colormap(W95_MAP_GRAYSCALE)};
    s_w95_object3 objects[] = {
        {.series = {.label = "Near", .scale = &scale}, .data = {.kind = W95_3D_TRIANGLES, .points = triangle, .count = 3}, .scalar = w95_values(values, 3), .cull = true},
        {.series = {.label = "Far"}, .data = {.kind = W95_3D_QUADS, .points = square, .count = 4}},
        {.series = {.label = "Point"}, .data = {.kind = W95_3D_SCATTER, .points = origin, .count = 1}}
    };
    s_w95_hit3 hit;

    for(int i = 0; i < 2; ++i){
        scene->view->perspective = i != 0;
        assert(w95_scene3_render(ctx, scene, objects, 3, &raster, 0));
        assert(w95_scene3_pick(scene, objects, 3, &raster, CENTER, CENTER, &hit));
        assert(hit.valid && hit.object == 0 && hit.element == 0);
        assert(fabs(hit.point.z - 0.5) < 1e-10 && fabs(hit.scalar - (hit.point.x + 1) / 2) < 1e-10);
        assert(abs(rgba[4 * (CENTER * SIDE + CENTER)] - 128) < 4);
        assert(!w95_scene3_pick(scene, objects, 3, &raster, -1, 1, &hit) && !hit.valid);
    }

    scene->view->perspective = false;
    s_w95_plane3 planes[] = {{{1, 0, 0}, -0.1}, {{0, 1, 0}, 0.3}};
    scene->planes = planes;
    scene->plane_count = 2;
    assert(w95_scene3_render(ctx, scene, objects, 3, &raster, 0));
    assert(!w95_raster3_pick(&raster, CENTER, CENTER));
    assert(w95_raster3_pick(&raster, CENTER + 10, CENTER) == 1);
    scene->planes = NULL;
    assert(!w95_scene3_render(ctx, scene, objects, 3, &raster, 0));
    scene->plane_count = 0;
    objects[2].data.points = (s_w95_point3[]){{0, 0, 0.2}};
    scene->view->near_clip = scene->view->distance - 0.25;
    assert(w95_scene3_render(ctx, scene, objects, 3, &raster, 0));
    assert(w95_scene3_pick(scene, objects, 3, &raster, CENTER, CENTER, &hit));
    assert(hit.object == 2 && hit.point.z == 0.2);
    scene->view->near_clip = 0.01;
    objects[0].data.points = (s_w95_point3[]){{1, -1, 0.5}, {-1, -1, 0.5}, {0, 1, 0.5}};
    assert(w95_scene3_render(ctx, scene, objects, 1, &raster, 0));
    assert(!w95_raster3_pick(&raster, CENTER, CENTER));
    objects[0].data.points = (s_w95_point3[3]){0};
    assert(w95_scene3_render(ctx, scene, objects, 1, &raster, 0));
    assert(!w95_raster3_pick(&raster, CENTER, CENTER));
    objects[0].data.count = 2;
    assert(!w95_scene3_render(ctx, scene, objects, 1, &raster, 0));
    assert(w95_scene3_render(ctx, scene, NULL, 0, &raster, 0));
}

/*========================================================================*/

static void test_mesh(s_w95 *ctx, s_w95_scene3 *scene){
    uint8_t texel[] = {15, 134, 253, 255};
    s_w95_object3 mesh = {.series = {.label = "Map"}, .data = {.kind = W95_3D_IMAGE, .points = square, .count = 4},
                          .width = 1, .height = 1, .rgba = texel};
    assert(w95_scene3_render(ctx, scene, &mesh, 1, &raster, 0));
    assert(!memcmp(rgba + 4 * (CENTER * SIDE + CENTER), texel, 4));
    mesh.width = 0;
    assert(!w95_scene3_render(ctx, scene, &mesh, 1, &raster, 0));
    mesh.data = (s_w95_spatial_layer){.kind = W95_3D_SURFACE, .points = square, .count = 4, .indices = indices, .triangles = 2};
    mesh.light = (s_w95_point3){0, 0, 1};
    mesh.faces = (s_w95_color[]){W95_COLOR_GREEN, W95_COLOR_RED};
    assert(w95_scene3_render(ctx, scene, &mesh, 1, &raster, 0));
    assert(w95_raster3_pick(&raster, CENTER + 8, CENTER) == 1);
    assert(w95_raster3_pick(&raster, CENTER - 8, CENTER) == 2);
    s_w95_point3 slope[] = {{-1, -1, -1}, {1, -1, 1}, {1, 1, 1}, {-1, 1, -1}};
    mesh.data.kind = W95_3D_BANDS;
    mesh.data.points = slope;
    mesh.data.levels = (double[]){0};
    mesh.data.level_count = 1;
    assert(w95_scene3_render(ctx, scene, &mesh, 1, &raster, 0));
    assert(w95_raster3_pick(&raster, CENTER + 8, CENTER) == 1);
    assert(memcmp(rgba + 4 * (CENTER * SIDE + CENTER - 8), rgba + 4 * (CENTER * SIDE + CENTER + 8), 4));
    mesh.data.kind = W95_3D_CONTOUR;
    assert(w95_scene3_render(ctx, scene, &mesh, 1, &raster, 0));
    assert(w95_raster3_pick(&raster, CENTER, CENTER));
    assert(!w95_raster3_pick(&raster, CENTER + 8, CENTER));
    mesh.data.levels = (double[]){NAN};
    assert(!w95_scene3_render(ctx, scene, &mesh, 1, &raster, 0));
    mesh.data.kind = W95_3D_SURFACE;
    mesh.data.indices = (uint32_t[]){4, 1, 2, 0, UINT32_MAX, 3};
    assert(w95_scene3_render(ctx, scene, &mesh, 1, &raster, 0));
    assert(!w95_raster3_pick(&raster, CENTER, CENTER));
    mesh.data.triangles = SIZE_MAX;
    assert(!w95_scene3_render(ctx, scene, &mesh, 1, &raster, 0));
    float xyz[] = {0, 0, 0, NAN, 0, INFINITY};
    mesh = (s_w95_object3){.data = {.kind = W95_3D_SCATTER, .count = 2}};

    for(int i = 0; i < 3; ++i){
        s_w95_values *v = i == 0 ? &mesh.x : i == 1 ? &mesh.y : &mesh.z;
        *v = (s_w95_values){.data = xyz + i, .stride = 3 * sizeof(float), .count = 2, .type = W95_F32};
    }

    assert(w95_scene3_render(ctx, scene, &mesh, 1, &raster, 0));
    assert(w95_raster3_pick(&raster, CENTER, CENTER) == 1);
    xyz[0] = NAN;
    assert(w95_scene3_render(ctx, scene, &mesh, 1, &raster, 0));
    assert(!w95_raster3_pick(&raster, CENTER, CENTER));
    mesh.data.count = SIZE_MAX;
    assert(!w95_scene3_render(ctx, scene, &mesh, 1, &raster, 0));
}

/*========================================================================*/

static void test_export(void){
    s_w95_bitmap image = {.pixels = rgba, .width = SIDE, .height = SIDE, .channels = 4, .depth = 8, .stride = SIDE * 4, .size = sizeof(rgba)};
    s_w95_image_buffer encoded = {0};
    s_w95_bitmap result = {0};
    w95_raster3_clear(&raster, W95_COLOR_BLUE);
    rgba[(6 * SIDE + 4) * 4] = 51;

    for(int i = 0; i < 2; ++i){
        assert(w95_plot_encode(&image, (s_w95_rect){2, 3, 10, 8}, 2, i ? W95_IMAGE_JPEG : W95_IMAGE_PNG, &encoded, NULL, NULL));
        assert(w95_image_decode(encoded.data, encoded.size, &result, NULL, NULL));
        assert(result.width == 20 && result.height == 16);
        assert(i || result.pixels[0] == 51);
        w95_image_buffer_free(&encoded);
        w95_bitmap_free(&result);
    }

    assert(!w95_plot_encode(&image, (s_w95_rect){2, 3, INT_MAX, 8}, 2, W95_IMAGE_PNG, &encoded, NULL, NULL));
    image.stride = 0;
    assert(!w95_plot_encode(&image, (s_w95_rect){2, 3, 10, 8}, 1, W95_IMAGE_PNG, &encoded, NULL, NULL));
}

/*========================================================================*/

static void on_select(void *user, s_w95_hit3 hit){
    assert(hit.valid && hit.object == 0);
    ++*(int *)user;
}

/*========================================================================*/

static void test_pair_frame(s_w95 *ctx, s_w95_scene3 scenes[2], s_w95_input input){
    const s_w95_object3 objects[] = {
        {.series = {.label = "Cloud"}, .data = {.kind = W95_3D_SCATTER, .points = origin, .count = 1}},
        {.series = {.label = "Surface"}, .data = {.kind = W95_3D_QUADS, .points = square, .count = 4}}
    };

    w95_begin_frame(ctx, 900, 400, &input);

    for(int i = 0; i < 2; ++i){
        test_layout_fixture(ctx, (s_w95_rect){450 * i, 0, 445, 390});
        assert(w95_plot_begin(ctx, i ? "Second" : "First", W95_PLOT_NO_LEGEND));
        assert(w95_plot_scene3(ctx, &scenes[i], &objects[i], 1));
        w95_plot_end(ctx);
    }

    w95_end_frame(ctx);
    assert(!w95_error(ctx));
}

/*========================================================================*/

static void test_pair(s_w95 *ctx){
    s_w95_view3 cameras[] = {w95_view3_default(), w95_view3_default()};
    s_w95_scene3 scenes[] = {{.view = &cameras[0]}, {.view = &cameras[1]}};
    cameras[0].rotate_button = cameras[1].rotate_button = W95_MOUSE_RIGHT;
    cameras[0].indicator = true;
    test_pair_frame(ctx, scenes, (s_w95_input){0});
    test_pair_frame(ctx, scenes, (s_w95_input){0});
    s_w95_rect left = scenes[0].area, right = scenes[1].area;
    assert(left.x + left.w <= right.x && left.w >= 200 && right.w >= 200);

    s_w95_input input = {.mx = left.x + left.w / 2, .my = left.y + left.h / 2};
    input.down[W95_MOUSE_RIGHT] = input.pressed[W95_MOUSE_RIGHT] = true;
    test_pair_frame(ctx, scenes, input);
    input.pressed[W95_MOUSE_RIGHT] = false;
    input.mx = right.x + right.w / 2;
    test_pair_frame(ctx, scenes, input);
    assert(cameras[0].rotation.x != cameras[0].home.x && cameras[1].rotation.x == cameras[1].home.x);
    assert(!scenes[1].hovered.valid);
    input.down[W95_MOUSE_RIGHT] = false;
    input.released[W95_MOUSE_RIGHT] = true;
    test_pair_frame(ctx, scenes, input);
    input.released[W95_MOUSE_RIGHT] = false;
    input.wheel_y = 2;
    test_pair_frame(ctx, scenes, input);
    assert(cameras[0].zoom == 1 && cameras[1].zoom > 1);
    input.wheel_y = 0;
    input.down[W95_MOUSE_RIGHT] = input.pressed[W95_MOUSE_RIGHT] = true;
    test_pair_frame(ctx, scenes, input);
    input.down[W95_MOUSE_RIGHT] = input.pressed[W95_MOUSE_RIGHT] = false;
    input.released[W95_MOUSE_RIGHT] = true;
    test_pair_frame(ctx, scenes, input);
    assert(scenes[1].hovered.valid && !scenes[1].selected.valid);

    input = (s_w95_input){.mx = left.x + left.w - 14, .my = left.y + left.h - 12, .time = 12};
    input.down[W95_MOUSE_LEFT] = input.pressed[W95_MOUSE_LEFT] = true;
    test_pair_frame(ctx, scenes, input);
    input.down[W95_MOUSE_LEFT] = input.pressed[W95_MOUSE_LEFT] = false;
    input.released[W95_MOUSE_LEFT] = true;
    input.mx -= 40;
    test_pair_frame(ctx, scenes, input);
    assert(cameras[0].rotation.w == 1 && !scenes[0].selected.valid);

    //<----- moving the pointer across scenes does not move keyboard focus.
    input = (s_w95_input){.mx = right.x + right.w / 2, .my = right.y + right.h / 2, .key[W95_KEY_RIGHT] = true};
    test_pair_frame(ctx, scenes, input);
    assert(cameras[0].rotation.w < 1 && cameras[1].rotation.w == cameras[1].home.w);
    double previous_pan = cameras[1].pan.y;
    test_pair_frame(ctx, scenes, (s_w95_input){.shift = true, .key[W95_KEY_UP] = true});
    assert(cameras[0].pan.y < 0 && cameras[1].pan.y == previous_pan);
    test_pair_frame(ctx, scenes, (s_w95_input){.key[W95_KEY_HOME] = true});
    assert(cameras[0].rotation.w == cameras[0].home.w && cameras[0].pan.y == 0);
    test_pair_frame(ctx, scenes, (s_w95_input){.key[W95_KEY_TAB] = true});
    double previous = cameras[1].zoom;
    test_pair_frame(ctx, scenes, (s_w95_input){.key[W95_KEY_PAGE_DOWN] = true});
    assert(cameras[0].zoom == 1 && cameras[1].zoom < previous);
    cameras[1].flags = W95_VIEW3_NO_INPUT;
    previous = cameras[1].zoom;
    test_pair_frame(ctx, scenes, (s_w95_input){.key[W95_KEY_PAGE_UP] = true});
    assert(cameras[1].zoom == previous && !w95_focused_widget(ctx));
}

/*========================================================================*/

static void test_frames(s_w95 *ctx, s_w95_scene3 *scene){
    int selected = 0;
    scene->user = &selected;
    scene->select = on_select;

    for(int frame = 0; frame < 6; ++frame){
        s_w95_input input = {.mx = scene->area.x + scene->area.w / 2, .my = scene->area.y + scene->area.h / 2};
        input.pressed[0] = input.down[0] = frame == 1;
        input.released[0] = frame == 2;
        input.wheel_y = frame == 5;
        w95_begin_frame(ctx, 420, 300, &input);
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING, .y.policy = W95_SIZE_EXPANDING});
        assert(w95_plot_begin(ctx, "Scope", 0));
        s_w95_object3 dot = {.series = {.label = "Probe"}, .data = {.kind = W95_3D_SCATTER, .points = origin, .count = 1}};
        assert(w95_plot_scene3(ctx, scene, &dot, 1));

        if(frame == 3 || frame == 5){
            assert(w95_plot_set_visible(ctx, "Probe", frame == 5));
        }

        w95_plot_end(ctx);
        assert(w95_plot_bounds(ctx).w >= scene->area.w);

        if(frame){
            assert(scene->hovered.valid == (frame < 3 || frame == 5));
        }

        w95_end_frame(ctx);
        assert(!w95_error(ctx));
    }

    assert(scene->selected.valid && selected == 1 && scene->view->zoom > 1);
}

/*========================================================================*/

int main(void){
    s_w95 *ctx = w95_create(NULL);
    s_w95_view3 view = w95_view3_default();
    s_w95_scene3 scene = {.view = &view};
    w95_view3_preset(&view, W95_VIEW3_TOP);
    test_geometry(ctx, &scene);
    test_mesh(ctx, &scene);
    test_export();
    test_frames(ctx, &scene);
    test_pair(ctx);
    w95_destroy(ctx);
    puts("Scene geometry, clipping, inspection, selection and plot exports passed.");

    return 0;
}
