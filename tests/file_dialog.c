#include "../w95.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef struct{
    bool open;
    e_w95_file_mode mode;
    int directory;
    char name[64];
    double time;
} s_file_test;

/*========================================================================*/

static bool test_files(void *user, int directory, s_w95_file_listing *listing){
    (void)user;
    static const char *const root[] = {"Plans.txt", "Notes.txt", "Projects", "Offline"};
    static const int directories[] = {-1, -1, 1, 2};
    static const char *const projects[] = {"Sketch.txt"};

    switch(directory){
        case 0:
            *listing = (s_w95_file_listing){.location = "Desktop", .parent = -1, .count = 4, .names = root, .directories = directories};
            return true;
        case 1:
            *listing = (s_w95_file_listing){.location = "Desktop/Projects", .parent = 0, .count = 1, .names = projects};
            return true;
        default:
            return false;
    }
}

/*========================================================================*/

static e_w95_dialog_result file_frame(s_w95 *ctx, s_file_test *t, s_w95_input input){
    input.time = (t->time += 0.5);
    w95_begin_frame(ctx, 500, 400, &input);
    e_w95_dialog_result result = w95_file_dialog(ctx, "Choose file", &t->open, t->mode, &t->directory, t->name, sizeof(t->name), test_files, NULL);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));

    return result;
}

/*========================================================================*/

static e_w95_dialog_result file_click(s_w95 *ctx, s_file_test *t, int x, int y){
    assert(file_frame(ctx, t, (s_w95_input){.mx = x, .my = y, .pressed = {true}, .down = {true}}) == W95_DIALOG_NONE);

    return file_frame(ctx, t, (s_w95_input){.mx = x, .my = y, .released = {true}});
}

/*========================================================================*/

static void file_type(s_w95 *ctx, s_file_test *t, const char *name){
    assert(file_click(ctx, t, 80, 298) == W95_DIALOG_NONE);
    assert(file_frame(ctx, t, (s_w95_input){.ctrl = true, .key = {[W95_KEY_A] = true}}) == W95_DIALOG_NONE);
    s_w95_input text = {0};
    snprintf(text.text, sizeof(text.text), "%s", name);
    assert(file_frame(ctx, t, text) == W95_DIALOG_NONE);
    assert(!strcmp(t->name, name));
}

/*========================================================================*/

static void file_type_match(s_w95 *ctx, s_file_test *t, const char *name){
    file_type(ctx, t, name);
    //<----- enter accepts the suggestion before the user chooses the dialog action.
    assert(file_frame(ctx, t, (s_w95_input){.key = {[W95_KEY_ENTER] = true}}) == W95_DIALOG_NONE && t->open);
}

/*========================================================================*/

void test_file_dialog(void){
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    s_file_test t = {.open = true, .mode = W95_FILE_OPEN};
    s_w95_input enter = {.key = {[W95_KEY_ENTER] = true}};
    s_w95_input escape = {.key = {[W95_KEY_ESCAPE] = true}};
    assert(file_frame(ctx, &t, (s_w95_input){0}) == W95_DIALOG_NONE);
    w95_bind_icon_atlas(ctx, 19);
    assert(file_frame(ctx, &t, (s_w95_input){0}) == W95_DIALOG_NONE);
    s_w95_draw_data draw = w95_draw_data(ctx);
    s_w95_image folder = w95_stock_icon(ctx, W95_ICON_FOLDER, 24, 1);
    s_w95_image page = w95_stock_icon(ctx, W95_ICON_PAGE, 24, 1);
    int folders = 0, pages = 0;

    for(size_t i = 0; i < draw.command_count; ++i){
        const s_w95_command *cmd = &draw.commands[i];

        if(cmd->texture == 19){
            for(size_t j = 0; j < cmd->count; j += 6){
                const s_w95_vertex *v = &draw.vertices[draw.indices[cmd->first + j]];
                folders += v->u == folder.u0 && v->v == folder.v0;
                pages += v->u == page.u0 && v->v == page.v0;
            }
        }
    }

    assert(folders == 2 && pages == 2);
    file_type(ctx, &t, "Missing.txt");
    assert(file_frame(ctx, &t, enter) == W95_DIALOG_NONE && t.open);
    file_type_match(ctx, &t, "Notes.txt");
    //<----- the outer part of each button cell must also respond to clicks.
    assert(file_click(ctx, &t, 220, 323) == W95_DIALOG_YES && !t.open && t.directory == 0);
    assert(!strcmp(t.name, "Notes.txt"));

    t.open = true;
    t.mode = W95_FILE_SAVE;
    assert(file_frame(ctx, &t, (s_w95_input){0}) == W95_DIALOG_NONE);
    file_type(ctx, &t, "New.txt");
    assert(file_click(ctx, &t, 62, 323) == W95_DIALOG_YES && !t.open);

    t.open = true;
    assert(file_frame(ctx, &t, (s_w95_input){0}) == W95_DIALOG_NONE);
    file_type_match(ctx, &t, "Notes.txt");
    assert(file_click(ctx, &t, 62, 323) == W95_DIALOG_NONE && t.open);
    file_type_match(ctx, &t, "Plans.txt");
    assert(file_click(ctx, &t, 62, 323) == W95_DIALOG_NONE && t.open);
    assert(file_click(ctx, &t, 62, 323) == W95_DIALOG_YES && !t.open);
    assert(!strcmp(t.name, "Plans.txt"));

    t.mode = W95_FILE_OPEN;
    t.open = true;
    assert(file_frame(ctx, &t, (s_w95_input){0}) == W95_DIALOG_NONE);
    assert(file_click(ctx, &t, 285, 139) == W95_DIALOG_NONE && !strcmp(t.name, "Projects"));
    assert(file_frame(ctx, &t, enter) == W95_DIALOG_NONE && t.open && t.directory == 1 && !t.name[0]);
    assert(file_click(ctx, &t, 220, 96) == W95_DIALOG_NONE && t.directory == 0);
    file_type_match(ctx, &t, "Offline");
    assert(file_click(ctx, &t, 62, 323) == W95_DIALOG_NONE && t.open && t.directory == 0);
    assert(file_frame(ctx, &t, escape) == W95_DIALOG_CANCEL && !t.open);
    assert(file_frame(ctx, &t, enter) == W95_DIALOG_NONE);

    t.open = true;
    assert(file_frame(ctx, &t, (s_w95_input){0}) == W95_DIALOG_NONE);
    assert(file_click(ctx, &t, 430, 323) == W95_DIALOG_CANCEL && !t.open);
    w95_destroy(ctx);
}
