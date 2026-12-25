#include "../w95.h"
#include "layout_fixture.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

#ifndef W95_NO_TRUETYPE
#include "../demos/demo_symbols.h"
#endif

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
    test_layout_fixture(ctx, (s_w95_rect){10, 10, 320, 170});
    bool changed = w95_code_editor(ctx, "Source", code, opt);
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

    s_code_alloc_test test = {0};
    s_w95_allocator a = {&test, code_alloc_test, code_free_test};
    s_w95_code *doc = w95_code_create("first\nsecond\nlast", &a);
    assert(doc && w95_code_select(doc, 8, 8));
    test.fail = test.calls + 1;
    assert(!w95_code_fold(doc, 0, 2, true));
    size_t anchor, caret;
    w95_code_selection(doc, &anchor, &caret);
    assert(anchor == 8 && caret == 8);
    assert(w95_code_fold(doc, 0, 2, true));
    w95_code_selection(doc, &anchor, &caret);
    assert(anchor == 5 && caret == 5);
    w95_code_destroy(doc);
    assert(!test.live);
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

typedef struct{
    s_w95 *contexts[2];
    s_w95_code *docs[2];
    unsigned frames;
} s_code_layout_test;

/*========================================================================*/

//<----- changing the built-in lexer's unused user pointer forces a full reference layout.
static void code_compare_layout(s_code_layout_test *pair, unsigned flags, int tab){
    s_w95_code_options opt = {.flags = flags, .tab_width = tab};
    code_test_frame(pair->contexts[0], pair->docs[0], &opt, (s_w95_input){0});
    opt.user = &pair->docs[pair->frames++ % 2u];
    code_test_frame(pair->contexts[1], pair->docs[1], &opt, (s_w95_input){0});
    s_w95_draw_data a = w95_draw_data(pair->contexts[0]), b = w95_draw_data(pair->contexts[1]);
    assert(a.command_count == b.command_count && a.vertex_count == b.vertex_count && a.index_count == b.index_count);
    assert(!memcmp(a.vertices, b.vertices, a.vertex_count * sizeof(*a.vertices)));
    assert(!memcmp(a.indices, b.indices, a.index_count * sizeof(*a.indices)));

    for(size_t i = 0; i < a.command_count; ++i){
        const s_w95_command *p = a.commands + i, *q = b.commands + i;
        assert(p->layer == q->layer && p->texture == q->texture && p->first == q->first && p->count == q->count);
        assert(p->clip.x == q->clip.x && p->clip.y == q->clip.y && p->clip.w == q->clip.w && p->clip.h == q->clip.h);
    }
}

/*========================================================================*/

static void code_pair_replace(s_code_layout_test *pair, const char *needle, const char *replacement){
    for(int i = 0; i < 2; ++i){
        const char *text = w95_code_text(pair->docs[i]);
        const char *found = strstr(text, needle);
        assert(found);
        size_t at = (size_t)(found - text);
        assert(w95_code_select(pair->docs[i], at, at + strlen(needle)));
        assert(w95_code_replace(pair->docs[i], replacement));
    }
}

/*========================================================================*/

static void code_test_incremental_layout(void){
    const char *source = "head\n{\n\tlongest..........................................................................\n{\ninner\n}\n}\noverlap\nouter\nend\n/*\ncomment\n*/\nlast\n";
    s_code_layout_test pair = {0};
    unsigned flags = W95_CODE_DEFAULT;

    for(int i = 0; i < 2; ++i){
        pair.docs[i] = w95_code_create(source, NULL);
        pair.contexts[i] = w95_create(NULL);
        assert(pair.docs[i] && pair.contexts[i]);
    }

    code_compare_layout(&pair, flags, 4);
    code_pair_replace(&pair, "..........................................................................", "short");
    code_compare_layout(&pair, flags, 4);

    for(int i = 0; i < 2; ++i){
        assert(w95_code_undo(pair.docs[i]));
        assert(w95_code_fold(pair.docs[i], 1, 6, true));
        assert(w95_code_fold(pair.docs[i], 3, 5, true));
        assert(w95_code_fold(pair.docs[i], 4, 8, true));
        assert(w95_code_fold(pair.docs[i], 11, 13, true));
        assert(w95_code_select(pair.docs[i], 0, 0));
    }

    code_compare_layout(&pair, flags, 4);
    code_pair_replace(&pair, "head", "head\nextra");
    code_pair_replace(&pair, "end", "end\nextra");
    code_compare_layout(&pair, flags, 4);
    code_pair_replace(&pair, "inner", "int value;");
    code_pair_replace(&pair, "head", "/*");
    code_compare_layout(&pair, flags, 4);
    code_compare_layout(&pair, flags | W95_CODE_WRAP, 8);

    for(int i = 0; i < 2; ++i){
        assert(w95_code_undo(pair.docs[i]));
        assert(w95_code_undo(pair.docs[i]));
        assert(w95_code_redo(pair.docs[i]));
    }

    code_compare_layout(&pair, flags | W95_CODE_WRAP, 8);
    code_compare_layout(&pair, flags & ~W95_CODE_FOLDING, 2);

    for(int i = 0; i < 2; ++i){
        assert(w95_code_select(pair.docs[i], 0, strlen(w95_code_text(pair.docs[i]))));
        assert(w95_code_replace(pair.docs[i], "\tint main(){}\n"));
        assert(w95_code_undo(pair.docs[i]));
    }

    code_compare_layout(&pair, flags, 4);

    for(int i = 0; i < 2; ++i){
        w95_code_destroy(pair.docs[i]);
        w95_destroy(pair.contexts[i]);
    }
}

/*========================================================================*/

static void code_test_focus(void){
    s_w95 *ctx = w95_create(NULL);
    s_w95_code *doc = w95_code_create("source", NULL);
    char clip[64] = "";
    s_w95_code_options opt = {.flags = W95_CODE_DEFAULT | W95_CODE_READ_ONLY};
    s_w95_shortcut copy = {.assigned = true, .ctrl = true, .key = W95_KEY_C};
    s_w95_input frames[] = {
        {0},
        {.ctrl = true, .key = {[W95_KEY_A] = true}},
        {.ctrl = true, .key = {[W95_KEY_C] = true}},
        {.key = {[W95_KEY_TAB] = true}},
        {.ctrl = true, .key = {[W95_KEY_C] = true}},
        {.shift = true, .key = {[W95_KEY_TAB] = true}},
        {.key = {[W95_KEY_ENTER] = true}},
        {.ctrl = true, .key = {[W95_KEY_TAB] = true}}
    };
    assert(ctx && doc);
    w95_set_platform(ctx, (s_w95_platform){clip, code_clip_get, code_clip_set});

    for(size_t frame = 0; frame < sizeof(frames) / sizeof(frames[0]); ++frame){
        w95_begin_frame(ctx, 360, 240, &frames[frame]);
        bool command = w95_accelerator(ctx, copy);

        if(!frame){
            w95_focus_next(ctx);
        }

        if(frame == 5){
            opt.flags &= ~W95_CODE_READ_ONLY;
        }

        test_layout_fixture(ctx, (s_w95_rect){10, 10, 320, 170});
        bool changed = w95_code_editor(ctx, "Source", doc, &opt);
        s_w95_id source = w95_last_widget_id(ctx);
        test_layout_fixture(ctx, (s_w95_rect){10, 188, 100, 26});
        assert(!w95_button_ex(ctx, "OK", W95_BUTTON_DEFAULT));
        s_w95_id ok = w95_last_widget_id(ctx);
        assert(!w95_accelerator(ctx, copy));
        w95_end_frame(ctx);

        assert(!w95_error(ctx) && command == (frame == 4));
        assert(changed == (frame == 6));
        assert(w95_focused_widget(ctx) == (frame == 3 || frame == 4 || frame == 7 ? ok : source));
    }

    assert(!strcmp(clip, "source") && !strcmp(w95_code_text(doc), "\n"));
    w95_code_destroy(doc);
    w95_destroy(ctx);
}

/*========================================================================*/

static void code_test_mono_quads(void){
    char source[81];
    memset(source, 'x', sizeof(source) - 1u);
    source[sizeof(source) - 1u] = 0;
    s_w95 *ctx = w95_create(NULL);
    s_w95_code *doc = w95_code_create(source, NULL);
    s_w95_code_options opt = {0};
    assert(ctx && doc && w95_code_select(doc, 34, 36));
    w95_style(ctx)->text = 0x174157ffu;
    w95_style(ctx)->selection_text = 0xebedf7ffu;
    w95_style(ctx)->opacity = 0.5f;
    w95_begin_frame(ctx, 800, 120, NULL);
    test_layout_fixture(ctx, (s_w95_rect){0, 0, 800, 120});
    assert(w95_push_clip(ctx, (s_w95_rect){15, 2, 530, 16}));
    w95_code_editor(ctx, "Source", doc, &opt);
    w95_pop_clip(ctx);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));

    //<----- both boundary glyphs are partial. selection splits the run after the first full batch.
    s_w95_draw_data draw = w95_draw_data(ctx);
    int glyphs = 0;

    for(size_t i = 0; i < draw.vertex_count; ++i){
        const s_w95_vertex *v = draw.vertices + i;

        if(v->v >= 256.0f / W95_FONT_HEIGHT){
            int column = glyphs / 4;
            assert(v->x == 10 + 8 * (column + (glyphs % 4 == 1 || glyphs % 4 == 2)));
            assert(v->r == (column >= 34 && column < 36 ? 0xeb : 0x17) && v->a == 128);
            ++glyphs;
        }
    }

    assert(glyphs == 67 * 4);
    w95_code_destroy(doc);
    w95_destroy(ctx);
}

/*========================================================================*/

static void code_test_fonts(void){
    s_w95 *ctx = w95_create(NULL);
    s_w95_code *doc = w95_code_create("AVÁ\nABCD\nABCD", NULL);
    s_w95_code_options opt = {.font_size = 30};
    assert(ctx && doc);

    //<----- the enlarged embedded face uses 16 by 30 cells and 31-pixel rows.
    code_test_frame(ctx, doc, &opt, (s_w95_input){.mx = 52, .my = 50, .pressed = {true}, .down = {true}});
    code_test_frame(ctx, doc, &opt, (s_w95_input){.mx = 52, .my = 50, .released = {true}});
    size_t caret;
    w95_code_selection(doc, NULL, &caret);
    assert(caret == strlen("AVÁ\nAB"));
    assert(w95_font_current(ctx) == W95_FONT_EMBEDDED && w95_font_size(ctx) == W95_FONT_LINE);

#ifndef W95_NO_TRUETYPE
    s_w95_font font = w95_font_load_memory(ctx, demo_symbols, sizeof(demo_symbols), "Source", 0u, W95_FONT_BORROW);
    assert(font != W95_FONT_INVALID && w95_font_set_default(ctx, font, 25.0f));
    int step = w95_text_width(ctx, "M");
    int row = w95_font_line(ctx) + 1;
    int columns = (320 - 4 - 8 - w95_style(ctx)->scrollbar) / step;
    assert(step > 8 && row > 16 && columns > 4);

    //<----- an application-wide custom font leaves the default editor untouched.
    code_test_frame(ctx, doc, NULL, (s_w95_input){0});
    assert(!w95_font_stats(ctx).rasterizations);
    assert(w95_font_current(ctx) == font && w95_font_size(ctx) == 25.0f);
    opt = (s_w95_code_options){.font = W95_FONT_CURRENT, .flags = W95_CODE_WRAP};
    int mx = 20 + 3 * step;
    code_test_frame(ctx, doc, &opt, (s_w95_input){.mx = mx, .my = 16, .pressed = {true}, .down = {true}, .time = 1.0});
    code_test_frame(ctx, doc, &opt, (s_w95_input){.mx = mx, .my = 16, .released = {true}, .time = 1.1});
    w95_code_selection(doc, NULL, &caret);
    assert(caret == strlen("AVÁ") && w95_font_stats(ctx).rasterizations >= 5u);
    assert(code_test_frame(ctx, doc, &opt, (s_w95_input){.key = {[W95_KEY_BACKSPACE] = true}}));
    assert(!strcmp(w95_code_text(doc), "AV\nABCD\nABCD"));
    assert(w95_code_select(doc, 0, strlen(w95_code_text(doc))));
    assert(w95_code_replace(doc, "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789"));
    assert(w95_code_select(doc, 0, 0));
    assert(w95_font_set_default(ctx, W95_FONT_EMBEDDED, 19.0f));
    opt.font = font;
    opt.font_size = 25.0f;
    int my = 16 + row;
    code_test_frame(ctx, doc, &opt, (s_w95_input){.mx = mx, .my = my, .pressed = {true}, .down = {true}, .time = 2.0});
    code_test_frame(ctx, doc, &opt, (s_w95_input){.mx = mx, .my = my, .released = {true}, .time = 2.1});
    w95_code_selection(doc, NULL, &caret);
    assert((int)caret == columns + 3);
    code_test_frame(ctx, doc, &opt, (s_w95_input){.key = {[W95_KEY_UP] = true}});
    w95_code_selection(doc, NULL, &caret);
    assert(caret == 3u);
    opt.flags = W95_CODE_DEFAULT;
    opt.font_size = 18.0f;
    code_test_frame(ctx, doc, &opt, (s_w95_input){0});
    assert(w95_font_current(ctx) == W95_FONT_EMBEDDED && w95_font_size(ctx) == 19.0f);
    assert(w95_font_remove(ctx, font));
#endif

    w95_code_destroy(doc);
    w95_destroy(ctx);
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
    code_test_focus();
    code_test_mono_quads();
    code_test_fonts();
    code_test_large();
    code_test_incremental_layout();
}
