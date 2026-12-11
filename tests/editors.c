#include "../w95.h"
#include "layout_fixture.h"
#include <assert.h>
#include <string.h>

typedef struct{
    char text[16];
    int index;
    int command;
    bool free_text;
    bool disabled;
    s_w95_date date;
    double time;
} s_editor_test;

/*========================================================================*/

static void editor_frame(s_w95 *ctx, s_editor_test *t, s_w95_input input){
    static const char *const files[] = {"Calendar", "Calculator", "Résumé", "Readme-longer-than-buffer", "Clock"};
    static const s_w95_menu menu[] = {{.label = "&Another", .command = 2}, {.label = "&Third", .command = 3}};
    const s_w95_date lo = {2024, 2, 28}, hi = {2024, 3, 5};
    input.time = t->time += 0.21;
    w95_begin_frame(ctx, 420, 400, &input);
    w95_set_disabled(ctx, t->disabled);
    test_layout_fixture(ctx, (s_w95_rect){12, 12, 180, 24});
    w95_edit_combo(ctx, "choice", t->text, sizeof(t->text), files, 5, &t->index, t->free_text);
    test_layout_fixture(ctx, (s_w95_rect){220, 12, 160, 24});
    int command = w95_split_button(ctx, "Open", 1, menu, 2);

    if(command){
        t->command = command;
    }

    test_layout_fixture(ctx, (s_w95_rect){12, 250, 180, 24});
    w95_date_picker(ctx, "date", &t->date, &lo, &hi, NULL);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));
}

/*========================================================================*/

static void editor_key(s_w95 *ctx, s_editor_test *t, e_w95_key key){
    s_w95_input in = {0};
    in.key[key] = true;
    editor_frame(ctx, t, in);
}

/*========================================================================*/

static void editor_click(s_w95 *ctx, s_editor_test *t, int x, int y){
    editor_frame(ctx, t, (s_w95_input){.mx = x, .my = y, .down = {true}, .pressed = {true}});
    editor_frame(ctx, t, (s_w95_input){.mx = x, .my = y, .released = {true}});
}

/*========================================================================*/

void test_editors(void){
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    s_editor_test t = {.text = "Test", .index = -1, .free_text = true, .date = {2024, 2, 28}};
    editor_frame(ctx, &t, (s_w95_input){0});
    assert(!strcmp(t.text, "Test"));
    editor_click(ctx, &t, 42, 24);
    editor_frame(ctx, &t, (s_w95_input){.ctrl = true, .key = {[W95_KEY_A] = true}});
    editor_frame(ctx, &t, (s_w95_input){.text = "ca"});
    editor_frame(ctx, &t, (s_w95_input){.text = "l"});
    assert(!strcmp(t.text, "cal") && t.index == -1);
    editor_key(ctx, &t, W95_KEY_DOWN);
    editor_key(ctx, &t, W95_KEY_ENTER);
    assert(!strcmp(t.text, "Calendar") && t.index == 0);
    t.free_text = false;
    editor_frame(ctx, &t, (s_w95_input){.ctrl = true, .key = {[W95_KEY_A] = true}});
    editor_frame(ctx, &t, (s_w95_input){.text = "R"});
    assert(!strcmp(t.text, "Calendar") && t.index == 0);
    editor_key(ctx, &t, W95_KEY_ESCAPE);
    assert(!strcmp(t.text, "Calendar") && t.index == 0);
    editor_frame(ctx, &t, (s_w95_input){.ctrl = true, .key = {[W95_KEY_A] = true}});
    editor_frame(ctx, &t, (s_w95_input){.text = "r"});
    editor_key(ctx, &t, W95_KEY_END);
    editor_key(ctx, &t, W95_KEY_ENTER);
    assert(t.index == 2 && !strcmp(t.text, "Résumé"));
    editor_click(ctx, &t, 184, 22);
    editor_click(ctx, &t, 52, 36 + 1 + 3 * 18 + 8);
    assert(!strcmp(t.text, "Clock") && t.index == 4);
    editor_click(ctx, &t, 235, 24);
    assert(t.command == 1);
    editor_key(ctx, &t, W95_KEY_DOWN);
    editor_key(ctx, &t, W95_KEY_END);
    editor_key(ctx, &t, W95_KEY_ENTER);
    assert(t.command == 3);
    editor_click(ctx, &t, 373, 24);
    editor_click(ctx, &t, 268, 46);
    assert(t.command == 2);
    editor_click(ctx, &t, 45, 261);
    editor_click(ctx, &t, 55, 220);
    assert(t.date.month == 2 && t.date.day == 28);
    editor_click(ctx, &t, 125, 220);
    assert(t.date.month == 2 && t.date.day == 29);
    editor_click(ctx, &t, 45, 261);
    editor_key(ctx, &t, W95_KEY_RIGHT);
    editor_key(ctx, &t, W95_KEY_ESCAPE);
    assert(t.date.month == 2 && t.date.day == 29);
    editor_click(ctx, &t, 45, 261);
    editor_key(ctx, &t, W95_KEY_RIGHT);
    editor_key(ctx, &t, W95_KEY_ENTER);
    assert(t.date.month == 3 && t.date.day == 1);
    editor_click(ctx, &t, 45, 261);
    editor_key(ctx, &t, W95_KEY_PAGE_DOWN);
    editor_key(ctx, &t, W95_KEY_ENTER);
    assert(t.date.month == 3 && t.date.day == 5);
    t.disabled = true;
    editor_click(ctx, &t, 45, 261);
    editor_key(ctx, &t, W95_KEY_LEFT);
    editor_key(ctx, &t, W95_KEY_ENTER);
    assert(t.date.month == 3 && t.date.day == 5);
    w95_destroy(ctx);
}
