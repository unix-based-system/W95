#include "../w95.h"
#include <assert.h>
#include <string.h>
#include <stdlib.h>

typedef struct{
    char copied[512];
    const char *paste;
    int failures;
    int changes;
    int cancellations;
    bool recurse;
    s_w95 *ctx;
    s_w95_sheet_view *view;
    double time;
} s_sheet_edit_fixture;

/*========================================================================*/

static const char *sheet_test_get(void *user){
    return ((s_sheet_edit_fixture *)user)->paste;
}

/*========================================================================*/

static void sheet_test_copy(void *user, const char *text){
    s_sheet_edit_fixture *f = user;
    assert(strlen(text) < sizeof(f->copied));
    strcpy(f->copied, text);
}

/*========================================================================*/

static void sheet_test_notify(s_w95_sheet *sheet, e_w95_sheet_event event, int row, int column, void *user){
    s_sheet_edit_fixture *f = user;
    assert(sheet && row >= 0 && column >= 0);
    f->failures += event == W95_SHEET_VALIDATION_FAILED;
    f->changes += event == W95_SHEET_VALUE_CHANGED;
    f->cancellations += event == W95_SHEET_EDIT_CANCELLED;

    if(f->recurse && event == W95_SHEET_VALUE_CHANGED){
        assert(!w95_sheet_command(f->ctx, sheet, f->view, NULL, W95_SHEET_UNDO));
        assert(!w95_sheet_change(sheet, row, column, (s_w95_sheet_value){0}, NULL));
    }
}

/*========================================================================*/

static bool sheet_test_validate(s_w95_sheet *sheet, int row, int column, s_w95_sheet_value value, void *user){
    (void)sheet;
    (void)row;
    (void)column;
    (void)user;

    return value.type != W95_SHEET_INTEGER || value.integer >= 0;
}

/*========================================================================*/

static void sheet_test_frame(s_w95 *ctx, s_w95_sheet *sheet, s_w95_sheet_view *view, const s_w95_sheet_config *cfg, s_w95_input input){
    s_sheet_edit_fixture *f = cfg->user;
    input.time = f->time += 0.1;
    w95_begin_frame(ctx, 420, 270, &input);
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = 220, .policy = W95_SIZE_FIXED}});
    w95_sheet_view(ctx, "budget", sheet, view, cfg);
    w95_button(ctx, "After table");
    w95_end_frame(ctx);
    assert(!w95_error(ctx));
}

typedef struct{
    int live;
    int stop;
} s_sheet_edit_memory;

/*========================================================================*/

static void *sheet_test_alloc(void *user, size_t bytes){
    s_sheet_edit_memory *memory = user;

    if(memory->stop >= 0 && memory->stop-- == 0){
        return NULL;
    }

    void *result = malloc(bytes);
    memory->live += result != NULL;

    return result;
}

/*========================================================================*/

static void sheet_test_free(void *user, void *ptr){
    s_sheet_edit_memory *memory = user;
    assert(ptr && memory->live > 0);
    --memory->live;
    free(ptr);
}

/*========================================================================*/

static void sheet_test_failed_paste(s_w95 *ctx, s_sheet_edit_fixture *f){
    bool success = false;

    for(int fail = 0; fail < 64 && !success; ++fail){
        s_sheet_edit_memory memory = {.stop = -1};
        s_w95_allocator allocator = {&memory, sheet_test_alloc, sheet_test_free};
        s_w95_sheet *sheet = w95_sheet_create_ex(2, 2, &allocator);
        s_w95_sheet_view view = {0};
        assert(sheet && w95_sheet_select(&view, 0, 0, false, false));
        assert(w95_sheet_set(sheet, 0, 0, (s_w95_sheet_value){.type = W95_SHEET_TEXT, .text = "old"}));
        f->paste = "updated\tmore\r\nvalues\there";
        memory.stop = fail;
        success = w95_sheet_command(ctx, sheet, &view, NULL, W95_SHEET_PASTE);

        if(!success){
            assert(!strcmp(w95_sheet_get(sheet, 0, 0).text, "old"));
            assert(w95_sheet_get(sheet, 0, 1).type == W95_SHEET_EMPTY);
            assert(w95_sheet_get(sheet, 1, 0).type == W95_SHEET_EMPTY);
            assert(w95_sheet_get(sheet, 1, 1).type == W95_SHEET_EMPTY);
        }

        w95_sheet_destroy(sheet);
        assert(!memory.live);
    }

    assert(success);
}

/*========================================================================*/

static void sheet_test_batch_erase(s_w95 *ctx){
    bool erased = false;

    for(int fail = 0; fail < 64 && !erased; ++fail){
        s_sheet_edit_memory memory = {.stop = -1};
        s_w95_allocator allocator = {&memory, sheet_test_alloc, sheet_test_free};
        s_w95_sheet *sheet = w95_sheet_create_ex(12, 1, &allocator);
        s_w95_sheet_view view = {0};
        s_sheet_edit_fixture events = {0};
        s_w95_sheet_config cfg = {.event = sheet_test_notify, .user = &events};
        assert(sheet);

        for(int i = 0; i < 12; ++i){
            assert(w95_sheet_set(sheet, i, 0, (s_w95_sheet_value){.type = W95_SHEET_TEXT, .text = "entry"}));
        }

        assert(w95_sheet_set_access(sheet, (s_w95_sheet_range){3, 0, 3, 0}, W95_SHEET_READ_ONLY));
        assert(w95_sheet_set_access(sheet, (s_w95_sheet_range){8, -1, 8, -1}, W95_SHEET_HIDDEN));
        assert(w95_sheet_change(sheet, 0, 0, (s_w95_sheet_value){.type = W95_SHEET_TEXT, .text = "earlier"}, NULL));
        assert(w95_sheet_select(&view, 1, 0, false, false));
        assert(w95_sheet_select(&view, 5, 0, true, false));
        assert(w95_sheet_select(&view, 8, 0, false, true));
        assert(w95_sheet_select(&view, 10, 0, true, false));
        memory.stop = fail;
        erased = w95_sheet_command(ctx, sheet, &view, &cfg, W95_SHEET_ERASE);
        memory.stop = -1;
        assert(events.changes == (erased ? 6 : 0));

        for(int i = 0; i < 12; ++i){
            s_w95_sheet_value value = w95_sheet_get(sheet, i, 0);
            bool empty = erased && (i == 1 || i == 2 || i == 4 || i == 5 || i == 9 || i == 10);

            if(empty){
                assert(value.type == W95_SHEET_EMPTY);
            }else{
                assert(value.type == W95_SHEET_TEXT && !strcmp(value.text, i ? "entry" : "earlier"));
            }
        }

        assert(w95_sheet_command(ctx, sheet, &view, &cfg, W95_SHEET_UNDO));
        assert(!strcmp(w95_sheet_get(sheet, 0, 0).text, erased ? "earlier" : "entry"));

        if(erased){
            assert(events.changes == 12);

            for(int i = 1; i < 12; ++i){
                assert(!strcmp(w95_sheet_get(sheet, i, 0).text, "entry"));
            }

            assert(w95_sheet_command(ctx, sheet, &view, &cfg, W95_SHEET_REDO));
            assert(events.changes == 18 && w95_sheet_get(sheet, 1, 0).type == W95_SHEET_EMPTY);
            assert(!strcmp(w95_sheet_get(sheet, 3, 0).text, "entry"));
        }

        w95_sheet_destroy(sheet);
        assert(!memory.live);
    }

    assert(erased);
}

/*========================================================================*/

void test_sheet_edit(void){
    s_sheet_edit_fixture f = {0};
    s_w95 *ctx = w95_create(NULL);
    s_w95_sheet *sheet = w95_sheet_create(1000000, 5);
    s_w95_sheet_view view = {0};
    s_w95_sheet_config cfg = {.type_to_edit = true, .event = sheet_test_notify, .validate = sheet_test_validate, .user = &f, .column_width = 60, .row_height = 24};
    assert(ctx && sheet);
    f.ctx = ctx;
    f.view = &view;
    f.recurse = true;
    w95_set_platform(ctx, (s_w95_platform){&f, sheet_test_get, sheet_test_copy});
    assert(w95_sheet_select(&view, 0, 0, false, false));
    assert(w95_sheet_set_access(sheet, (s_w95_sheet_range){0, 1, 0, 1}, W95_SHEET_READ_ONLY));
    f.paste = "17\t99\t\"line one\r\nline \"\"two\"\"\"\r\n\tTRUE\t8\r\n";
    assert(w95_sheet_command(ctx, sheet, &view, &cfg, W95_SHEET_PASTE));
    assert(w95_sheet_get(sheet, 0, 0).integer == 17);
    assert(w95_sheet_get(sheet, 0, 1).type == W95_SHEET_EMPTY);
    assert(!strcmp(w95_sheet_get(sheet, 0, 2).text, "line one\r\nline \"two\""));
    assert(w95_sheet_get(sheet, 1, 1).boolean);
    assert(w95_sheet_get(sheet, 1, 2).integer == 8);
    assert(w95_sheet_command(ctx, sheet, &view, &cfg, W95_SHEET_UNDO));
    assert(w95_sheet_get(sheet, 0, 0).type == W95_SHEET_EMPTY);
    assert(w95_sheet_get(sheet, 1, 1).type == W95_SHEET_EMPTY);
    assert(w95_sheet_command(ctx, sheet, &view, &cfg, W95_SHEET_REDO));
    assert(w95_sheet_select(&view, 1, 2, true, false));
    assert(w95_sheet_command(ctx, sheet, &view, &cfg, W95_SHEET_COPY));
    assert(!strcmp(f.copied, "17\t\t\"line one\r\nline \"\"two\"\"\"\r\n\tTRUE\t8"));
    assert(w95_sheet_select(&view, 0, 0, false, false));
    f.paste = "25\t\tupdated\n-1";
    assert(!w95_sheet_command(ctx, sheet, &view, &cfg, W95_SHEET_PASTE));
    assert(f.failures == 1 && w95_sheet_get(sheet, 0, 0).integer == 17);
    f.paste = "25\t\t\"unfinished";
    assert(!w95_sheet_command(ctx, sheet, &view, &cfg, W95_SHEET_PASTE));
    assert(w95_sheet_get(sheet, 0, 0).integer == 17);
    assert(w95_sheet_select(&view, 999999, 4, false, false));
    f.paste = "edge\toverflow\r\noutside";
    assert(w95_sheet_command(ctx, sheet, &view, &cfg, W95_SHEET_PASTE));
    assert(!strcmp(w95_sheet_get(sheet, 999999, 4).text, "edge"));
    assert(w95_sheet_set(sheet, 4, 2, (s_w95_sheet_value){.type = W95_SHEET_BOOLEAN, .boolean = true}));
    assert(!w95_sheet_command(ctx, sheet, &view, &cfg, W95_SHEET_UNDO));

    sheet_test_frame(ctx, sheet, &view, &cfg, (s_w95_input){.mx = 87, .my = 62, .pressed = {true}, .down = {true}});
    sheet_test_frame(ctx, sheet, &view, &cfg, (s_w95_input){.mx = 87, .my = 62, .released = {true}});
    assert(view.row == 1 && view.column == 0);
    sheet_test_frame(ctx, sheet, &view, &cfg, (s_w95_input){.text = "draft"});
    assert(view.editing);
    sheet_test_frame(ctx, sheet, &view, &cfg, (s_w95_input){.key = {[W95_KEY_ESCAPE] = true}});
    assert(!view.editing && w95_sheet_get(sheet, 1, 0).type == W95_SHEET_EMPTY);
    sheet_test_frame(ctx, sheet, &view, &cfg, (s_w95_input){.key = {[W95_KEY_F2] = true}});
    sheet_test_frame(ctx, sheet, &view, &cfg, (s_w95_input){.text = "28"});
    sheet_test_frame(ctx, sheet, &view, &cfg, (s_w95_input){.key = {[W95_KEY_TAB] = true}});
    assert(!view.editing && view.column == 1 && w95_sheet_get(sheet, 1, 0).integer == 28);
    sheet_test_frame(ctx, sheet, &view, &cfg, (s_w95_input){.key = {[W95_KEY_TAB] = true}, .shift = true});
    assert(view.row == 1 && view.column == 0);
    sheet_test_frame(ctx, sheet, &view, &cfg, (s_w95_input){.key = {[W95_KEY_RIGHT] = true}, .shift = true});
    assert(w95_sheet_selected(&view, 1, 0) && w95_sheet_selected(&view, 1, 1));
    sheet_test_frame(ctx, sheet, &view, &cfg, (s_w95_input){.key = {[W95_KEY_END] = true}, .ctrl = true});
    assert(view.row == 999999 && view.column == 4 && view.first_row > 999000);
    sheet_test_frame(ctx, sheet, &view, &cfg, (s_w95_input){.key = {[W95_KEY_HOME] = true}, .ctrl = true});
    assert(view.row == 0 && view.column == 0 && view.first_row == 0);
    sheet_test_frame(ctx, sheet, &view, &cfg, (s_w95_input){.key = {[W95_KEY_A] = true}, .ctrl = true});
    assert(w95_sheet_selected(&view, 999999, 4));
    sheet_test_frame(ctx, sheet, &view, &cfg, (s_w95_input){.key = {[W95_KEY_DELETE] = true}});
    assert(w95_sheet_get(sheet, 999999, 4).type == W95_SHEET_EMPTY);
    sheet_test_frame(ctx, sheet, &view, &cfg, (s_w95_input){.key = {[W95_KEY_Z] = true}, .ctrl = true});
    assert(!strcmp(w95_sheet_get(sheet, 999999, 4).text, "edge"));
    sheet_test_frame(ctx, sheet, &view, &cfg, (s_w95_input){.key = {[W95_KEY_F2] = true}});
    assert(view.editing);
    assert(w95_sheet_set(sheet, 0, 0, (s_w95_sheet_value){.type = W95_SHEET_INTEGER, .integer = 42}));
    sheet_test_frame(ctx, sheet, &view, &cfg, (s_w95_input){0});
    assert(!view.editing && f.cancellations == 2 && w95_sheet_get(sheet, 0, 0).integer == 42);
    sheet_test_frame(ctx, sheet, &view, &cfg, (s_w95_input){.text = "draft"});
    assert(view.editing);
    sheet_test_frame(ctx, sheet, &view, &cfg, (s_w95_input){.key = {[W95_KEY_TAB] = true}, .ctrl = true});
    assert(!view.editing && f.cancellations == 3 && w95_sheet_get(sheet, 0, 0).integer == 42);
    int failures = f.failures;
    int changes = f.changes;
    s_w95_sheet_value toggle = {.type = W95_SHEET_BOOLEAN, .boolean = false};
    assert(!w95_sheet_change(sheet, -1, 0, toggle, &cfg));
    assert(!w95_sheet_change(sheet, 0, 1, toggle, &cfg));
    assert(!w95_sheet_change(sheet, 1, 1, (s_w95_sheet_value){.type = W95_SHEET_INTEGER, .integer = -1}, &cfg));
    assert(f.failures == failures + 2 && f.changes == changes);
    assert(w95_sheet_change(sheet, 1, 1, toggle, &cfg));
    assert(f.changes == changes + 1 && !w95_sheet_get(sheet, 1, 1).boolean);
    assert(w95_sheet_command(ctx, sheet, &view, &cfg, W95_SHEET_UNDO));
    assert(w95_sheet_get(sheet, 1, 1).boolean);
    assert(w95_sheet_set_style(sheet, (s_w95_sheet_range){2, 0, 2, 0}, &(s_w95_sheet_style){.format = W95_SHEET_CURRENCY}));
    assert(w95_sheet_set_style(sheet, (s_w95_sheet_range){2, 1, 2, 2}, &(s_w95_sheet_style){.format = W95_SHEET_PERCENT}));
    assert(w95_sheet_select(&view, 2, 0, false, false));
    f.paste = "$12.50\t12.5%\t0.125";
    assert(w95_sheet_command(ctx, sheet, &view, &cfg, W95_SHEET_PASTE));
    assert(w95_sheet_get(sheet, 2, 0).number == 12.5);
    assert(w95_sheet_get(sheet, 2, 1).number == 0.125);
    assert(w95_sheet_get(sheet, 2, 2).number == 0.125);
    w95_sheet_destroy(sheet);
    sheet_test_failed_paste(ctx, &f);
    sheet_test_batch_erase(ctx);
    w95_destroy(ctx);
}
