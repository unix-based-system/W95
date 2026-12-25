//<----- linux regression test for framebuffer pixels and the state shared with a host opengl renderer.
#define GL_GLEXT_PROTOTYPES
#include <GL/gl.h>
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define W95_IMPLEMENTATION
#define W95_OPENGL
#include "w95.h"
#include "../demos/demo_symbols.h"

#define CHECK(expression) do{ if(!(expression)){ fprintf(stderr, "check failed at line %d: %s\n", __LINE__, #expression); exit(EXIT_FAILURE); } }while(0)

/*========================================================================*/

static int integer_state(unsigned name){
    int value = 0;
    glGetIntegerv(name, &value);

    return value;
}

/*========================================================================*/

static void check_pixel(int x, int y, int red, int green, int blue){
    uint8_t pixel[4];
    glReadPixels(x, y, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, pixel);
    CHECK(pixel[0] == red && pixel[1] == green && pixel[2] == blue);
}

/*========================================================================*/

static void test_font_pixels(s_w95 *ctx, s_w95_gl *renderer){
    const char *text = "éV";
    int advance = w95_text_width(ctx, text);
    CHECK(advance == 14);
    w95_begin_frame(ctx, 64, 64, NULL);
    w95_fill(ctx, (s_w95_rect){0, 0, 64, 64}, 0xffffffffu);
    w95_text(ctx, 4, 4, text, 0x000000ffu);
    w95_plot_vertical_text(ctx, 32, 32, text, 0x000000ffu);
    w95_end_frame(ctx);
    CHECK(!w95_error(ctx));
    w95_gl_render(renderer, w95_draw_data(ctx), 64, 64);

    uint8_t pixels[64][64][4];
    glReadPixels(0, 0, 64, 64, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
    bool fringe = false, overhang = false;

    for(int y = 0; y < W95_FONT_LINE; ++y){
        for(int x = 0; x <= advance; ++x){
            const uint8_t *pixel = pixels[63 - (4 + y)][4 + x];
            const uint8_t *rotated = pixels[63 - (31 - x)][32 + y];
            CHECK(memcmp(pixel, rotated, 4) == 0);
            fringe |= pixel[0] > 0 && pixel[0] < 255;
            overhang |= x == advance && pixel[0] < 255;
        }
    }

    CHECK(fringe && overhang);
}

#ifndef W95_NO_TRUETYPE

/*========================================================================*/

static void test_dynamic_pixels(s_w95 *ctx, s_w95_gl *renderer){
    s_w95_font font = w95_font_load_memory(ctx, demo_symbols, sizeof(demo_symbols), NULL, 0, W95_FONT_BORROW);
    CHECK(w95_font_push(ctx, font, 20));
    CHECK(w95_set_pixel_scale(ctx, 2));
    int buffer = integer_state(GL_PIXEL_UNPACK_BUFFER_BINDING);
    int sampler = integer_state(GL_SAMPLER_BINDING);
    int alignment = integer_state(GL_UNPACK_ALIGNMENT);
    int skip = integer_state(GL_UNPACK_SKIP_ROWS);
    int binding = integer_state(GL_TEXTURE_BINDING_2D);
    GLuint texture = 0;

    for(int pass = 0; pass < 2; ++pass){
        w95_begin_frame(ctx, 32, 32, NULL);
        w95_fill(ctx, (s_w95_rect){0, 0, 32, 32}, 0xffffffffu);
        w95_text(ctx, 3, 3, pass ? "Á" : "O", 0x000000ffu);
        w95_end_frame(ctx);
        w95_gl_render(renderer, w95_draw_data(ctx), 64, 64);
        CHECK(!w95_error(ctx) && glGetError() == GL_NO_ERROR);
        CHECK(integer_state(GL_PIXEL_UNPACK_BUFFER_BINDING) == buffer && integer_state(GL_UNPACK_ALIGNMENT) == alignment);
        CHECK(integer_state(GL_UNPACK_SKIP_ROWS) == skip && integer_state(GL_TEXTURE_BINDING_2D) == binding);
        CHECK(integer_state(GL_SAMPLER_BINDING) == sampler);
        CHECK(renderer->pages[0] && (!pass || texture == renderer->pages[0]));
        texture = renderer->pages[0];
        s_w95_font_page page;
        CHECK(w95_font_page(ctx, 0, &page) && !page.dirty.w);
        s_w95_draw_data data = w95_draw_data(ctx);
        CHECK(data.command_count == 2 && data.commands[1].linear && data.commands[1].texture == page.texture);
        const s_w95_vertex *v = data.vertices + data.indices[data.commands[1].first];
        int x = (int)lround(v[0].x * 2), y = (int)lround(v[0].y * 2);
        int u = (int)lround(v[0].u * page.width), t = (int)lround(v[0].v * page.height);
        int w = (int)lround((v[2].x - v[0].x) * 2), h = (int)lround((v[2].y - v[0].y) * 2);
        CHECK(w > 10 && h > 20 && x >= 0 && y >= 0 && x + w <= 64 && y + h <= 64);
        uint8_t pixels[64][64][4];
        glReadPixels(0, 0, 64, 64, GL_RGBA, GL_UNSIGNED_BYTE, pixels);

        for(int j = 0; j < h; ++j){
            for(int i = 0; i < w; ++i){
                int alpha = page.alpha[(t + j) * page.width + u + i];
                CHECK(abs(255 - alpha - pixels[63 - y - j][x + i][0]) <= 1);
            }
        }
    }

    w95_font_pop(ctx);
    CHECK(w95_font_remove(ctx, font));
    CHECK(glIsTexture(texture));
    w95_begin_frame(ctx, 64, 64, NULL);
    w95_end_frame(ctx);
    CHECK(!glIsTexture(texture));
    CHECK(w95_set_pixel_scale(ctx, 1));
}
#endif

/*========================================================================*/

static void test_plot_pixels(s_w95 *ctx, s_w95_gl *renderer){
    const s_w95_color palette[] = {W95_RGBA(18, 73, 91, 255), W95_RGBA(216, 111, 15, 255)};
    const double cells[] = {0, 1, 1, NAN};
    s_w95_axis axis = {.range = {0, 2}, .flags = W95_AXIS_MANUAL | W95_AXIS_NO_GRID | W95_AXIS_NO_LABELS | W95_AXIS_NO_TICKS};
    s_w95_plot_style *style = w95_plot_style(ctx);
    s_w95_plot_style saved = *style;
    style->colormap = (s_w95_colormap){palette, 2, true};
    style->background = W95_RGBA(231, 246, 222, 255);

    for(int scale = 1; scale <= 2; ++scale){
        int size = 64 / scale;
        w95_begin_frame(ctx, size, size, NULL);
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = size, .policy = W95_SIZE_FIXED}, .y = {.preferred = size, .policy = W95_SIZE_FIXED}});
        CHECK(w95_plot_begin(ctx, "Color grid", W95_PLOT_NO_TITLE | W95_PLOT_NO_LEGEND));
        w95_plot_axis(ctx, false, 0, axis);
        w95_plot_axis(ctx, true, 0, axis);
        CHECK(w95_plot_heatmap(ctx, (s_w95_series){.label = "Cells"}, w95_values(cells, 4), 2, 2, (s_w95_point){0, 0}, (s_w95_point){2, 2}, (s_w95_range){0, 1}, false));
        w95_plot_end(ctx);
        w95_end_frame(ctx);
        CHECK(!w95_error(ctx));
        w95_gl_render(renderer, w95_draw_data(ctx), 64, 64);

        for(int i = 0; i < 4; ++i){
            s_w95_point sample = {0.5 + i % 2, 1.5 - i / 2};
            double x, y;
            CHECK(w95_plot_pixels(ctx, sample, &x, &y));
            s_w95_color ink = isfinite(cells[i]) ? palette[(int)cells[i]] : style->background;
            check_pixel((int)(x * scale), 63 - (int)(y * scale), ink >> 24, (ink >> 16) & 255, (ink >> 8) & 255);
        }
    }

    *style = saved;
}

/*========================================================================*/

static void check_plot_line_coverage(s_w95 *ctx, s_w95_gl *renderer, bool dense, bool smooth, int scale){
    double samples[2048];
    size_t count = dense ? sizeof(samples) / sizeof(samples[0]) : 2;
    s_w95_point start = dense ? (s_w95_point){.23, .12} : (s_w95_point){.08, .27};
    s_w95_point end = dense ? (s_w95_point){.68, .89} : (s_w95_point){.92, .65};

    for(size_t i = 0; i < count; ++i){
        samples[i] = start.y + (end.y - start.y) * (double)i / (double)(count - 1);
    }

    s_w95_xy data = {.y = w95_values(samples, count), .x_start = start.x, .x_step = (end.x - start.x) / (double)(count - 1)};
    s_w95_series series = {.label = "Trace", .color = W95_RGBA(0, 0, 0, 255), .thickness = 1};
    s_w95_axis axis = {.range = {0, 1}, .flags = W95_AXIS_MANUAL | W95_AXIS_NO_GRID | W95_AXIS_NO_LABELS | W95_AXIS_NO_TICKS};
    int size = 64 / scale;
    w95_begin_frame(ctx, size, size, NULL);
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = size, .policy = W95_SIZE_FIXED}, .y = {.preferred = size, .policy = W95_SIZE_FIXED}});
    CHECK(w95_plot_begin(ctx, "Line coverage", W95_PLOT_NO_TITLE | W95_PLOT_NO_LEGEND | W95_PLOT_NO_INPUT));
    w95_plot_axis(ctx, false, 0, axis);
    w95_plot_axis(ctx, true, 0, axis);
    CHECK(w95_plot_series(ctx, W95_LINE, series, data, (s_w95_plot_options){.flags = dense ? W95_DATA_LOD : 0}));
    w95_plot_end(ctx);
    w95_end_frame(ctx);
    CHECK(!w95_error(ctx));
    w95_gl_render(renderer, w95_draw_data(ctx), 64, 64);

    uint8_t pixels[64][64][4];
    glReadPixels(0, 0, 64, 64, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
    double x0, y0, x1, y1;
    CHECK(w95_plot_pixels(ctx, start, &x0, &y0) && w95_plot_pixels(ctx, end, &x1, &y1));
    double dx = x1 - x0, dy = y1 - y0, length = hypot(dx, dy);
    double coverage = 0;
    size_t core = 0, background = 0, fringe[2] = {0};

    //<----- sample an interior strip, clear of the end caps, axes and plot border.
    for(int y = 0; y < 64; ++y){
        for(int x = 0; x < 64; ++x){
            double rx = (x + .5) / scale - x0, ry = (y + .5) / scale - y0;
            double along = (rx * dx + ry * dy) / length;
            double across = (rx * dy - ry * dx) / length;

            if(along < .15 * length || along > .85 * length || fabs(across) > 3){
                continue;
            }

            const uint8_t *pixel = pixels[63 - y][x];
            CHECK(pixel[0] == pixel[1] && pixel[1] == pixel[2]);
            coverage += (255 - pixel[0]) / 255.0;

            if(!smooth){
                CHECK(pixel[0] == 0 || pixel[0] == 255);
            }

            if(fabs(across) > 2){
                CHECK(pixel[0] >= 253);
                ++background;
            }else if(pixel[0] > 2 && pixel[0] < 253){
                ++fringe[across > 0];
            }

            if(fabs(across) <= .5 && pixel[0] < 128){
                ++core;
            }
        }
    }

    CHECK(core >= 4 && background >= 8);

    if(smooth){
        CHECK(fringe[0] >= 4 && fringe[1] >= 4);

        //<----- summed coverage estimates the painted area of a one-pixel-wide line in the sampled strip.
        double width = coverage / (.7 * length * scale * scale);
        CHECK(width > .75 && width < 1.25);
    }
}

/*========================================================================*/

static void test_plot_line_antialias(s_w95 *ctx, s_w95_gl *renderer){
    s_w95_plot_style *style = w95_plot_style(ctx);
    s_w95_plot_style saved = *style;
    CHECK(style->antialias);
    style->background = W95_RGBA(255, 255, 255, 255);
    for(int scale = 1; scale <= 2; ++scale){
        style->antialias = true;
        check_plot_line_coverage(ctx, renderer, false, true, scale);
        check_plot_line_coverage(ctx, renderer, true, true, scale);
        style->antialias = false;
        check_plot_line_coverage(ctx, renderer, false, false, scale);
        check_plot_line_coverage(ctx, renderer, true, false, scale);
    }

    *style = saved;
}

/*========================================================================*/

static int window_pixel_gray(int x, int y){
    uint8_t pixel[4];
    glReadPixels(x, 63 - y, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, pixel);
    CHECK(pixel[0] == pixel[1] && pixel[1] == pixel[2]);

    return pixel[0];
}

/*========================================================================*/

static void test_outline_pixels(s_w95 *ctx, s_w95_gl *renderer){
    w95_begin_frame(ctx, 64, 64, NULL);
    w95_fill(ctx, (s_w95_rect){0, 0, 64, 64}, 0xffffffffu);
    w95_outline(ctx, (s_w95_rect){5, 5, 10, 10}, 0x00000080u);
    w95_outline(ctx, (s_w95_rect){20, 5, 1, 10}, 0x00000080u);
    w95_end_frame(ctx);
    CHECK(!w95_error(ctx));
    w95_gl_render(renderer, w95_draw_data(ctx), 64, 64);

    int edge = window_pixel_gray(10, 5);
    CHECK(edge == 127 && window_pixel_gray(10, 6) == 255);
    CHECK(window_pixel_gray(5, 14) == edge && window_pixel_gray(14, 14) == edge);
    CHECK(window_pixel_gray(20, 5) == edge && window_pixel_gray(20, 14) == edge);
}

/*========================================================================*/

static void window_shadow_frame(s_w95 *ctx, s_w95_gl *renderer, unsigned flags, bool raise_back){
    w95_begin_frame(ctx, 64, 64, NULL);
    w95_fill(ctx, (s_w95_rect){0, 0, 64, 64}, 0xffffffffu);
    w95_workspace(ctx, (s_w95_rect){2, 2, 56, 56});

    if(w95_begin_window(ctx, "Back", (s_w95_rect){20, 23, 38, 27}, NULL, 0)){
        w95_end_window(ctx);
    }

    if(w95_begin_window(ctx, "Front", (s_w95_rect){8, 8, 32, 28}, NULL, flags)){
        w95_end_window(ctx);
    }

    if(raise_back){
        w95_window_raise(ctx, "Back");
    }

    w95_end_frame(ctx);
    CHECK(!w95_error(ctx));
    w95_gl_render(renderer, w95_draw_data(ctx), 64, 64);
}

/*========================================================================*/

static void test_window_shadows(s_w95 *ctx, s_w95_gl *renderer){
    s_w95_style *style = w95_style(ctx);
    CHECK(!style->window_shadows && style->desktop == W95_RGBA(54, 88, 128, 255));
    int face = (int)(style->face >> 24);
    w95_window_limits(ctx, "Back", 1, 1, 0, 0);
    w95_window_limits(ctx, "Front", 1, 1, 0, 0);
    window_shadow_frame(ctx, renderer, 0, false);
    CHECK(window_pixel_gray(41, 30) == face && window_pixel_gray(15, 37) == 255);
    style->window_shadows = true;
    window_shadow_frame(ctx, renderer, 0, false);

    //<----- the right edge falls on the lower window; the bottom edge falls on the white desktop.
    int overlap = window_pixel_gray(41, 30);
    int desktop = window_pixel_gray(15, 37);
    CHECK(overlap > 0 && overlap < face && desktop > 0 && desktop < 255);
    CHECK(window_pixel_gray(58, 30) == 255);
    window_shadow_frame(ctx, renderer, 0, true);
    CHECK(window_pixel_gray(41, 30) == face);

    style->window_shadows = false;
    window_shadow_frame(ctx, renderer, W95_WINDOW_MODAL, false);
    CHECK(window_pixel_gray(41, 30) == face && window_pixel_gray(15, 37) == 255);
    style->window_shadows = true;
    window_shadow_frame(ctx, renderer, W95_WINDOW_MODAL, false);
    CHECK(window_pixel_gray(41, 30) == overlap && window_pixel_gray(15, 37) == desktop);

    CHECK(w95_window_set_placement(ctx, "Front", (s_w95_window_placement){.bounds = {8, 8, 32, 28}, .minimized = true}));
    window_shadow_frame(ctx, renderer, W95_WINDOW_TITLE | W95_WINDOW_MINIMIZE, false);
    CHECK(window_pixel_gray(15, 57) == desktop && window_pixel_gray(15, 58) == 255);
    CHECK(window_pixel_gray(41, 15) == 255);
    style->window_shadows = false;
}

/*========================================================================*/

static void overflow_frame(s_w95 *ctx, s_w95_gl *renderer, s_w95_rect workspace, s_w95_rect bounds){
    w95_begin_frame(ctx, 64, 64, NULL);
    w95_fill(ctx, (s_w95_rect){0, 0, 64, 64}, 0xffffffffu);
    w95_workspace(ctx, workspace);
    CHECK(w95_window_set_placement(ctx, "Overflow", (s_w95_window_placement){.bounds = bounds}));

    if(w95_begin_window(ctx, "Overflow", bounds, NULL, W95_WINDOW_TITLE | W95_WINDOW_BORDER | W95_WINDOW_MOVE | W95_WINDOW_RESIZE)){
        w95_fill(ctx, (s_w95_rect){0, 0, 64, 64}, W95_RGBA(15, 137, 97, 255));
        w95_end_window(ctx);
    }

    w95_end_frame(ctx);
    CHECK(!w95_error(ctx));
    w95_gl_render(renderer, w95_draw_data(ctx), 64, 64);
}

/*========================================================================*/

static void test_window_overflow(s_w95 *ctx, s_w95_gl *renderer){
    const s_w95_rect desktop = {0, 0, 64, 64}, workspace = {12, 12, 40, 40};
    const s_w95_rect bounds[] = {{4, 5, 30, 32}, {36, 24, 24, 34}, {53, 14, 10, 32}};
    const uint8_t white[] = {255, 255, 255, 255};
    uint8_t full[64][64][4], clipped[64][64][4];
    s_w95_style *style = w95_style(ctx);
    CHECK(!style->window_overflow);
    style->window_overflow = true;
    style->window_shadows = true;
    w95_window_limits(ctx, "Overflow", 1, 1, 0, 0);

    //<----- settle activation after the preceding modal so both comparison frames use the same title color.
    overflow_frame(ctx, renderer, desktop, bounds[0]);

    for(size_t i = 0; i < sizeof(bounds) / sizeof(bounds[0]); ++i){
        overflow_frame(ctx, renderer, desktop, bounds[i]);
        glReadPixels(0, 0, 64, 64, GL_RGBA, GL_UNSIGNED_BYTE, full);

        if(i == 0){
            check_pixel(20, 63 - 30, 15, 137, 97);
            int shade = window_pixel_gray(35, 20);
            CHECK(shade > 0 && shade < 255);
        }

        overflow_frame(ctx, renderer, workspace, bounds[i]);
        glReadPixels(0, 0, 64, 64, GL_RGBA, GL_UNSIGNED_BYTE, clipped);

        for(int y = 0; y < 64; ++y){
            for(int x = 0; x < 64; ++x){
                const uint8_t *expected = w95_contains(workspace, x, y) ? full[63 - y][x] : white;
                CHECK(!memcmp(clipped[63 - y][x], expected, 4));
            }
        }
    }

    style->window_overflow = false;
    style->window_shadows = false;
}

/*========================================================================*/

static void test_window_title_gradient(s_w95 *ctx, s_w95_gl *renderer){
    const char *titles[] = {"##Gradient upper", "##Gradient lower"};
    const int top[] = {4, 34};
    const int left[] = {10, 36, 106};
    const int right[] = {166, 202, 240};
    const int columns[] = {0, 27, 55};

    for(int i = 0; i < 2; ++i){
        w95_window_limits(ctx, titles[i], 1, 1, 0, 0);
    }

    for(int active = 0; active < 2; ++active){
        w95_begin_frame(ctx, 64, 64, NULL);

        for(int i = 0; i < 2; ++i){
            CHECK(w95_begin_window(ctx, titles[i], (s_w95_rect){4, top[i], 56, 25}, NULL, W95_WINDOW_TITLE));
            w95_end_window(ctx);
        }

        w95_window_raise(ctx, titles[active]);
        w95_end_frame(ctx);
        CHECK(!w95_error(ctx));
        w95_gl_render(renderer, w95_draw_data(ctx), 64, 64);

        for(size_t i = 0; i < sizeof(columns) / sizeof(columns[0]); ++i){
            int x = columns[i];
            uint8_t pixel[4];
            glReadPixels(4 + x, 63 - top[active], 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, pixel);

            for(int channel = 0; channel < 3; ++channel){
                int expected = left[channel] + ((right[channel] - left[channel]) * (2 * x + 1) + 56) / 112;
                CHECK(abs(pixel[channel] - expected) <= 1);
            }

            check_pixel(4 + x, 63 - top[1 - active], 128, 128, 128);
        }
    }
}

#ifndef W95_NO_IMAGES

/*========================================================================*/

static void test_surface_pixels(s_w95 *ctx, s_w95_gl *renderer){
    uint8_t rgba[13 * 9 * 4], expected[sizeof(rgba)];
    const s_w95_rect changes[] = {{0}, {3, 2, 5, 4}, {0}, {-2, 6, 8, 9}, {0}};
    int buffer = integer_state(GL_PIXEL_UNPACK_BUFFER_BINDING);
    int binding = integer_state(GL_TEXTURE_BINDING_2D);
    s_w95_id id = 0;
    GLuint texture = 0;
    glPixelStorei(GL_UNPACK_ROW_LENGTH, 19);
    glPixelStorei(GL_UNPACK_SKIP_PIXELS, 3);

    for(int pass = 0; pass < 5; ++pass){
        s_w95_rect area = {7 + pass, 11, pass < 2 ? 11 : 13, pass < 2 ? 8 : 9};
        s_w95_rect dirty = changes[pass];

        //<----- bytes outside the dirty region change too. the retained texture must preserve its prior values.
        for(int y = 0; y < area.h; ++y){
            for(int x = 0; x < area.w; ++x){
                size_t offset = 4u * (size_t)(y * area.w + x);
                rgba[offset] = (uint8_t)(x + 25 * pass);
                rgba[offset + 1] = (uint8_t)(y + 31 * pass);
                rgba[offset + 2] = (uint8_t)(x + 17 * y + pass);
                rgba[offset + 3] = 255;

                if(pass == 0 || pass == 2 || w95_contains(dirty, x, y)){
                    memcpy(expected + offset, rgba + offset, 4);
                }
            }
        }

        w95_begin_frame(ctx, 64, 64, NULL);
        id = w95_id(ctx, "Inspection surface");
        CHECK(w95_surface_update(ctx, id, area, rgba, dirty));
        w95_end_frame(ctx);
        CHECK(!w95_error(ctx));
        s_w95_draw_data draw = w95_draw_data(ctx);
        CHECK(draw.command_count == 1 && draw.commands[0].texture > W95_FONT_TEXTURE);
        GLuint name = (GLuint)(draw.commands[0].texture - 2u);
        CHECK(glIsTexture(name));
        CHECK(pass == 0 || pass == 2 || name == texture);
        texture = name;
        w95_gl_render(renderer, draw, 64, 64);
        CHECK(integer_state(GL_PIXEL_UNPACK_BUFFER_BINDING) == buffer && integer_state(GL_TEXTURE_BINDING_2D) == binding);
        CHECK(integer_state(GL_UNPACK_ALIGNMENT) == 8 && integer_state(GL_UNPACK_SKIP_ROWS) == 2);
        CHECK(integer_state(GL_UNPACK_ROW_LENGTH) == 19 && integer_state(GL_UNPACK_SKIP_PIXELS) == 3);
        s_w95_bitmap capture = {0};
        CHECK(w95_gl_capture(renderer, 64, 64, &capture, NULL, NULL));

        for(int y = 0; y < area.h; ++y){
            const uint8_t *row = capture.pixels + (area.y + y) * capture.stride + 4 * area.x;
            CHECK(!memcmp(row, expected + 4 * y * area.w, 4u * (size_t)area.w));
        }

        w95_bitmap_free(&capture);
        CHECK(glGetError() == GL_NO_ERROR);
    }

    CHECK(w95_surface_drop(ctx, id) && !glIsTexture(texture));
    CHECK(!w95_surface_drop(ctx, id));
    glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
    glPixelStorei(GL_UNPACK_SKIP_PIXELS, 0);
}

/*========================================================================*/

static void test_image_pixels(s_w95 *ctx, s_w95_gl *renderer, GLuint buffer){
    uint8_t rgb[] = {200, 30, 0, 0, 40, 100, 8, 9, 10};
    s_w95_bitmap src = {.pixels = rgb, .width = 1, .height = 2, .channels = 3, .depth = 8, .stride = 6, .size = sizeof(rgb)};
    s_w95_image image = w95_gl_image(renderer, &src);
    CHECK(image.texture && image.width == 1 && image.height == 2 && image.u1 == 1 && image.v1 == 1);
    w95_begin_frame(ctx, 64, 64, NULL);
    w95_picture(ctx, (s_w95_rect){0, 0, 64, 64}, image.texture, 0, 0, 1, 1, 0xffffffffu);
    w95_end_frame(ctx);
    w95_gl_render(renderer, w95_draw_data(ctx), 64, 64);
    w95_gl_delete_texture(renderer, image.texture);

    glBindBuffer(GL_PIXEL_PACK_BUFFER, buffer);
    glPixelStorei(GL_PACK_ALIGNMENT, 8);
    glPixelStorei(GL_PACK_ROW_LENGTH, 84);
    glPixelStorei(GL_PACK_SKIP_ROWS, 5);
    glPixelStorei(GL_PACK_SKIP_PIXELS, 4);

    s_w95_bitmap capture = {0};
    const char *error = NULL;
    CHECK(w95_gl_capture(renderer, 64, 64, &capture, NULL, &error));
    CHECK(!error && capture.channels == 4 && capture.stride == 256 && capture.size == 16384);
    CHECK(!memcmp(capture.pixels, rgb, 3));
    CHECK(!memcmp(capture.pixels + 63 * capture.stride, rgb + 6, 3));
    w95_bitmap_free(&capture);

    CHECK(integer_state(GL_PIXEL_PACK_BUFFER_BINDING) == (int)buffer);
    CHECK(integer_state(GL_PACK_ALIGNMENT) == 8 && integer_state(GL_PACK_ROW_LENGTH) == 84);
    CHECK(integer_state(GL_PACK_SKIP_ROWS) == 5 && integer_state(GL_PACK_SKIP_PIXELS) == 4);
    glPixelStorei(GL_PACK_ALIGNMENT, 4);
    glPixelStorei(GL_PACK_ROW_LENGTH, 0);
    glPixelStorei(GL_PACK_SKIP_ROWS, 0);
    glPixelStorei(GL_PACK_SKIP_PIXELS, 0);
    glBindBuffer(GL_PIXEL_PACK_BUFFER, 0);
}
#endif

/*========================================================================*/

static void test_render(void){
    s_w95 *ctx = w95_create(NULL);
    CHECK(ctx);
    const size_t base_memory = w95_memory_used(ctx);

    GLuint buffers[2], vao, textures[2], sampler;
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);
    glGenBuffers(2, buffers);
    glBindBuffer(GL_ARRAY_BUFFER, buffers[0]);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, buffers[1]);
    glBindBuffer(GL_PIXEL_UNPACK_BUFFER, buffers[0]);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 8);
    glPixelStorei(GL_UNPACK_SKIP_ROWS, 2);
    glGenTextures(2, textures);
    glBindTexture(GL_TEXTURE_2D, textures[0]);
    glGenSamplers(1, &sampler);
    glBindSampler(0, sampler);
    glActiveTexture(GL_TEXTURE3);
    glBindTexture(GL_TEXTURE_2D, textures[1]);

    s_w95_gl *renderer = w95_gl_create(ctx, eglGetProcAddress);
    CHECK(renderer);
    const uint8_t green[] = {0, 255, 0, 255};
    s_w95_texture image = w95_gl_texture(renderer, 1, 1, green);
    CHECK(image > W95_FONT_TEXTURE);
    CHECK(integer_state(GL_PIXEL_UNPACK_BUFFER_BINDING) == (int)buffers[0]);
    CHECK(integer_state(GL_UNPACK_ALIGNMENT) == 8 && integer_state(GL_UNPACK_SKIP_ROWS) == 2);
    CHECK(integer_state(GL_TEXTURE_BINDING_2D) == (int)textures[1]);
    CHECK(glGetError() == GL_NO_ERROR);

    glClearColor(1, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT);
    glViewport(1, 2, 23, 24);
    glScissor(3, 4, 5, 6);
    glEnable(GL_SCISSOR_TEST);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glEnable(GL_RASTERIZER_DISCARD);
    glEnable(GL_CLIP_DISTANCE1);
    glDisablei(GL_BLEND, 0);
    glColorMaski(0, 0, 1, 0, 1);
    glBlendFuncSeparate(GL_DST_COLOR, GL_ONE_MINUS_SRC_COLOR, GL_ZERO, GL_ONE);
    glBlendEquationSeparate(GL_FUNC_REVERSE_SUBTRACT, GL_FUNC_SUBTRACT);
    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    //<----- use a real gui frame to exercise both the atlas brush and an independent texture inside a scissor.
    w95_begin_frame(ctx, 32, 32, NULL);
    CHECK(w95_push_clip(ctx, (s_w95_rect){1, 2, 10, 16}));
    w95_fill(ctx, (s_w95_rect){0, 0, 32, 32}, W95_RGBA(0, 0, 255, 255));
    w95_picture(ctx, (s_w95_rect){0, 6, 32, 10}, image, 0, 0, 1, 1, W95_RGBA(255, 255, 255, 255));
    w95_pop_clip(ctx);
    w95_end_frame(ctx);
    CHECK(!w95_error(ctx));
    w95_gl_render(renderer, w95_draw_data(ctx), 64, 64);
    check_pixel(12, 57, 0, 0, 255);
    check_pixel(12, 50, 0, 255, 0);
    check_pixel(12, 27, 255, 0, 0);

    CHECK(integer_state(GL_CURRENT_PROGRAM) == 0);
    CHECK(integer_state(GL_VERTEX_ARRAY_BINDING) == (int)vao);
    CHECK(integer_state(GL_ARRAY_BUFFER_BINDING) == (int)buffers[0]);
    CHECK(integer_state(GL_ELEMENT_ARRAY_BUFFER_BINDING) == (int)buffers[1]);
    CHECK(integer_state(GL_ACTIVE_TEXTURE) == GL_TEXTURE3);
    CHECK(integer_state(GL_TEXTURE_BINDING_2D) == (int)textures[1]);
    glActiveTexture(GL_TEXTURE0);
    CHECK(integer_state(GL_TEXTURE_BINDING_2D) == (int)textures[0]);
    int v[4];
    glGetIntegeri_v(GL_SAMPLER_BINDING, 0, v);
    CHECK(v[0] == (int)sampler);
    glGetIntegerv(GL_POLYGON_MODE, v);
    CHECK(v[0] == GL_LINE && v[1] == GL_LINE);
    CHECK(glIsEnabled(GL_SCISSOR_TEST) && glIsEnabled(GL_DEPTH_TEST) && glIsEnabled(GL_CULL_FACE));
    CHECK(glIsEnabled(GL_RASTERIZER_DISCARD) && glIsEnabled(GL_CLIP_DISTANCE1) && !glIsEnabledi(GL_BLEND, 0));
    glGetIntegerv(GL_SCISSOR_BOX, v);
    CHECK(v[0] == 3 && v[1] == 4 && v[2] == 5 && v[3] == 6);
    glGetIntegerv(GL_VIEWPORT, v);
    CHECK(v[0] == 1 && v[1] == 2 && v[2] == 23 && v[3] == 24);
    CHECK(integer_state(GL_BLEND_EQUATION_RGB) == GL_FUNC_REVERSE_SUBTRACT);
    CHECK(integer_state(GL_BLEND_SRC_RGB) == GL_DST_COLOR);
    unsigned char mask[4];
    glGetBooleani_v(GL_COLOR_WRITEMASK, 0, mask);
    CHECK(!mask[0] && mask[1] && !mask[2] && mask[3]);

#ifndef W95_NO_IMAGES
    test_surface_pixels(ctx, renderer);
    test_image_pixels(ctx, renderer, buffers[0]);
#endif
    test_font_pixels(ctx, renderer);
#ifndef W95_NO_TRUETYPE
    test_dynamic_pixels(ctx, renderer);
#endif
    test_outline_pixels(ctx, renderer);
    test_plot_pixels(ctx, renderer);
    test_plot_line_antialias(ctx, renderer);
    test_window_shadows(ctx, renderer);
    test_window_overflow(ctx, renderer);
    test_window_title_gradient(ctx, renderer);
    size_t before_release = w95_memory_used(ctx);
    w95_gl_delete_texture(renderer, image);
    w95_gl_destroy(renderer);
    CHECK(w95_memory_used(ctx) < before_release && w95_memory_used(ctx) >= base_memory);
    w95_destroy(ctx);
    glDeleteSamplers(1, &sampler);
    glDeleteTextures(2, textures);
    glDeleteVertexArrays(1, &vao);
    glDeleteBuffers(2, buffers);
    CHECK(glGetError() == GL_NO_ERROR);
}

/*========================================================================*/

int main(void){
    EGLDisplay display = eglGetPlatformDisplay(EGL_PLATFORM_SURFACELESS_MESA, EGL_DEFAULT_DISPLAY, NULL);
    CHECK(display != EGL_NO_DISPLAY && eglInitialize(display, NULL, NULL));
    CHECK(eglBindAPI(EGL_OPENGL_API));

    const EGLint format[] = {
        EGL_SURFACE_TYPE, EGL_PBUFFER_BIT, EGL_RENDERABLE_TYPE, EGL_OPENGL_BIT,
        EGL_RED_SIZE, 8, EGL_GREEN_SIZE, 8, EGL_BLUE_SIZE, 8, EGL_ALPHA_SIZE, 8, EGL_NONE
    };
    EGLConfig config;
    EGLint count = 0;
    CHECK(eglChooseConfig(display, format, &config, 1, &count) && count == 1);
    const EGLint size[] = {EGL_WIDTH, 64, EGL_HEIGHT, 64, EGL_NONE};
    EGLSurface surface = eglCreatePbufferSurface(display, config, size);
    CHECK(surface != EGL_NO_SURFACE);
    const EGLint version[] = {EGL_CONTEXT_MAJOR_VERSION, 3, EGL_CONTEXT_MINOR_VERSION, 3, EGL_CONTEXT_OPENGL_PROFILE_MASK, EGL_CONTEXT_OPENGL_CORE_PROFILE_BIT, EGL_NONE};
    EGLContext context = eglCreateContext(display, config, EGL_NO_CONTEXT, version);
    CHECK(context != EGL_NO_CONTEXT && eglMakeCurrent(display, surface, surface, context));

    test_render();
    printf("Framebuffer and OpenGL state checks passed on %s.\n", glGetString(GL_VERSION));
    eglMakeCurrent(display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
    eglDestroyContext(display, context);
    eglDestroySurface(display, surface);
    eglTerminate(display);

    return EXIT_SUCCESS;
}
