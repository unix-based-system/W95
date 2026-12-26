#ifdef __EMSCRIPTEN__

/*========================================================================*/

//<----- a newer selection or a closed demo invalidates any outstanding browser read.
EM_JS(void, demo_web_files, (void *state, size_t limit, int fonts), {
    const input = document.getElementById(fonts ? 'font-file' : 'image-file');
    const load = Module[fonts ? '_demo_web_font' : '_demo_web_image'];
    let serial = 0;
    const select = async event => {
        const picker = event.currentTarget;
        const file = picker.files[0];
        picker.value = "";
        picker.ownerDocument.querySelector('canvas').focus();
        if(!file){
            return;
        }

        const ticket = ++serial;
        if(file.size > limit){
            load(state, 0, limit + 1, 0);
            return;
        }

        let buffer;
        try {
            buffer = await file.arrayBuffer();
        } catch {
            buffer = null;
        }
        if(input.onchange !== select || ticket !== serial){
            return;
        }

        const bytes = buffer ? _malloc(file.size || 1) : 0;
        const name = stringToNewUTF8(file.name);
        try {
            if(bytes){
                HEAPU8.set(new Uint8Array(buffer), bytes);
            }
            load(state, bytes, file.size, name);
        } finally {
            _free(name);
            _free(bytes);
        }
    };
    input.onchange = state ? select : null;
})

/*========================================================================*/

//<----- the document that received the gesture must also own its file chooser.
EM_JS(void, demo_web_choose, (int fonts), {
    const input = document.getElementById(fonts ? 'font-file' : 'image-file');
    const windows = Module['w95Windows'];
    const popup = windows && windows.get(windows.active);

    if(!popup || !popup.page.hasFocus()){
        input.click();
        return;
    }

    let picker = popup.page.getElementById(input.id);

    if(!picker){
        picker = popup.page.importNode(input, false);
        popup.page.body.appendChild(picker);
    }

    picker.onchange = input.onchange;
    picker.click();
})

#else
//<----- the native demo uses the directory interfaces shared by posix and mingw-w64.
#include <dirent.h>
#include <strings.h>
#include <sys/stat.h>
#include <unistd.h>

enum{
    DEMO_IMAGE_PATH = 4096,
    DEMO_IMAGE_NAME = 256
};

typedef struct{
    char name[DEMO_IMAGE_NAME];
    bool folder;
} s_demo_image_entry;

typedef struct{
    char path[DEMO_IMAGE_PATH];
    char selection[DEMO_IMAGE_PATH];
    char name[DEMO_IMAGE_NAME];
    char error[128];
    s_demo_image_entry *entries;
    const char **names;
    int *directories;
    int count;
    int directory;
    bool open;
    bool fonts;
    s_w95_image folder_image;
    s_w95_image file_image;
} s_demo_image_picker;

/*========================================================================*/

static void demo_image_picker_destroy(s_demo_image_picker *p){
    free(p->entries);
    free(p->names);
    free(p->directories);
    p->entries = NULL;
    p->names = NULL;
    p->directories = NULL;
    p->count = 0;
}

/*========================================================================*/

static int demo_image_entry_order(const void *a, const void *b){
    const s_demo_image_entry *left = a, *right = b;

    if(left->folder != right->folder){
        return left->folder ? -1 : 1;
    }

    return strcasecmp(left->name, right->name);
}

/*========================================================================*/

static bool demo_picker_filename(const char *name, bool fonts){
    const char *suffix = strrchr(name, '.');

    if(fonts){
        return suffix && (!strcasecmp(suffix, ".ttf") || !strcasecmp(suffix, ".ttc") || !strcasecmp(suffix, ".otf"));
    }

    return suffix && (!strcasecmp(suffix, ".png") || !strcasecmp(suffix, ".jpg") || !strcasecmp(suffix, ".jpeg"));
}

/*========================================================================*/

static bool demo_image_join(char *out, const char *path, const char *name, bool folder){
    int length = snprintf(out, DEMO_IMAGE_PATH, "%s%s%s", path, name, folder ? "/" : "");

    return length >= 0 && length < DEMO_IMAGE_PATH;
}

/*========================================================================*/

//<----- cache one folder for all frames. keep the previous listing intact if navigation fails.
static bool demo_image_scan(s_demo_image_picker *p, const char *path, int directory){
    DIR *dir = opendir(path);

    if(!dir){
        return false;
    }

    struct dirent *entry;
    s_demo_image_entry *entries = NULL;
    int count = 0, capacity = 0;
    bool ok = true;

    while((entry = readdir(dir))){
        const char *name = entry->d_name;
        char full[DEMO_IMAGE_PATH];

        if(name[0] == '.' || strlen(name) >= DEMO_IMAGE_NAME || !demo_image_join(full, path, name, false)){
            continue;
        }

        struct stat info;

        if(stat(full, &info) || (!S_ISDIR(info.st_mode) && !(S_ISREG(info.st_mode) && demo_picker_filename(name, p->fonts)))){
            continue;
        }

        if(count == capacity){
            if(capacity > INT_MAX / 4 || (size_t)capacity > SIZE_MAX / 2 / sizeof(*entries)){
                ok = false;
                break;
            }

            capacity = capacity ? capacity * 2 : 32;
            s_demo_image_entry *grown = realloc(entries, (size_t)capacity * sizeof(*entries));

            if(!grown){
                ok = false;
                break;
            }

            entries = grown;
        }

        memcpy(entries[count].name, name, strlen(name) + 1);
        entries[count++].folder = S_ISDIR(info.st_mode);
    }

    closedir(dir);
    const char **names = count ? malloc((size_t)count * sizeof(*names)) : NULL;
    int *directories = count ? malloc((size_t)count * sizeof(*directories)) : NULL;

    if(!ok || (count && (!names || !directories))){
        free(entries);
        free(names);
        free(directories);
        return false;
    }

    if(count > 1){
        qsort(entries, (size_t)count, sizeof(*entries), demo_image_entry_order);
    }

    //<----- opposite parity keeps the current directory id distinct from all navigation targets.
    for(int i = 0; i < count; ++i){
        names[i] = entries[i].name;
        directories[i] = entries[i].folder ? 2 * (i + 1) + !(directory & 1) : -1;
    }

    demo_image_picker_destroy(p);
    p->entries = entries;
    p->names = names;
    p->directories = directories;
    p->count = count;
    p->directory = directory;
    memmove(p->path, path, strlen(path) + 1);

    return true;
}

/*========================================================================*/

static void demo_image_picker_open(s_demo_image_picker *p){
    char path[DEMO_IMAGE_PATH];

    if(p->path[0] && demo_image_scan(p, p->path, 0)){
        p->name[0] = 0;
        p->open = true;
        return;
    }

    if(!getcwd(path, sizeof(path) - 1)){
        snprintf(p->error, sizeof(p->error), "Cannot find the current folder.");
        return;
    }

#ifdef _WIN32
    for(char *c = path; *c; ++c){
        if(*c == '\\'){
            *c = '/';
        }
    }
#endif

    if(path[strlen(path) - 1] != '/'){
        strcat(path, "/");
    }

    p->name[0] = 0;
    p->open = demo_image_scan(p, path, 0);

    if(!p->open){
        snprintf(p->error, sizeof(p->error), "Cannot read the current folder.");
    }
}

/*========================================================================*/

static bool demo_image_listing(void *user, int directory, s_w95_file_listing *listing){
    s_demo_image_picker *p = user;

    if(directory != p->directory){
        char path[DEMO_IMAGE_PATH];
        int row = directory / 2 - 1;

        if(directory < 2){
            memcpy(path, p->path, strlen(p->path) + 1);
            path[strlen(path) - 1] = 0;
            char *slash = strrchr(path, '/');

            if(!slash){
                return false;
            }

            slash[1] = 0;
        }else if(row >= p->count || p->directories[row] != directory || !demo_image_join(path, p->path, p->names[row], true)){
            return false;
        }

        if(!demo_image_scan(p, path, directory)){
            return false;
        }
    }

    bool root = strchr(p->path, '/') == p->path + strlen(p->path) - 1;
    *listing = (s_w95_file_listing){.location = p->path, .parent = root ? -1 : !(directory & 1),
        .count = p->count, .names = p->names, .directories = p->directories, .folder_image = p->folder_image, .file_image = p->file_image};

    return true;
}

/*========================================================================*/

static const char *demo_image_picker_dialog(s_w95 *ctx, s_demo_image_picker *p, s_w95_image folder, s_w95_image file){
    if(!p->open){
        return NULL;
    }

    p->folder_image = folder;
    p->file_image = file;
    const char *title = p->fonts ? "Open TrueType font" : "Open PNG or JPEG";
    e_w95_dialog_result result = w95_file_dialog(ctx, title, &p->open, W95_FILE_OPEN, &p->directory,
                                                p->name, sizeof(p->name), demo_image_listing, p);

    if(!p->open){
        demo_image_picker_destroy(p);
    }

    return result == W95_DIALOG_YES && demo_image_join(p->selection, p->path, p->name, false) ? p->selection : NULL;
}
#endif
