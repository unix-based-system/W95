#include "../w95.h"
#include "layout_fixture.h"
#include <assert.h>

typedef struct{
    int width;
    int command;
    int folder;
    double time;
    bool disabled;
} s_command_test;

/*========================================================================*/

static void commands_frame(s_w95 *ctx, s_command_test *t, s_w95_input input){
    static const s_w95_menu create[] = {
        {.label = "Report", .command = 3}, {.label = "Folder", .command = 4}
    };
    static const s_w95_tool tools[] = {
        {.action = {.label = "New", .command = 1, .children = create, .count = 2}},
        {.action = {.flags = W95_MENU_SEPARATOR}},
        {.action = {.label = "Pin", .command = 2, .flags = W95_MENU_CHECKED}},
        {.action = {.label = "Print", .command = 5, .flags = W95_MENU_DISABLED}},
        {.action = {.label = "Project", .command = 6}, .caption = "R&D##first"},
        {.action = {.label = "Project", .command = 7}, .caption = "R&D##second"}
    };
    static const char *const names[] = {"One", "Two", "Three"};
    static const int ids[] = {7, 11, 42};
    static const s_w95_breadcrumb path[] = {
        {.label = "Root", .directory = 0},
        {.label = "Work", .directory = 3},
        {.label = "Two", .directory = 11, .siblings = names, .sibling_ids = ids, .sibling_count = 3}
    };
    input.time = t->time += 0.5;
    w95_begin_frame(ctx, 420, 260, &input);
    w95_set_disabled(ctx, t->disabled);
    test_layout_fixture(ctx, (s_w95_rect){10, 10, t->width, 32});
    t->command = w95_toolbar(ctx, "Actions", tools, 6);
    test_layout_fixture(ctx, (s_w95_rect){10, 75, t->width, 24});
    t->folder = w95_breadcrumb_bar(ctx, "Path", path, 3);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));
}

/*========================================================================*/

static void commands_click(s_w95 *ctx, s_command_test *t, int x, int y){
    commands_frame(ctx, t, (s_w95_input){.mx = x, .my = y, .pressed = {true}, .down = {true}});
    commands_frame(ctx, t, (s_w95_input){.mx = x, .my = y, .released = {true}});
}

/*========================================================================*/

static void commands_key(s_w95 *ctx, s_command_test *t, e_w95_key key){
    s_w95_input in = {0};
    in.key[key] = true;
    commands_frame(ctx, t, in);
}

/*========================================================================*/

void test_commands(void){
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    s_command_test t = {.width = 400};
    commands_frame(ctx, &t, (s_w95_input){0});
    assert(!t.command && t.folder == -1);
    commands_click(ctx, &t, 24, 24);
    assert(t.command == 1);
    commands_key(ctx, &t, W95_KEY_DOWN);
    commands_key(ctx, &t, W95_KEY_END);
    commands_key(ctx, &t, W95_KEY_ENTER);
    assert(t.command == 4);

    const s_w95_style *style = w95_style(ctx);
    int pad = 2 * style->padding;
    int new_width = w95_text_width(ctx, "New") + pad + 6 + style->scrollbar;
    int pin_x = 13 + new_width + 7;
    int print_x = pin_x + w95_text_width(ctx, "Pin") + pad + 6;
    commands_click(ctx, &t, pin_x + 5, 24);
    assert(t.command == 2);
    commands_click(ctx, &t, print_x + 5, 24);
    assert(!t.command);
    commands_click(ctx, &t, 18, 87);
    assert(t.folder == 0);
    int arrow_x = 12 + w95_text_width(ctx, "Root") + w95_text_width(ctx, "Work") + w95_text_width(ctx, "Two") + 3 * (pad + style->scrollbar) - 6;
    commands_click(ctx, &t, arrow_x, 87);
    commands_key(ctx, &t, W95_KEY_DOWN);
    commands_key(ctx, &t, W95_KEY_ENTER);
    assert(t.folder == 42);

    t.width = 44;
    commands_click(ctx, &t, 40, 24);
    commands_key(ctx, &t, W95_KEY_HOME);
    commands_key(ctx, &t, W95_KEY_RIGHT);
    commands_key(ctx, &t, W95_KEY_ENTER);
    assert(t.command == 1);
    commands_click(ctx, &t, 40, 24);
    commands_key(ctx, &t, W95_KEY_D);
    assert(!t.command);
    commands_key(ctx, &t, W95_KEY_END);
    commands_key(ctx, &t, W95_KEY_ENTER);
    assert(t.command == 7);
    commands_click(ctx, &t, 19, 87);
    commands_key(ctx, &t, W95_KEY_END);
    commands_key(ctx, &t, W95_KEY_ENTER);
    assert(t.folder == 3);

    t.disabled = true;
    commands_click(ctx, &t, 40, 24);
    commands_key(ctx, &t, W95_KEY_ENTER);
    assert(!t.command);
    commands_click(ctx, &t, 19, 87);
    commands_key(ctx, &t, W95_KEY_ENTER);
    assert(t.folder == -1);
    w95_destroy(ctx);
}
