//<----- standalone benchmark. define W95_BENCH_STB and supply an external include path to compare codecs.
#define W95_IMPLEMENTATION
#include "../w95.h"
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef union{
    size_t size;
    long double alignment;
} u_bench_header;

static size_t GLOB_LIVE;
static size_t GLOB_PEAK;

/*========================================================================*/

static void bench_require(bool ok, const char *error){
    if(!ok){
        fprintf(stderr, "%s\n", error ? error : "benchmark failed");
        exit(EXIT_FAILURE);
    }
}

/*========================================================================*/

static void *bench_resize(void *ptr, size_t size){
    u_bench_header *header = ptr ? (u_bench_header *)ptr - 1 : NULL;
    size_t old = header ? header->size : 0;

    bench_require(size <= SIZE_MAX - sizeof(*header), "allocation overflow");
    header = realloc(header, sizeof(*header) + size);
    bench_require(header != NULL, "allocation failed");
    header->size = size;
    GLOB_LIVE = GLOB_LIVE - old + size;

    if(GLOB_LIVE > GLOB_PEAK){
        GLOB_PEAK = GLOB_LIVE;
    }

    return header + 1;
}

/*========================================================================*/

static void *bench_alloc(void *user, size_t size){
    (void)user;

    return bench_resize(NULL, size);
}

/*========================================================================*/

static void bench_free(void *user, void *ptr){
    (void)user;

    if(ptr){
        u_bench_header *header = (u_bench_header *)ptr - 1;
        GLOB_LIVE -= header->size;
        free(header);
    }
}

#ifdef W95_BENCH_STB
#define STBI_ONLY_JPEG
#define STBI_ONLY_PNG
#define STBI_NO_STDIO
#define STBI_MALLOC(n) bench_alloc(NULL, (n))
#define STBI_REALLOC(p, n) bench_resize((p), (n))
#define STBI_FREE(p) bench_free(NULL, (p))
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>
#define STBI_WRITE_NO_STDIO
#define STBIW_MALLOC(n) bench_alloc(NULL, (n))
#define STBIW_REALLOC(p, n) bench_resize((p), (n))
#define STBIW_FREE(p) bench_free(NULL, (p))
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb_image_write.h>

typedef struct{
    uint8_t *bytes;
    size_t size;
    size_t capacity;
} s_bench_sink;

/*========================================================================*/

static void bench_write(void *user, void *data, int count){
    s_bench_sink *sink = user;
    bench_require(count >= 0 && (size_t)count <= SIZE_MAX - sink->size, "output overflow");
    size_t end = sink->size + (size_t)count;

    if(end > sink->capacity){
        size_t capacity = sink->capacity ? sink->capacity : 1024;

        while(capacity < end){
            bench_require(capacity <= SIZE_MAX / 2, "output too large");
            capacity *= 2;
        }

        sink->bytes = bench_resize(sink->bytes, capacity);
        sink->capacity = capacity;
    }

    memcpy(sink->bytes + sink->size, data, (size_t)count);
    sink->size = end;
}
#endif

/*========================================================================*/

//<----- keep an untracked copy only for validation and identical input to both decoders.
static void bench_encode(bool stb, e_w95_image_format format, const s_w95_bitmap *src, const s_w95_image_options *opts, s_w95_image_buffer *copy){
    s_w95_image_buffer out = {0};

#ifdef W95_BENCH_STB
    if(stb){
        s_bench_sink sink = {0};
        int ok = format == W95_IMAGE_PNG
            ? stbi_write_png_to_func(bench_write, &sink, src->width, src->height, src->channels, src->pixels, (int)src->stride)
            : stbi_write_jpg_to_func(bench_write, &sink, src->width, src->height, src->channels, src->pixels, opts->jpeg_quality);
        bench_require(ok && sink.size, "stb encode failed");
        out.data = sink.bytes;
        out.size = sink.size;
    }
#endif

    if(!stb){
        const char *error = NULL;
        bool ok = w95_image_encode(format, src, &out, opts, &error);
        bench_require(ok, error);
    }

    if(copy){
        copy->size = out.size;
        copy->data = malloc(out.size);
        bench_require(copy->data != NULL, "copy failed");
        memcpy(copy->data, out.data, out.size);
    }

    if(stb){
        bench_free(NULL, out.data);
    }else{
        w95_image_buffer_free(&out);
    }
}

/*========================================================================*/

static void bench_decode(bool stb, const s_w95_image_buffer *input, const s_w95_image_options *opts){
#ifdef W95_BENCH_STB
    if(stb){
        int width, height, channels;
        bench_require(input->size <= INT_MAX, "input too large");
        uint8_t *pixels = stbi_load_from_memory(input->data, (int)input->size, &width, &height, &channels, opts->channels);
        bench_require(pixels != NULL, stbi_failure_reason());
        stbi_image_free(pixels);

        return;
    }
#else
    (void)stb;
#endif

    s_w95_bitmap out;
    const char *error = NULL;
    bool ok = w95_image_decode(input->data, input->size, &out, opts, &error);
    bench_require(ok, error);
    w95_bitmap_free(&out);
}

/*========================================================================*/

//<----- use one decoder for all PSNR measurements. exclude synthesized opaque alpha.
static double bench_quality(e_w95_image_format format, const s_w95_bitmap *src, const s_w95_image_buffer *input, const s_w95_image_options *opts){
    s_w95_bitmap out;
    const char *error = NULL;
    bool ok = w95_image_decode(input->data, input->size, &out, opts, &error);
    bench_require(ok, error);
    bench_require(src->width == out.width && src->height == out.height && src->channels == out.channels, "unexpected dimensions");
    const int n = format == W95_IMAGE_JPEG && src->channels == 4 ? 3 : src->channels;
    double sum = 0;

    for(int y = 0; y < src->height; ++y){
        for(int x = 0; x < src->width; ++x){
            for(int k = 0; k < n; ++k){
                size_t i = (size_t)x * src->channels + k;
                int diff = src->pixels[y * src->stride + i] - out.pixels[y * out.stride + i];
                sum += diff * diff;
            }
        }
    }

    w95_bitmap_free(&out);
    bench_require(format != W95_IMAGE_PNG || sum == 0, "PNG round trip failed");

    return sum ? 10.0 * log10(255.0 * 255.0 * src->width * src->height * n / sum) : INFINITY;
}

/*========================================================================*/

static void bench_format(const char *name, const s_w95_bitmap *src, e_w95_image_format format){
    s_w95_image_options opts = w95_image_defaults();
    opts.allocator = (s_w95_allocator){NULL, bench_alloc, bench_free};
    opts.channels = src->channels;
    opts.jpeg_quality = 90;
    opts.subsampling = W95_JPEG_420;
    opts.png_level = 6;
    int pixels = src->width * src->height;
    int repeat = 3 + 1000000 / pixels;
    int codecs = 1;
    s_w95_image_buffer common = {0};

    if(repeat > 40){
        repeat = 40;
    }

#ifdef W95_BENCH_STB
    stbi_write_png_compression_level = opts.png_level;
    codecs = 2;
#endif

    for(int i = 0; i < codecs; ++i){
        s_w95_image_buffer encoded = {0};
        bench_encode(i, format, src, &opts, &encoded);
        double psnr = bench_quality(format, src, &encoded, &opts);

        if(!i){
            common = encoded;
        }

        bench_decode(i, &common, &opts);
        bench_require(!GLOB_LIVE, "warmup leak");
        GLOB_PEAK = 0;
        clock_t start = clock();

        for(int j = 0; j < repeat; ++j){
            bench_encode(i, format, src, &opts, NULL);
        }

        clock_t encode_ticks = clock() - start;
        size_t encode_peak = GLOB_PEAK;
        bench_require(!GLOB_LIVE, "encoder leak");
        GLOB_PEAK = 0;
        start = clock();

        for(int j = 0; j < repeat; ++j){
            bench_decode(i, &common, &opts);
        }

        clock_t decode_ticks = clock() - start;
        double rate = (double)repeat * pixels * CLOCKS_PER_SEC / 1e6;
        bench_require(!GLOB_LIVE, "decoder leak");
        bench_require(encode_ticks > 0 && decode_ticks > 0, "increase repeat count for this timer resolution");
        printf("%s,%dx%d,%d,%s,%s,%d,%.2f,%.2f,%zu,%zu,%zu,%.2f\n", name, src->width, src->height, src->channels,
               format == W95_IMAGE_PNG ? "PNG" : "JPEG", i ? "stb" : "W95", repeat,
               rate / encode_ticks, rate / decode_ticks, encode_peak, GLOB_PEAK, encoded.size, psnr);

        if(i){
            free(encoded.data);
        }
    }

    free(common.data);
}

/*========================================================================*/

static void bench_synthetic(const char *name, int w, int h, int n, bool detail){
    s_w95_bitmap src = {.width = w, .height = h, .channels = n, .depth = 8, .stride = (size_t)w * n};
    src.size = src.stride * h;
    src.pixels = malloc(src.size);
    bench_require(src.pixels != NULL, "source allocation failed");
    uint32_t state = 17;

    for(int y = 0; y < h; ++y){
        for(int x = 0; x < w; ++x){
            uint8_t *p = src.pixels + y * src.stride + x * n;

            if(n == 4){
                memcpy(p, (uint8_t[]){48, 96, 192, 255}, 4);
            }else if(n == 1){
                *p = (uint8_t)((x ^ y) + y / 3);
            }else{
                p[0] = (uint8_t)(x * 255 / (w - 1));
                p[1] = (uint8_t)(y * 255 / (h - 1));
                p[2] = (uint8_t)((p[0] + p[1]) / 2);

                if(detail){
                    for(int k = 0; k < 3; ++k){
                        state = state * 1664525u + 1013904223u;
                        p[k] = (uint8_t)(p[k] ^ (state >> 26));
                    }
                }
            }
        }
    }

    bench_format(name, &src, W95_IMAGE_PNG);
    bench_format(name, &src, W95_IMAGE_JPEG);
    free(src.pixels);
}

/*========================================================================*/

int main(int argc, char **argv){
    puts("case,size,channels,format,codec,repeats,encode_MPix_s,decode_MPix_s,encode_peak_bytes,decode_peak_bytes,encoded_bytes,PSNR_dB");
    bench_synthetic("flat", 256, 256, 4, false);
    bench_synthetic("gray", 511, 377, 1, false);
    bench_synthetic("gradient", 1280, 720, 3, false);
    bench_synthetic("detail", 1024, 768, 3, true);

    for(int i = 1; i < argc; ++i){
        s_w95_bitmap src;
        const char *error = NULL;
        s_w95_image_options opts = w95_image_defaults();
        opts.channels = 3;
        bool ok = w95_image_load(argv[i], &src, &opts, &error);
        bench_require(ok, error);
        bench_format(argv[i], &src, W95_IMAGE_PNG);
        bench_format(argv[i], &src, W95_IMAGE_JPEG);
        w95_bitmap_free(&src);
    }

    return 0;
}
