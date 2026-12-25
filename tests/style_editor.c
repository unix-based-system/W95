#define W95_IMPLEMENTATION
#include "../w95.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

/*========================================================================*/

//<----- use the same fixed-height control rows as desktop explorer.
static bool demo_row_begin(s_w95 *ctx, const char *label){
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING, .y = {.preferred = w95_control_height(ctx), .policy = W95_SIZE_FIXED}});

    if(!w95_panel_begin(ctx, label, 0)){
        return false;
    }

    w95_layout_box(ctx, W95_LAYOUT_HBOX);

    return true;
}

#include "../demos/demo_style.h"

typedef struct{
    s_w95 *ctx;
    float scale;
    double time;
    const char *paste;
    char clipboard[32768];
} s_editor_test;

/*========================================================================*/

static const char *editor_paste(void *user){
    s_editor_test *test = user;

    return test->paste;
}

/*========================================================================*/

static void editor_copy(void *user, const char *text){
    s_editor_test *test = user;
    snprintf(test->clipboard, sizeof(test->clipboard), "%s", text);
}

/*========================================================================*/

static void editor_frame(s_editor_test *test, s_w95_input input){
    test->time += 1.0 / 60;
    input.time = test->time;
    w95_begin_frame(test->ctx, 920, 500, &input);
    demo_style(test->ctx, &test->scale);
    w95_end_frame(test->ctx);
    assert(!w95_error(test->ctx));
}

/*========================================================================*/

static void editor_settle(s_editor_test *test){
    for(int i = 0; i < 6; ++i){
        editor_frame(test, (s_w95_input){0});
    }
}

/*========================================================================*/

static void editor_click(s_editor_test *test, int x, int y){
    editor_frame(test, (s_w95_input){.mx = x, .my = y, .pressed = {true}, .down = {true}});
    editor_frame(test, (s_w95_input){.mx = x, .my = y, .released = {true}});
    editor_settle(test);
}

/*========================================================================*/

static void editor_replace(s_editor_test *test, const char *text){
    test->paste = text;
    editor_click(test, 50, 260);
    editor_frame(test, (s_w95_input){.ctrl = true, .key = {[W95_KEY_A] = true}});
    editor_frame(test, (s_w95_input){.ctrl = true, .key = {[W95_KEY_V] = true}});
    editor_click(test, 440, 145);
}

/*========================================================================*/

int main(void){
    s_w95 *ctx = w95_create_themed(NULL, W95_THEME_MODERN_DARK);
    s_editor_test test = {.ctx = ctx, .scale = 1};
    assert(ctx);
    w95_set_platform(ctx, (s_w95_platform){&test, editor_paste, editor_copy});
    editor_settle(&test);
    s_w95_color face = w95_style(ctx)->face;

    //<----- replay toolbar and color picker interactions at 920 by 500 logical pixels.
    editor_click(&test, 576, 16);
    assert(w95_theme_current(ctx) == W95_THEME_CUSTOM);
    editor_click(&test, 722, 16);
    assert(w95_theme_current(ctx) == W95_THEME_MODERN_DARK);
    editor_click(&test, 778, 16);
    assert(w95_theme_current(ctx) == W95_THEME_CUSTOM);
    editor_click(&test, 722, 16);
    editor_click(&test, 225, 214);
    editor_click(&test, 193, 248);
    assert(w95_style(ctx)->face == 0x000000ffu);
    editor_click(&test, 202, 341);
    editor_click(&test, 722, 16);
    assert(w95_style(ctx)->face == face);
    editor_click(&test, 778, 16);
    assert(w95_style(ctx)->face == 0x000000ffu);
    editor_click(&test, 385, 112);
    assert(w95_style(ctx)->face == face);

    //<----- export through the text field, then replace the selection with two clipboard samples.
    editor_click(&test, 140, 44);
    editor_click(&test, 50, 144);
    editor_click(&test, 50, 260);
    editor_frame(&test, (s_w95_input){.ctrl = true, .key = {[W95_KEY_A] = true}});
    editor_frame(&test, (s_w95_input){.ctrl = true, .key = {[W95_KEY_C] = true}});
    s_w95_theme_file exported;
    assert(w95_theme_import(ctx, test.clipboard, strlen(test.clipboard), &exported, NULL, 0));
    assert(exported.style.face == face);
    editor_replace(&test, "[theme]\nversion=1\nbase=Modern Dark\nname=Trial\n[Colors]\nface=#123456\n");
    assert(w95_style(ctx)->face == 0x123456ffu);
    editor_replace(&test, "[theme]\nversion=1\n[Colors]\nface=#bad\n");
    assert(w95_style(ctx)->face == 0x123456ffu);
    editor_click(&test, 722, 16);
    assert(w95_style(ctx)->face == face);
    editor_click(&test, 778, 16);
    assert(w95_style(ctx)->face == 0x123456ffu);

    //<----- registry growth crosses several capacities. stable frames reuse the last name array.
    for(int i = 0; i < 40; ++i){
        assert(w95_theme_add(ctx, "Measurement", NULL, w95_style(ctx)) >= W95_THEME_CUSTOM);
        editor_frame(&test, (s_w95_input){0});
    }

    editor_settle(&test);
    size_t before = w95_memory_used(ctx);
    editor_settle(&test);
    assert(w95_memory_used(ctx) == before);
    w95_destroy(ctx);
    puts("Style editor interaction passed.");

    return 0;
}
