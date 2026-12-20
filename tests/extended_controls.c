#include "../w95.h"
#include "layout_fixture.h"
#include <assert.h>
#include <limits.h>
#include <string.h>

typedef struct{
    int selected;
    char text[64];
    char next_field[24];
    s_w95_completion options;
    unsigned events;
    int mode;
    bool disabled;
} s_completion_test;

static const char *const markets[] = {"BTC-EUR", "ETH-EUR", "PEPE-EUR", "BTC-USD", "ETH-USD"};

/*========================================================================*/

static bool counted_match(const char *item, const char *query, size_t *offset, size_t *length, void *user){
    ++*(int *)user;

    return w95_match_text(item, query, NULL, offset, length);
}

/*========================================================================*/

static void completion_frame(s_w95 *ctx, s_completion_test *test, s_w95_input input){
    w95_begin_frame(ctx, 360, 240, &input);
    w95_set_disabled(ctx, test->disabled);
    test_layout_fixture(ctx, (s_w95_rect){12, 12, 192, 24});
    bool event;

    if(test->mode == 0){
        event = w95_search_field(ctx, "search", test->text, sizeof(test->text), markets, 5, &test->selected, &test->options);
    }else if(test->mode == 1){
        event = w95_edit_combo_ex(ctx, "restricted", test->text, sizeof(test->text), markets, 5, &test->selected, false, &test->options);
    }else{
        event = w95_autocomplete(ctx, "text", test->text, sizeof(test->text), markets, 5, &test->selected, &test->options);
    }

    test_layout_fixture(ctx, (s_w95_rect){12, 170, 192, 24});
    w95_edit(ctx, "Following field", test->next_field, sizeof(test->next_field), false);
    test->events += event;
    w95_end_frame(ctx);
    assert(!w95_error(ctx));
}

/*========================================================================*/

static void test_completion(void){
    size_t pos, bytes;
    assert(w95_match_text("BTC-EUR", "eUr", NULL, &pos, &bytes) && pos == 4 && bytes == 3);
    assert(!w95_match_text("BTC-EUR", "EUR", &(s_w95_completion){.mode = W95_MATCH_PREFIX}, &pos, &bytes));
    assert(w95_match_text("BTC-EUR", "btc-eur", &(s_w95_completion){.mode = W95_MATCH_EXACT}, NULL, NULL));
    assert(!w95_match_text("BTC-EUR", "eur", &(s_w95_completion){.case_sensitive = true}, NULL, NULL));
    assert(w95_match_text("é", "", NULL, &pos, &bytes) && !pos && !bytes);
    assert(!w95_match_text(NULL, "a", NULL, NULL, NULL));
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    const int reverse[] = {4, 3, 2, 1, 0};
    int calls = 0;
    s_completion_test t = {.selected = -1, .options = {.placeholder = "Filter", .order = reverse, .revision = 1, .clear_button = true, .visible = 2,
        .no_results = "No markets", .match = counted_match, .user = &calls}};
    completion_frame(ctx, &t, (s_w95_input){0});
    completion_frame(ctx, &t, (s_w95_input){.key = {[W95_KEY_TAB] = true}});
    completion_frame(ctx, &t, (s_w95_input){.text = "eUr"});
    assert(t.events == 1 && !strcmp(t.text, "eUr") && calls == 5);
    completion_frame(ctx, &t, (s_w95_input){.key = {[W95_KEY_DOWN] = true}});
    completion_frame(ctx, &t, (s_w95_input){.key = {[W95_KEY_ENTER] = true}});
    assert(t.selected == 2 && !strcmp(t.text, markets[2]) && calls == 5);
    completion_frame(ctx, &t, (s_w95_input){.ctrl = true, .key = {[W95_KEY_A] = true}});
    completion_frame(ctx, &t, (s_w95_input){.text = "xyz"});
    assert(t.selected == -1 && !strcmp(t.text, "xyz"));
    completion_frame(ctx, &t, (s_w95_input){.mx = 197, .my = 24, .pressed = {true}, .down = {true}});
    completion_frame(ctx, &t, (s_w95_input){.mx = 197, .my = 24, .released = {true}});
    assert(!t.text[0]);
    completion_frame(ctx, &t, (s_w95_input){.key = {[W95_KEY_HOME] = true}});
    completion_frame(ctx, &t, (s_w95_input){.key = {[W95_KEY_ENTER] = true}});
    assert(t.selected == 4 && !strcmp(t.text, markets[4]));
    t.disabled = true;
    completion_frame(ctx, &t, (s_w95_input){.text = "abc"});
    assert(t.selected == 4);
    w95_destroy(ctx);

    ctx = w95_create(NULL);
    assert(ctx);
    t = (s_completion_test){.mode = 1, .selected = 3, .options = {.complete = true}};
    completion_frame(ctx, &t, (s_w95_input){0});
    completion_frame(ctx, &t, (s_w95_input){.key = {[W95_KEY_TAB] = true}});
    completion_frame(ctx, &t, (s_w95_input){.ctrl = true, .key = {[W95_KEY_A] = true}});
    completion_frame(ctx, &t, (s_w95_input){.text = "PEP"});
    assert(t.selected == 3 && !strcmp(t.text, markets[3]));
    completion_frame(ctx, &t, (s_w95_input){.key = {[W95_KEY_ENTER] = true}});
    assert(t.selected == 2 && !strcmp(t.text, markets[2]));
    w95_destroy(ctx);
}

/*========================================================================*/

static unsigned calendar_frame(s_w95 *ctx, s_w95_calendar *calendar, s_w95_calendar_options options, s_w95_input input){
    w95_begin_frame(ctx, 300, 240, &input);
    unsigned events = w95_calendar(ctx, "Calendar", calendar, &options);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));

    return events;
}

/*========================================================================*/

static void test_calendar_range(void){
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    s_w95_calendar calendar = {.cursor = {2024, 2, 28}};
    const s_w95_calendar_mark marks[] = {{{2024, 3, 2}, 0, true}};
    s_w95_calendar_options options = {.today = {2024, 2, 29}, .range = true, .first_weekday = 6, .week_numbers = true,
        .marks = marks, .mark_count = 1, .minimum = {2024, 2, 1}, .maximum = {2024, 3, 10}};
    s_w95_input right = {.key = {[W95_KEY_RIGHT] = true}};
    s_w95_input enter = {.key = {[W95_KEY_ENTER] = true}};
    calendar_frame(ctx, &calendar, options, (s_w95_input){0});
    calendar_frame(ctx, &calendar, options, (s_w95_input){.key = {[W95_KEY_TAB] = true}});
    assert(calendar_frame(ctx, &calendar, options, enter) == W95_CALENDAR_SELECTED);
    assert(calendar.first.day == 28 && calendar.extending);
    assert(calendar_frame(ctx, &calendar, options, right) == W95_CALENDAR_NAVIGATED && calendar.cursor.day == 29);
    calendar_frame(ctx, &calendar, options, right);
    assert(calendar_frame(ctx, &calendar, options, enter) == W95_CALENDAR_SELECTED);
    assert(calendar.first.month == 2 && calendar.last.month == 3 && calendar.last.day == 1 && !calendar.extending);
    calendar_frame(ctx, &calendar, options, right);
    assert(!calendar_frame(ctx, &calendar, options, enter) && calendar.last.day == 1);
    calendar_frame(ctx, &calendar, options, (s_w95_input){.ctrl = true, .key = {[W95_KEY_PAGE_DOWN] = true}});
    assert(calendar.cursor.day == 10 && calendar.cursor.month == 3);
    options.range = false;
    assert(!calendar_frame(ctx, &calendar, options, (s_w95_input){0}));
    assert(calendar.first.month == calendar.last.month && calendar.first.day == calendar.last.day && !calendar.extending);
    options.mark_count = INT_MAX;
    options.marks = NULL;
    assert(!calendar_frame(ctx, &calendar, options, enter));
    w95_destroy(ctx);
}

/*========================================================================*/

static bool shortcut_conflict(s_w95_shortcut shortcut, void *user){
    (void)user;

    return shortcut.ctrl && shortcut.key == W95_KEY_C;
}

/*========================================================================*/

static bool shortcut_frame(s_w95 *ctx, s_w95_shortcut *shortcut, s_w95_input input){
    w95_begin_frame(ctx, 250, 100, &input);
    bool changed = w95_shortcut_editor(ctx, "Shortcut", shortcut, shortcut_conflict, NULL);
    w95_end_frame(ctx);

    return changed;
}

/*========================================================================*/

static void test_shortcut(void){
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    s_w95_shortcut shortcut = {0};
    char caption[32];
    shortcut_frame(ctx, &shortcut, (s_w95_input){0});
    shortcut_frame(ctx, &shortcut, (s_w95_input){.key = {[W95_KEY_TAB] = true}});
    shortcut_frame(ctx, &shortcut, (s_w95_input){.key = {[W95_KEY_ENTER] = true}});
    assert(!shortcut_frame(ctx, &shortcut, (s_w95_input){.ctrl = true, .key = {[W95_KEY_C] = true}}));
    assert(shortcut_frame(ctx, &shortcut, (s_w95_input){.ctrl = true, .shift = true, .key = {[W95_KEY_F12] = true}}));
    assert(shortcut.assigned && w95_shortcut_format(shortcut, caption, sizeof(caption)) == 14 && !strcmp(caption, "Ctrl+Shift+F12"));
    assert(w95_shortcut_format(shortcut, caption, 5) == 14 && !strcmp(caption, "Ctrl"));
    shortcut_frame(ctx, &shortcut, (s_w95_input){.key = {[W95_KEY_ENTER] = true}});
    assert(shortcut_frame(ctx, &shortcut, (s_w95_input){.key = {[W95_KEY_DELETE] = true}}) && !shortcut.assigned);
    w95_destroy(ctx);
}

/*========================================================================*/

static e_w95_dialog_result prompt_frame(s_w95 *ctx, bool *open, s_w95_prompt *draft, s_w95_input input){
    w95_begin_frame(ctx, 500, 300, &input);
    e_w95_dialog_result result = w95_input_dialog(ctx, "Input", open, true, draft);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));

    return result;
}

/*========================================================================*/

static void test_prompts(void){
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    s_w95_prompt draft = {.kind = W95_PROMPT_INTEGER, .integer = 42};
    bool open = true;
    s_w95_input enter = {.key = {[W95_KEY_ENTER] = true}};
    prompt_frame(ctx, &open, &draft, (s_w95_input){0});
    prompt_frame(ctx, &open, &draft, (s_w95_input){.ctrl = true, .key = {[W95_KEY_A] = true}});
    prompt_frame(ctx, &open, &draft, (s_w95_input){.text = "invalid"});
    assert(prompt_frame(ctx, &open, &draft, enter) == W95_DIALOG_NONE && open && draft.integer == 42);
    prompt_frame(ctx, &open, &draft, (s_w95_input){.ctrl = true, .key = {[W95_KEY_A] = true}});
    prompt_frame(ctx, &open, &draft, (s_w95_input){.text = "-51"});
    assert(prompt_frame(ctx, &open, &draft, enter) == W95_DIALOG_YES && !open && draft.integer == -51);

    //<----- click near the right edge of each expanded button, well beyond its caption.
    open = true;
    prompt_frame(ctx, &open, &draft, (s_w95_input){0});
    prompt_frame(ctx, &open, &draft, (s_w95_input){.mx = 220, .my = 184, .pressed = {true}, .down = {true}});
    assert(prompt_frame(ctx, &open, &draft, (s_w95_input){.mx = 220, .my = 184, .released = {true}}) == W95_DIALOG_YES && !open);

    open = true;
    prompt_frame(ctx, &open, &draft, (s_w95_input){0});
    prompt_frame(ctx, &open, &draft, (s_w95_input){.mx = 390, .my = 184, .pressed = {true}, .down = {true}});
    assert(prompt_frame(ctx, &open, &draft, (s_w95_input){.mx = 390, .my = 184, .released = {true}}) == W95_DIALOG_CANCEL && !open);

    open = true;
    w95_begin_frame(ctx, 500, 300, NULL);
    assert(w95_progress_dialog(ctx, "Progress", &open, false, "Working", -1, false) == W95_DIALOG_NONE && open);
    w95_end_frame(ctx);
    w95_begin_frame(ctx, 500, 300, NULL);
    assert(w95_progress_dialog(ctx, "Progress", &open, false, "Done", 1, false) == W95_DIALOG_YES && !open);
    w95_end_frame(ctx);
    w95_destroy(ctx);
}

typedef struct{
    int volume;
    float gain;
    bool visited;
    int hits;
    int drawn[2];
    s_w95_section sections[2];
} s_organizer_test;

/*========================================================================*/

static void test_link_hit(void *user){
    ++((s_organizer_test *)user)->hits;
}

/*========================================================================*/

static void test_section_content(s_w95 *ctx, int section, void *user){
    s_organizer_test *test = user;
    ++test->drawn[section];
    w95_label(ctx, "Content");
}

/*========================================================================*/

static void organizer_frame(s_w95 *ctx, s_organizer_test *test, s_w95_input input, bool disabled){
    w95_begin_frame(ctx, 420, 400, &input);
    w95_set_disabled(ctx, disabled);
    test_layout_fixture(ctx, (s_w95_rect){0, 0, 60, 60});
    w95_dial_int(ctx, "Volume", &test->volume, 0, 10, 2, (s_w95_dial_options){.ticks = 6, .show_value = true});
    test_layout_fixture(ctx, (s_w95_rect){70, 0, 60, 60});
    w95_dial_float(ctx, "Gain", &test->gain, -1.0f, 1.0f, 0.25f, (s_w95_dial_options){0});
    test_layout_fixture(ctx, (s_w95_rect){144, 0, 96, 24});
    w95_hyperlink(ctx, "Open", &test->visited, test_link_hit, test);
    test_layout_fixture(ctx, (s_w95_rect){0, 84, 180, 160});
    w95_toolbox(ctx, "Panels", test->sections, 2, true, test_section_content, test);
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 32, .policy = W95_SIZE_FIXED}, .y = {.preferred = 10, .policy = W95_SIZE_FIXED}});
    w95_activity(ctx, 8);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));
}

/*========================================================================*/

static void test_organizers(void){
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    s_organizer_test test = {.sections = {{.label = "First", .size = {.preferred = 48, .policy = W95_SIZE_FIXED}}, {.label = "Second", .size = {.preferred = 48, .policy = W95_SIZE_FIXED}}}};
    organizer_frame(ctx, &test, (s_w95_input){.mx = 28, .my = 28, .wheel_y = 2}, false);
    assert(test.volume == 4 && !w95_input(ctx)->wheel_y);
    organizer_frame(ctx, &test, (s_w95_input){.mx = 92, .my = 24, .wheel_y = -2}, false);
    assert(test.gain == -0.5f);
    organizer_frame(ctx, &test, (s_w95_input){.mx = 80, .my = 30, .pressed = {true}, .down = {true}}, false);
    assert(test.gain == -0.75f);
    organizer_frame(ctx, &test, (s_w95_input){.mx = 120, .my = 30, .released = {true}}, false);
    assert(test.gain == 0.75f);
    organizer_frame(ctx, &test, (s_w95_input){.mx = 28, .my = 28, .wheel_y = 2}, true);
    assert(test.volume == 4);
    organizer_frame(ctx, &test, (s_w95_input){.mx = 160, .my = 12, .pressed = {true}, .down = {true}}, false);
    organizer_frame(ctx, &test, (s_w95_input){.mx = 160, .my = 12, .released = {true}}, false);
    assert(test.visited && test.hits == 1);
    organizer_frame(ctx, &test, (s_w95_input){.key = {[W95_KEY_ENTER] = true}}, false);
    assert(test.hits == 2);
    organizer_frame(ctx, &test, (s_w95_input){.mx = 30, .my = 94, .pressed = {true}, .down = {true}}, false);
    organizer_frame(ctx, &test, (s_w95_input){.mx = 30, .my = 94, .released = {true}}, false);
    assert(test.sections[0].expanded && test.drawn[0] == 1 && !test.drawn[1]);
    organizer_frame(ctx, &test, (s_w95_input){.mx = 30, .my = 176, .pressed = {true}, .down = {true}}, false);
    organizer_frame(ctx, &test, (s_w95_input){.mx = 30, .my = 176, .released = {true}}, false);
    assert(!test.sections[0].expanded && test.sections[1].expanded);
    w95_destroy(ctx);
}

/*========================================================================*/

static bool test_folder_listing(void *user, int directory, s_w95_file_listing *listing){
    (void)user;

    if(directory != 17){
        return false;
    }

    *listing = (s_w95_file_listing){.location = "Archive", .parent = -1};

    return true;
}

/*========================================================================*/

static void test_folder_and_find(void){
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    int directory = 17;
    bool open = true;
    s_w95_input enter = {.key = {[W95_KEY_ENTER] = true}};
    w95_begin_frame(ctx, 480, 360, NULL);
    assert(!w95_directory_dialog(ctx, "Folder", &open, true, &directory, test_folder_listing, NULL));
    w95_end_frame(ctx);
    w95_begin_frame(ctx, 480, 360, &enter);
    assert(w95_directory_dialog(ctx, "Folder", &open, true, &directory, test_folder_listing, NULL) == W95_DIALOG_YES && directory == 17);
    w95_end_frame(ctx);
    open = true;
    char query[32] = "code", replacement[32] = "source";
    s_w95_find draft = {query, sizeof(query), replacement, sizeof(replacement), true, true};
    w95_begin_frame(ctx, 480, 360, NULL);
    assert(!w95_find_dialog(ctx, "Find", &open, false, &draft));
    w95_end_frame(ctx);
    w95_begin_frame(ctx, 480, 360, &enter);
    assert(w95_find_dialog(ctx, "Find", &open, false, &draft) == W95_FIND_NEXT && open);
    w95_end_frame(ctx);
    w95_begin_frame(ctx, 480, 360, &(s_w95_input){.key = {[W95_KEY_ESCAPE] = true}});
    assert(w95_find_dialog(ctx, "Find", &open, false, &draft) == W95_FIND_CLOSED && !open);
    w95_end_frame(ctx);

    //<----- find without replacement uses both halves of the action row.
    open = true;
    draft.replacement = NULL;
    w95_begin_frame(ctx, 480, 360, NULL);
    assert(!w95_find_dialog(ctx, "Search", &open, false, &draft));
    w95_end_frame(ctx);
    w95_begin_frame(ctx, 480, 360, &(s_w95_input){.mx = 215, .my = 226, .pressed = {true}, .down = {true}});
    assert(!w95_find_dialog(ctx, "Search", &open, false, &draft));
    w95_end_frame(ctx);
    w95_begin_frame(ctx, 480, 360, &(s_w95_input){.mx = 215, .my = 226, .released = {true}});
    assert(w95_find_dialog(ctx, "Search", &open, false, &draft) == W95_FIND_NEXT && open);
    w95_end_frame(ctx);
    w95_destroy(ctx);
}

/*========================================================================*/

static void test_completion_reorder_and_tab(void){
    const int reverse[] = {4, 3, 2, 1, 0};
    s_completion_test t = {.selected = -1, .options = {.revision = 1, .no_results = "No rows"}};
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    completion_frame(ctx, &t, (s_w95_input){0});
    completion_frame(ctx, &t, (s_w95_input){.key = {[W95_KEY_TAB] = true}});
    completion_frame(ctx, &t, (s_w95_input){.text = "eur"});
    completion_frame(ctx, &t, (s_w95_input){.key = {[W95_KEY_DOWN] = true}});
    t.options.order = reverse;
    completion_frame(ctx, &t, (s_w95_input){.key = {[W95_KEY_ENTER] = true}});
    assert(t.selected == 0 && !strcmp(t.text, "BTC-EUR"));
    completion_frame(ctx, &t, (s_w95_input){.ctrl = true, .key = {[W95_KEY_A] = true}});
    completion_frame(ctx, &t, (s_w95_input){.text = "btc"});
    completion_frame(ctx, &t, (s_w95_input){.key = {[W95_KEY_DOWN] = true}});
    t.options.case_sensitive = true;
    completion_frame(ctx, &t, (s_w95_input){.key = {[W95_KEY_ENTER] = true}});
    assert(t.selected == -1 && !strcmp(t.text, "btc"));
    completion_frame(ctx, &t, (s_w95_input){.ctrl = true, .key = {[W95_KEY_A] = true}});
    completion_frame(ctx, &t, (s_w95_input){.text = "ETH"});
    completion_frame(ctx, &t, (s_w95_input){.key = {[W95_KEY_TAB] = true}});
    completion_frame(ctx, &t, (s_w95_input){.text = "next"});
    assert(!strcmp(t.text, "ETH") && !strcmp(t.next_field, "next"));
    w95_destroy(ctx);
}

/*========================================================================*/

void test_extended_controls(void){
    test_completion();
    test_completion_reorder_and_tab();
    test_calendar_range();
    test_shortcut();
    test_prompts();
    test_organizers();
    test_folder_and_find();
}
