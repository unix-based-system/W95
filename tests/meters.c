#include "../w95.h"
#include "layout_fixture.h"
#include <assert.h>
#include <float.h>
#include <math.h>

/*========================================================================*/

static bool range_frame(s_w95 *ctx, float *low, float *high, float minimum, float maximum, s_w95_input input, bool disabled){
    w95_begin_frame(ctx, 200, 80, &input);
    test_layout_fixture(ctx, (s_w95_rect){5, 5, 111, 24});
    w95_set_disabled(ctx, disabled);
    bool changed = w95_range_slider(ctx, "range", low, high, minimum, maximum);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));

    return changed;
}

/*========================================================================*/

static void test_range_slider(s_w95 *ctx){
    float low = -25, high = 25;
    s_w95_input press = {.mx = 35, .my = 15, .down = {true}, .pressed = {true}};
    s_w95_input drag = {.mx = 160, .my = 15, .down = {true}};
    assert(!range_frame(ctx, &low, &high, -50, 50, press, false));
    assert(range_frame(ctx, &low, &high, -50, 50, drag, false));
    assert(low == 25 && high == 25);
    range_frame(ctx, &low, &high, -50, 50, (s_w95_input){.mx = 160, .my = 15, .released = {true}}, false);

    s_w95_input tab = {.key = {[W95_KEY_TAB] = true}};
    s_w95_input end = {.key = {[W95_KEY_END] = true}};
    s_w95_input home = {.key = {[W95_KEY_HOME] = true}};
    range_frame(ctx, &low, &high, -50, 50, tab, false);
    assert(range_frame(ctx, &low, &high, -50, 50, end, false));
    assert(low == 25 && high == 50);
    assert(range_frame(ctx, &low, &high, -50, 50, (s_w95_input){.key = {[W95_KEY_LEFT] = true}}, false));
    assert(high == 49);
    assert(range_frame(ctx, &low, &high, -50, 50, home, false));
    assert(high == low);
    assert(!range_frame(ctx, &low, &high, -50, 50, end, true));

    low = 90;
    high = -75;
    assert(!range_frame(ctx, &low, &high, 0, 0, (s_w95_input){0}, false));
    assert(low == 90 && high == -75);
    assert(range_frame(ctx, &low, &high, -50, 50, (s_w95_input){0}, false));
    assert(low == -50 && high == 50);
    low = NAN;
    high = NAN;
    assert(range_frame(ctx, &low, &high, -FLT_MAX, FLT_MAX, (s_w95_input){0}, false));
    assert(low == -FLT_MAX && high == FLT_MAX);
}

/*========================================================================*/

//<----- sample the indexed, flat-colored triangles in painter's order at the center of a pixel.
static s_w95_color meter_pixel(s_w95_draw_data draw, int x, int y){
    s_w95_color color = 0;

    for(size_t i = 0; i < draw.command_count; ++i){
        const s_w95_command *cmd = &draw.commands[i];

        if(!w95_contains(cmd->clip, x, y)){
            continue;
        }

        for(size_t j = cmd->first; j < cmd->first + cmd->count; j += 3){
            float cross[3];

            for(int edge = 0; edge < 3; ++edge){
                const s_w95_vertex *a = &draw.vertices[draw.indices[j + edge]];
                const s_w95_vertex *b = &draw.vertices[draw.indices[j + (edge + 1) % 3]];
                cross[edge] = (b->x - a->x) * (y + 0.5f - a->y) - (b->y - a->y) * (x + 0.5f - a->x);
            }

            if((cross[0] >= 0 && cross[1] >= 0 && cross[2] >= 0) || (cross[0] <= 0 && cross[1] <= 0 && cross[2] <= 0)){
                const s_w95_vertex *v = &draw.vertices[draw.indices[j]];
                color = W95_RGBA(v->r, v->g, v->b, v->a);
            }
        }
    }

    return color;
}

/*========================================================================*/

static void test_level_meter(s_w95 *ctx){
    float peak = 0.9f;
    const int offsets[] = {40, 60, 80, 89, 95};
    const s_w95_style *style = w95_style(ctx);

    for(int vertical = 0; vertical <= 1; ++vertical){
        for(int marker = 0; marker <= 1; ++marker){
            w95_begin_frame(ctx, 140, 140, NULL);
            test_layout_fixture(ctx, (s_w95_rect){10, 10, vertical ? 24 : 104, vertical ? 104 : 24});
            w95_level_meter(ctx, 0.85f, 0.5f, 0.75f, marker ? &peak : NULL, vertical != 0);
            w95_end_frame(ctx);
            assert(!w95_error(ctx));
            const s_w95_color expected[] = {0x21ce48ffu, 0xffda28ffu, 0xe43935ffu, marker ? style->highlight : style->dark, style->dark};

            for(size_t i = 0; i < sizeof(offsets) / sizeof(offsets[0]); ++i){
                int x = vertical ? 21 : 12 + offsets[i];
                int y = vertical ? 111 - offsets[i] : 21;
                assert(meter_pixel(w95_draw_data(ctx), x, y) == expected[i]);
            }
        }
    }
}

/*========================================================================*/

void test_meters(void){
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    test_range_slider(ctx);
    test_level_meter(ctx);
    w95_destroy(ctx);
}
