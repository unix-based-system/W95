#include "../w95.h"
#include "layout_fixture.h"
#include <assert.h>
#include <limits.h>
#include <math.h>

typedef struct{
    int number;
    int integer_changes;
    int real_changes;
    int color_changes;
    float real;
    s_w95_color color;
    bool disabled;
    bool alpha;
    double time;
} s_value_test;

/*========================================================================*/

static void value_frame(s_w95 *ctx, s_value_test *sample, s_w95_input input){
    sample->time += 0.5;
    input.time = sample->time;
    w95_begin_frame(ctx, 360, 280, &input);
    w95_set_disabled(ctx, sample->disabled);
    test_layout_fixture(ctx, (s_w95_rect){8, 8, 132, 24});
    sample->integer_changes += w95_stepper_int(ctx, "count", &sample->number, INT_MIN, INT_MAX, 3);
    test_layout_fixture(ctx, (s_w95_rect){8, 40, 132, 24});
    sample->real_changes += w95_stepper_float(ctx, "scale", &sample->real, -1.0f, 1.0f, 0.25f);
    test_layout_fixture(ctx, (s_w95_rect){8, 72, 132, 24});
    sample->color_changes += w95_color_picker(ctx, "ink", &sample->color, sample->alpha);
    w95_set_disabled(ctx, false);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));
}

/*========================================================================*/

static void value_click(s_w95 *ctx, s_value_test *sample, int x, int y){
    value_frame(ctx, sample, (s_w95_input){.mx = x, .my = y, .down = {true}, .pressed = {true}});
    value_frame(ctx, sample, (s_w95_input){.mx = x, .my = y, .released = {true}});
}

/*========================================================================*/

void test_value_controls(void){
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    s_value_test sample = {.number = INT_MAX - 1, .color = 0x18263480u};
    value_frame(ctx, &sample, (s_w95_input){0});
    assert(sample.integer_changes == 0);

    value_click(ctx, &sample, 132, 13);
    assert(sample.number == INT_MAX && sample.integer_changes == 1);
    value_frame(ctx, &sample, (s_w95_input){.key = {[W95_KEY_DOWN] = true}});
    assert(sample.number == INT_MAX - 3 && sample.integer_changes == 2);
    sample.number = INT_MIN + 1;
    value_click(ctx, &sample, 132, 26);
    assert(sample.number == INT_MIN);

    value_click(ctx, &sample, 132, 45);
    assert(sample.real == 0.25f && sample.real_changes == 1);
    value_frame(ctx, &sample, (s_w95_input){.ctrl = true, .key = {[W95_KEY_A] = true}});
    value_frame(ctx, &sample, (s_w95_input){.text = "-0.5"});
    assert(sample.real == -0.5f);
    value_frame(ctx, &sample, (s_w95_input){.key = {[W95_KEY_UP] = true}});
    assert(sample.real == -0.25f);
    sample.real = NAN;
    value_frame(ctx, &sample, (s_w95_input){0});
    assert(sample.real == -1.0f);

    sample.disabled = true;
    value_click(ctx, &sample, 132, 45);
    assert(sample.real == -1.0f);
    sample.disabled = false;
    value_click(ctx, &sample, 80, 84);
    value_click(ctx, &sample, 55, 110);
    assert(sample.color == 0xffffff80u && sample.color_changes == 1);

    value_frame(ctx, &sample, (s_w95_input){.key = {[W95_KEY_ESCAPE] = true}});
    value_click(ctx, &sample, 22, 110);
    assert(sample.color == 0xffffff80u);
    sample.alpha = true;
    value_click(ctx, &sample, 80, 84);
    value_click(ctx, &sample, 245, 161);
    assert(sample.color == 0xffffff81u && sample.color_changes == 2);
    value_click(ctx, &sample, 321, 240);
    value_click(ctx, &sample, 245, 161);
    assert(sample.color == 0xffffff81u);
    w95_destroy(ctx);
}
