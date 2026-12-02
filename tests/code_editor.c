#include "../w95.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

typedef struct{
    int calls;
    int fail;
    int live;
} s_code_alloc_test;

/*========================================================================*/

static void *code_alloc_test(void *user, size_t size){
    s_code_alloc_test *test = user;

    if(++test->calls == test->fail){
        return NULL;
    }

    void *result = malloc(size);
    test->live += result != NULL;

    return result;
}

/*========================================================================*/

static void code_free_test(void *user, void *ptr){
    s_code_alloc_test *test = user;
    assert(ptr && test->live > 0);
    --test->live;
    free(ptr);
}

/*========================================================================*/

static bool code_test_frame(s_w95 *ctx, s_w95_code *code, const s_w95_code_options *opt, s_w95_input input){
    w95_begin_frame(ctx, 360, 240, &input);
    w95_next_rect(ctx, (s_w95_rect){10, 10, 320, 170});
    bool changed = w95_code_editor(ctx, "Source", code, opt, 170);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));

    return changed;
}

/*========================================================================*/

static size_t code_count_token(const char *text, size_t bytes, unsigned *state, e_w95_code_token *token, void *user){
    int *calls = user;
    ++*calls;

    return w95_code_c_token(text, bytes, state, token, NULL);
}

/*========================================================================*/

static const char *code_clip_get(void *user){
    return user;
}

/*========================================================================*/

static void code_clip_set(void *user, const char *text){
    assert(strlen(text) < 64);
    strcpy(user, text);
}

/*========================================================================*/

static void code_test_model(void){
    assert(!w95_code_create("\xc0\xaf", NULL));
    s_w95_code *doc = w95_code_create("é\r\nRed redder RED\rred", NULL);
    assert(doc && w95_code_lines(doc) == 3 && !strcmp(w95_code_text(doc), "é\nRed redder RED\nred"));
    assert(!w95_code_select(doc, 1, 0) && !w95_code_select(doc, 0, SIZE_MAX));
    assert(w95_code_select(doc, 0, 0) && w95_code_find(doc, "red", false, true));
    size_t anchor, caret;
    w95_code_selection(doc, &anchor, &caret);
    assert(anchor == 3 && caret == 6);
    assert(w95_code_replace(doc, "α\nβ"));
    assert(w95_code_lines(doc) == 4 && !strcmp(w95_code_text(doc), "é\nα\nβ redder RED\nred"));
    assert(w95_code_undo(doc) && w95_code_lines(doc) == 3);
    w95_code_selection(doc, &anchor, &caret);
    assert(anchor == 3 && caret == 6);
    assert(w95_code_redo(doc) && w95_code_find(doc, "red", true, true));
    assert(w95_code_replace(doc, "done") && w95_code_undo(doc) && w95_code_undo(doc));
    assert(w95_code_replace_all(doc, "red", "red red", false, true) == 3);
    assert(!strcmp(w95_code_text(doc), "é\nred red redder red red\nred red"));
    assert(!w95_code_redo(doc) && w95_code_undo(doc));
    assert(!strcmp(w95_code_text(doc), "é\nRed redder RED\nred"));
    assert(!w95_code_find(doc, "", false, false) && !w95_code_replace(doc, "\xe0\xa0"));
    assert(w95_code_replace_all(doc, "red", "", false, true) == 3);
    assert(w95_code_mark(doc, 1, W95_CODE_BOOKMARK | W95_CODE_ERROR, W95_COLOR_RED));
    s_w95_color color;
    assert(w95_code_markers(doc, 1, &color) == (W95_CODE_BOOKMARK | W95_CODE_ERROR) && color == W95_COLOR_RED);
    assert(!w95_code_mark(doc, 3, 0, 0) && !w95_code_mark(doc, 0, 0x80u, 0));
    assert(w95_code_fold(doc, 0, 2, true) && w95_code_fold(doc, 0, 2, false));
    assert(!w95_code_fold(doc, -1, 1, true) && !w95_code_fold(doc, 1, 3, false));
    assert(w95_code_select(doc, 0, strlen(w95_code_text(doc))));
    assert(w95_code_replace(doc, w95_code_text(doc)));
    w95_code_destroy(doc);
    w95_code_destroy(NULL);
}

/*========================================================================*/

static void code_test_allocation(void){
    for(int fail = 1; fail <= 11; ++fail){
        s_code_alloc_test test = {.fail = fail};
        s_w95_allocator a = {&test, code_alloc_test, code_free_test};
        s_w95_code *doc = w95_code_create("x", &a);

        if(doc){
            assert(w95_code_select(doc, 0, 1));
            const char *insert = "new line\nnew line\nnew line";
            bool changed = w95_code_replace(doc, insert);
            assert(!strcmp(w95_code_text(doc), changed ? insert : "x"));
            assert(w95_code_lines(doc) == (changed ? 3 : 1));

            if(!changed){
                size_t anchor, caret;
                w95_code_selection(doc, &anchor, &caret);
                assert(!anchor && caret == 1 && !w95_code_undo(doc));
                assert(w95_code_replace(doc, insert));
            }

            assert(w95_code_undo(doc) && !strcmp(w95_code_text(doc), "x"));
        }

        w95_code_destroy(doc);
        assert(!test.live);
    }
}

/*========================================================================*/

static void code_test_input(void){
    s_w95 *ctx = w95_create(NULL);
    s_w95_code *doc = w95_code_create("    α", NULL);
    char clip[64] = "";
    assert(ctx && doc);
    w95_set_platform(ctx, (s_w95_platform){clip, code_clip_get, code_clip_set});
    code_test_frame(ctx, doc, NULL, (s_w95_input){.mx = 80, .my = 20, .pressed = {true}, .down = {true}});
    code_test_frame(ctx, doc, NULL, (s_w95_input){.mx = 80, .my = 20, .released = {true}});
    code_test_frame(ctx, doc, NULL, (s_w95_input){.key = {[W95_KEY_END] = true}});
    assert(code_test_frame(ctx, doc, NULL, (s_w95_input){.key = {[W95_KEY_ENTER] = true}}));
    assert(!strcmp(w95_code_text(doc), "    α\n    "));
    assert(code_test_frame(ctx, doc, NULL, (s_w95_input){.key = {[W95_KEY_TAB] = true}}));
    assert(!strcmp(w95_code_text(doc), "    α\n        "));
    assert(code_test_frame(ctx, doc, NULL, (s_w95_input){.ctrl = true, .key = {[W95_KEY_Z] = true}}));
    assert(!strcmp(w95_code_text(doc), "    α\n    "));
    assert(code_test_frame(ctx, doc, NULL, (s_w95_input){.ctrl = true, .key = {[W95_KEY_Y] = true}}));
    code_test_frame(ctx, doc, NULL, (s_w95_input){.ctrl = true, .key = {[W95_KEY_A] = true}});
    assert(code_test_frame(ctx, doc, NULL, (s_w95_input){.text = "猫"}));
    assert(code_test_frame(ctx, doc, NULL, (s_w95_input){.key = {[W95_KEY_BACKSPACE] = true}}));
    assert(!*w95_code_text(doc));
    size_t anchor, caret;
    assert(code_test_frame(ctx, doc, NULL, (s_w95_input){.ctrl = true, .key = {[W95_KEY_Z] = true}}));
    w95_code_selection(doc, &anchor, &caret);
    assert(anchor == 3 && caret == 3);
    assert(w95_code_select(doc, 0, 0));
    assert(code_test_frame(ctx, doc, NULL, (s_w95_input){.key = {[W95_KEY_DELETE] = true}}));
    assert(code_test_frame(ctx, doc, NULL, (s_w95_input){.ctrl = true, .key = {[W95_KEY_Z] = true}}));
    w95_code_selection(doc, &anchor, &caret);
    assert(anchor == 0 && caret == 0);
    assert(w95_code_select(doc, 3, 0));
    s_w95_code_options opt = {.flags = W95_CODE_DEFAULT | W95_CODE_READ_ONLY | W95_CODE_WRAP};
    code_test_frame(ctx, doc, &opt, (s_w95_input){.ctrl = true, .key = {[W95_KEY_C] = true}});
    assert(!strcmp(clip, "猫"));
    assert(!code_test_frame(ctx, doc, &opt, (s_w95_input){.ctrl = true, .key = {[W95_KEY_X] = true}}));
    strcpy(clip, "α\r\nα");
    assert(!code_test_frame(ctx, doc, &opt, (s_w95_input){.ctrl = true, .key = {[W95_KEY_V] = true}}));
    assert(!code_test_frame(ctx, doc, &opt, (s_w95_input){.text = "no"}));
    assert(!code_test_frame(ctx, doc, &opt, (s_w95_input){.ctrl = true, .key = {[W95_KEY_Z] = true}}));
    assert(!strcmp(w95_code_text(doc), "猫"));
    assert(code_test_frame(ctx, doc, NULL, (s_w95_input){.ctrl = true, .key = {[W95_KEY_V] = true}}));
    assert(!strcmp(w95_code_text(doc), "α\nα"));
    assert(w95_code_select(doc, 0, strlen(w95_code_text(doc))));
    assert(code_test_frame(ctx, doc, NULL, (s_w95_input){.ctrl = true, .key = {[W95_KEY_X] = true}}));
    assert(!strcmp(clip, "α\nα") && !*w95_code_text(doc));
    assert(w95_code_replace(doc, "int f(){\n    return 0;\n}\nlast"));
    opt.flags &= ~W95_CODE_READ_ONLY;
    assert(w95_code_fold(doc, 0, 2, true));
    assert(w95_code_select(doc, 0, 0));
    code_test_frame(ctx, doc, &opt, (s_w95_input){.key = {[W95_KEY_DOWN] = true}});
    w95_code_selection(doc, NULL, &caret);
    assert(caret == strlen("int f(){\n    return 0;\n}\n"));
    code_test_frame(ctx, doc, &opt, (s_w95_input){.mx = 24, .my = 20, .pressed = {true}, .down = {true}, .time = 1.0});
    code_test_frame(ctx, doc, &opt, (s_w95_input){.mx = 24, .my = 20, .released = {true}, .time = 1.1});
    assert(w95_code_select(doc, 0, 0));
    code_test_frame(ctx, doc, &opt, (s_w95_input){.key = {[W95_KEY_DOWN] = true}});
    w95_code_selection(doc, NULL, &caret);
    assert(caret == strlen("int f(){\n"));
    code_test_frame(ctx, doc, &opt, (s_w95_input){.mx = 14, .my = 20, .pressed = {true}, .down = {true}, .time = 2.0});
    assert(w95_code_markers(doc, 0, NULL) == W95_CODE_BOOKMARK);
    w95_code_destroy(doc);
    w95_destroy(ctx);
}

/*========================================================================*/

static void code_test_large(void){
    const int lines = 100000;
    char *source = malloc(2u * (size_t)lines + 1u);
    assert(source);

    for(int i = 0; i < lines; ++i){
        source[2 * i] = 'x';
        source[2 * i + 1] = '\n';
    }

    source[2 * lines] = 0;
    s_w95_code *doc = w95_code_create(source, NULL);
    free(source);
    s_w95 *ctx = w95_create(NULL);
    int calls = 0;
    s_w95_code_options opt = {.lexer = code_count_token, .user = &calls, .flags = W95_CODE_DEFAULT};
    assert(ctx && doc && w95_code_lines(doc) == lines + 1);
    code_test_frame(ctx, doc, &opt, (s_w95_input){0});
    assert(calls == lines);
    size_t allocated = w95_memory_used(ctx);
    assert(w95_code_select(doc, 2u * (size_t)lines, 2u * (size_t)lines));
    code_test_frame(ctx, doc, &opt, (s_w95_input){0});
    assert(calls == lines && w95_draw_data(ctx).vertex_count < 1500);
    code_test_frame(ctx, doc, &opt, (s_w95_input){0});
    assert(calls == lines && w95_memory_used(ctx) <= allocated * 2u);
    assert(w95_code_replace(doc, "int"));
    code_test_frame(ctx, doc, &opt, (s_w95_input){0});
    assert(calls == lines + 1);
    s_w95_input wheel = {.mx = 100, .my = 50, .wheel_y = -2};
    code_test_frame(ctx, doc, &opt, wheel);
    assert(w95_input(ctx)->wheel_y == -2);
    wheel.wheel_y = 2;
    code_test_frame(ctx, doc, &opt, wheel);
    assert(!w95_input(ctx)->wheel_y);
    assert(w95_code_select(doc, 0, strlen(w95_code_text(doc))));
    char long_line[4097];
    memset(long_line, 'a', sizeof(long_line) - 1u);
    long_line[0] = '\t';
    long_line[4095] = '\t';
    long_line[4096] = 0;
    assert(w95_code_replace(doc, long_line));
    opt.flags |= W95_CODE_WRAP;
    code_test_frame(ctx, doc, &opt, (s_w95_input){0});
    assert(w95_draw_data(ctx).vertex_count < 3000);
    assert(w95_code_select(doc, 257, 513) && w95_code_replace(doc, "\n"));
    code_test_frame(ctx, doc, &opt, (s_w95_input){0});
    assert(w95_code_undo(doc) && !strcmp(w95_code_text(doc), long_line));
    code_test_frame(ctx, doc, &opt, (s_w95_input){0});
    w95_destroy(ctx);
    w95_code_destroy(doc);
}

/*========================================================================*/

void test_code_editor(void){
    unsigned state = 0;
    e_w95_code_token token = W95_CODE_PLAIN;
    assert(w95_code_c_token("constexpr", 9, &state, &token, NULL) == 9 && token == W95_CODE_KEYWORD);
    assert(w95_code_c_token("/* hi", 5, &state, &token, NULL) == 5 && state && token == W95_CODE_COMMENT);
    assert(w95_code_c_token(" */int", 6, &state, &token, NULL) == 3 && !state && token == W95_CODE_COMMENT);
    assert(w95_code_c_token("0x10", 4, &state, &token, NULL) == 4 && token == W95_CODE_NUMBER);
    assert(w95_code_c_token("\"[\"", 3, &state, &token, NULL) == 3 && token == W95_CODE_STRING);
    code_test_model();
    code_test_allocation();
    code_test_input();
    code_test_large();
}
