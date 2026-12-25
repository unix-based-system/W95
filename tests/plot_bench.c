#define W95_IMPLEMENTATION
#include "../w95.h"
#include <assert.h>
#include <stdio.h>
#include <time.h>

/*========================================================================*/

static void *bench_allocate(void *user, size_t bytes){
    ++*(size_t *)user;

    return malloc(bytes);
}

/*========================================================================*/

static void bench_release(void *user, void *memory){
    (void)user;
    free(memory);
}

/*========================================================================*/

static void bench_plot(size_t count, int kind){
    bool spatial = kind >= 1 && kind <= 3;
    size_t calls = 0;
    s_w95_allocator allocator = {&calls, bench_allocate, bench_release};
    s_w95 *ctx = w95_create(&allocator);
    s_w95_point3 *data = malloc(count * sizeof(*data));
    s_w95_axis axis = {.range = {-1, 1}, .flags = W95_AXIS_MANUAL};
    s_w95_series series = {.label = "Data", .marker = kind == 4 || kind == 5 || kind == 7 ? W95_MARKER_NONE : W95_MARKER_SQUARE};
    size_t side = (size_t)sqrt((double)count);
    size_t faces = (side - 1) * (side - 1) * 2;
    uint32_t *indices = malloc(faces * 3 * sizeof(*indices));
    assert(data && ctx && indices);

    for(size_t i = 0; i < count; ++i){
        double x = spatial ? 24.0 * (i % side) / side - 12 : 2.0 * i / count - 1;
        double y = 24.0 * (i / side) / side - 12;
        data[i] = (s_w95_point3){x, sin(i * 0.1), y};
    }

    for(size_t i = 0; i < faces / 2; ++i){
        uint32_t a = (uint32_t)(i + i / (side - 1));
        uint32_t b = a + (uint32_t)side;
        memcpy(indices + i * 6, (uint32_t[]){a, a + 1, b, b, a + 1, b + 1}, 6 * sizeof(*indices));
    }

    s_w95_spatial_layer layer = {.kind = kind == 1 ? W95_3D_SCATTER : W95_3D_SURFACE, .points = data, .count = count};

    if(kind == 2){
        layer.indices = indices;
        layer.triangles = faces;
    }else if(kind == 3){
        layer.rows = layer.cols = side;
        layer.count = side * side;
    }

    clock_t start = 0;
    const int frames = kind >= 4 ? 25 : 5;

    for(int i = 0; i <= frames; ++i){
        if(i == 1){
            calls = 0;
            start = clock();
        }

        static const char *const titles[] = {"Scope", "Signal", "Input", "Output"};
        int views = kind == 8 ? 4 : 1;
        w95_begin_frame(ctx, views == 4 ? 1280 : 800, views == 4 ? 900 : 600, NULL);

        for(int view = 0; view < views; ++view){
            s_w95_layout_hint hint = {.x.policy = W95_SIZE_EXPANDING, .y.policy = W95_SIZE_EXPANDING};

            if(views == 4){
                hint.y.policy = W95_SIZE_FIXED;
                hint.y.preferred = 210;
            }

            w95_layout_next_hint(ctx, hint);
            assert(w95_plot_begin(ctx, titles[view], W95_PLOT_NO_INPUT));
            s_w95_axis horizontal = axis;

            if(kind == 5){
                horizontal.range = (s_w95_range){0.1, 0.15};
            }

            w95_plot_axis(ctx, false, 0, horizontal);
            w95_plot_axis(ctx, true, 0, axis);

            if(spatial){
                assert(w95_plot_spatial(ctx, series, (s_w95_camera3){0}, &layer, 1));
            }else{
                s_w95_xy xy = w95_xy(&data->x, &data->y, count);
                xy.x.stride = xy.y.stride = sizeof(*data);
                e_w95_plot_kind type = kind == 6 ? W95_SCATTER : kind == 7 ? W95_SHADED : W95_LINE;
                unsigned flags = kind == 0 ? W95_DATA_SORTED | W95_DATA_LOD : 0u;
                assert(w95_plot_series(ctx, type, series, xy, (s_w95_plot_options){.flags = flags}));
            }

            w95_plot_end(ctx);
        }

        w95_end_frame(ctx);
        assert(!w95_error(ctx));
    }

    double ms = 1000.0 * (clock() - start) / CLOCKS_PER_SEC / frames;
    s_w95_draw_data draw = w95_draw_data(ctx);
    printf("%d %llu %.3f %llu %llu %llu %llu %llu\n", kind, (unsigned long long)count, ms,
        (unsigned long long)w95_memory_used(ctx), (unsigned long long)calls, (unsigned long long)draw.command_count,
        (unsigned long long)draw.vertex_count, (unsigned long long)draw.index_count);
    w95_destroy(ctx);
    free(indices);
    free(data);
}

/*========================================================================*/

int main(void){
    puts("kind count ms ctx_bytes allocations batches vertices indices");

    for(int k = 0; k < 4; ++k){
        for(size_t n = 1000; n <= (k < 2 ? 1000000u : 100000u); n *= 10){
            bench_plot(n, k);
        }
    }

    //<----- full resolution lines, clipped lines without sorted hints, scatter and shaded bands.
    for(int k = 4; k <= 7; ++k){
        bench_plot(100000, k);
    }

    bench_plot(10000, 8);

    return 0;
}
