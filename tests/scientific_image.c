#define W95_IMPLEMENTATION
#include "../w95.h"
#include "layout_fixture.h"
#include <time.h>

/*========================================================================*/

static void test_native(void){
    const int16_t signed16[][4] = {{-32768, 0, 7, 11}, {13, 21, 32767, 55}};
    s_w95_scientific_image image = {
        .source = {.width = 3, .height = 2, .data = signed16, .format = W95_SAMPLE_I16, .stride = sizeof(signed16[0])},
        .origin = {-4, 8}, .spacing = {2, .5}, .units = "mm"
    };
    s_w95_pixel pixel;
    assert(w95_image_pixel(&image, 2, 1, &pixel));
    assert(pixel.channels == 1 && pixel.value == 32767);
    assert(pixel.physical.x == 1 && pixel.physical.y == 8.75);
    assert(!w95_image_pixel(&image, -1, 0, &pixel));
    assert(!w95_image_pixel(&image, 1, 2, &pixel));

    s_w95_image_viewer v = {0};
    assert(w95_image_render(&v, &image, 3, 2));
    assert(v.scale.range.min == -32768 && v.scale.range.max == 32767);
    assert(v.rgba[0] == 0 && v.rgba[4] == 128 && v.rgba[20] == 255);
    assert(!v.reused && w95_image_render(&v, &image, 3, 2) && !v.reused);

    int32_t signed32[] = {INT32_MIN, 1, 0, 0, INT32_MAX, 0};
    image.source.data = signed32;
    image.source.format = W95_SAMPLE_I32;
    image.source.stride = 0;
    assert(w95_image_render(&v, &image, 3, 2));
    assert(v.scale.range.min == INT32_MIN && v.scale.range.max == INT32_MAX);
    assert(w95_image_pixel(&image, 1, 1, &pixel) && pixel.value == INT32_MAX);

    image.source.stride = SIZE_MAX;
    assert(!w95_image_render(&v, &image, 3, 2));
    image.source.stride = 3;
    assert(!w95_image_pixel(&image, 1, 0, &pixel));
    image.source.stride = 0;
    image.spacing.x = NAN;
    assert(!w95_image_render(&v, &image, 3, 2));
    image.spacing.x = 1;
    image.channel = 2;
    assert(!w95_image_render(&v, &image, 3, 2));
    image.channel = 0;
    v.max_pixels = 5;
    assert(!w95_image_render(&v, &image, 3, 2) && !v.rgba);
    v.max_pixels = SIZE_MAX;
    assert(!w95_image_render(&v, &image, INT_MAX, 4));
    assert(!w95_image_render(NULL, &image, 1, 1));
    w95_image_viewer_free(&v);
    w95_image_viewer_free(&v);
    assert(!v.cache && !v.rgba);
}

/*========================================================================*/

static void test_statistics(void){
    const double values[] = {1, 2, NAN, 4, 5, INFINITY, 7, 8, 9};
    s_w95_scientific_image image = {
        .source = {.width = 3, .height = 3, .data = values, .format = W95_SAMPLE_F64},
        .spacing = {.25, .5}
    };
    s_w95_roi roi = {.a = {2, 2}, .b = {0, 0}};
    s_w95_roi_stats stats;
    double bins[2];
    double sorted[9];
    s_w95_roi_outputs out = {.sorted = sorted, .capacity = 9, .bins = bins, .bin_count = 2, .range = {1, 5}};
    assert(w95_roi_statistics(&image, &roi, &out, &stats));
    assert(stats.pixels == 4 && stats.valid == 4 && stats.area == .5);
    assert(stats.sum == 12 && stats.mean == 3 && stats.variance == 2.5);
    assert(stats.min == 1 && stats.max == 5 && stats.median == 3);
    assert(stats.deviation == sqrt(2.5) && fabs(stats.rms - sqrt(11.5)) < 1e-14);
    assert(bins[0] == 2 && bins[1] == 2);
    assert(w95_roi_percentile(sorted, 4, 25) == 1.75);
    assert(isnan(w95_roi_percentile(sorted, 4, 101)));

    s_w95_image_viewer v = {0};
    assert(w95_image_percentiles(&v, sorted, 4, 25, 75));
    assert(v.manual_range && v.scale.range.min == 1.75 && v.scale.range.max == 4.25);
    assert(!w95_image_percentiles(&v, sorted, 4, 80, 20));

    assert(w95_roi_statistics(&image, NULL, &out, &stats));
    assert(stats.pixels == 9 && stats.valid == 7 && stats.median == 5 && stats.sum == 36);
    out.capacity = 6;
    assert(!w95_roi_statistics(&image, NULL, &out, &stats));

    roi = (s_w95_roi){.a = {2, 0}, .b = {3, 2}};
    assert(w95_roi_statistics(&image, &roi, NULL, &stats));
    assert(stats.pixels == 2 && !stats.valid && isnan(stats.mean) && isnan(stats.deviation) && isnan(stats.min));
    roi = (s_w95_roi){.kind = W95_ROI_CIRCLE, .a = {1.5, 1.5}, .b = {2.5, 1.5}};
    assert(w95_roi_statistics(&image, &roi, NULL, &stats) && stats.pixels == 5);
    roi = (s_w95_roi){.kind = W95_ROI_ELLIPSE, .a = {.5, 1}, .b = {2.5, 2}};
    assert(w95_roi_statistics(&image, &roi, NULL, &stats) && stats.pixels == 3);
    roi = (s_w95_roi){.kind = W95_ROI_LINE, .a = {.5, .5}, .b = {2.5, 2.5}};
    assert(w95_roi_statistics(&image, &roi, NULL, &stats) && stats.pixels == 3 && stats.sum == 15);

    s_w95_point points[] = {{0, 0}, {2, 0}, {2, 2}, {0, 2}};
    roi = (s_w95_roi){.kind = W95_ROI_POLYGON, .vertices = points, .count = 4};
    assert(w95_roi_statistics(&image, &roi, NULL, &stats) && stats.pixels == 4 && stats.sum == 12);
    points[2].x = NAN;
    assert(!w95_roi_statistics(&image, &roi, NULL, &stats));
    roi.count = SIZE_MAX;
    assert(!w95_roi_statistics(&image, &roi, NULL, &stats));

    double x[3];
    double y[3];
    assert(w95_image_profile(&image, (s_w95_point){.5, .5}, (s_w95_point){2.5, 2.5}, 1, true, 3, x, y));
    assert(x[0] == 0 && x[2] == hypot(.5, 1) && y[0] == 1 && y[1] == 5 && y[2] == 9);
    assert(w95_image_profile(&image, (s_w95_point){.5, 1.5}, (s_w95_point){2.5, 1.5}, 3, false, 3, x, y));
    assert(x[2] == 2 && y[0] == 4 && y[1] == 5 && y[2] == 9);
    assert(w95_image_profile(&image, (s_w95_point){2.5, .5}, (s_w95_point){2.5, 2.5}, 1, false, 3, NULL, y));
    assert(isnan(y[0]) && isnan(y[1]) && y[2] == 9);
    assert(!w95_image_profile(&image, (s_w95_point){NAN, 0}, (s_w95_point){0}, 1, false, 3, x, y));
}

/*========================================================================*/

static void test_rotation(void){
    const uint8_t values[] = {0, 51, 102, 153, 204, 255};
    s_w95_scientific_image image = {.source = {.width = 3, .height = 2, .data = values, .revision = 2}};
    s_w95_image_navigation link = {.fit = W95_FIT_ACTUAL};
    s_w95_image_viewer v = {.link = &link};

    for(unsigned turns = 0; turns < 4; ++turns){
        for(int flips = 0; flips < 4; ++flips){
            link.turns = turns;
            link.flip_x = (flips & 1) != 0;
            link.flip_y = (flips & 2) != 0;
            int width = turns & 1 ? 2 : 3;
            int height = turns & 1 ? 3 : 2;
            assert(w95_image_render(&v, &image, width, height));

            for(int i = 0; i < 6; ++i){
                s_w95_point pixel = {i % 3 + .5, i / 3 + .5};
                s_w95_point screen = w95_image_to_screen(&v, pixel);
                s_w95_point native = w95_image_from_screen(&v, screen);
                assert(native.x == pixel.x && native.y == pixel.y);
                assert(screen.x >= 0 && screen.x < width && screen.y >= 0 && screen.y < height);
                assert(v.rgba[((int)screen.y * width + (int)screen.x) * 4] == values[i]);
            }

            if(turns == 1 && !flips){
                assert(v.rgba[0] == 153 && v.rgba[4] == 0 && v.rgba[16] == 255);
            }

            assert(w95_image_render(&v, &image, width, height) && v.reused);
        }
    }

    link = (s_w95_image_navigation){.fit = W95_FIT_WIDTH};
    assert(w95_image_render(&v, &image, 6, 8) && v.transform.scale == 2);
    link.fit = W95_FIT_HEIGHT;
    assert(w95_image_render(&v, &image, 6, 8) && v.transform.scale == 4);
    link = (s_w95_image_navigation){.center = {1.2, .8}, .zoom = 6.2, .turns = 3};
    s_w95_image_viewer second = {.link = &link};
    assert(w95_image_render(&v, &image, 64, 21));
    assert(w95_image_render(&second, &image, 56, 40));
    s_w95_point p = w95_image_from_screen(&v, (s_w95_point){32, 10.5});
    s_w95_point q = w95_image_from_screen(&second, (s_w95_point){28, 20});
    assert(fabs(p.x - q.x) < 1e-14 && fabs(p.y - q.y) < 1e-14);
    w95_image_viewer_free(&second);
    w95_image_viewer_free(&v);
}

/*========================================================================*/

static void test_comparison(void){
    uint16_t a[] = {0, 1, 6, 12};
    uint16_t b[] = {1, 1, 3, 0};
    s_w95_scientific_image src = {.source = {.width = 4, .height = 1, .format = W95_SAMPLE_U16, .data = a, .revision = 9}};
    s_w95_scientific_image ref = src;
    ref.source.data = b;
    s_w95_image_viewer v = {.comparison = W95_IMAGE_RATIO, .reference = &ref};
    v.scale.invalid = 0xff00aaffu;
    assert(w95_image_render(&v, &src, 4, 1));
    assert(v.scale.range.min == 0 && v.scale.range.max == 2 && v.rgba[12] == 255 && v.rgba[14] == 170);
    assert(w95_image_render(&v, &src, 2, 1));
    assert(v.rgba[0] == 64 && v.rgba[4] == 255);
    v.comparison = W95_IMAGE_DIFFERENCE;
    assert(w95_image_render(&v, &src, 4, 1) && v.scale.range.min == -1 && v.scale.range.max == 12);
    v.comparison = W95_IMAGE_ABSOLUTE;
    assert(w95_image_render(&v, &src, 4, 1) && v.scale.range.min == 0 && v.scale.range.max == 12);
    v.comparison = W95_IMAGE_SPLIT;
    v.split = .5;
    assert(w95_image_render(&v, &src, 4, 1) && v.rgba[0] == 0 && v.rgba[8] == 64 && v.rgba[12] == 0);
    v.split = 0;
    assert(w95_image_render(&v, &src, 4, 1) && !v.reused && v.rgba[0] == 21 && v.rgba[12] == 0);
    v.split = 1;
    assert(w95_image_render(&v, &src, 4, 1) && !v.reused && v.rgba[0] == 0 && v.rgba[12] == 255);
    v.comparison = W95_IMAGE_BLEND;
    v.alpha = .5;
    assert(w95_image_render(&v, &src, 4, 1) && v.rgba[12] == 128);
    v.comparison = W95_IMAGE_PAIR;
    assert(w95_image_render(&v, &src, 9, 1));
    assert(v.rgba[12] == 255 && v.rgba[19] == 0 && v.rgba[20] == 21 && v.rgba[32] == 0);
    assert(w95_image_from_screen(&v, (s_w95_point){6.5, .5}).x == 1.5);

    ref.origin.y = 1;
    assert(!w95_image_compatible(&src, &ref) && !w95_image_render(&v, &src, 8, 1));
    ref.origin.y = 0;
    ref.units = "mm";
    assert(!w95_image_compatible(&src, &ref));
    ref.units = NULL;
    ref.spacing.x = 1.1;
    assert(!w95_image_compatible(&src, &ref));
    ref.spacing.x = 1;
    ref.source.width = 3;
    assert(!w95_image_compatible(&src, &ref));
    w95_image_viewer_free(&v);
}

/*========================================================================*/

static void test_filter_pipeline(void){
    double values[12 * 10];
    double expected[6 * 5];

    for(int i = 0; i < 12 * 10; ++i){
        values[i] = i == 36 ? NAN : .5 + .4 * cos(i * 2.8);
    }

    s_w95_scientific_image image = {.source = {.width = 12, .height = 10, .format = W95_SAMPLE_F64, .data = values, .revision = 1}};
    s_w95_image_viewer v = {.manual_range = true, .scale.range = {0, 1}};
    s_w95_resampler cache = {0};

    for(int i = 0; i <= W95_FILTER_GAUSSIAN; ++i){
        v.filter = (e_w95_filter)i;
        s_w95_sampling sampling = {.width = 6, .height = 5, .step_x = 2, .step_y = 2, .filter = v.filter};
        assert(w95_resample(&cache, &image.source, &sampling, expected));
        assert(w95_image_render(&v, &image, 6, 5));

        for(int j = 0; j < 30; ++j){
            s_w95_color color = w95_color_value(&v.scale, expected[j]);
            const uint8_t *rgba = v.rgba + 4 * j;
            assert(W95_RGBA(rgba[0], rgba[1], rgba[2], rgba[3]) == color);
        }
    }

    assert(isnan(values[36]));
    w95_resampler_free(&cache);
    w95_image_viewer_free(&v);
}

/*========================================================================*/

static void test_mapping(void){
    float values[] = {NAN, -1, 0, 1, 10, 100, INFINITY};
    s_w95_scientific_image image = {.source = {.width = 7, .height = 1, .data = values, .format = W95_SAMPLE_F32, .revision = 1}};
    s_w95_image_viewer v = {.scale = {.logarithmic = true, .invalid = 0x40b060ffu}};
    assert(w95_image_render(&v, &image, 7, 1));
    assert(v.scale.range.min == 1 && v.scale.range.max == 100);
    assert(v.rgba[0] == 64 && v.rgba[8] == 64 && v.rgba[16] == 128 && v.rgba[20] == 255 && v.rgba[24] == 64);
    assert(w95_image_render(&v, &image, 7, 3) && v.rgba[3] == 0 && v.rgba[31] == 255);
    v.scale.logarithmic = false;
    v.scale.under = 0x303030ffu;
    v.scale.over = 0xfe2020ffu;
    assert(!w95_image_window(&v, 0, 5) && w95_image_window(&v, 20, 10));
    assert(w95_image_render(&v, &image, 7, 1) && v.rgba[4] == 48 && v.rgba[20] == 254);
    v.gamma = 2;
    assert(w95_image_render(&v, &image, 7, 1) && v.rgba[16] == 180);
    v.scale.reversed = true;
    v.contrast = 2;
    v.brightness = .5;
    assert(w95_image_render(&v, &image, 7, 1) && v.rgba[16] == 0 && values[4] == 10);

    const uint8_t rgba[] = {255, 0, 21, 33, 2, 127, 5, 255};
    image = (s_w95_scientific_image){.source = {.width = 2, .height = 1, .data = rgba, .format = W95_SAMPLE_RGBA8, .revision = 2}};
    assert(w95_image_render(&v, &image, 2, 1) && !memcmp(v.rgba, rgba, 8));
    image.channel = 2;
    s_w95_pixel pixel;
    assert(w95_image_pixel(&image, 1, 0, &pixel) && pixel.channels == 4 && pixel.value == 127 && pixel.values[3] == 255);
    assert(w95_image_render(&v, &image, 2, 1) && v.rgba[4] == 254);
    w95_image_viewer_free(&v);
}

typedef struct{
    char bytes[1024];
    size_t count;
} s_science_csv;

/*========================================================================*/

static bool csv_write(void *user, const char *text, size_t bytes){
    s_science_csv *csv = user;

    if(!csv || bytes >= sizeof(csv->bytes) - csv->count){
        return false;
    }

    memcpy(csv->bytes + csv->count, text, bytes);
    csv->count += bytes;
    csv->bytes[csv->count] = 0;

    return true;
}

/*========================================================================*/

static void test_export(void){
    double values[] = {1, 1.0000000000000002, 1.5};
    s_w95_scientific_image image = {.source = {.width = 3, .height = 1, .data = values, .format = W95_SAMPLE_F64}};
    s_w95_roi roi = {.a = {1, 0}, .b = {2, 1}};
    s_science_csv csv = {0};
    assert(w95_image_csv(&image, &roi, csv_write, &csv));
    assert(strstr(csv.bytes, "1,0,1.5,0.5,1.0000000000000002\n") && !strstr(csv.bytes, "2,0,"));
    assert(!w95_image_csv(&image, NULL, csv_write, NULL));
    roi.name = "test";
    assert(w95_roi_outline_csv(&roi, csv_write, &csv) && strstr(csv.bytes, "0,1,2,1,00000000,\"test\""));

    s_w95_roi_stats stats;
    assert(w95_roi_statistics(&image, NULL, NULL, &stats));
    assert(w95_roi_csv(&stats, csv_write, &csv) && strstr(csv.bytes, "pixels,valid"));
    assert(w95_profile_csv(values, values, 3, csv_write, &csv) && strstr(csv.bytes, "1.5,1.5\n"));
    s_w95_image_annotation mark = {.text = "Control \"A\""};
    assert(w95_annotations_csv(&mark, 1, csv_write, &csv) && strstr(csv.bytes, "\"Control \"\"A\"\"\"\n"));

#if !defined(W95_NO_IMAGES) && !defined(W95_NO_PNG_ENCODE) && !defined(W95_NO_PNG_DECODE)
    s_w95_image_viewer v = {0};
    s_w95_bitmap result = {0};
    s_w95_image_buffer buffer = {0};
    assert(w95_image_render(&v, &image, 9, 3));
    assert(w95_image_viewer_encode(&v, W95_IMAGE_PNG, &buffer, NULL, NULL));
    assert(w95_image_decode(buffer.data, buffer.size, &result, NULL, NULL));
    assert(result.width == 9 && result.height == 3 && result.channels == 4 && !memcmp(v.rgba, result.pixels, 9 * 3 * 4));
    w95_bitmap_free(&result);
    w95_image_buffer_free(&buffer);
    w95_image_viewer_free(&v);
    assert(!w95_image_original_png(&image, &buffer, NULL, NULL));

    const uint16_t native[] = {7, 65534, 9, 511, 65535, 44};
    image.source = (s_w95_source){.width = 2, .height = 2, .data = native, .format = W95_SAMPLE_U16, .stride = 6};
    s_w95_image_options options = w95_image_defaults();
    options.keep_16 = true;
    options.channels = 1;
    assert(w95_image_original_png(&image, &buffer, NULL, NULL));
    assert(w95_image_decode(buffer.data, buffer.size, &result, &options, NULL));
    assert(result.width == 2 && result.height == 2 && result.depth == 16 && !memcmp(native, result.pixels, 4));
    assert(!memcmp(native + 3, result.pixels + result.stride, 4));
    w95_bitmap_free(&result);
    w95_image_buffer_free(&buffer);
#endif
}

typedef struct{
    int reads;
    int live;
    int fail;
    int uploads;
    int drops;
} s_science_data;

/*========================================================================*/

static double sample_data(int x, int y, void *user){
    s_science_data *data = user;
    ++data->reads;

    return x + y * 10;
}

/*========================================================================*/

static void *science_alloc(void *user, size_t bytes){
    s_science_data *data = user;

    if(data->fail > 0 && !--data->fail){
        return NULL;
    }

    ++data->live;

    return malloc(bytes);
}

/*========================================================================*/

static void science_free(void *user, void *ptr){
    s_science_data *data = user;
    --data->live;
    free(ptr);
}

/*========================================================================*/

static bool science_upload(void *user, s_w95_texture *texture, int width, int height, const uint8_t *rgba, s_w95_rect dirty){
    s_science_data *data = user;

    if(!rgba){
        ++data->drops;
        *texture = 0;
    }else{
        assert(dirty.w == width && dirty.h == height);
        ++data->uploads;
        *texture = 5;
    }

    return true;
}

/*========================================================================*/

static void test_cache(void){
    s_science_data data = {0};
    s_w95_scientific_image image = {.source = {.width = 10, .height = 10, .read = sample_data, .user = &data, .revision = 1}};
    s_w95_image_viewer v = {.allocator = {&data, science_alloc, science_free}};

    for(int fail = 1; fail < 22; ++fail){
        data.fail = fail;
        w95_image_render(&v, &image, 6, 6);
        data.fail = 0;
        assert(w95_image_render(&v, &image, 6, 6));
        w95_image_viewer_free(&v);
        assert(!data.live);
    }

    assert(w95_image_render(&v, &image, 6, 6) && data.reads);
    data.reads = 0;
    assert(w95_image_render(&v, &image, 6, 6) && v.reused && !data.reads);
    v.scale.map = w95_colormap(W95_MAP_BWR);
    assert(w95_image_render(&v, &image, 6, 6) && !v.reused && !data.reads);
    ++image.source.revision;
    assert(w95_image_render(&v, &image, 6, 6) && !v.reused && data.reads);

    for(int i = 1; i < 80; ++i){
        v.filter = (e_w95_filter)(i % (W95_FILTER_GAUSSIAN + 1));
        assert(w95_image_render(&v, &image, i, 80 - i));
    }

    w95_image_viewer_free(&v);
    assert(!data.live);
}

/*========================================================================*/

static void viewer_frame(s_w95 *ctx, s_w95_image_viewer *v, const s_w95_scientific_image *image, s_w95_input input){
    w95_begin_frame(ctx, 220, 216, &input);
    test_layout_fixture(ctx, (s_w95_rect){10, 4, 200, 200});
    assert(w95_image_viewer(ctx, "Measurement", v, image));
    w95_end_frame(ctx);
    assert(!w95_error(ctx));
}

/*========================================================================*/

static void test_frames(void){
    s_science_data data = {0};
    s_w95_scientific_image image = {.source = {.width = 10, .height = 10, .read = sample_data, .user = &data, .revision = 1}};
    s_w95_roi roi = {.name = "Corner", .a = {0, 0}, .b = {2, 2}};
    s_w95_image_annotation annotations[] = {
        {.kind = W95_IMAGE_ARROW, .anchor = W95_ANCHOR_PHYSICAL, .a = {0, 2}, .b = {7, 8}},
        {.kind = W95_IMAGE_MARKER, .anchor = W95_ANCHOR_SCREEN, .a = {3, 10}},
        {.kind = W95_IMAGE_DISTANCE, .a = {1, 1}, .b = {2, 9}},
        {.kind = W95_IMAGE_ANGLE, .a = {1, 1}, .b = {2, 3}, .c = {3, 4}}
    };
    s_w95_image_viewer v = {
        .flags = W95_IMAGE_CROSSHAIR | W95_IMAGE_GRID | W95_IMAGE_SCALE | W95_IMAGE_VALUES | W95_IMAGE_RULERS |
                 W95_IMAGE_INSPECT | W95_IMAGE_HIGHLIGHT | W95_IMAGE_EDIT_ROIS,
        .rois = &roi, .roi_count = 1, .annotations = annotations, .annotation_count = 4
    };
    s_w95 *ctx = w95_create(NULL);
    assert(ctx && w95_theme_apply(ctx, W95_THEME_DARK));
    w95_surface_renderer(ctx, science_upload, &data);
    viewer_frame(ctx, &v, &image, (s_w95_input){.mx = 121, .my = 111});
    assert(v.hovered && v.pixel.x == 5 && v.pixel.y == 5 && v.pixel.value == 55 && v.pixel.color);
    viewer_frame(ctx, &v, &image, (s_w95_input){.mx = 123, .my = 115, .pressed = {true}, .down = {true}});
    assert(v.picked && v.marked && v.crosshair.x == 5.5 && data.uploads == 1);
    assert(w95_mouse_capture(ctx) && w95_focused_widget(ctx));
    viewer_frame(ctx, &v, &image, (s_w95_input){.mx = 223, .my = 115, .released = {true}});
    assert(!w95_mouse_capture(ctx) && !v.hovered);

    viewer_frame(ctx, &v, &image, (s_w95_input){.mx = 50, .my = 44, .pressed = {true}, .down = {true}, .time = 1});
    viewer_frame(ctx, &v, &image, (s_w95_input){.mx = 90, .my = 84, .down = {true}, .time = 1.1});
    assert(v.roi_changed && v.dragging && roi.b.x > 4 && roi.b.x < 4.1);
    viewer_frame(ctx, &v, &image, (s_w95_input){.mx = 90, .my = 84, .released = {true}, .time = 1.2});
    assert(!v.dragging);
    viewer_frame(ctx, &v, &image, (s_w95_input){.mx = 30, .my = 24, .pressed = {true}, .down = {true}, .time = 2});
    viewer_frame(ctx, &v, &image, (s_w95_input){.mx = 50, .my = 44, .released = {true}, .time = 2.2});
    assert(v.roi_changed && fabs(roi.a.x - 1) < 1e-14);

    s_w95_point cursor = {41.5, 151.5};
    s_w95_point before = w95_image_from_screen(&v, cursor);
    viewer_frame(ctx, &v, &image, (s_w95_input){.mx = 41, .my = 151, .wheel_y = 1});
    s_w95_point after = w95_image_from_screen(&v, cursor);
    assert(fabs(before.x - after.x) < 1e-12 && fabs(before.y - after.y) < 1e-12 && v.transform.scale == 24);
    double old_x = v.transform.x;
    viewer_frame(ctx, &v, &image, (s_w95_input){.mx = 50, .my = 44, .pressed = {true}, .down = {true}, .shift = true, .time = 3});
    viewer_frame(ctx, &v, &image, (s_w95_input){.mx = 150, .my = 44, .released = {true}, .time = 3.2});
    assert(fabs(v.transform.x - old_x - 100) < 1e-12);
    viewer_frame(ctx, &v, &image, (s_w95_input){.mx = 50, .my = 44, .pressed = {true}, .down = {true}, .ctrl = true, .time = 4});
    viewer_frame(ctx, &v, &image, (s_w95_input){.mx = 150, .my = 144, .released = {true}, .time = 4.1});
    assert(v.transform.scale == 48);
    viewer_frame(ctx, &v, &image, (s_w95_input){.key = {[W95_KEY_HOME] = true}});
    assert(v.transform.scale == 20);
    viewer_frame(ctx, &v, &image, (s_w95_input){.key = {[W95_KEY_PAGE_UP] = true}});
    assert(v.transform.scale == 24);
    viewer_frame(ctx, &v, &image, (s_w95_input){.key = {[W95_KEY_RIGHT] = true}});
    assert(v.transform.x < -39);

    v.draw_roi = true;
    v.draw_kind = W95_ROI_LINE;
    viewer_frame(ctx, &v, &image, (s_w95_input){.mx = 18, .my = 44, .pressed = {true}, .down = {true}, .time = 5});
    assert(v.roi_changed && !v.draw_roi && roi.kind == W95_ROI_LINE);
    viewer_frame(ctx, &v, &image, (s_w95_input){.mx = 130, .my = 114, .released = {true}, .time = 5.2});
    assert(v.roi_changed && roi.b.x > roi.a.x);

    s_w95_image_viewer independent = {0};
    s_w95 *other = w95_create(NULL);
    viewer_frame(other, &independent, &image, (s_w95_input){0});
    assert(independent.transform.scale == 20 && independent.rgba != v.rgba && !independent.marked);
    int uploads = data.uploads;
    viewer_frame(ctx, &independent, &image, (s_w95_input){0});
    viewer_frame(ctx, &v, &image, (s_w95_input){0});
    assert(data.uploads == uploads + 2 && v.reused);

    independent.comparison = W95_IMAGE_PAIR;
    independent.reference = &image;
    independent.navigation = (s_w95_image_navigation){.center = {5, 5}, .zoom = 30};
    w95_begin_frame(other, 220, 216, &(s_w95_input){.mx = 110, .my = 104, .pressed = {true}, .released = {true}});
    test_layout_fixture(other, (s_w95_rect){10, 4, 201, 200});
    assert(w95_image_viewer(other, "Measurement", &independent, &image));
    w95_end_frame(other);
    assert(!independent.picked && !independent.hovered);

    independent.comparison = W95_IMAGE_SINGLE;
    independent.navigation.zoom = 1e-8;
    viewer_frame(other, &independent, &image, (s_w95_input){.mx = 50, .my = 44, .pressed = {true}, .down = {true}, .shift = true, .time = 10});
    viewer_frame(other, &independent, &image, (s_w95_input){.mx = 20000, .my = 44, .released = {true}, .time = 10.1});
    viewer_frame(other, &independent, &image, (s_w95_input){.key = {[W95_KEY_HOME] = true}});
    assert(independent.transform.scale == 20);
    w95_image_viewer_free(&independent);
    w95_destroy(other);
    w95_image_viewer_free(&v);
    w95_destroy(ctx);
    assert(data.drops == 1);
}

/*========================================================================*/

static void bench_scientific(void){
    size_t count = 4096u * 4096u;
    uint16_t *pixels = malloc(count * sizeof(*pixels));
    assert(pixels);

    for(size_t i = 0; i < count; ++i){
        pixels[i] = (uint16_t)(i * 13);
    }

    s_w95_scientific_image image = {.source = {.width = 4096, .height = 4096, .data = pixels, .format = W95_SAMPLE_U16, .revision = 1}};
    s_w95_image_viewer v = {0};
    clock_t start = clock();
    assert(w95_image_render(&v, &image, 640, 480));
    clock_t first = clock();

    for(int i = 0; i < 1000; ++i){
        assert(w95_image_render(&v, &image, 640, 480) && v.reused);
    }

    clock_t end = clock();
    printf("4096 x 4096 U16 to 640 x 480, first %.3f ms, 1000 cached %.3f ms\n", 1e3 * (first - start) / CLOCKS_PER_SEC, 1e3 * (end - first) / CLOCKS_PER_SEC);

    const int frames = 10;
    start = clock();

    for(int i = 0; i < frames; ++i){
        pixels[0] = (uint16_t)i;
        ++image.source.revision;
        assert(w95_image_render(&v, &image, 640, 480) && !v.reused);
    }

    end = clock();
    printf("4096 x 4096 U16 to 640 x 480, %d refreshed frames with autorange, %.3f ms/frame\n", frames, 1e3 * (end - start) / CLOCKS_PER_SEC / frames);

    v.navigation = (s_w95_image_navigation){.center = {2048, 2048}, .zoom = 1};
    assert(w95_image_render(&v, &image, 1280, 720) && !v.reused);
    start = clock();

    for(int i = 0; i < frames; ++i){
        v.navigation.center.x += 1;
        assert(w95_image_render(&v, &image, 1280, 720) && !v.reused);
    }

    end = clock();
    printf("4096 x 4096 U16, 1280 x 720 native pans, %.3f ms/frame\n", 1e3 * (end - start) / CLOCKS_PER_SEC / frames);

    s_w95_scientific_image reference = image;
    reference.source.data = pixels + 1;
    reference.source.stride = image.source.stride = 4096u * sizeof(*pixels);
    reference.source.width = image.source.width = 4095;
    v.reference = &reference;
    v.comparison = W95_IMAGE_SPLIT;
    v.manual_range = true;
    assert(w95_image_render(&v, &image, 1280, 720) && !v.reused);
    start = clock();

    for(int i = 1; i <= frames; ++i){
        v.split = (double)i / frames;
        assert(w95_image_render(&v, &image, 1280, 720) && !v.reused);
    }

    end = clock();
    printf("1280 x 720 U16 split comparison, %.3f ms/frame\n", 1e3 * (end - start) / CLOCKS_PER_SEC / frames);
    w95_image_viewer_free(&v);
    free(pixels);
}

/*========================================================================*/

int main(int argc, char **argv){
    test_native();
    test_statistics();
    test_rotation();
    test_comparison();
    test_mapping();
    test_filter_pipeline();
    test_export();
    test_cache();
    test_frames();

    if(argc > 1 && !strcmp(argv[1], "--bench")){
        bench_scientific();
    }

    puts("scientific image tests passed");

    return 0;
}
