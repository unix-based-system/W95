#define W95_IMPLEMENTATION
#include "../w95.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <time.h>

enum{
    WIDTH = 53,
    HEIGHT = 39,
    VIEW = 63
};

typedef enum{
    UNIFORM,
    IMPULSE,
    STEP,
    STRIPES,
    FRACTIONAL,
    SINE,
    ROTATED,
    CROSS,
    GRADIENT,
    DEFECT,
    PERIODIC,
    TRANSITION,
    PATTERNS
} e_pattern;

/*========================================================================*/

static double pattern(e_pattern kind, int x, int y){
    const double tau = 6.283185307179586;
    double phase = tau * x / 2.71;

    switch(kind){
        case UNIFORM:
            return 0.73;
        case IMPULSE:
            return x == WIDTH / 2 && y == HEIGHT / 2;
        case STEP:
            return x > 21;
        case STRIPES:
            return x & 1;
        case FRACTIONAL:
            return fmod(x, 2.71) > 0.86;
        case SINE:
            return 0.5 + 0.5 * sin(0.94 * tau * 0.5 * x);
        case ROTATED:
            return fmod(x * 0.923 + y * 0.384, 3.17) > 0.82;
        case CROSS:
            return (0.53 + 0.4 * cos(phase)) * (0.56 + 0.42 * cos(tau * y / 3.19));
        case GRADIENT:
            return exp(-0.02 * x);
        case DEFECT:
            return (x == 27 && y > 11 && y < 25) ? 0.01 : 0.75 + 0.23 * cos(phase);
        case PERIODIC:
            return 0.55 + 0.4 * cos(phase + 0.22 * sin(tau * y / 10.37));
        case TRANSITION:
            return exp(-(x < 19 ? 0.1 : 0.85) * (1.0 + 0.6 * cos(phase)));
        default:
            abort();
    }
}

/*========================================================================*/

//<----- independent reference: sum the area of each intersection directly in long double.
static long double reference_area(const double *data, int w, int h, long double x0, long double y0, long double dx, long double dy){
    long double x1 = fminl(w, x0 + dx);
    long double y1 = fminl(h, y0 + dy);
    long double integral = 0.0L;
    long double measure = 0.0L;
    x0 = fmaxl(0, x0);
    y0 = fmaxl(0, y0);

    for(int y = (int)y0; y < y1; ++y){
        for(int x = (int)x0; x < x1; ++x){
            double value = data[y * w + x];

            if(isfinite(value)){
                long double width = fminl(x + 1, x1) - fmaxl(x, x0);
                long double height = fminl(y + 1, y1) - fmaxl(y, y0);
                integral += width * height * value;
                measure += width * height;
            }
        }
    }

    return measure > 0 ? integral / measure : NAN;
}

/*========================================================================*/

static long double compare(double value, long double expected, long double tolerance){
    long double error = fabsl(value - expected);

    if(isnan(expected)){
        assert(isnan(value));
        return 0.0L;
    }

    if(!(error <= tolerance)){
        fprintf(stderr, "Got %.17g, expected %.21Lg (error %.6Lg, tolerance %.6Lg)\n", value, expected, error, tolerance);
        abort();
    }

    return error;
}

/*========================================================================*/

static void test_area(void){
    static const double zoom[] = {0.01, 0.05, 0.1, 0.173, 0.25, 0.333, 0.5, 0.75, 0.81, 0.99, 1, 1.01, 1.5, 2, 5, 10};
    static const double offsets[][2] = {{0, 0}, {-0.875, 0.28125}, {0.375, -0.75}, {0.191, 0.923}};
    double data[WIDTH * HEIGHT];
    double original[WIDTH * HEIGHT];
    double out[VIEW * VIEW];
    s_w95_source src = {.data = data, .format = W95_SAMPLE_F64, .width = WIDTH, .height = HEIGHT};
    s_w95_resampler cache = {0};
    long double maximum = 0;

    for(int kind = 0; kind < PATTERNS; ++kind){
        long double total = 0;
        double low = INFINITY;
        double high = -INFINITY;

        for(int i = 0; i < WIDTH * HEIGHT; ++i){
            data[i] = pattern(kind, i % WIDTH, i / WIDTH);
            low = fmin(low, data[i]);
            high = fmax(high, data[i]);
            total += data[i];
        }

        memcpy(original, data, sizeof(data));
        ++src.revision;

        for(size_t z = 0; z < sizeof(zoom) / sizeof(*zoom); ++z){
            double step = 1.0 / zoom[z];

            for(size_t phase = 0; phase < sizeof(offsets) / sizeof(*offsets); ++phase){
                s_w95_sampling v = {
                    .width = (int)fmin(VIEW, ceil(WIDTH * zoom[z]) + 2),
                    .height = (int)fmin(VIEW, ceil(HEIGHT * zoom[z]) + 2),
                    .step_x = step, .step_y = step,
                    .x = offsets[phase][0] + fmax(0, WIDTH - VIEW * step) * 0.5,
                    .y = offsets[phase][1] + fmax(0, HEIGHT - VIEW * step) * 0.5,
                    .filter = W95_FILTER_AREA
                };

                assert(w95_resample(&cache, &src, &v, out));

                for(int y = 0; y < v.height; ++y){
                    for(int x = 0; x < v.width; ++x){
                        long double left = v.x + (long double)x * step;
                        long double top = v.y + (long double)y * step;
                        long double ref = reference_area(original, WIDTH, HEIGHT, left, top, step, step);
                        double value = out[y * v.width + x];
                        maximum = fmaxl(maximum, compare(value, ref, 2e-12L));
                        assert(isnan(value) || (value >= low - 2e-12 && value <= high + 2e-12));
                    }
                }

                if(step > 1){
                    double automatic[VIEW * VIEW];
                    v.filter = W95_FILTER_AUTO;
                    assert(w95_resample(&cache, &src, &v, automatic));

                    for(int i = 0; i < v.width * v.height; ++i){
                        compare(automatic[i], out[i], 2e-12L);
                    }
                }
            }
        }

        s_w95_sampling full = {.width = 13, .height = 23, .step_x = WIDTH / 13.0, .step_y = HEIGHT / 23.0};
        assert(w95_resample(&cache, &src, &full, out));
        long double sum = 0;

        for(int i = 0; i < full.width * full.height; ++i){
            sum += out[i];
        }

        compare((double)(sum / (full.width * full.height)), total / (WIDTH * HEIGHT), 2e-13L);
        assert(!memcmp(original, data, sizeof(data)));
    }

    printf("12 patterns, 16 zooms, 4 phases. Peak area error %.3Lg. Full-field means conserved.\n", maximum);
    w95_resampler_free(&cache);
}

/*========================================================================*/

static long double kernel(e_w95_filter filter, long double d, long double sigma){
    d = fabsl(d);

    if(d == 0){
        return 1;
    }

    if(filter == W95_FILTER_BILINEAR){
        return fmaxl(0, 1 - d);
    }

    if(filter == W95_FILTER_BICUBIC){
        if(d <= 1){
            return 1 - 2.5L * d * d + 1.5L * d * d * d;
        }

        return d < 2 ? (2 - d) * (2 - d) * (1 - d) * 0.5L : 0;
    }

    if(filter == W95_FILTER_GAUSSIAN){
        return d <= 4 * sigma ? expl(-d * d / (2 * sigma * sigma)) : 0;
    }

    int a = filter == W95_FILTER_LANCZOS2 ? 2 : filter == W95_FILTER_LANCZOS3 ? 3 : 4;
    long double r = acosl(-1.0L) * d;

    return d < a ? a * sinl(r) * sinl(r / a) / (r * r) : 0;
}

/*========================================================================*/

//<----- compare separable implementations with a direct two-dimensional convolution.
static long double reference_kernel(const double *data, int w, int h, s_w95_sampling v, int x, int y){
    long double cx = fmaxl(0, fminl(w - 1, v.x + (x + 0.5L) * v.step_x - 0.5L));
    long double cy = fmaxl(0, fminl(h - 1, v.y + (y + 0.5L) * v.step_y - 0.5L));
    long double sx = v.disable_aa ? 1 : fmaxl(1, v.step_x);
    long double sy = v.disable_aa ? 1 : fmaxl(1, v.step_y);
    long double intensity = 0;
    long double weight = 0;

    for(int j = 0; j < h; ++j){
        for(int i = 0; i < w; ++i){
            double sample = data[j * w + i];

            if(isfinite(sample)){
                long double k = kernel(v.filter, (cx - i) / sx, v.sigma) * kernel(v.filter, (cy - j) / sy, v.sigma);
                intensity += sample * k;
                weight += k;
            }
        }
    }

    return intensity / weight;
}

/*========================================================================*/

static void test_kernels(void){
    double data[WIDTH * HEIGHT];
    double transpose[WIDTH * HEIGHT];
    s_w95_source src = {.width = WIDTH, .height = HEIGHT, .format = W95_SAMPLE_F64, .data = data, .revision = 1};
    s_w95_source other = {.width = HEIGHT, .height = WIDTH, .format = W95_SAMPLE_F64, .data = transpose, .revision = 1};
    s_w95_resampler cache = {0};
    double out[35];
    double rotated[35];
    long double maximum = 0;

    for(int i = 0; i < WIDTH * HEIGHT; ++i){
        data[i] = pattern(CROSS, i % WIDTH, i / WIDTH);
        transpose[(i % WIDTH) * HEIGHT + i / WIDTH] = data[i];
    }

    for(int f = W95_FILTER_AUTO; f <= W95_FILTER_GAUSSIAN; ++f){
        for(int k = 0; k < 3; ++k){
            s_w95_sampling v = {
                .width = 7, .height = 5, .filter = f, .sigma = 0.681,
                .x = -0.237, .y = 4.117,
                .step_x = k == 0 ? 0.67 : 4.12, .step_y = k == 1 ? 2.71 : 0.58, .disable_aa = k == 2
            };
            s_w95_sampling t = v;
            t.width = v.height;
            t.height = v.width;
            t.x = v.y;
            t.y = v.x;
            t.step_x = v.step_y;
            t.step_y = v.step_x;
            assert(w95_resample(&cache, &src, &v, out));
            assert(w95_resample(&cache, &other, &t, rotated));

            for(int y = 0; y < v.height; ++y){
                for(int x = 0; x < v.width; ++x){
                    double sample = out[y * v.width + x];
                    compare(sample, rotated[x * t.width + y], 2e-12L);

                    if(f == W95_FILTER_NEAREST){
                        int ix = (int)(v.x + (x + 0.5) * v.step_x);
                        int iy = (int)(v.y + (y + 0.5) * v.step_y);
                        assert(sample == data[iy * WIDTH + ix]);
                    }else if(f == W95_FILTER_AREA || (f == W95_FILTER_AUTO && k == 1)){
                        long double ref = reference_area(data, WIDTH, HEIGHT, v.x + x * v.step_x, v.y + y * v.step_y, v.step_x, v.step_y);
                        compare(sample, ref, 2e-12L);
                    }else{
                        s_w95_sampling filter = v;
                        filter.filter = f == W95_FILTER_AUTO ? W95_FILTER_BILINEAR : f;
                        maximum = fmaxl(maximum, compare(sample, reference_kernel(data, WIDTH, HEIGHT, filter, x, y), 2e-12L));
                    }
                }
            }
        }
    }

    printf("Kernel reduction, magnification and axis exchange passed. Peak kernel error %.3Lg.\n", maximum);
    w95_resampler_free(&cache);
}

/*========================================================================*/

static void test_formats(void){
    const uint8_t u8[2][3] = {{0, 100, 255}, {12, 255, 0}};
    const uint16_t u16[2][3] = {{0, 1000, 1}, {12, 65535, 0}};
    const float f32[2][3] = {{0.125f, -0.5f, 0}, {0.01f, 1.01f, 0}};
    const uint8_t rgb[2][7] = {{0, 70, 255, 22, 42, 33, 99}, {25, 4, 6, 8, 10, 12, 0}};
    const uint8_t rgba[8] = {0, 7, 3, 5, 6, 8, 1, 21};
    s_w95_source src = {.width = 2, .height = 2, .data = u8, .stride = sizeof(u8[0]), .format = W95_SAMPLE_U8};
    s_w95_sampling v = {.width = 1, .height = 1, .step_x = 2, .step_y = 2};
    s_w95_resampler cache = {0};
    double out[4];

    assert(w95_resample(&cache, &src, &v, out) && out[0] == 367.0 / 4);
    src.data = u16;
    src.stride = sizeof(u16[0]);
    src.format = W95_SAMPLE_U16;
    assert(w95_resample(&cache, &src, &v, out) && out[0] == 66547.0 / 4);
    src.data = f32;
    src.stride = sizeof(f32[0]);
    src.format = W95_SAMPLE_F32;
    assert(w95_resample(&cache, &src, &v, out));
    compare(out[0], (0.125L - 0.5L + f32[1][0] + f32[1][1]) / 4, 1e-14L);
    src.data = rgb;
    src.stride = sizeof(rgb[0]);
    src.format = W95_SAMPLE_RGB8;
    assert(w95_resample(&cache, &src, &v, out));
    assert(out[0] == 55.0 / 4 && out[1] == 126.0 / 4 && out[2] == 306.0 / 4);
    src.data = rgba;
    src.height = 1;
    src.stride = 0;
    src.format = W95_SAMPLE_RGBA8;
    assert(w95_resample(&cache, &src, &v, out));
    assert(out[0] == 3 && out[1] == 7.5 && out[2] == 2 && out[3] == 13);
    w95_resampler_free(&cache);
}

/*========================================================================*/

static void direct_release(int first, int end, void *user){
    int *rows = user;
    assert(first >= 0 && first < end && end <= 2);
    *rows += end - first;
}

/*========================================================================*/

//<----- compare native nearest output to the streaming path across padded, unaligned rows.
static void test_direct(void){
    const double samples[][3] = {{1, NAN, -0.0}, {INFINITY, DBL_MAX, -INFINITY}};
    uint8_t bytes[2 * (sizeof(samples[0]) + 1)];
    uint8_t rgba[24];

    for(int y = 0; y < 2; ++y){
        memcpy(bytes + 1 + y * (sizeof(samples[0]) + 1), samples[y], sizeof(samples[y]));
    }

    for(size_t i = 0; i < sizeof(rgba); ++i){
        rgba[i] = (uint8_t)(i * 13);
    }

    s_w95_source sources[] = {
        {.width = 3, .height = 2, .data = bytes + 1, .stride = sizeof(samples[0]) + 1, .format = W95_SAMPLE_F64},
        {.width = 3, .height = 2, .data = rgba, .format = W95_SAMPLE_RGBA8}
    };
    s_w95_sampling views[] = {
        {.width = 2, .height = 2, .x = 1, .step_x = 1, .step_y = 1},
        {.width = 6, .height = 6, .x = -1, .y = -.5, .step_x = .75, .step_y = .5, .filter = W95_FILTER_NEAREST},
        {.width = 3, .height = 4, .step_x = 1, .step_y = .5},
        {.width = 2, .height = 2, .step_x = 1.5, .step_y = 1}
    };
    s_w95_resampler cache = {0};
    double direct[6 * 6 * 4];
    double streamed[6 * 6 * 4];

    for(size_t i = 0; i < sizeof(sources) / sizeof(sources[0]); ++i){
        for(size_t j = 0; j < sizeof(views) / sizeof(views[0]); ++j){
            int rows = 0;
            s_w95_source src = sources[i];
            assert(w95_resample(&cache, &src, &views[j], direct));
            src.release = direct_release;
            src.user = &rows;
            assert(w95_resample(&cache, &src, &views[j], streamed) && rows == 2);

            for(int k = 0; k < views[j].width * views[j].height * (i ? 4 : 1); ++k){
                assert(direct[k] == streamed[k] || (isnan(direct[k]) && isnan(streamed[k])));
                assert(direct[k] != 0 || signbit(direct[k]) == signbit(streamed[k]));
            }
        }
    }

    w95_resampler_free(&cache);
}

/*========================================================================*/

static void test_boundaries(void){
    const double field[] = {NAN, INFINITY, -INFINITY, 0.75, 0, 1, 0.25, 0.5, 0.125};
    s_w95_resampler cache = {0};
    s_w95_source src = {.width = 3, .height = 3, .format = W95_SAMPLE_F64, .data = field};
    s_w95_sampling v = {.width = 3, .height = 3, .step_x = 1, .step_y = 1};
    double out[9];

    assert(w95_resample(&cache, &src, &v, out));

    for(int i = 0; i < 9; ++i){
        compare(out[i], isfinite(field[i]) ? field[i] : NAN, 0);
    }

    v = (s_w95_sampling){.width = 1, .height = 1, .x = -0.25, .y = 0.75, .step_x = 2.5, .step_y = 1.75};
    assert(w95_resample(&cache, &src, &v, out));
    compare(out[0], reference_area(field, 3, 3, v.x, v.y, v.step_x, v.step_y), 2e-14L);
    v.filter = W95_FILTER_BILINEAR;
    assert(w95_resample(&cache, &src, &v, out));
    compare(out[0], reference_kernel(field, 3, 3, v, 0, 0), 2e-14L);
    v = (s_w95_sampling){.width = 3, .height = 1, .x = -2.25, .step_x = 1, .step_y = 1};
    src.width = 1;
    src.height = 1;
    src.data = &field[3];

    for(int f = W95_FILTER_AUTO; f <= W95_FILTER_GAUSSIAN; ++f){
        v.filter = f;
        assert(w95_resample(&cache, &src, &v, out));
        assert(isnan(out[0]) && isnan(out[1]) && out[2] == 0.75);
    }

    v = (s_w95_sampling){.width = 1, .height = 1, .x = -5e9, .y = -5e9, .step_x = 1e10, .step_y = 1e10};
    assert(w95_resample(&cache, &src, &v, out) && out[0] == 0.75);
    v.x = v.y = 0.356;
    v.step_x = v.step_y = 1e-10;
    assert(w95_resample(&cache, &src, &v, out) && out[0] == 0.75);
    src.data = field;
    assert(w95_resample(&cache, &src, &v, out) && isnan(out[0]));
    v.step_x = 0;
    assert(!w95_resample(&cache, &src, &v, out));
    v.step_x = INFINITY;
    assert(!w95_resample(&cache, &src, &v, out));
    v.step_x = 1;
    v.x = NAN;
    assert(!w95_resample(&cache, &src, &v, out));
    v.x = 0;
    src.data = NULL;
    assert(!w95_resample(&cache, &src, &v, out));
    src.data = field;
    src.height = 3;
    src.stride = SIZE_MAX;
    assert(!w95_resample(&cache, &src, &v, out));
    src.stride = 1;
    assert(!w95_resample(&cache, &src, &v, out));

    double saturated[32];

    for(int i = 0; i < 32; ++i){
        saturated[i] = DBL_MAX;
    }

    src = (s_w95_source){.width = 8, .height = 4, .data = saturated, .format = W95_SAMPLE_F64};
    v = (s_w95_sampling){.width = 1, .height = 1, .step_x = 8.0, .step_y = 4.0};
    assert(w95_resample(&cache, &src, &v, out));
    assert(isfinite(out[0]) && out[0] == saturated[0]);
    v.x = 0.2;
    v.step_x = 4.77;
    assert(w95_resample(&cache, &src, &v, out));
    compare(out[0] / DBL_MAX, 1.0, 1e-14L);
    w95_resampler_free(&cache);
}

typedef struct{
    int reads;
    double row[4097];
} s_profile;

/*========================================================================*/

static double profile_read(int x, int y, void *user){
    s_profile *p = user;
    assert(x >= 0 && x < 4097 && y == 0);
    ++p->reads;

    return p->row[x];
}

/*========================================================================*/

static void test_cache(void){
    s_profile p = {0};
    s_w95_source src = {.width = 4097, .height = 1, .read = profile_read, .user = &p, .revision = 1};
    s_w95_sampling v = {.width = 17, .height = 1, .step_x = 241, .step_y = 1};
    s_w95_resampler cache = {0};
    double out[17];

    for(int i = 0; i < src.width; ++i){
        p.row[i] = 0.4 + (i % 7) * 0.0731;
    }

    assert(w95_resample(&cache, &src, &v, out));
    assert(p.reads >= src.width);
    p.reads = 0;
    v.x = 0.323;
    v.step_x = 240.971;
    assert(w95_resample(&cache, &src, &v, out));
    assert(p.reads < src.width / 2);

    for(int i = 0; i < v.width; ++i){
        compare(out[i], reference_area(p.row, src.width, 1, v.x + i * v.step_x, 0, v.step_x, 1), 2e-12L);
    }

    p.row[3] = 40;
    ++src.revision;
    assert(w95_resample(&cache, &src, &v, out));
    compare(out[0], reference_area(p.row, src.width, 1, v.x, 0, v.step_x, 1), 2e-12L);
    src.revision = 0;
    assert(w95_resample(&cache, &src, &v, out));
    p.row[3] = NAN;
    assert(w95_resample(&cache, &src, &v, out));
    compare(out[0], reference_area(p.row, src.width, 1, v.x, 0, v.step_x, 1), 2e-12L);
    v.width = 1;
    v.x = 4096.999999;
    v.step_x = 3.125;
    assert(w95_resample(&cache, &src, &v, out));
    compare(out[0], p.row[4096], 2e-12L);
    assert(w95_resampler_bytes(&cache) > 0 && w95_resampler_bytes(&cache) < 1024u * 1024u);
    w95_resampler_free(&cache);
    w95_resampler_free(&cache);
    assert(!w95_resampler_bytes(&cache));
}

typedef struct{
    int rows_read;
    int rows_released;
} s_rows;

/*========================================================================*/

static double stream_read(int x, int y, void *user){
    s_rows *rows = user;
    assert(x >= 0 && x < 3009 && y >= rows->rows_released && y < 153);
    rows->rows_read = y + 1;

    return x + 2.0 * y;
}

/*========================================================================*/

static void release_rows(int first, int end, void *user){
    s_rows *rows = user;
    assert(first == rows->rows_released && end > first && end <= rows->rows_read);
    rows->rows_released = end;
}

/*========================================================================*/

//<----- an uncached callback can discard blocks as soon as the last dependent row is consumed.
static void test_stream(void){
    s_rows rows = {0};
    s_w95_source src = {.width = 3009, .height = 153, .read = stream_read, .release = release_rows, .user = &rows};
    s_w95_sampling v = {.width = 13, .height = 7, .step_x = 3009.0 / 13, .step_y = 153.0 / 7};
    s_w95_resampler cache = {0};
    double out[91];
    double sum = 0;
    assert(w95_resample(&cache, &src, &v, out));
    assert(rows.rows_released == 153);

    for(int i = 0; i < 91; ++i){
        sum += out[i];
    }

    compare(sum / 91, 1504 + 152, 1e-10L);
    assert(w95_resampler_bytes(&cache) < 1024u * 1024u);
    w95_resampler_free(&cache);
}

typedef struct{
    int reads;
    double bias;
} s_callback;

/*========================================================================*/

static double callback_read(int x, int y, void *user){
    s_callback *state = user;
    ++state->reads;

    return x + 2.0 * y + state->bias;
}

/*========================================================================*/

static void test_callback_budget(void){
    static double out[240 * 240];
    s_callback state = {0};
    s_w95_source src = {.width = 720, .height = 720, .read = callback_read, .user = &state, .revision = 1};
    s_w95_sampling v = {.width = 240, .height = 240, .step_x = 3, .step_y = 3};
    s_w95_resampler cache = {.sample_budget = 8u * 1024u * 1024u};
    assert(w95_resample(&cache, &src, &v, out));
    assert(state.reads >= 720 * 720 && out[0] == 3);
    state.reads = 0;
    v.x = v.y = 0.5;
    v.width = v.height = 239;
    assert(w95_resample(&cache, &src, &v, out));
    assert(!state.reads && out[0] == 4.5);
    ++src.revision;
    state.bias = 2;
    assert(w95_resample(&cache, &src, &v, out));
    assert(state.reads && out[0] == 6.5);
    cache.sample_budget = 0;
    state.reads = 0;
    assert(w95_resample(&cache, &src, &v, out));
    assert(state.reads && out[0] == 6.5);
    assert(w95_resampler_bytes(&cache) < 1024u * 1024u);
    w95_resampler_free(&cache);
}

/*========================================================================*/

static void test_mixed_axes(void){
    const double samples[] = {2, 6, 8, 3, 0, 0};
    s_w95_source src = {.data = samples, .width = 3, .height = 2, .format = W95_SAMPLE_F64};
    s_w95_sampling v = {.width = 1, .height = 1, .x = 0.5, .y = 0.5, .step_x = 2, .step_y = 0.5};
    s_w95_resampler cache = {0};
    double value;
    assert(w95_resample(&cache, &src, &v, &value));
    compare(value, 0.75L * 5.5L + 0.25L * 0.75L, 1e-14L);
    v.x = 0.25;
    v.y = 0;
    v.step_x = v.step_y = 1;
    assert(w95_resample(&cache, &src, &v, &value));
    compare(value, 3, 1e-14L);
    w95_resampler_free(&cache);
}

typedef struct{
    size_t calls;
    size_t fail;
    size_t live;
} s_heap;

/*========================================================================*/

static void *test_alloc(void *user, size_t bytes){
    s_heap *heap = user;

    if(++heap->calls == heap->fail){
        return NULL;
    }

    ++heap->live;

    return malloc(bytes);
}

/*========================================================================*/

static void test_free(void *user, void *p){
    s_heap *heap = user;
    assert(p && heap->live);
    --heap->live;
    free(p);
}

/*========================================================================*/

static void test_failures(void){
    double data[WIDTH * HEIGHT] = {1};
    s_w95_source src = {.width = WIDTH, .height = HEIGHT, .format = W95_SAMPLE_F64, .data = data, .revision = 1};
    s_w95_sampling v = {.width = 9, .height = 11, .step_x = 5.32, .step_y = 3.3};
    double out[99];

    for(size_t fail = 1; fail < 100; ++fail){
        s_heap heap = {.fail = fail};
        s_w95_resampler cache = {.allocator = {&heap, test_alloc, test_free}};
        v.filter = W95_FILTER_AUTO;
        bool ok = w95_resample(&cache, &src, &v, out);
        v.filter = W95_FILTER_LANCZOS4;
        ok = ok && w95_resample(&cache, &src, &v, out);
        bool complete = heap.calls < fail;
        assert(ok || !complete);
        heap.fail = 0;
        v.filter = W95_FILTER_AUTO;
        assert(w95_resample(&cache, &src, &v, out));
        compare(out[0], 1.0L / (v.step_x * v.step_y), 1e-14L);
        w95_resampler_free(&cache);
        assert(!heap.live);

        if(complete){
            return;
        }
    }

    abort();
}

/*========================================================================*/

static void test_transform(void){
    s_w95_image_transform t = {0};
    assert(w95_image_fit(&t, 4300, 1201, 709, 502, W95_FIT_ACTUAL));
    assert(t.scale == 1 && t.x == floor(t.x) && t.y == floor(t.y));
    assert(w95_image_fit(&t, 4300, 1201, 709, 502, W95_FIT_WIDTH));
    compare(t.scale * 4300, 709, 1e-12L);
    assert(w95_image_fit(&t, 4300, 1201, 709, 502, W95_FIT_HEIGHT));
    compare(t.scale * 1201, 502, 1e-12L);
    assert(w95_image_fit(&t, 4300, 1201, 709, 502, W95_FIT_IMAGE));
    compare(t.scale * 4300, 709, 1e-12L);
    assert(w95_image_pan(&t, -35.75, 7.13));
    compare(t.x, -35.75, 1e-12L);
    const s_w95_image_transform start = t;

    for(int i = 0; i < 2000; ++i){
        double x = (i * 43) % 709 + 0.5;
        double y = (i * 73) % 502 + 0.5;
        double u = (x - t.x) / t.scale;
        double v = (y - t.y) / t.scale;
        assert(w95_image_zoom(&t, x, y, t.scale * 1.137));
        compare((x - t.x) / t.scale, u, 3e-12L);
        compare((y - t.y) / t.scale, v, 3e-12L);
        assert(w95_image_zoom(&t, x, y, start.scale));
    }

    compare(t.x, start.x, 1e-9L);
    compare(t.y, start.y, 1e-9L);
    assert(!w95_image_zoom(&t, 0, 0, 0));
    assert(!w95_image_pan(&t, NAN, 0));
    assert(!w95_image_fit(&t, 1, 1, 0, 100, W95_FIT_IMAGE));
}

/*========================================================================*/

//<----- reduction by three folds this tone above the new nyquist limit back into the visible band.
static void test_alias(void){
    double tone[1024];
    double out[320];
    static const e_w95_filter methods[] = {W95_FILTER_NEAREST, W95_FILTER_AREA, W95_FILTER_GAUSSIAN};
    double residual[3];
    s_w95_source src = {.width = 1024, .height = 1, .format = W95_SAMPLE_F64, .data = tone, .revision = 1};
    s_w95_sampling v = {.width = 320, .height = 1, .x = 30, .step_x = 3, .step_y = 1, .sigma = 0.75};
    s_w95_resampler cache = {0};

    for(int i = 0; i < 1024; ++i){
        tone[i] = 0.5 + 0.5 * cos(0.75 * acos(-1.0) * i);
    }

    for(int k = 0; k < 3; ++k){
        v.filter = methods[k];
        assert(w95_resample(&cache, &src, &v, out));
        double power = 0;

        for(int i = 0; i < 320; ++i){
            power += (out[i] - 0.5) * (out[i] - 0.5);
        }

        residual[k] = sqrt(power / 320);
    }

    compare(residual[0], sqrtl(0.125L), 1e-12L);
    compare(residual[1], sqrtl(0.125L) * (sqrtl(2) - 1) / 3, 1e-12L);
    assert(residual[2] < residual[1] * 0.01);
    printf("Folded tone RMS at 3:1 reduction. Nearest %.7g, area %.7g, Gaussian %.7g.\n", residual[0], residual[1], residual[2]);
    w95_resampler_free(&cache);
}

enum{
    SIDE = 4300,
    PORT = 900,
    TRIALS = 7
};

/*========================================================================*/

//<----- mimic extracting one linear intensity from each seven-channel detector sample.
static double bench_callback(int x, int y, void *user){
    const double *pixel = (const double *)user + ((size_t)y * SIDE + x) * 7;
    double reference = pixel[0] + pixel[2];

    return reference > 1e-14 ? (pixel[1] + pixel[3]) / reference : NAN;
}

/*========================================================================*/

static void benchmark(bool callback){
    static const struct{
        const char *name;
        e_w95_filter filter;
        double step;
        bool callback;
        size_t budget;
    } cases[] = {
        {"nearest", W95_FILTER_NEAREST, 4.77, false, 0},
        {"auto area", W95_FILTER_AUTO, 4.77, false, 0},
        {"auto direct", W95_FILTER_AUTO, 1, false, 0},
        {"auto bilinear", W95_FILTER_AUTO, 0.5, false, 0},
        {"Gaussian", W95_FILTER_GAUSSIAN, 4.77, false, 0},
        {"callback", W95_FILTER_AUTO, (double)SIDE / PORT, true, 0},
        {"cached callback", W95_FILTER_AUTO, (double)SIDE / PORT, true, 160u * 1024u * 1024u}
    };

    int stride = callback ? 7 : 1;
    double *data = malloc(sizeof(double) * SIDE * SIDE * stride);
    double *out = malloc(sizeof(double) * PORT * PORT);
    s_w95_source src = {.width = SIDE, .height = SIDE, .format = W95_SAMPLE_F64, .data = data, .revision = 1};
    assert(data && out);

    if(callback){
        src.data = NULL;
        src.read = bench_callback;
        src.user = data;
    }

    for(int i = 0; i < SIDE * SIDE; ++i){
        double value = (1 + (i % SIDE) % 7) * (2 + (i / SIDE) % 11) / 84.0;

        if(callback){
            data[i * stride] = 1;
            data[i * stride + 1] = value;
            data[i * stride + 2] = 0.5;
            data[i * stride + 3] = 0.5 * value;
        }else{
            data[i] = value;
        }
    }

    printf("%d x %d to %d x %d, native doubles. Process CPU time. First call, median of %d pans, retained cache.\n", SIDE, SIDE, PORT, PORT, TRIALS);

    for(size_t k = 0; k < sizeof(cases) / sizeof(*cases); ++k){
        if(callback != cases[k].callback){
            continue;
        }

        s_w95_resampler cache = {.sample_budget = cases[k].budget};
        double times[TRIALS];
        double first = 0;
        double step = cases[k].step;
        s_w95_sampling v = {.width = PORT, .height = PORT, .step_x = step, .step_y = step, .filter = cases[k].filter};

        for(int i = 0; i <= TRIALS; ++i){
            v.x = step == 1 ? i : 0.375 * i;
            v.y = step == 1 ? i : 0.28125 * i;
            clock_t start = clock();
            assert(w95_resample(&cache, &src, &v, out));
            double ms = 1000.0 * (clock() - start) / CLOCKS_PER_SEC;
            assert(isfinite(out[PORT * PORT / 2]));

            if(i == 0){
                first = ms;
            }else{
                int j = i - 1;

                while(j && times[j - 1] > ms){
                    times[j] = times[j - 1];
                    --j;
                }

                times[j] = ms;
            }
        }

        printf("%-15s %8.2f ms  %8.2f ms  %10llu bytes\n", cases[k].name, first, times[TRIALS / 2], (unsigned long long)w95_resampler_bytes(&cache));
        assert(w95_resampler_bytes(&cache) < cache.sample_budget + 32u * 1024u * 1024u);
        w95_resampler_free(&cache);
    }

    free(data);
    free(out);
}

/*========================================================================*/

int main(int argc, char **argv){
    if(argc == 2 && (!strcmp(argv[1], "--bench") || !strcmp(argv[1], "--bench-callback"))){
        benchmark(!strcmp(argv[1], "--bench-callback"));
        return 0;
    }

    test_area();
    test_kernels();
    test_formats();
    test_direct();
    test_boundaries();
    test_cache();
    test_stream();
    test_callback_budget();
    test_mixed_axes();
    test_failures();
    test_transform();
    test_alias();

    return 0;
}
