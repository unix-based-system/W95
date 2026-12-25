//<----- compile with an implementation object from the chosen revision.
//<----- see docs/font-performance.md for the matching compiler commands.
#include "w95.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#if defined(W95_FONT_EMBEDDED) && !defined(W95_NO_TRUETYPE)
#include "../demos/demo_symbols.h"
#define BENCH_TRUETYPE
#endif

enum{
    BENCH_BATCHES = 9,
    BENCH_STARTS = 5000,
    BENCH_ATLASES = 128,
    BENCH_COLD = 16,
    BENCH_FRAMES = 100
};

/*========================================================================*/

static void bench_require(bool ok){
    if(!ok){
        fputs("font benchmark failed\n", stderr);
        exit(EXIT_FAILURE);
    }
}

/*========================================================================*/

static double bench_elapsed(clock_t start, int count){
    clock_t end = clock();
    bench_require(start != (clock_t)-1 && end != (clock_t)-1 && end >= start);

    return 1000000.0 * (end - start) / CLOCKS_PER_SEC / count;
}

/*========================================================================*/

static int bench_compare(const void *a, const void *b){
    double left = *(const double *)a;
    double right = *(const double *)b;

    return (left > right) - (left < right);
}

/*========================================================================*/

static double bench_median(double *times){
    qsort(times, BENCH_BATCHES, sizeof(*times), bench_compare);

    return times[BENCH_BATCHES / 2];
}

/*========================================================================*/

static void *bench_allocate(void *user, size_t bytes){
    size_t *calls = user;
    ++*calls;

    return malloc(bytes);
}

/*========================================================================*/

static void bench_free(void *user, void *ptr){
    (void)user;
    free(ptr);
}

/*========================================================================*/

static s_w95 *bench_create(int sizes, size_t *calls){
    s_w95_allocator allocator = {calls, bench_allocate, bench_free};
    s_w95 *ctx = w95_create(&allocator);
    bench_require(ctx != NULL);

#ifdef BENCH_TRUETYPE
    if(sizes){
        s_w95_font face = w95_font_load_memory(ctx, demo_symbols, sizeof(demo_symbols), "Source", 0u, W95_FONT_BORROW);
        bench_require(face != W95_FONT_INVALID && w95_font_set_default(ctx, face, 18.0f));
    }
#else
    (void)sizes;
#endif

    return ctx;
}

/*========================================================================*/

static void bench_frame(s_w95 *ctx, int sizes){
    const char *line = "ABCDEFGHIJKLMNOPQRSTUVWXYZ 0123456789 AVATAR Á";
    w95_begin_frame(ctx, 1280, 720, NULL);

    for(int row = 0; row < 24; ++row){
#ifdef BENCH_TRUETYPE
        const float pixels[] = {14, 18, 24};

        if(sizes > 1){
            bench_require(w95_font_push(ctx, W95_FONT_CURRENT, pixels[row % 3]));
        }
#else
        (void)sizes;
#endif
        int width = w95_text_width(ctx, line);
        bench_require(width > 0 && width < 1280);
        w95_text(ctx, (1280 - width) / 2, 8 + row * 29, line, 0x000000ffu);

#ifdef BENCH_TRUETYPE
        if(sizes > 1){
            w95_font_pop(ctx);
        }
#endif
    }

    w95_end_frame(ctx);
    bench_require(!w95_error(ctx) && w95_draw_data(ctx).vertex_count);
}

/*========================================================================*/

static void bench_run(const char *label, int sizes){
    double startup[BENCH_BATCHES], cold[BENCH_BATCHES], warm[BENCH_BATCHES];
    size_t calls = 0;

    for(int batch = 0; batch < BENCH_BATCHES; ++batch){
        clock_t start = clock();

        for(int i = 0; i < BENCH_STARTS; ++i){
            w95_destroy(bench_create(sizes, &calls));
        }

        startup[batch] = bench_elapsed(start, BENCH_STARTS);
        cold[batch] = 0;

        for(int i = 0; i < BENCH_COLD; ++i){
            s_w95 *ctx = bench_create(sizes, &calls);
            start = clock();
            bench_frame(ctx, sizes);
            cold[batch] += bench_elapsed(start, BENCH_COLD);
            w95_destroy(ctx);
        }
    }

    s_w95 *ctx = bench_create(sizes, &calls);
    size_t ready = w95_memory_used(ctx);

    for(int i = 0; i < 8; ++i){
        bench_frame(ctx, sizes);
    }

    size_t atlas = 0, rasterized = 0;
#ifdef BENCH_TRUETYPE
    rasterized = w95_font_stats(ctx).rasterizations;
    atlas = w95_font_stats(ctx).bytes;
#endif

    calls = 0;

    for(int batch = 0; batch < BENCH_BATCHES; ++batch){
        clock_t start = clock();

        for(int i = 0; i < BENCH_FRAMES; ++i){
            bench_frame(ctx, sizes);
        }

        warm[batch] = bench_elapsed(start, BENCH_FRAMES);
    }

#ifdef BENCH_TRUETYPE
    bench_require(w95_font_stats(ctx).rasterizations == rasterized && !w95_font_stats(ctx).missing);
#endif
    s_w95_draw_data draw = w95_draw_data(ctx);
    printf("%s,%.3f,%.2f,%.2f,%zu,%zu,%zu,%zu,%zu,%zu,%zu\n", label, bench_median(startup), bench_median(cold), bench_median(warm),
        ready, w95_memory_used(ctx), atlas, rasterized, calls, draw.command_count, draw.vertex_count);
    w95_destroy(ctx);
}

/*========================================================================*/

int main(void){
    static uint8_t alpha[W95_FONT_WIDTH * W95_FONT_HEIGHT];
    double atlas[BENCH_BATCHES];

    for(int batch = 0; batch < BENCH_BATCHES; ++batch){
        clock_t start = clock();

        for(int i = 0; i < BENCH_ATLASES; ++i){
            w95_font_atlas(alpha);
        }

        atlas[batch] = bench_elapsed(start, BENCH_ATLASES);
    }

    printf("static_atlas_us,%.2f\n", bench_median(atlas));
    puts("font,setup_teardown_us,cold_us,warm_us,ready_bytes,live_bytes,cache_bytes,rasterized,warm_allocs,commands,vertices");
    bench_run("embedded", 0);

#ifdef BENCH_TRUETYPE
    bench_run("symbols18", 1);
    bench_run("symbols14_18_24", 3);
#endif

    return 0;
}
