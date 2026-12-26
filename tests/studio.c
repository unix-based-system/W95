#define W95_IMPLEMENTATION
#include "../w95.h"
#include "layout_fixture.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

/*========================================================================*/

static void test_transitions(s_w95 *ctx){
    s_w95_transition t = {0};
    w95_begin_frame(ctx, 600, 460, &(s_w95_input){.time = 1});
    assert(w95_transition(ctx, &t, 0, 2, W95_EASE_IN) == 0 && !t.running);
    assert(w95_transition(ctx, &t, 8, 2, W95_EASE_IN) == 0 && t.running);
    w95_end_frame(ctx);
    w95_begin_frame(ctx, 600, 460, &(s_w95_input){.time = 2});
    assert(w95_transition(ctx, &t, 4, 1, W95_EASE_LINEAR) == 2 && t.running);
    w95_end_frame(ctx);
    w95_begin_frame(ctx, 600, 460, &(s_w95_input){.time = 2.5});
    assert(w95_transition(ctx, &t, 4, 1, W95_EASE_LINEAR) == 3 && t.running);
    assert(w95_push_int(ctx, W95_STYLE_REDUCE_MOTION, 1));
    assert(w95_transition(ctx, &t, 4, 1, W95_EASE_LINEAR) == 4 && !t.running);
    assert(w95_style_pop(ctx));
    assert(w95_transition_color(0, UINT32_MAX, .5) == 0x7f7f7f7fu);
    w95_end_frame(ctx);
}

/*========================================================================*/

static bool validate_step(int at, void *user){
    assert(at == 0 || at == 2);

    return *(const bool *)user;
}

/*========================================================================*/

static void test_wizard(s_w95 *ctx){
    const s_w95_wizard_step steps[] = {
        {.title = "Device", .validate = validate_step},
        {.title = "Hidden", .hidden = true},
        {.title = "Setup", .optional = true, .validate = validate_step},
        {.title = "Review"}
    };
    bool valid = false;
    int at = 1;
    assert(w95_wizard_move(steps, 4, &at, W95_WIZARD_NEXT, &valid) == W95_WIZARD_INVALID && at == 0);
    assert(w95_wizard_move(steps, 4, &at, W95_WIZARD_SKIP, &valid) == W95_WIZARD_INVALID);
    valid = true;
    assert(w95_wizard_move(steps, 4, &at, W95_WIZARD_NEXT, &valid) == W95_WIZARD_NEXT && at == 2);
    assert(w95_wizard_move(steps, 4, &at, W95_WIZARD_BACK, &valid) == W95_WIZARD_BACK && at == 0);
    assert(w95_wizard_move(steps, 4, &at, W95_WIZARD_NEXT, &valid) == W95_WIZARD_NEXT && at == 2);
    valid = false;
    assert(w95_wizard_move(steps, 4, &at, W95_WIZARD_SKIP, &valid) == W95_WIZARD_SKIP && at == 3);
    assert(w95_wizard_move(steps, 4, &at, W95_WIZARD_NEXT, &valid) == W95_WIZARD_FINISH);
    assert(w95_wizard_move(steps, 4, &at, W95_WIZARD_CANCEL, &valid) == W95_WIZARD_CANCEL);

    for(int i = 0; i < 3; ++i){
        w95_begin_frame(ctx, 640, 480, NULL);
        assert(w95_wizard(ctx, "Device", steps, 4, &at, &valid) == W95_WIZARD_IDLE);
        w95_end_frame(ctx);
        assert(!w95_error(ctx));
    }
}

/*========================================================================*/

static void test_modern(s_w95 *ctx){
    int selected = 0;
    int current = 0;
    int notice = -1;
    s_w95_notice messages[] = {{"One", 2, false}, {"Two", 0, true}};
    const char *names[] = {"One", "Two"};
    s_w95_check_item items[] = {{.label = "Blue"}, {.label = "Green"}};

    for(int theme = 0; theme < W95_THEME_CUSTOM; ++theme){
        assert(w95_theme_apply(ctx, theme));

        for(int frame = 0; frame < 4; ++frame){
            w95_begin_frame(ctx, 640, 480, &(s_w95_input){.time = frame});
            assert(w95_push_clip(ctx, (s_w95_rect){0, 0, 500, 300}));
            w95_segments(ctx, "switch", names, 2, &selected, false);
            w95_metric_card(ctx, "Pulse", "2 Hz", "Measured");
            w95_skeleton(ctx, .5f);
            w95_multi_combo(ctx, "Filters", items, 2, &current);
            w95_notification_center(ctx, "Notifications", messages, 2, &notice);
            w95_pop_clip(ctx);
            assert(w95_toasts(ctx, messages, 2, 1) == (frame < 2));
            w95_end_frame(ctx);
            assert(!w95_error(ctx));
            assert(w95_draw_data(ctx).vertex_count);
        }
    }

    assert(w95_theme_apply(ctx, W95_THEME_CLASSIC));
}

/*========================================================================*/

int main(void){
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    test_transitions(ctx);
    test_wizard(ctx);
    test_modern(ctx);
    w95_destroy(ctx);
    puts("studio tests passed");

    return 0;
}
