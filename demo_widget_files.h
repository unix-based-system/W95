enum{
    DEMO_FILE_FOLDERS = 2,
    DEMO_FILE_SLOTS = 8,
    DEMO_FILE_NAME_CAP = 64
};

typedef struct{
    char name[DEMO_FILE_NAME_CAP];
    char text[384];
} s_demo_document;

typedef struct{
    s_demo_document docs[DEMO_FILE_FOLDERS][DEMO_FILE_SLOTS];
    s_demo_document editor;
    int count[DEMO_FILE_FOLDERS];
    int directory;
    char name[DEMO_FILE_NAME_CAP];
    char status[120];
    const char *names[DEMO_FILE_SLOTS + 1];
    int directories[DEMO_FILE_SLOTS + 1];
    s_w95_image folder_image;
    s_w95_image file_image;
    e_w95_file_mode mode;
    bool open;
} s_demo_widget_files;

/*========================================================================*/

static void demo_widget_files_init(s_demo_widget_files *state){
    *state = (s_demo_widget_files){
        .docs = {{{"Welcome.txt", "Welcome to the document editor."}}, {{"Example.txt", "A note in the Notes folder."}}},
        .count = {1, 1}, .editor = {"Untitled.txt", ""}
    };
}

/*========================================================================*/

static bool demo_widget_file_listing(void *user, int directory, s_w95_file_listing *listing){
    s_demo_widget_files *state = user;

    if(directory < 0 || directory >= DEMO_FILE_FOLDERS){
        return false;
    }

    static const char *const locations[] = {"Documents", "Notes"};
    static const int ids[] = {0, 1};
    static const s_w95_breadcrumb path[] = {
        {.label = "Documents", .directory = 0, .siblings = locations, .sibling_ids = ids, .sibling_count = 2},
        {.label = "Notes", .directory = 1}
    };
    int count = 0;

    if(!directory){
        state->names[count] = "Notes";
        state->directories[count++] = 1;
    }

    for(int i = 0; i < state->count[directory]; ++i){
        state->names[count] = state->docs[directory][i].name;
        state->directories[count++] = -1;
    }

    *listing = (s_w95_file_listing){.location = directory ? "Documents / Notes" : "Documents",
        .parent = directory ? 0 : -1, .count = count, .names = state->names, .directories = state->directories,
        .folder_image = state->folder_image, .file_image = state->file_image, .breadcrumbs = path, .breadcrumb_count = directory ? 2 : 1};

    return true;
}

/*========================================================================*/

static void demo_widget_files(s_w95 *ctx, s_demo_widget_files *state){
    w95_label(ctx, state->editor.name);
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = W95_FONT_LINE * 6, .policy = W95_SIZE_FIXED}});
    w95_edit(ctx, "Document contents", state->editor.text, sizeof(state->editor.text), true);
    bool open = w95_button(ctx, "Open...");

    bool save = w95_button(ctx, "Save As...");

    if(open || save){
        state->mode = save ? W95_FILE_SAVE : W95_FILE_OPEN;
        snprintf(state->name, sizeof(state->name), "%s", save ? state->editor.name : "");
        state->open = true;
    }

    w95_label(ctx, state->status[0] ? state->status : "Documents are stored for this demo session.");
}

/*========================================================================*/

static void demo_widget_file_dialog(s_w95 *ctx, s_demo_widget_files *state, s_w95_image folder, s_w95_image file){
    state->folder_image = folder;
    state->file_image = file;
    const char *title = state->mode == W95_FILE_OPEN ? "Open document" : "Save document as";

    if(w95_file_dialog(ctx, title, &state->open, state->mode, &state->directory, state->name, sizeof(state->name), demo_widget_file_listing, state) != W95_DIALOG_YES){
        return;
    }

    int *count = &state->count[state->directory];
    s_demo_document *docs = state->docs[state->directory];
    int i = 0;

    while(i < *count && strcmp(docs[i].name, state->name)){
        ++i;
    }

    if(state->mode == W95_FILE_OPEN){
        if(i < *count){
            state->editor = docs[i];
        }
    }else{
        if(i == DEMO_FILE_SLOTS){
            snprintf(state->status, sizeof(state->status), "This demo folder is full.");
            return;
        }

        if(i == *count){
            ++*count;
        }

        snprintf(state->editor.name, sizeof(state->editor.name), "%s", state->name);
        docs[i] = state->editor;
    }

    snprintf(state->status, sizeof(state->status), "%s %s", state->mode == W95_FILE_OPEN ? "Opened" : "Saved", state->editor.name);
}
