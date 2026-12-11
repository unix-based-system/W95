#include "../w95.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*========================================================================*/

static void *log_alloc(void *user, size_t size){
    void *block = malloc(size);

    if(block){
        ++*(size_t *)user;
    }

    return block;
}

/*========================================================================*/

static void log_free(void *user, void *block){
    --*(size_t *)user;
    free(block);
}

/*========================================================================*/

static bool queue_frame(s_w95 *ctx, int *selected, s_w95_list_move *move, s_w95_input input, bool disabled){
    static const char *const names[] = {"One", "Two", "Three", "Four", "Five", "Six"};
    w95_begin_frame(ctx, 200, 150, &input);
    w95_set_disabled(ctx, disabled);
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = 112, .policy = W95_SIZE_FIXED}});
    bool changed = w95_reorder_list(ctx, "queue", names, 6, selected, move);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));

    return changed;
}

/*========================================================================*/

static void test_reorder_queue(s_w95 *ctx){
    int selected = -1;
    s_w95_list_move move;
    s_w95_input start = {.mx = 10, .my = 12, .pressed = {true}, .down = {true}};
    s_w95_input end = {.mx = 10, .my = 64, .released = {true}};
    assert(!queue_frame(ctx, &selected, &move, start, false) && selected == 0);
    assert(!queue_frame(ctx, &selected, &move, (s_w95_input){.mx = 10, .my = 64, .down = {true}}, false));
    assert(queue_frame(ctx, &selected, &move, end, false));
    assert(move.from == 0 && move.to == 3 && selected == 3);

    assert(queue_frame(ctx, &selected, &move, (s_w95_input){.ctrl = true, .key = {[W95_KEY_UP] = true}}, false));
    assert(move.from == 3 && move.to == 2 && selected == 2);
    assert(!queue_frame(ctx, &selected, &move, (s_w95_input){.key = {[W95_KEY_DOWN] = true}}, false));
    assert(move.from == -1 && move.to == -1 && selected == 3);
    assert(!queue_frame(ctx, &selected, &move, start, false));
    assert(!queue_frame(ctx, &selected, &move, (s_w95_input){.mx = 10, .my = 143, .released = {true}}, false));
    assert(selected == 0 && move.from == -1);
    assert(!queue_frame(ctx, &selected, &move, start, true));
    assert(!queue_frame(ctx, &selected, &move, end, true));
}

typedef struct{
    int count;
    int calls;
    int selected;
    int last;
    bool replaced;
    s_w95_log_filter filter;
    char text[64];
    char clipboard[64];
} s_log_test;

/*========================================================================*/

static s_w95_log_entry test_log_entry(int index, void *user){
    s_log_test *t = user;
    assert(index >= 0 && index < t->count);
    ++t->calls;
    t->last = index;
    const char *message = index % 4 == 1 ? "Disk low\nCheck volume" : "Task complete";
    snprintf(t->text, sizeof(t->text), "%d %s", index, message);

    return (s_w95_log_entry){!t->replaced && index % 2 ? W95_LOG_WARNING : W95_LOG_INFO, t->text};
}

/*========================================================================*/

static void test_log_copy(void *user, const char *text){
    s_log_test *t = user;
    snprintf(t->clipboard, sizeof(t->clipboard), "%s", text);
}

/*========================================================================*/

static bool log_frame(s_w95 *ctx, s_log_test *t, s_w95_input input){
    t->calls = 0;
    t->last = -1;
    w95_begin_frame(ctx, 250, 140, &input);
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = 58, .policy = W95_SIZE_FIXED}});
    bool changed = w95_log_view(ctx, "events", t->count, t->filter, &t->selected, test_log_entry, t);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));

    return changed;
}

/*========================================================================*/

void test_logs(void){
    size_t live_blocks = 0;
    s_w95 *ctx = w95_create(&(s_w95_allocator){&live_blocks, log_alloc, log_free});
    assert(ctx);
    test_reorder_queue(ctx);
    s_log_test t = {.count = 10000, .selected = -1, .filter = {.levels = W95_LOG_ALL}};
    w95_set_platform(ctx, (s_w95_platform){.user = &t, .set_clipboard = test_log_copy});
    assert(!log_frame(ctx, &t, (s_w95_input){0}));
    assert(t.calls == 3 && t.last == 2);
    t.filter.follow = true;
    assert(!log_frame(ctx, &t, (s_w95_input){0}));
    assert(t.calls == 3 && t.last == 9999);

    t.filter.levels = W95_LOG_WARNING;
    t.filter.search = "dIsK";
    assert(!log_frame(ctx, &t, (s_w95_input){0}));
    assert(t.calls == 10003 && t.last == 9997);
    assert(!log_frame(ctx, &t, (s_w95_input){0}) && t.calls == 3);
    t.count += 3;
    assert(!log_frame(ctx, &t, (s_w95_input){0}) && t.calls == 6 && t.last == 10001);
    assert(!log_frame(ctx, &t, (s_w95_input){.mx = 10, .my = 47, .pressed = {true}, .down = {true}}));
    assert(log_frame(ctx, &t, (s_w95_input){.mx = 10, .my = 47, .released = {true}}));
    assert(t.selected == 10001);
    assert(!log_frame(ctx, &t, (s_w95_input){.ctrl = true, .key = {[W95_KEY_C] = true}}));
    assert(!strcmp(t.clipboard, "10001 Disk low\nCheck volume"));

    t.replaced = true;
    ++t.filter.revision;
    assert(log_frame(ctx, &t, (s_w95_input){0}));
    assert(t.calls == t.count && t.selected == -1);
    t.count = 0;
    t.replaced = false;
    assert(!log_frame(ctx, &t, (s_w95_input){0}) && !t.calls);
    t.count = 2;
    assert(!log_frame(ctx, &t, (s_w95_input){0}) && t.calls == 3 && t.last == 1);
    t.filter.levels = 0;
    assert(!log_frame(ctx, &t, (s_w95_input){0}) && !t.calls);
    w95_destroy(ctx);
    assert(!live_blocks);
}
