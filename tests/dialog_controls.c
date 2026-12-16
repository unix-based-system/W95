#include "../w95.h"
#include <assert.h>

static const s_w95_menu test_nested[] = {
    {.label = "&On", .command = 2, .flags = W95_MENU_CHECKED}
};

static const s_w95_menu test_commands[] = {
    {.label = "&Disabled", .command = 3, .flags = W95_MENU_DISABLED},
    {.flags = W95_MENU_SEPARATOR},
    {.label = "&Open", .command = 1},
    {.label = "&More", .children = test_nested, .count = 1}
};

/*========================================================================*/

static int test_context_frame(s_w95 *ctx, s_w95_input input, bool disabled){
    w95_begin_frame(ctx, 420, 270, &input);
    w95_set_disabled(ctx, disabled);
    int command = w95_context_menu(ctx, "actions", (s_w95_rect){12, 12, 400, 250}, test_commands, 4);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));

    return command;
}

/*========================================================================*/

static void test_context_commands(s_w95 *ctx){
    s_w95_input open = {.mx = 406, .my = 255, .pressed = {[W95_MOUSE_RIGHT] = true}};
    s_w95_input accept = {.key = {[W95_KEY_ENTER] = true}};
    s_w95_input first = {.key = {[W95_KEY_HOME] = true}};
    s_w95_input escape = {.key = {[W95_KEY_ESCAPE] = true}};

    assert(!test_context_frame(ctx, open, true));
    assert(!test_context_frame(ctx, first, false));
    assert(!test_context_frame(ctx, accept, false));
    assert(!test_context_frame(ctx, open, false));
    assert(!test_context_frame(ctx, first, false));
    assert(test_context_frame(ctx, accept, false) == 1);
    assert(!test_context_frame(ctx, accept, false));

    assert(!test_context_frame(ctx, open, false));
    assert(!test_context_frame(ctx, (s_w95_input){.key = {[W95_KEY_M] = true}}, false));
    assert(test_context_frame(ctx, accept, false) == 2);

    open.mx = 40;
    open.my = 40;
    assert(!test_context_frame(ctx, open, false));
    int row_y = open.my + 1 + 2 + w95_style(ctx)->row_h + w95_style(ctx)->spacing + 3 + w95_style(ctx)->row_h / 2;
    assert(!test_context_frame(ctx, (s_w95_input){.mx = 50, .my = row_y, .pressed = {true}, .down = {true}}, false));
    assert(test_context_frame(ctx, (s_w95_input){.mx = 50, .my = row_y, .released = {true}}, false) == 1);

    assert(!test_context_frame(ctx, open, false));
    assert(!test_context_frame(ctx, escape, false));
    assert(!test_context_frame(ctx, (s_w95_input){.key = {[W95_KEY_O] = true}}, false));
    assert(!test_context_frame(ctx, open, false));
    assert(!test_context_frame(ctx, (s_w95_input){.mx = 0, .my = 0, .pressed = {true}}, false));
    assert(!test_context_frame(ctx, (s_w95_input){.key = {[W95_KEY_O] = true}}, false));
}

/*========================================================================*/

static e_w95_dialog_result test_confirm_frame(s_w95 *ctx, bool *open, s_w95_input input){
    w95_begin_frame(ctx, 420, 270, &input);
    e_w95_dialog_result result = w95_confirm_box(ctx, "Confirm action", "Continue?", open);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));

    return result;
}

/*========================================================================*/

void test_dialog_controls(void){
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    test_context_commands(ctx);
    bool open = true;
    s_w95_input enter = {.key = {[W95_KEY_ENTER] = true}};

    assert(test_confirm_frame(ctx, &open, enter) == W95_DIALOG_NONE && open);
    assert(test_confirm_frame(ctx, &open, enter) == W95_DIALOG_YES && !open);
    assert(test_confirm_frame(ctx, &open, enter) == W95_DIALOG_NONE);

    open = true;
    assert(test_confirm_frame(ctx, &open, (s_w95_input){0}) == W95_DIALOG_NONE);
    assert(test_confirm_frame(ctx, &open, (s_w95_input){.key = {[W95_KEY_ESCAPE] = true}}) == W95_DIALOG_CANCEL && !open);

    open = true;
    assert(test_confirm_frame(ctx, &open, (s_w95_input){0}) == W95_DIALOG_NONE);
    s_w95_window_placement placement;
    assert(w95_window_get_placement(ctx, "Confirm action", &placement));
    int x = placement.bounds.x + placement.bounds.w / 2;
    int y = placement.bounds.y + placement.bounds.h - w95_style(ctx)->control_h / 2 - 9;
    assert(test_confirm_frame(ctx, &open, (s_w95_input){.mx = x, .my = y, .pressed = {true}, .down = {true}}) == W95_DIALOG_NONE);
    assert(test_confirm_frame(ctx, &open, (s_w95_input){.mx = x, .my = y, .released = {true}}) == W95_DIALOG_NO && !open);

    open = true;
    assert(test_confirm_frame(ctx, &open, (s_w95_input){0}) == W95_DIALOG_NONE);
    x = placement.bounds.x + placement.bounds.w - 6 - w95_style(ctx)->title_h / 2;
    y = placement.bounds.y + 3 + w95_style(ctx)->title_h / 2;
    assert(test_confirm_frame(ctx, &open, (s_w95_input){.mx = x, .my = y, .pressed = {true}, .down = {true}}) == W95_DIALOG_NONE);
    assert(test_confirm_frame(ctx, &open, (s_w95_input){.mx = x, .my = y, .released = {true}}) == W95_DIALOG_CANCEL && !open);
    open = true;
    const char *long_message = "Delete all older runs in this simulation? Run 11 and all its points will be kept.";

    for(int i = 0; i < 3; ++i){
        w95_begin_frame(ctx, 382, 270, NULL);
        assert(w95_confirm_box(ctx, "Confirm action", long_message, &open) == W95_DIALOG_NONE);
        w95_end_frame(ctx);
    }

    s_w95_window_placement wrapped;
    assert(w95_window_get_placement(ctx, "Confirm action", &wrapped));
    assert(wrapped.bounds.w == 382 && wrapped.bounds.h >= placement.bounds.h + W95_FONT_LINE);
    w95_destroy(ctx);
}
