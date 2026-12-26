#define W95_IMPLEMENTATION
#define W95_SOFTWARE
#include "../w95.h"
#include <assert.h>
#include <time.h>

/*========================================================================*/

static void pixels(s_w95 *ctx, s_w95_software *sw){
    uint8_t bytes[4 * 19] = {0};
    s_w95_framebuffer frame = {bytes, 4, 4, 19, W95_FRAME_BGRA};
    const uint8_t samples[] = {255, 0, 0, 255, 0, 255, 0, 255};
    s_w95_texture tex = w95_software_texture(sw, 2, 1, samples);
    assert(tex && !w95_software_texture(sw, -1, 1, samples));
    w95_begin_frame(ctx, 4, 4, NULL);
    w95_fill(ctx, (s_w95_rect){0, 0, 4, 4}, 0x0000ffffu);
    assert(w95_push_clip(ctx, (s_w95_rect){-1, 0, 4, 3}));
    assert(w95_push_clip(ctx, (s_w95_rect){1, 1, 4, 4}));
    w95_fill(ctx, (s_w95_rect){0, 0, 4, 4}, 0xff000080u);
    w95_pop_clip(ctx);
    w95_pop_clip(ctx);
    w95_picture_filtered(ctx, (s_w95_rect){0, 0, 4, 1}, tex, 0, 0, 1, 1, UINT32_MAX, true);
    assert(w95_surface_present(ctx, 13, (s_w95_rect){1, 3, 2, 1}, samples, false));
    w95_end_frame(ctx);
    s_w95_draw_data draw = w95_draw_data(ctx);
    assert(w95_software_render(sw, draw, frame, NULL, false));
    assert(bytes[0] == 0 && bytes[2] == 255 && bytes[5] == 63 && bytes[6] == 191);
    assert(bytes[19] == 255 && bytes[23] == 127 && bytes[25] == 128 && bytes[31] == 255);
    assert(bytes[63] == 255 && bytes[66] == 255);

    for(int y = 0; y < 4; ++y){
        assert(!bytes[19 * y + 16] && !bytes[19 * y + 17] && !bytes[19 * y + 18]);
    }

    frame.stride = 15;
    assert(!w95_software_render(sw, draw, frame, NULL, false));
    frame.stride = 19;
    w95_software_delete_texture(sw, tex);
    assert(!w95_software_render(sw, draw, frame, NULL, false));

    w95_begin_frame(ctx, 4, 4, NULL);
    const uint8_t changed[] = {0, 0, 0, 0, 0, 0, 255, 255};
    assert(w95_surface_update(ctx, 13, (s_w95_rect){1, 3, 2, 1}, changed, (s_w95_rect){1, 0, 1, 1}));
    w95_end_frame(ctx);
    assert(w95_software_render(sw, w95_draw_data(ctx), frame, NULL, true));
    assert(bytes[63] == 255 && bytes[65] == 255 && bytes[66] == 0);

    memset(bytes, 0, sizeof(bytes));
    s_w95_vertex v[] = {{.a = 128}, {.x = 4, .a = 128}, {.x = 4, .y = 4, .a = 128}, {.y = 4, .a = 128}};
    uint32_t indices[] = {2, 1, 0, 0, 2, 3};
    s_w95_command cmd = {.clip = {0, 0, 4, 4}, .count = 6};
    draw = (s_w95_draw_data){v, indices, &cmd, 4, 6, 1, 4, 4};
    assert(w95_software_render(sw, draw, frame, NULL, false));

    for(int i = 0; i < 16; ++i){
        assert(bytes[i / 4 * 19 + i % 4 * 4 + 3] == 128);
    }

    v[1].x = FLT_MAX;
    v[0].x = -FLT_MAX;
    assert(w95_software_render(sw, draw, frame, NULL, false));
    v[1].x = NAN;
    assert(!w95_software_render(sw, draw, frame, NULL, false));
    indices[0] = 100;
    assert(!w95_software_render(sw, draw, frame, NULL, false));
    cmd.first = SIZE_MAX;
    assert(!w95_software_render(sw, draw, frame, NULL, false));
    draw.index_count = SIZE_MAX;
    cmd.first = SIZE_MAX - 6;
    assert(!w95_software_render(sw, draw, frame, NULL, false));
}

/*========================================================================*/

static void cell(s_w95 *ctx, int row, int col, void *user){
    (void)user;
    char value[32];
    snprintf(value, sizeof(value), "%d", row + col);
    w95_label(ctx, value);
}

/*========================================================================*/

static void gallery(s_w95 *ctx, s_w95_nodes *nodes, int width, int height, bool inactive){
    static const double values[] = {2, 4, 8, 3, 6};
    s_w95_column columns[] = {{"Time", W95_COL_FIXED, 100, 0}, {"Sample", W95_COL_FIXED, 120, 0}};
    s_w95_table_state table = {0};
    s_w95_canvas canvas = w95_canvas_default();
    s_w95_input input = {.mx = 10, .my = 10, .unfocused = inactive};
    w95_begin_frame(ctx, width, height, &input);
    w95_fill(ctx, w95_clip_rect(ctx), w95_style(ctx)->face);
    assert(w95_layout_grid(ctx, 2));
    w95_focus_next(ctx);
    w95_button(ctx, "Measure");
    w95_set_disabled(ctx, true);
    w95_button(ctx, "Stop");
    w95_set_disabled(ctx, false);
    w95_table(ctx, "Samples", columns, 2, 100000, 20, W95_TABLE_HEADER, &table, cell, NULL);

    if(w95_plot_begin(ctx, "Signal", 0)){
        w95_plot_series(ctx, W95_LINE, (s_w95_series){.label = "X"}, w95_xy(NULL, values, 5), (s_w95_plot_options){0});
        w95_plot_end(ctx);
    }

    w95_node_editor(ctx, "Process", nodes);

    if(w95_canvas_begin(ctx, "Part", &canvas)){
        s_w95_shape shape = {.kind = W95_SHAPE_ELLIPSE, .a = {-60, -35}, .b = {60, 35}, .fill = w95_style(ctx)->accent};
        assert(w95_canvas_draw(ctx, &canvas, NULL, &shape, 1));
        w95_canvas_end(ctx, &canvas);
    }

    w95_end_frame(ctx);
    assert(!w95_error(ctx));
}

/*========================================================================*/

//<----- compact framebuffer references for each theme, at one and two pixels per logical pixel.
//<----- compare mean luminance in 16 tiles to tolerate small rasterization differences.
static void reference_pixels(s_w95_framebuffer frame, int theme, int scale){
    static const uint8_t expected[][16] = {
        {217, 230, 212, 220, 249, 253, 232, 248, 238, 245, 223, 235, 201, 233, 219, 211},
        {221, 234, 216, 223, 249, 253, 234, 249, 229, 244, 226, 236, 216, 233, 225, 219},
        {49, 42, 53, 49, 32, 33, 46, 35, 37, 35, 51, 44, 43, 33, 55, 60},
        {46, 40, 51, 47, 32, 32, 44, 35, 38, 34, 49, 43, 39, 33, 50, 54},
        {226, 236, 221, 227, 249, 253, 236, 249, 239, 246, 229, 238, 204, 233, 221, 214},
        {229, 239, 223, 229, 250, 253, 238, 249, 231, 245, 232, 240, 218, 233, 227, 221},
        {48, 36, 41, 40, 33, 30, 39, 35, 36, 32, 40, 38, 40, 32, 52, 58},
        {44, 35, 40, 39, 33, 30, 38, 35, 37, 32, 39, 37, 37, 32, 48, 53},
        {241, 249, 245, 245, 252, 254, 246, 249, 249, 253, 244, 248, 246, 253, 232, 225},
        {244, 250, 245, 246, 252, 254, 247, 250, 248, 253, 246, 248, 249, 253, 236, 230}
    };
    int index = 2 * theme + scale - 1;
    int width = frame.width / 4;
    int height = frame.height / 4;
    assert(index >= 0 && (size_t)index < sizeof(expected) / sizeof(expected[0]));

    for(int i = 0; i < 16; ++i){
        uint64_t sum = 0;

        for(int y = 0; y < height; ++y){
            const uint8_t *row = frame.pixels + frame.stride * (y + height * (i / 4)) + 4 * width * (i % 4);

            for(int x = 0; x < width; ++x){
                sum += row[4 * x] + 2u * row[4 * x + 1] + row[4 * x + 2];
            }
        }

        int mean = (int)(sum / (4 * width * height));
        assert(abs(mean - expected[index][i]) <= 2);
    }
}

/*========================================================================*/

static void visual(s_w95 *ctx, s_w95_software *sw, bool bench){
    s_w95_nodes *nodes = w95_nodes_create(NULL);
    assert(nodes && w95_nodes_set_node(nodes, (s_w95_node){.id = 1, .title = "Probe", .body = "Channel A", .x = 35, .y = 12}));
    uint8_t *pixels = calloc(2u * 720 * 520, 16u);
    assert(pixels);

    for(int theme = 0; theme < W95_THEME_CUSTOM; ++theme){
        assert(w95_theme_apply(ctx, theme));

        for(int scale = 1; scale <= 2; ++scale){
            int w = scale == 1 ? 640 : 720;
            int h = scale == 1 ? 480 : 520;
            size_t stride = (size_t)w * scale * 4u;
            size_t size = stride * h * scale;
            s_w95_framebuffer frame = {pixels, w * scale, h * scale, stride, W95_FRAME_RGBA};
            s_w95_framebuffer split = frame;
            split.pixels += size;
            assert(w95_set_pixel_scale(ctx, (float)scale));

            for(int i = 0; i < 4; ++i){
                gallery(ctx, nodes, w, h, scale == 2);
            }

            s_w95_draw_data draw = w95_draw_data(ctx);
            memset(pixels, 0, size * 2u);
            assert(draw.command_count > 8 && w95_software_render(sw, draw, frame, NULL, false));
            reference_pixels(frame, theme, scale);
            size_t memory = w95_memory_used(ctx);
            int cut = frame.width / 2 + 19;
            assert(w95_software_render(sw, draw, split, &(s_w95_rect){cut, 0, frame.width - cut, frame.height}, false));
            assert(!split.pixels[3]);
            assert(w95_software_render(sw, draw, split, &(s_w95_rect){0, 0, cut, frame.height}, false));
            assert(!memcmp(pixels, split.pixels, size));
            assert(memory == w95_memory_used(ctx));

            if(bench && theme == W95_THEME_MODERN_LIGHT){
                int rounds = 25;
                clock_t start = clock();

                for(int i = 0; i < rounds; ++i){
                    assert(w95_software_render(sw, draw, frame, NULL, false));
                }

                double elapsed = (double)(clock() - start) / CLOCKS_PER_SEC;
                printf("software %dx%d, %zu triangles, %.3f ms CPU/frame, %zu extra bytes\n", frame.width, frame.height, draw.index_count / 3u, elapsed * 1000 / rounds, w95_memory_used(ctx) - memory);
            }
        }
    }

    free(pixels);
    w95_nodes_destroy(nodes);
}

/*========================================================================*/

int main(int argc, char **argv){
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    size_t before = w95_memory_used(ctx);
    s_w95_software *sw = w95_software_create(ctx);
    assert(sw && !w95_software_create(ctx));
    w95_surface_renderer(ctx, NULL, NULL);
    w95_software_destroy(sw);
    assert(!w95_stock_icon(ctx, W95_ICON_SAVE, 16, 1).texture);
    assert(before == w95_memory_used(ctx));
    sw = w95_software_create(ctx);
    assert(sw);
    pixels(ctx, sw);
    visual(ctx, sw, argc > 1 && !strcmp(argv[1], "--bench"));
    w95_software_destroy(sw);
    w95_destroy(ctx);
    puts("software rendering passed");

    return 0;
}
