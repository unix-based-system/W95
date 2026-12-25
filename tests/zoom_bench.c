//<----- use the same source with both headers. measure fresh renders independently of texture uploads.
#define W95_IMPLEMENTATION
#include "../w95.h"
#include <assert.h>
#include <stdio.h>
#include <time.h>

#ifndef BENCH_FRAMES
#define BENCH_FRAMES 101
#endif

typedef struct{
    int width;
    int height;
    int side;
    bool indexed;
    bool motion;
    int views;
} s_zoom_case;

/*========================================================================*/

static void *zoom_allocate(void *user, size_t bytes){
    ++*(size_t *)user;

    return malloc(bytes);
}

/*========================================================================*/

static void zoom_release(void *user, void *memory){
    (void)user;
    free(memory);
}

/*========================================================================*/

static int zoom_compare(const void *left, const void *right){
    double a = *(const double *)left;
    double b = *(const double *)right;

    return (a > b) - (a < b);
}

/*========================================================================*/

static uint32_t zoom_checksum(uint32_t hash, const void *data, size_t size){
    const uint8_t *bytes = data;

    for(size_t i = 0; i < size; ++i){
        hash = (hash ^ bytes[i]) * 16777619u;
    }

    return hash;
}

/*========================================================================*/

static void zoom_run(s_zoom_case config, int zoom){
    size_t calls = 0;
    s_w95_allocator allocator = {&calls, zoom_allocate, zoom_release};
    s_w95 *ctx = w95_create(&allocator);
    int side = config.side;
    int count = side * side;
    int faces = 2 * (side - 1) * (side - 1);
    s_w95_point3 *points = malloc(count * sizeof(*points));
    uint32_t *indices = malloc(3 * faces * sizeof(*indices));
    size_t pixels = (size_t)config.width * config.height;
    s_w95_raster3 r = {config.width, config.height, malloc(4 * pixels), malloc(sizeof(double) * pixels), malloc(sizeof(uint32_t) * pixels)};
    assert(ctx && points && indices && r.rgba && r.depth && r.ids);

    for(int i = 0; i < count; ++i){
        double x = 2.0 * (i % side) / (side - 1) - 1;
        double y = 2.0 * (i / side) / (side - 1) - 1;
        double z = 0.58 * sin(3.5 * x + 1.6 * y) * cos(3.1 * y) * exp(-0.4 * (x * x + y * y));
        points[i] = (s_w95_point3){x, y, z};
    }

    for(int i = 0; i < faces / 2; ++i){
        uint32_t a = (uint32_t)(i + i / (side - 1));
        uint32_t b = a + (uint32_t)side;
        memcpy(indices + i * 6, (uint32_t[]){a, a + 1, b + 1, a, b + 1, b}, 6 * sizeof(*indices));
    }

    s_w95_view3 view = w95_view3_default();
    s_w95_scene3 scene = {.view = &view};
    s_w95_color_scale scale = {.range = {-0.62, 0.62}, .map = w95_colormap(W95_MAP_TURBO)};
    s_w95_object3 object = {
        .series = {.scale = &scale}, .light = {0.35, -0.52, 0.9},
        .data = {.kind = W95_3D_SURFACE, .points = points, .count = count, .rows = side, .cols = side}
    };

    if(config.indexed){
        object.data.indices = indices;
        object.data.triangles = faces;
        object.edges = W95_RGBA(0, 0, 0, 255);
    }

    view.perspective = config.motion;
    view.zoom = zoom;
    double samples[BENCH_FRAMES];
    double total = 0;

    for(int i = -2; i < BENCH_FRAMES; ++i){
        if(!i){
            calls = 0;
        }

        clock_t start = clock();

        for(int j = 0; j < config.views; ++j){
            if(config.motion){
                double t = 0.05 * i + j;
                w95_view3_orbit(&view, 0.75 + 0.2 * sin(t), 0.6 + 0.1 * cos(t));
                view.pan.x = 0.04 * cos(t);
            }

            assert(w95_scene3_render(ctx, &scene, &object, 1, &r, 0));
        }

        clock_t end = clock();
        assert(start != (clock_t)-1 && end >= start);

        if(i >= 0){
            samples[i] = 1000.0 * (end - start) / CLOCKS_PER_SEC;
            total += samples[i];
        }
    }

    qsort(samples, BENCH_FRAMES, sizeof(*samples), zoom_compare);
    size_t covered = 0;

    for(size_t i = 0; i < pixels; ++i){
        covered += r.ids[i] != 0;
    }

    assert(covered && total > 0);
    uint32_t hash = zoom_checksum(2166136261u, r.rgba, 4 * pixels);
    hash = zoom_checksum(hash, r.depth, pixels * sizeof(*r.depth));
    hash = zoom_checksum(hash, r.ids, pixels * sizeof(*r.ids));
    printf("%s,%dx%d,%d,%d,%d,%.3f,%.3f,%.3f,%.3f,%.1f,%llu,%llu,%llu,%08lx\n",
        config.indexed ? "mesh" : config.motion ? "orbit" : "surface", r.width, r.height, config.views, faces, zoom,
        total / BENCH_FRAMES, samples[(BENCH_FRAMES - 1) / 2], samples[(BENCH_FRAMES * 95 - 1) / 100], samples[(BENCH_FRAMES * 99 - 1) / 100],
        1000 * BENCH_FRAMES / total, (unsigned long long)w95_memory_used(ctx), (unsigned long long)calls, (unsigned long long)covered, (unsigned long)hash);
    free(r.ids);
    free(r.depth);
    free(r.rgba);
    free(indices);
    free(points);
    w95_destroy(ctx);
}

/*========================================================================*/

int main(void){
    static const int zooms[] = {1, 2, 4, 8, 32, 1024, 100000};
    puts("case,resolution,views,faces_per_view,zoom,mean_ms,p50_ms,p95_ms,p99_ms,cpu_fps,ctx_bytes,timed_allocs,covered_last,checksum");

    for(size_t i = 0; i < sizeof(zooms) / sizeof(zooms[0]); ++i){
        zoom_run((s_zoom_case){800, 480, 37, false, false, 1}, zooms[i]);
    }

    zoom_run((s_zoom_case){800, 480, 193, true, false, 1}, 1);
    zoom_run((s_zoom_case){800, 480, 193, true, false, 1}, 32);
    zoom_run((s_zoom_case){1280, 720, 65, false, true, 1}, 4);
    zoom_run((s_zoom_case){480, 320, 65, false, true, 4}, 4);

    return 0;
}
