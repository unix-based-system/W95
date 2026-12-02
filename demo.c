//<----- a self-contained desktop sample. the simulated drive contains generated records.
#define W95_IMPLEMENTATION
#define W95_GLFW_OPENGL
#include "w95.h"
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#include <emscripten/html5.h>
#endif

enum{
    ICON_COMPUTER,
    ICON_DRIVE,
    ICON_FOLDER,
    ICON_DISPLAY,
    ICON_PAGE,
    ICON_NETWORK,
    ICON_CHART,
    ICON_COUNT
};

enum{
    CMD_COMPUTER = 1,
    CMD_DRIVE,
    CMD_DISPLAY,
    CMD_DETAILS,
    CMD_ABOUT,
    CMD_EXIT,
    CMD_TEAL,
    CMD_GREY,
    CMD_MARINE,
    CMD_GRID,
    CMD_GALLERY,
    CMD_WIDGETS,
    CMD_CASCADE,
    CMD_TILE_H,
    CMD_TILE_V,
    CMD_RESTORE
};

enum{
    FILE_COUNT = 4096
};
#define COMPUTER_TITLE "My Computer"
#define DRIVE_TITLE "Local Disk (C:)"
#define DISPLAY_TITLE "Display Properties"
#define GALLERY_TITLE "Plot Gallery"

typedef struct{
    char name[32];
    int kind;
    int kb;
    bool archived;
} s_demo_file;

typedef struct{
    bool details;
    bool grid;
    bool preview;
    bool extra_tab;
    bool stripes;
    bool window_shadows;
    int pattern;
    int color;
    int archive;
    int spacing;
    s_w95_color custom_color;
    float intensity;
    float zoom;
    char machine[48];
    char note[256];
} s_demo_settings;

/*========================================================================*/

//<----- start each demo window inside the workspace, including on small logical desktops.
static s_w95_rect demo_window_initial(s_w95_rect area, s_w95_rect bounds){
    bounds.w = (int)fmax(0, fmin(bounds.w, area.w));
    bounds.h = (int)fmax(0, fmin(bounds.h, area.h));
    bounds.x = (int)fmax(area.x, fmin(bounds.x, area.x + area.w - bounds.w));
    bounds.y = (int)fmax(area.y, fmin(bounds.y, area.y + area.h - bounds.h));

    return bounds;
}

#include "demo_gallery.h"
#include "demo_widgets.h"

typedef struct{
    GLFWwindow *window;
    s_w95_texture icons;
    s_w95_texture patterns;
    s_demo_file files[FILE_COUNT];
    int file_rows[FILE_COUNT];
    int file_count;
    uint8_t icon_selection[(FILE_COUNT + 7) / 8];
    int drive_view;
    int selected_icons;
    s_w95_tree_node folders[4];
    int folder;
    int folder_width;
    s_w95_column columns[4];
    s_w95_table_state table;
    s_demo_settings applied;
    s_demo_settings staged;
    s_demo_gallery gallery;
    s_demo_widgets widgets;
    bool computer;
    bool drive;
    bool display;
    bool about;
    int tab;
    int icon;
    int scale;
    char message[320];
    char status[128];
    char password[48];
    double fps;
    double gui_ms;
    double render_ms;
    s_w95_draw_data last;
} s_demo;

typedef struct{
    GLFWwindow *window;
    s_w95 *ctx;
    s_w95_glfw *backend;
    s_demo *app;
    bool smoke;
    bool widgets_smoke;
    bool gallery_smoke;
    int requested_scale;
    int frames;
    int result;
#ifdef __EMSCRIPTEN__
    GLFWkeyfun key;
    const char *paste;
#else
    bool settle;
    double hover_deadline;
#endif
    double last_frame;
} s_demo_loop;

static const char *const demo_kinds[] = {"File folder", "Text document", "Bitmap image", "Application"};
static const char *const demo_patterns[] = {"(None)", "Brick", "Crosshatch", "Dots", "Grid", "Tiles", "Weave", "Wide stripes", "Diagonal", "Fine mesh"};
static const char *const demo_colors[] = {"Windows Standard", "Storm Grey", "Marine Blue", "Spruce", "Plum", "Custom"};
static const s_w95_color demo_swatches[] = {0x008080ffu, 0x808080ffu, 0x365880ffu, 0x36715bffu, 0x785978ffu};

enum{
    DEMO_TEAL,
    DEMO_GREY,
    DEMO_MARINE_BLUE,
    DEMO_CUSTOM_COLOR = sizeof(demo_swatches) / sizeof(demo_swatches[0])
};

/*========================================================================*/

//<----- original 16 by 16 indexed-color artwork. each icon occupies one atlas subregion.
static const char *const demo_art[ICON_COUNT][16] = {
    {
        "  kkkkkkkkkkk   ", "  kWWWWWWWWWSk  ", "  kWkkkkkkkWSk  ", "  kWkbbbcCkWSk  ",
        "  kWkbbcCCkWSk  ", "  kWkbcCCCkWSk  ", "  kWkcCCCWkWSk  ", "  kWkkkkkkkWSk  ",
        "  kWSSSSSSSWSk  ", "  kSSSSSSSSSSk  ", "   kkkkSSkkkk   ", " kWWWWWWWWWWWk  ",
        " kWSSSSSSSSSSSk ", " kWSSSkkkkkGSsk ", " kssssssssssssk ", "  kkkkkkkkkkkkk "
    },{
        "                ", "                ", "     kkkkkkkkk  ", "    kWWWWWWWSsk ",
        "   kWWWWWWWSssk ", "  kWWWWWWWSSssk ", " kWWWWWWWSSSSsk ", "kWWWWWWWWWWWssk ",
        "kWSSSSSSSSSSSsk ", "kWSkkkkkkkSSGsk ", "kWSSSSSSSSSSssk ", "kssssssssssssk  ",
        " kkkkkkkkkkkk   ", "                ", "                ", "                "
    },{
        "                ", "                ", "  kkkkk         ", " kWYYYWkkkkkk   ",
        " kWYYYYYYYYYsk  ", " kWYYYYYYYYYsk  ", " kWkkkkkkkkkkkk ", " kWkWWWWWWWWWYk ",
        " kkWYYYYYYYYYsk ", " kWYYYYYYYYYsk  ", " kWYYYYYYYYYsk  ", " kYYYYYYYYYsk   ",
        " ksYYYYYYYssk   ", " ksssssssssk    ", "  kkkkkkkkk     ", "                "
    },{
        " kkkkkkkkkkkk   ", " kWWWWWWWWWWsk  ", " kWsssssssssSk  ", " kWskbbbbbcSsk  ",
        " kWskbbcCCCSsk  ", " kWskbbCWWCSsk  ", " kWskbcCWCCSsk  ", " kWskcCCCCCSsk  ",
        " kWsSSSSSSSSsk  ", " kWSSSSSSGSSsk  ", " ksssssssssssk  ", "  kkkkkSskkkk   ",
        "     kWSSsk     ", "    kWWSSssk    ", "    kssssssk    ", "     kkkkkk     "
    },{
        "   kkkkkkkk     ", "   kWWWWWWsk    ", "   kWWWWWWsWk   ", "   kWWWWWWsssk  ",
        "   kWWWWWWWWWk  ", "   kWbbbbbbWWk  ", "   kWWWWWWWWWk  ", "   kWsssssssWk  ",
        "   kWWWWWWWWWk  ", "   kWsssssssWk  ", "   kWWWWWWWWWk  ", "   kWsssssWWWk  ",
        "   kWWWWWWWWWk  ", "   kWWWWWWWWWk  ", "   ksssssssssk  ", "   kkkkkkkkkkk  "
    },{
        " kkkkkkkk       ", " kWWWWWSsk      ", " kWkbbbWsk      ", " kWkbcCWsk      ",
        " kWkCCCWsk      ", " kWSSSSSsk      ", "  kkkkkkk       ", "  kWSSssk       ",
        "   kkkkkskkkkk  ", "      k kWCCWsk ", "      k kWCCWsk ", "      k kWSSSsk ",
        "  kkkkWk kkkkk  ", "  bbbWWWbbkWsk  ", "      W   kkkk  ", "                "
    },{
        "   kkkkkkkkkk   ", "   kWWWWWWWSWk  ", "   kWWWWWWWsSk  ", "   kWWWWWWWkkk  ",
        "   kWWWWWWWWWk  ", "   kWWWWWbbWWk  ", "   kWWWWWbbWWk  ", "   kWWbbWbbWWk  ",
        "   kWWbbWbbWWk  ", "   kWGbbWbbWWk  ", "   kWGbbWbbWWk  ", "   kWkkkkkkWWk  ",
        "   kWWWWWWWWWk  ", "   kWWWWWWWWWk  ", "   ksssssssssk  ", "   kkkkkkkkkkk  "
    }
};

/*========================================================================*/

static s_w95_color demo_pixel(char p){
    switch(p){
        case 'k': return 0x101010ffu;
        case 'W': return 0xffffffffu;
        case 'S': return 0xc0c0c0ffu;
        case 's': return 0x808080ffu;
        case 'Y': return 0xffff80ffu;
        case 'G': return 0x20dd40ffu;
        case 'b': return 0x000080ffu;
        case 'c': return 0x008080ffu;
        case 'C': return 0x55ddddffu;
        default: return 0u;
    }
}

/*========================================================================*/

static s_w95_texture demo_atlas(s_w95_glfw *backend){
    uint8_t pixels[16 * ICON_COUNT * 16 * 4];

    for(int y = 0; y < 16; ++y){
        for(int icon = 0; icon < ICON_COUNT; ++icon){
            for(int x = 0; x < 16; ++x){
                s_w95_color c = demo_pixel(demo_art[icon][y][x]);
                size_t i = (size_t)(y * ICON_COUNT * 16 + icon * 16 + x) * 4u;
                pixels[i] = (uint8_t)(c >> 24);
                pixels[i + 1] = (uint8_t)(c >> 16);
                pixels[i + 2] = (uint8_t)(c >> 8);
                pixels[i + 3] = (uint8_t)c;
            }
        }
    }

    return w95_glfw_texture(backend, ICON_COUNT * 16, 16, pixels);
}

/*========================================================================*/

static s_w95_image demo_icon(const s_demo *app, int index, int size){
    return (s_w95_image){app->icons, size, size, (float)index / ICON_COUNT, 0.0f, (float)(index + 1) / ICON_COUNT, 1.0f};
}

/*========================================================================*/

static void demo_blit(s_w95 *ctx, const s_demo *app, int icon, s_w95_rect r){
    s_w95_image img = demo_icon(app, icon, r.w);
    w95_picture(ctx, r, img.texture, img.u0, img.v0, img.u1, img.v1, 0xffffffffu);
}

/*========================================================================*/

static void demo_files(s_demo *app){
    static const char *const names[] = {"Desktop", "Program Files", "Windows"};
    static const char *const samples[] = {"Readme.txt", "Clouds.bmp", "Explorer.exe", "Setup notes.txt", "Rivets.bmp", "Notepad.exe"};
    static const char *const stems[] = {"Readme", "Clouds", "Setup", "Notes", "Rivets", "Viewer"};
    static const char *const extensions[] = {"", "txt", "bmp", "exe"};
    int folders = (int)(sizeof(names) / sizeof(names[0]));
    app->folders[0] = (s_w95_tree_node){DRIVE_TITLE, 0, true};
    app->folder_width = 144;
    app->file_count = FILE_COUNT;

    for(int i = 0; i < folders; ++i){
        app->folders[i + 1] = (s_w95_tree_node){names[i], 1, false};
    }

    for(int i = 0; i < FILE_COUNT; ++i){
        s_demo_file *f = &app->files[i];
        app->file_rows[i] = i;
        f->kind = i < folders ? 0 : 1 + (i - folders) % 3;
        f->kb = f->kind ? 2 + (i * 37) % 1783 : 0;
        f->archived = f->kind && i % 4 != 0;

        if(!f->kind){
            snprintf(f->name, sizeof(f->name), "%s", names[i]);
        }else if(i - folders < 6){
            snprintf(f->name, sizeof(f->name), "%s", samples[i - folders]);
        }else{
            snprintf(f->name, sizeof(f->name), "%s %04d.%s", stems[(i - folders) % 6], i - folders + 1, extensions[f->kind]);
        }
    }
}

/*========================================================================*/

static int demo_compare(const s_demo_file *a, const s_demo_file *b, int column){
    switch(column){
        case 1: return strcmp(demo_kinds[a->kind], demo_kinds[b->kind]);
        case 2: return (a->kb > b->kb) - (a->kb < b->kb);
        case 3: return (int)a->archived - (int)b->archived;
        default: return strcmp(a->name, b->name);
    }
}

/*========================================================================*/

static void demo_sort(s_demo *app){
    int selected = app->table.selected_row < 0 ? -1 : app->file_rows[app->table.selected_row];

    for(int gap = app->file_count / 2; gap; gap /= 2){
        for(int i = gap; i < app->file_count; ++i){
            int current = app->file_rows[i];
            int j = i;

            while(j >= gap){
                int order = demo_compare(&app->files[app->file_rows[j - gap]], &app->files[current], app->table.sort_column);

                if(app->table.descending ? order >= 0 : order <= 0){
                    break;
                }

                app->file_rows[j] = app->file_rows[j - gap];
                j -= gap;
            }

            app->file_rows[j] = current;
        }
    }

    for(int i = 0; i < app->file_count; ++i){
        if(app->file_rows[i] == selected){
            app->table.selected_row = i;
            break;
        }
    }
}

/*========================================================================*/

static void demo_filter_folder(s_demo *app){
    static const int folder_for_kind[] = {0, 1, 3, 2};
    app->file_count = 0;
    memset(app->icon_selection, 0, sizeof(app->icon_selection));
    app->selected_icons = 0;
    app->table.selected_row = app->table.selected_column = -1;

    for(int i = 0; i < FILE_COUNT; ++i){
        if(!app->folder || folder_for_kind[app->files[i].kind] == app->folder){
            app->file_rows[app->file_count++] = i;
        }
    }

    if(app->table.sort_column >= 0){
        demo_sort(app);
    }
}

/*========================================================================*/

static void demo_command(s_demo *app, s_w95 *ctx, int cmd){
    switch(cmd){
        case CMD_COMPUTER:
            app->computer = true;
            w95_window_raise(ctx, COMPUTER_TITLE);
            break;
        case CMD_DRIVE:
            app->drive = true;
            w95_window_raise(ctx, DRIVE_TITLE);
            break;
        case CMD_DISPLAY:
            if(!app->display){
                app->staged = app->applied;
            }

            app->display = true;
            w95_window_raise(ctx, DISPLAY_TITLE);
            break;
        case CMD_GALLERY:
            app->gallery.open = true;
            w95_window_raise(ctx, GALLERY_TITLE);
            break;
        case CMD_WIDGETS:
            app->widgets.open = true;
            w95_window_raise(ctx, WIDGETS_TITLE);
            break;
        case CMD_CASCADE:
            w95_window_arrange(ctx, W95_CASCADE);
            break;
        case CMD_TILE_H:
            w95_window_arrange(ctx, W95_TILE_HORIZONTAL);
            break;
        case CMD_TILE_V:
            w95_window_arrange(ctx, W95_TILE_VERTICAL);
            break;
        case CMD_RESTORE:
            w95_window_arrange(ctx, W95_RESTORE_ALL);
            break;
        case CMD_DETAILS:
            app->applied.details = !app->applied.details;
            app->staged.details = app->applied.details;
            break;
        case CMD_GRID:
            app->applied.grid = !app->applied.grid;
            app->staged.grid = app->applied.grid;
            break;
        case CMD_TEAL:
        case CMD_GREY:
        case CMD_MARINE:
            app->applied.color = cmd - CMD_TEAL;
            app->staged.color = app->applied.color;
            break;
        case CMD_ABOUT:
            snprintf(app->message, sizeof(app->message), "Desktop Explorer\n\nA Windows 95-style desktop built with w95.\nAll files in this workspace are simulated.");
            app->about = true;
            break;
        case CMD_EXIT:
            glfwSetWindowShouldClose(app->window, GLFW_TRUE);
            break;
        default:
            break;
    }
}

/*========================================================================*/

static void demo_chrome(s_w95 *ctx, s_demo *app, int w){
    static const s_w95_menu file_menu[] = {
        {"&Open drive", "Alt+F, O", CMD_DRIVE, 0, NULL, 0}, {"Print...", NULL, 0, W95_MENU_DISABLED, NULL, 0},
        {NULL, NULL, 0, W95_MENU_SEPARATOR, NULL, 0}, {"E&xit", "Alt+F, X", CMD_EXIT, 0, NULL, 0}
    };
    s_w95_menu colors[] = {
        {"&Teal", "Alt+V, C, T", CMD_TEAL, app->applied.color == DEMO_TEAL ? W95_MENU_CHECKED : 0, NULL, 0},
        {"&Grey", "Alt+V, C, G", CMD_GREY, app->applied.color == DEMO_GREY ? W95_MENU_CHECKED : 0, NULL, 0},
        {"&Marine Blue", "Alt+V, C, M", CMD_MARINE, app->applied.color == DEMO_MARINE_BLUE ? W95_MENU_CHECKED : 0, NULL, 0}
    };
    s_w95_menu view[] = {
        {"Desktop &color", NULL, 0, 0, colors, (int)(sizeof(colors) / sizeof(colors[0]))}, {"&Grid lines", "Alt+V, G", CMD_GRID, app->applied.grid ? W95_MENU_CHECKED : 0, NULL, 0},
        {"&Diagnostics", "Alt+V, D", CMD_DETAILS, app->applied.details ? W95_MENU_CHECKED : 0, NULL, 0}
    };
    static const s_w95_menu windows[] = {
        {"&My Computer", "Alt+W, M", CMD_COMPUTER, 0, NULL, 0}, {"&Local Disk (C:)", "Alt+W, L", CMD_DRIVE, 0, NULL, 0},
        {"&Display Properties", "Alt+W, D", CMD_DISPLAY, 0, NULL, 0}, {"&Plot Gallery", "Alt+W, P", CMD_GALLERY, 0, NULL, 0},
        {"&Widget Gallery", "Alt+W, W", CMD_WIDGETS, 0, NULL, 0},
        {.flags = W95_MENU_SEPARATOR}, {.label = "&Cascade", .command = CMD_CASCADE}, {.label = "Tile &horizontally", .command = CMD_TILE_H},
        {.label = "Tile &vertically", .command = CMD_TILE_V}, {.label = "&Restore all", .command = CMD_RESTORE}
    };
    static const s_w95_menu help[] = {{"&About Desktop Explorer...", "Alt+H, A", CMD_ABOUT, 0, NULL, 0}};
    s_w95_menu bar[] = {
        {"&File", NULL, 0, 0, file_menu, 4}, {"&View", NULL, 0, 0, view, 3},
        {"&Window", NULL, 0, 0, windows, (int)(sizeof(windows) / sizeof(windows[0]))}, {"&Help", NULL, 0, 0, help, 1}
    };
    s_w95_style *s = w95_style(ctx);
    w95_fill(ctx, (s_w95_rect){0, 0, w, 22}, s->face);
    int action = w95_menu_bar(ctx, (s_w95_rect){2, 0, w - 4, 22}, bar, 4);
    demo_command(app, ctx, action);

    const s_w95_tool tools[] = {
        {.action = {.label = "My Computer", .command = CMD_COMPUTER}, .image = demo_icon(app, ICON_COMPUTER, 16), .tooltip = "Open My Computer"},
        {.action = {.label = "Local Disk", .command = CMD_DRIVE}, .image = demo_icon(app, ICON_DRIVE, 16), .tooltip = "Browse drive C:"},
        {.action = {.label = "Properties", .command = CMD_DISPLAY, .children = view, .count = 3}, .image = demo_icon(app, ICON_DISPLAY, 16), .tooltip = "Change display properties"},
        {.action = {.flags = W95_MENU_SEPARATOR}},
        {.action = {.label = "Plot Gallery", .command = CMD_GALLERY}, .image = demo_icon(app, ICON_CHART, 16), .tooltip = "Open the plot gallery"},
        {.action = {.label = "Widget Gallery", .command = CMD_WIDGETS}, .image = demo_icon(app, ICON_PAGE, 16), .tooltip = "Try widgets and change their properties"},
        {.action = {.flags = W95_MENU_SEPARATOR}},
        {.action = {.label = "Diagnostics", .command = CMD_DETAILS, .flags = app->applied.details ? W95_MENU_CHECKED : 0u}}
    };
    demo_command(app, ctx, w95_toolbar(ctx, "Desktop toolbar", (s_w95_rect){0, 22, w, 34}, tools, (int)(sizeof(tools) / sizeof(tools[0]))));
}

/*========================================================================*/

static void demo_computer(s_w95 *ctx, s_demo *app, s_w95_rect workspace){
    int width = workspace.w < 760 ? 280 : 342;
    s_w95_rect initial = demo_window_initial(workspace, (s_w95_rect){22, 81, width, 239});

    if(!w95_begin_window(ctx, COMPUTER_TITLE, initial, &app->computer, W95_WINDOW_DEFAULT)){
        return;
    }

    s_w95_style *s = w95_style(ctx);
    static const int icons[] = {ICON_DRIVE, ICON_FOLDER, ICON_DISPLAY, ICON_NETWORK, ICON_PAGE, ICON_COMPUTER};
    static const char *const names[] = {"Local Disk (C:)", "Documents", "Control Panel", "Network", "Readme.txt", "System"};

    enum{
        ICON_OPEN = 1,
        ICON_INFO
    };

    static const s_w95_menu actions[] = {{.label = "&Open", .command = ICON_OPEN}, {.label = "&Properties", .command = ICON_INFO}};
    static const char *const types[] = {"Local disk", "File folder", "Settings folder", "Network folder", "Text document", "System settings"};
    s_w95_rect panel = w95_place(ctx, 0, 163);
    w95_fill(ctx, panel, s->field);
    w95_bevel(ctx, panel, true);
    s_w95_rect inside = w95_inset(panel, 4);

    if(w95_push_clip(ctx, inside)){
        int cell_w = inside.w / 3;

        for(int i = 0; i < 6; ++i){
            s_w95_rect cell = {inside.x + i % 3 * cell_w, inside.y + 3 + i / 3 * 74, cell_w, 70};
            s_w95_action a = w95_interact(ctx, w95_id(ctx, names[i]), cell, true);
            int tw = w95_text_width(ctx, names[i]);
            s_w95_rect caption = {cell.x + (cell.w - tw) / 2 - 2, cell.y + 43, tw + 4, 17};
            demo_blit(ctx, app, icons[i], (s_w95_rect){cell.x + (cell.w - 32) / 2, cell.y + 6, 32, 32});

            if(a.pressed){
                app->icon = i;
            }

            if(app->icon == i){
                w95_fill(ctx, caption, s->selection);
            }

            w95_text(ctx, caption.x + 2, caption.y + 1, names[i], app->icon == i ? s->selection_text : s->text);

            if(a.focused){
                w95_focus_ring(ctx, caption);
            }

            int command = w95_context_menu(ctx, names[i], cell, actions, 2);

            if(command){
                app->icon = i;
            }

            if(command == ICON_INFO){
                snprintf(app->message, sizeof(app->message), "%s\n\nType: %s", names[i], types[i]);
                app->about = true;
            }else if(command == ICON_OPEN || (a.pressed && w95_double_clicked(ctx)) || (a.focused && w95_input(ctx)->key[W95_KEY_ENTER])){
                if(i == 2 || i == 5){
                    demo_command(app, ctx, CMD_DISPLAY);
                }else if(i == 0 || i == 1){
                    demo_command(app, ctx, CMD_DRIVE);
                }else{
                    snprintf(app->message, sizeof(app->message), "%s\n\n%s", names[i], i == 3 ? "No network connections are configured." : app->applied.note);
                    app->about = true;
                }
            }
        }

        w95_pop_clip(ctx);
    }

    w95_status(ctx, app->icon < 0 ? "6 object(s)" : names[app->icon]);
    w95_end_window(ctx);
}

/*========================================================================*/

static void demo_cell(s_w95 *ctx, int row, int col, void *user){
    s_demo *app = user;
    s_demo_file *f = &app->files[app->file_rows[row]];
    char size[32];

    switch(col){
        case 0:
            w95_next_size(ctx, 0, 18);
            w95_image_label(ctx, demo_icon(app, f->kind ? ICON_PAGE : ICON_FOLDER, 16), f->name, W95_LEFT, 0u);
            break;
        case 1:
            w95_label(ctx, demo_kinds[f->kind]);
            break;
        case 2:
            if(f->kb){
                snprintf(size, sizeof(size), "%d KB", f->kb);
                w95_label_ex(ctx, size, W95_RIGHT, app->table.selected_row == row ? w95_style(ctx)->selection_text : w95_style(ctx)->text, 0u, false);
            }
            break;
        case 3:
            w95_checkbox(ctx, "##archived", &f->archived);
            break;
    }
}

/*========================================================================*/

static s_w95_icon demo_file_icon(int index, void *user){
    const s_demo *app = user;
    const s_demo_file *file = &app->files[app->file_rows[index]];

    return (s_w95_icon){file->name, demo_icon(app, file->kind ? ICON_PAGE : ICON_FOLDER, 32)};
}

/*========================================================================*/

static void demo_drive_icons(s_w95 *ctx, s_demo *app, int height){
    int activated;

    if(w95_icon_view(ctx, app->folders[app->folder].label, app->file_count, 96, 60, height, &app->table.selected_row, app->icon_selection, &activated, demo_file_icon, app)){
        app->selected_icons = 0;

        for(int i = 0; i < app->file_count; ++i){
            app->selected_icons += (app->icon_selection[i / 8] >> (i % 8)) & 1u;
        }
    }

    if(activated >= 0){
        int file_index = app->file_rows[activated];
        const s_demo_file *file = &app->files[file_index];

        if(!file->kind){
            app->folder = file_index + 1;
            app->folders[0].expanded = true;
            demo_filter_folder(app);
        }else{
            snprintf(app->message, sizeof(app->message), "%s\n\n%s, %d KB", file->name, demo_kinds[file->kind], file->kb);
            app->about = true;
        }
    }
}

/*========================================================================*/

static void demo_drive(s_w95 *ctx, s_demo *app, s_w95_rect workspace, int h){
    s_w95_rect initial = demo_window_initial(workspace, (s_w95_rect){workspace.w / 16, h / 2 - 14, 566, h / 2 - 19});

    if(!w95_begin_window(ctx, DRIVE_TITLE, initial, &app->drive, W95_WINDOW_DEFAULT)){
        return;
    }

    s_w95_style *s = w95_style(ctx);
    const char *locations[] = {"C:\\", app->folders[1].label, app->folders[2].label, app->folders[3].label};
    static const int directories[] = {0, 1, 2, 3};
    s_w95_breadcrumb path[] = {
        {.label = locations[0], .directory = 0, .siblings = locations, .sibling_ids = directories, .sibling_count = 4},
        {.label = locations[app->folder], .directory = app->folder, .siblings = locations + 1, .sibling_ids = directories + 1, .sibling_count = 3}
    };
    int width = w95_available(ctx).w;

    if(width > 148){
        w95_next_size(ctx, width - 104 - s->spacing, s->control_h);
    }

    int directory = w95_breadcrumb_bar(ctx, "Drive location", path, app->folder ? 2 : 1);

    if(directory >= 0 && directory != app->folder){
        app->folder = directory;
        app->folders[0].expanded = true;
        demo_filter_folder(app);
    }

    if(width > 148){
        w95_same_line(ctx);
    }

    static const char *const views[] = {"Details", "Large Icons"};

    if(w95_combo(ctx, "##drive-view", views, 2, &app->drive_view) && app->drive_view){
        int row = app->table.selected_row;
        memset(app->icon_selection, 0, sizeof(app->icon_selection));
        app->selected_icons = row >= 0;

        if(row >= 0){
            app->icon_selection[row / 8] = (uint8_t)(1u << (row % 8));
        }
    }

    s_w95_rect available = w95_available(ctx);
    int height = available.h - s->control_h - s->spacing;
    s_w95_rect panel = w95_place(ctx, 0, height > 80 ? height : 80);
    s_w95_rect tree, files;
    w95_splitter(ctx, "folder divider", panel, true, &app->folder_width, 68, 160, &tree, &files);

    if(w95_begin_container(ctx, "folder pane", tree, 0)){
        int previous = app->folder;
        w95_next_size(ctx, 0, tree.h);
        w95_tree(ctx, "folders", app->folders, (int)(sizeof(app->folders) / sizeof(app->folders[0])), &app->folder);

        if(previous != app->folder){
            demo_filter_folder(app);
        }

        w95_end_container(ctx);
    }

    if(w95_begin_container(ctx, "file pane", files, 0)){
        unsigned flags = W95_TABLE_HEADER | W95_TABLE_FIXED_HEADER | W95_TABLE_SELECT_ROW | W95_TABLE_SORT | W95_TABLE_RESIZE;

        if(app->applied.grid){
            flags |= W95_TABLE_HLINES | W95_TABLE_VLINES;
        }

        if(app->applied.stripes){
            flags |= W95_TABLE_STRIPED;
        }

        bool show_archive = app->applied.archive == 1 || (app->applied.archive == 2 && files.w >= 460);
        const char *table_id = app->folders[app->folder].label;

        if(app->drive_view){
            demo_drive_icons(ctx, app, files.h);
        }else if(w95_table(ctx, table_id, app->columns, show_archive ? 4 : 3, app->file_count, 22, files.h, flags, &app->table, demo_cell, app)){
            demo_sort(app);
        }

        w95_end_container(ctx);
    }

    char status[96];
    int current = app->table.selected_row;

    if(app->drive_view && (app->selected_icons != 1 || current < 0 || !(app->icon_selection[current / 8] & (1u << (current % 8))))){
        snprintf(status, sizeof(status), "%d object(s)     %d selected", app->file_count, app->selected_icons);
    }else{
        const char *selected = current >= 0 ? app->files[app->file_rows[current]].name : app->folders[app->folder].label;
        snprintf(status, sizeof(status), "%d object(s)     %s", app->file_count, selected);
    }

    w95_status(ctx, status);
    w95_end_window(ctx);
}

/*========================================================================*/

//<----- pack repeated monochrome desktop tiles side by side in a single texture.
enum{
    PATTERN_SIZE = 32,
    PATTERN_COUNT = 9
};

/*========================================================================*/

static s_w95_texture demo_pattern_atlas(s_w95_glfw *backend){
    static const uint8_t masks[PATTERN_COUNT][8] = {
        {0xff, 0x80, 0x80, 0x80, 0xff, 0x08, 0x08, 0x08},
        {0x81, 0x42, 0x24, 0x18, 0x18, 0x24, 0x42, 0x81},
        {0x80, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00},
        {0xff, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80},
        {0xff, 0x81, 0xbd, 0xa5, 0xa5, 0xbd, 0x81, 0xff},
        {0x88, 0x54, 0x22, 0x45, 0x88, 0x15, 0x22, 0x51},
        {0xff, 0xff, 0, 0, 0, 0, 0, 0},
        {0x80, 0x40, 0x20, 0x10, 0x08, 0x04, 0x02, 0x01},
        {0xaa, 0x55, 0xaa, 0x55, 0xaa, 0x55, 0xaa, 0x55}
    };
    uint8_t pixels[PATTERN_COUNT * PATTERN_SIZE * PATTERN_SIZE * 4];
    memset(pixels, 255, sizeof(pixels));

    for(int y = 0; y < PATTERN_SIZE; ++y){
        for(int pattern = 0; pattern < PATTERN_COUNT; ++pattern){
            for(int x = 0; x < PATTERN_SIZE; ++x){
                int i = (y * PATTERN_COUNT + pattern) * PATTERN_SIZE + x;
                pixels[4 * i + 3] = masks[pattern][y % 8] & (128u >> (x % 8)) ? 255u : 0u;
            }
        }
    }

    return w95_glfw_texture(backend, PATTERN_COUNT * PATTERN_SIZE, PATTERN_SIZE, pixels);
}

/*========================================================================*/

static s_w95_color demo_desktop_color(const s_demo_settings *settings){
    return settings->color == DEMO_CUSTOM_COLOR ? settings->custom_color : demo_swatches[settings->color];
}

/*========================================================================*/

static void demo_wallpaper(s_w95 *ctx, s_w95_rect area, const s_demo_settings *settings, s_w95_texture texture){
    w95_fill(ctx, area, demo_desktop_color(settings));

    if(!settings->pattern || !w95_push_clip(ctx, area)){
        return;
    }

    int pitch = (5 + settings->spacing) * (PATTERN_SIZE / 8);
    float u0 = (float)(settings->pattern - 1) / PATTERN_COUNT;
    float u1 = (float)settings->pattern / PATTERN_COUNT;
    s_w95_color tint = (s_w95_color)(20.0f + 100.0f * settings->intensity);

    for(int y = area.y; y < area.y + area.h; y += pitch){
        for(int x = area.x; x < area.x + area.w; x += pitch){
            w95_picture(ctx, (s_w95_rect){x, y, pitch, pitch}, texture, u0, 0.0f, u1, 1.0f, tint);
        }
    }

    w95_pop_clip(ctx);
}

/*========================================================================*/

static void demo_monitor(s_w95 *ctx, const s_demo *app){
    s_w95_style *s = w95_style(ctx);
    s_w95_rect outer = w95_place(ctx, 0, 129);
    s_w95_rect frame = {outer.x + outer.w / 2 - 77, outer.y + 4, 154, 102};
    s_w95_rect glass = {frame.x + 11, frame.y + 8, 132, 78};
    w95_fill(ctx, (s_w95_rect){frame.x + 50, frame.y + 102, 54, 8}, s->shadow);
    s_w95_rect foot = {frame.x + 31, frame.y + 109, 92, 10};
    w95_fill(ctx, foot, s->face);
    w95_bevel(ctx, foot, false);
    w95_fill(ctx, frame, s->face);
    w95_bevel(ctx, frame, false);
    w95_bevel(ctx, glass, true);
    s_w95_rect screen = w95_inset(glass, 2);
    w95_fill(ctx, screen, s->dark);

    if(app->staged.preview){
        demo_wallpaper(ctx, screen, &app->staged, app->patterns);
        s_w95_rect sample = {screen.x + 24, screen.y + 12, 78, 41};
        w95_fill(ctx, sample, s->face);
        w95_bevel(ctx, sample, false);
        w95_fill(ctx, (s_w95_rect){sample.x + 2, sample.y + 2, 74, 8}, s->title);
        w95_fill(ctx, (s_w95_rect){sample.x + 4, sample.y + 5, 22, 1}, s->title_text);
        w95_fill(ctx, (s_w95_rect){sample.x + 68, sample.y + 3, 6, 5}, s->face);
        w95_fill(ctx, (s_w95_rect){sample.x + 5, sample.y + 15, 68, 21}, s->field);
        s_w95_rect icons = {sample.x + 5, sample.y + 15, 68, 21};

        if(w95_push_clip(ctx, icons)){
            int size = (int)(16.0f * app->staged.zoom + 0.5f);
            demo_blit(ctx, app, ICON_FOLDER, (s_w95_rect){icons.x + 4, icons.y + 1, size, size});
            demo_blit(ctx, app, ICON_PAGE, (s_w95_rect){icons.x + 8 + size, icons.y + 1, size, size});
            w95_pop_clip(ctx);
        }

        s_w95_rect taskbar = {screen.x, screen.y + screen.h - 7, screen.w, 7};
        w95_fill(ctx, taskbar, s->face);
        w95_fill(ctx, (s_w95_rect){taskbar.x + 2, taskbar.y + 2, 12, 3}, s->shadow);
    }

    w95_fill(ctx, (s_w95_rect){frame.x + frame.w - 23, frame.y + 93, 4, 2}, app->staged.preview ? 0x007e20ffu : s->shadow);
}

/*========================================================================*/

static bool demo_settings_changed(const s_demo_settings *a, const s_demo_settings *b){
    return a->window_shadows != b->window_shadows || a->details != b->details || a->grid != b->grid || a->preview != b->preview || a->extra_tab != b->extra_tab || a->stripes != b->stripes ||
           a->pattern != b->pattern || a->color != b->color || a->custom_color != b->custom_color || a->archive != b->archive || a->spacing != b->spacing ||
           a->intensity != b->intensity || a->zoom != b->zoom || strcmp(a->machine, b->machine) || strcmp(a->note, b->note);
}

/*========================================================================*/

static void demo_properties(s_w95 *ctx, s_demo *app, s_w95_rect workspace){
    s_demo_settings *settings = &app->staged;
    int width = workspace.w < 760 ? 327 : 382;
    s_w95_rect initial = demo_window_initial(workspace, (s_w95_rect){workspace.w - width - 33, 99, width, 461});

    if(!w95_begin_window(ctx, DISPLAY_TITLE, initial, &app->display, W95_WINDOW_DEFAULT)){
        if(!app->display){
            app->staged = app->applied;
        }

        return;
    }

    s_w95_tab tabs[] = {{"Background", 0, NULL}, {"Appearance", 0, NULL}, {"Settings", 0, NULL}, {"Notes", 0, &settings->extra_tab}};
    s_w95_style *s = w95_style(ctx);

    if(w95_tabs_begin(ctx, "properties", tabs, 4, &app->tab, 382)){
        if(app->tab == 0){
            demo_monitor(ctx, app);

            if(w95_group_begin(ctx, "Wallpaper", 134)){
                w95_label(ctx, "Select a pattern for the desktop.");
                w95_next_size(ctx, 0, 80);
                w95_listbox(ctx, "##patterns", demo_patterns, 10, &settings->pattern);
                w95_group_end(ctx);
            }

            w95_checkbox(ctx, "Show monitor preview", &settings->preview);
            w95_label(ctx, "Color scheme");
            w95_next_size(ctx, w95_fraction(ctx, 0.53f), 0);
            w95_combo(ctx, "##scheme", demo_colors, DEMO_CUSTOM_COLOR + 1, &settings->color);
            w95_same_line(ctx);
            s_w95_color color = demo_desktop_color(settings);

            if(w95_color_picker(ctx, "##desktop-color", &color, false)){
                settings->color = DEMO_CUSTOM_COLOR;
                settings->custom_color = color;
            }
        }else if(app->tab == 1){
            w95_checkbox(ctx, "Show window shadows", &settings->window_shadows);

            if(w95_group_begin(ctx, "Directory view", 128)){
                w95_checkbox(ctx, "Show grid lines", &settings->grid);
                w95_checkbox(ctx, "Alternate row colors", &settings->stripes);
                static const char *const archive_modes[] = {"Hidden", "Visible", "Automatic for wide windows"};
                w95_check3(ctx, "Archive column", &settings->archive);
                w95_label(ctx, archive_modes[settings->archive]);
                w95_group_end(ctx);
            }

            w95_label(ctx, "Pattern contrast");
            w95_slider(ctx, "##contrast", &settings->intensity, 0.0f, 1.0f);
            char contrast[16];
            snprintf(contrast, sizeof(contrast), "%.0f%%", 100.0 * settings->intensity);
            int readout_width = w95_text_width(ctx, "100%") * 2 + 1;
            int bar_width = w95_available(ctx).w - readout_width - s->spacing;

            if(bar_width > 0){
                w95_next_size(ctx, bar_width, 2 * W95_FONT_LINE);
            }

            w95_progress(ctx, settings->intensity);

            if(bar_width > 0){
                w95_same_line(ctx);
            }

            w95_next_size(ctx, readout_width, 2 * W95_FONT_LINE);
            w95_value_label(ctx, contrast, W95_RIGHT, s->text, 2);
            w95_label(ctx, "Preview scale");

            int preset = settings->zoom == 1.0f ? 0 : settings->zoom == 2.0f ? 1 : -1;

            if(w95_radio(ctx, "Normal", &preset, 0)){
                settings->zoom = 1.0f;
            }

            w95_same_line(ctx);

            if(w95_radio(ctx, "Large", &preset, 1)){
                settings->zoom = 2.0f;
            }

            int size = (int)(16.0f * settings->zoom + 0.5f);
            w95_next_size(ctx, 0, 40);
            w95_image_label(ctx, demo_icon(app, ICON_DISPLAY, size), "Desktop monitor", W95_LEFT, 0u);
        }else if(app->tab == 2){
            if(w95_group_begin(ctx, "Computer", 96)){
                w95_label(ctx, "Computer name");
                w95_edit(ctx, "##name", settings->machine, sizeof(settings->machine), false);
                w95_group_end(ctx);
            }

            w95_label(ctx, "Masked input sample");
            w95_password(ctx, "##password", app->password, sizeof(app->password));
            w95_label(ctx, "Pattern spacing (1 to 32 pixels)");

            w95_stepper_int(ctx, "##spacing", &settings->spacing, 1, 32, 1);

            w95_label(ctx, "Preview magnification (0.5 to 2)");

            w95_stepper_float(ctx, "##zoom", &settings->zoom, 0.5f, 2.0f, 0.25f);

            w95_separator(ctx);
            w95_toggle(ctx, "Show diagnostics", &settings->details);
            w95_same_line(ctx);
            w95_set_disabled(ctx, true);
            w95_button(ctx, "Detect hardware...");
            w95_set_disabled(ctx, false);

            if(!settings->extra_tab && w95_button_ex(ctx, "Reopen Notes", W95_BUTTON_TEXT)){
                settings->extra_tab = true;
            }
        }else{
            w95_label(ctx, "System notes");
            w95_next_size(ctx, 0, 175);
            w95_edit(ctx, "##notes", settings->note, sizeof(settings->note), true);

            if(w95_button_ex(ctx, "About Desktop Explorer...", W95_BUTTON_TEXT)){
                demo_command(app, ctx, CMD_ABOUT);
            }
        }

        w95_tabs_end(ctx);
    }

    s_w95_rect room = w95_available(ctx);
    int button_w = room.w > 250 ? 73 : room.w / 3 - s->spacing;
    w95_next_rect(ctx, (s_w95_rect){room.w - 3 * button_w - 2 * s->spacing, 389, button_w, s->control_h});
    bool ok = w95_button_ex(ctx, "OK", W95_BUTTON_DEFAULT);
    w95_same_line(ctx);
    w95_next_size(ctx, button_w, s->control_h);
    bool cancel = w95_button(ctx, "Cancel");
    w95_same_line(ctx);
    w95_next_size(ctx, button_w, s->control_h);
    w95_set_disabled(ctx, !demo_settings_changed(&app->applied, settings));
    bool apply = w95_button(ctx, "Apply");
    w95_set_disabled(ctx, false);

    if(ok || apply){
        app->applied = *settings;
        snprintf(app->status, sizeof(app->status), "Display properties updated.");
    }else if(cancel){
        *settings = app->applied;
    }

    if(ok || cancel){
        app->display = false;
    }

    w95_end_window(ctx);
}

/*========================================================================*/

static void demo_frame(s_w95 *ctx, s_demo *app, int w, int h){
    s_w95_style *s = w95_style(ctx);
    int bottom = h > 27 ? h - 27 : 0;
    int task_height = s->control_h + 4;
    int task_y = bottom > task_height ? bottom - task_height : 0;
    s_w95_rect workspace = {0, 56, w, task_y > 56 ? task_y - 56 : 0};
    s->desktop = demo_desktop_color(&app->applied);
    s->window_shadows = app->applied.window_shadows;
    w95_workspace(ctx, workspace);
    demo_wallpaper(ctx, workspace, &app->applied, app->patterns);
    demo_widget_file_dialog(ctx, &app->widgets.files, demo_icon(app, ICON_FOLDER, 24), demo_icon(app, ICON_PAGE, 24));
    w95_message_box(ctx, "Desktop Explorer", app->message, &app->about);
    demo_chrome(ctx, app, w);
    demo_computer(ctx, app, workspace);
    demo_drive(ctx, app, workspace, h);
    demo_properties(ctx, app, workspace);
    demo_gallery(ctx, &app->gallery, workspace, app->icons, (float)ICON_CHART / ICON_COUNT, app->fps, app->render_ms);
    app->widgets.hierarchy.folder_image = demo_icon(app, ICON_FOLDER, 16);
    app->widgets.hierarchy.file_image = demo_icon(app, ICON_PAGE, 16);
    demo_widgets(ctx, &app->widgets, workspace, demo_icon(app, ICON_COMPUTER, 16));
    w95_task_strip(ctx, "Open windows", (s_w95_rect){0, task_y, w, bottom - task_y});
    w95_fill(ctx, (s_w95_rect){0, bottom, w, 27}, s->face);
    w95_fill(ctx, (s_w95_rect){0, bottom, w, 1}, s->highlight);
    int sidebar = w > 480 ? 155 : 85;
    w95_next_rect(ctx, (s_w95_rect){3, bottom + 3, w - sidebar - 8, 21});

    if(app->applied.details){
        char metrics[200];
        snprintf(metrics, sizeof(metrics), "%.1f FPS    GUI %.2f ms    Draw %.2f ms    %zu batches    %zu vertices    %zu indices    %zu KiB",
                 app->fps, app->gui_ms, app->render_ms, app->last.command_count, app->last.vertex_count, app->last.index_count, w95_memory_used(ctx) / 1024u);
        w95_status(ctx, metrics);
    }else{
        w95_status(ctx, app->status);
    }

    w95_next_rect(ctx, (s_w95_rect){w - sidebar - 3, bottom + 3, sidebar, 21});
    w95_status(ctx, app->applied.machine);
}

/*========================================================================*/

static void demo_glfw_error(int code, const char *description){
    fprintf(stderr, "GLFW error %d: %s\n", code, description);
}

#ifndef __EMSCRIPTEN__

/*========================================================================*/

static bool demo_input_changed(const s_w95_input *in, int mx, int my){
    if(in->mx != mx || in->my != my || in->wheel_x || in->wheel_y || in->text[0]){
        return true;
    }

    for(int i = 0; i < W95_MOUSE_COUNT; ++i){
        if(in->pressed[i] || in->released[i]){
            return true;
        }
    }

    for(int i = 0; i < W95_KEY_COUNT; ++i){
        if(in->key[i]){
            return true;
        }
    }

    return false;
}

#endif

/*========================================================================*/

static bool demo_step(s_demo_loop *loop){
    s_demo *app = loop->app;
    s_w95 *ctx = loop->ctx;
    s_w95_glfw *backend = loop->backend;
    GLFWwindow *window = loop->window;

#ifdef __EMSCRIPTEN__
    double css_w, css_h;
    int window_w, window_h;
    glfwGetWindowSize(window, &window_w, &window_h);

    if(emscripten_get_element_css_size("#canvas", &css_w, &css_h) == EMSCRIPTEN_RESULT_SUCCESS && css_w >= 1 && css_h >= 1){
        int width = (int)lround(css_w);
        int height = (int)lround(css_h);

        if(width != window_w || height != window_h){
            glfwSetWindowSize(window, width, height);
        }
    }
#else
    bool widget_animation = app->widgets.open && (app->widgets.page == WIDGET_ORGANIZERS || app->widgets.extended.progress_open);
    bool continuous = loop->smoke || widget_animation || app->applied.details || gallery_animating(&app->gallery) || glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;

    if(continuous || loop->settle){
        glfwPollEvents();
    }else if(loop->hover_deadline > 0){
        double remaining = loop->hover_deadline - glfwGetTime();

        if(remaining > 0){
            glfwWaitEventsTimeout(remaining);
        }

        if(glfwGetTime() >= loop->hover_deadline){
            loop->hover_deadline = 0;
        }
    }else{
        glfwWaitEvents();
    }

#ifdef GLFW_SCALE_TO_MONITOR
    if(!loop->requested_scale){
        float horizontal, vertical;
        glfwGetWindowContentScale(window, &horizontal, &vertical);
        app->scale = (int)fminf(8.0f, fmaxf(1.0f, fmaxf(horizontal, vertical) + 0.5f));
    }
#endif
#endif

    if(loop->widgets_smoke){
        int pass = loop->frames / (2 * WIDGET_FAMILY_COUNT);

        if(pass == 2){
            puts("Rendered every widget family at both test scales.");
            return false;
        }

        app->scale = pass + 1;
        app->widgets.page = (loop->frames / 2) % WIDGET_FAMILY_COUNT;
        app->widgets.hierarchy.variable = pass != 0;
        app->widgets.extended.field = pass ? 2 : 0;
        app->widgets.extended.sections[1].expanded = true;
        app->widgets.extended.progress_open = app->widgets.page == WIDGET_DIALOGS && pass;
        app->widgets.extended.started = glfwGetTime();
    }

    if(loop->gallery_smoke){
        w95_plot_style(ctx)->antialias = (loop->frames % 2) == 0;

        if(!gallery_smoke_frame(&app->gallery, window, loop->frames, &app->scale)){
            printf("Rendered all plot gallery examples at both test scales.\n");
            return false;
        }
    }

    double start = glfwGetTime();
#ifndef __EMSCRIPTEN__
    int old_x = w95_input(ctx)->mx, old_y = w95_input(ctx)->my;
#endif
    w95_glfw_begin(backend, app->scale);
    s_w95_rect desktop = w95_available(ctx);
    demo_frame(ctx, app, desktop.w, desktop.h);
#ifndef __EMSCRIPTEN__
    loop->settle = !loop->frames || demo_input_changed(w95_input(ctx), old_x, old_y) || desktop.w != app->last.width || desktop.h != app->last.height;

    if(loop->settle || continuous){
        //<----- paint the interaction result on the next frame and the delayed tooltip after a stationary hover.
        loop->hover_deadline = glfwGetTime() + 0.52;
    }
#endif

    w95_end_frame(ctx);
    double rendered_at = glfwGetTime();
    w95_glfw_render(backend);
    double end = glfwGetTime();
    app->gui_ms = (rendered_at - start) * 1000.0;
    app->render_ms = (end - rendered_at) * 1000.0;
    app->last = w95_draw_data(ctx);

    if(loop->frames > 0 && start > loop->last_frame){
        double sample = 1.0 / (start - loop->last_frame);
        app->fps = loop->frames == 1 ? sample : 0.9 * app->fps + 0.1 * sample;
    }

    loop->last_frame = start;

    if(loop->gallery_smoke && !gallery_smoke_rendered(&app->gallery)){
        fprintf(stderr, "Empty plot in %s / %s at scale %d.\n", gallery_titles[app->gallery.page],
                gallery_examples[app->gallery.page].names[app->gallery.example[app->gallery.page]], app->scale);
        loop->result = EXIT_FAILURE;
        return false;
    }

    if(w95_error(ctx) || (loop->smoke && (glGetError() != GL_NO_ERROR || !app->last.command_count))){
        fprintf(stderr, "Frame failed: %s\n", w95_error(ctx) ? w95_error(ctx) : "OpenGL smoke check");
        loop->result = EXIT_FAILURE;
        return false;
    }

    glfwSwapBuffers(window);
    ++loop->frames;

    if(loop->smoke && !loop->widgets_smoke && !loop->gallery_smoke && loop->frames == 3){
        printf("Rendered %zu batches, %zu vertices, %zu indices.\n", app->last.command_count, app->last.vertex_count, app->last.index_count);
        return false;
    }

    return true;
}

/*========================================================================*/

static void demo_cleanup(s_demo_loop *loop){
    s_demo *app = loop->app;
    s_w95_glfw *backend = loop->backend;

    if(app && backend){
        w95_glfw_delete_texture(backend, app->patterns);
        w95_glfw_delete_texture(backend, app->icons);
    }

    if(app){
        demo_widget_hierarchy_destroy(&app->widgets.hierarchy);
        demo_widget_code_destroy(&app->widgets.code);
        w95_sheet_destroy(app->widgets.sheet.orders);
        free(app->gallery.large);
    }

    free(app);
    w95_glfw_destroy(backend);
    w95_destroy(loop->ctx);
    glfwDestroyWindow(loop->window);
    glfwTerminate();
}

#ifdef __EMSCRIPTEN__

/*========================================================================*/

EM_JS(void, demo_web_state, (const char *state), {
    if(Module['onDemoState']){
        Module['onDemoState'](UTF8ToString(state));
    }
})

/*========================================================================*/

//<----- defer keyboard clipboard shortcuts to the browser's copy, cut and paste events.
static void demo_web_key(GLFWwindow *window, int key, int scancode, int action, int mods){
    s_demo_loop *loop = glfwGetWindowUserPointer(window);

    if((mods & (GLFW_MOD_CONTROL | GLFW_MOD_SUPER)) && (key == GLFW_KEY_C || key == GLFW_KEY_X || key == GLFW_KEY_V)){
        return;
    }

    loop->key(window, key, scancode, action, mods);
}

/*========================================================================*/

static const char *demo_web_paste(void *user){
    return ((s_demo_loop *)user)->paste;
}

/*========================================================================*/

EM_JS(void, demo_web_copy, (void *user, const char *text), {
    if(Module['w95Clipboard']){
        Module['w95Clipboard'].setData('text/plain', UTF8ToString(text));
    }
})

/*========================================================================*/

//<----- finish the frame while the browser grants access to the clipboard event's data.
EMSCRIPTEN_KEEPALIVE void demo_web_clipboard(s_demo_loop *loop, int key, const char *paste){
    if(!loop->frames || glfwWindowShouldClose(loop->window)){
        return;
    }

    loop->paste = paste;
    loop->key(loop->window, key, 0, GLFW_PRESS, GLFW_MOD_CONTROL);
    loop->key(loop->window, key, 0, GLFW_RELEASE, GLFW_MOD_CONTROL);

    if(!demo_step(loop)){
        glfwSetWindowShouldClose(loop->window, GLFW_TRUE);
    }

    loop->paste = NULL;
}

EM_JS_DEPS(demo_clipboard, "$stringToNewUTF8")

/*========================================================================*/

EM_JS(void, demo_web_clip_events, (s_demo_loop *loop), {
    if(!loop){
        Module['w95ClipListeners'].abort();
        delete Module['w95ClipListeners'];
        return;
    }

    const canvas = Module['canvas'];
    const listeners = new AbortController();
    Module['w95ClipListeners'] = listeners;
    const keys = {copy: 67, cut: 88, paste: 86};
    for(const type of Object.keys(keys)){
        document.addEventListener(type, event => {
            if(document.activeElement !== canvas || !event.clipboardData){
                return;
            }

            const text = type === 'paste' ? stringToNewUTF8(event.clipboardData.getData('text/plain')) : 0;
            Module['w95Clipboard'] = event.clipboardData;
            try {
                _demo_web_clipboard(loop, keys[type], text);
                if(type === 'paste' || event.clipboardData.types.includes('text/plain')){
                    event.preventDefault();
                }
            } finally {
                delete Module['w95Clipboard'];
                _free(text);
            }
        }, {signal: listeners.signal});
    }
})

/*========================================================================*/

static void demo_web_frame(void *user){
    s_demo_loop *loop = user;

    if(!glfwWindowShouldClose(loop->window) && demo_step(loop)){
        if(loop->frames == 1){
            demo_web_state("ready");
        }

        return;
    }

    emscripten_cancel_main_loop();
    demo_web_clip_events(NULL);
    glfwSetKeyCallback(loop->window, loop->key);
    demo_cleanup(loop);
    demo_web_state(loop->result == EXIT_SUCCESS ? "exit" : "error");
}
#endif

/*========================================================================*/

static int demo_run(int argc, char **argv){
    static s_demo_loop loop;
    bool gallery_open = false, widgets_open = false, sheet_open = false, dock_open = false;

    for(int i = 1; i < argc; ++i){
        if(!strcmp(argv[i], "--smoke")){
            loop.smoke = true;
        }else if(!strcmp(argv[i], "--gallery")){
            gallery_open = true;
        }else if(!strcmp(argv[i], "--sheet")){
            widgets_open = sheet_open = true;
        }else if(!strcmp(argv[i], "--widgets")){
            widgets_open = true;
        }else if(!strcmp(argv[i], "--workspace")){
            dock_open = widgets_open = true;
        }else if(!strcmp(argv[i], "--widgets-smoke")){
            loop.widgets_smoke = widgets_open = loop.smoke = true;
        }else if(!strcmp(argv[i], "--gallery-smoke")){
            loop.smoke = gallery_open = loop.gallery_smoke = true;
        }else if(!strcmp(argv[i], "--scale") && i + 1 < argc && strlen(argv[i + 1]) == 1 && argv[i + 1][0] >= '1' && argv[i + 1][0] <= '8'){
            loop.requested_scale = argv[++i][0] - '0';
        }else{
            fprintf(stderr, "Usage: %s [--scale 1..8] [--smoke] [--gallery] [--gallery-smoke] [--widgets] [--sheet] [--workspace] [--widgets-smoke]\n", argv[0]);
            return EXIT_FAILURE;
        }
    }

    glfwSetErrorCallback(demo_glfw_error);

    if(!glfwInit()){
        return EXIT_FAILURE;
    }

#ifdef __EMSCRIPTEN__
    glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_ES_API);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
#else
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_VISIBLE, loop.smoke ? GLFW_FALSE : GLFW_TRUE);
#ifdef GLFW_SCALE_TO_MONITOR
    glfwWindowHint(GLFW_SCALE_TO_MONITOR, GLFW_TRUE);
#endif
#endif
    GLFWwindow *window = glfwCreateWindow(960, 652, "Desktop Explorer", NULL, NULL);

    if(!window){
        glfwTerminate();
        return EXIT_FAILURE;
    }

    glfwMakeContextCurrent(window);
#ifndef __EMSCRIPTEN__
    glfwSwapInterval(loop.smoke ? 0 : 1);
#endif
    s_w95 *ctx = w95_create(NULL);
    s_w95_glfw *backend = ctx ? w95_glfw_create(window, ctx) : NULL;
    s_demo *app = calloc(1, sizeof(*app));
    loop.window = window;
    loop.ctx = ctx;
    loop.backend = backend;
    loop.app = app;

    if(!app || !backend){
        fprintf(stderr, "Unable to initialize GUI or OpenGL backend: %s\n", ctx && w95_error(ctx) ? w95_error(ctx) : "allocation failed");
        demo_cleanup(&loop);
        return EXIT_FAILURE;
    }

    app->window = window;
    app->icons = demo_atlas(backend);
    app->patterns = demo_pattern_atlas(backend);

    if(!app->icons || !app->patterns){
        fprintf(stderr, "Unable to upload demo textures.\n");
        demo_cleanup(&loop);
        return EXIT_FAILURE;
    }

    w95_style(ctx)->window_overflow = true;
    app->computer = app->drive = app->display = true;
    app->applied = (s_demo_settings){.color = DEMO_MARINE_BLUE, .custom_color = w95_style(ctx)->desktop, .preview = true, .extra_tab = true, .archive = 2, .spacing = 3, .intensity = 0.45f, .zoom = 1.0f,
                                     .window_shadows = w95_style(ctx)->window_shadows};
    app->scale = loop.requested_scale ? loop.requested_scale : 1;
    app->icon = -1;
    app->columns[0] = (s_w95_column){"Name", W95_COL_WEIGHT, 2, 0};
    app->columns[1] = (s_w95_column){"Type", W95_COL_FIXED, 113, 0};
    app->columns[2] = (s_w95_column){"Size", W95_COL_FIXED, 75, 0};
    app->columns[3] = (s_w95_column){"Archive", W95_COL_AUTO, 0, 0};
    app->table = (s_w95_table_state){-1, -1, -1, false};
    snprintf(app->applied.machine, sizeof(app->applied.machine), "WORKSTATION");
    snprintf(app->applied.note, sizeof(app->applied.note), "Desktop Explorer\n\nOpen a drive to browse its contents.\nUse Display Properties to change the desktop.");
    snprintf(app->status, sizeof(app->status), "Ready");
    app->staged = app->applied;
    demo_files(app);
    app->gallery.open = gallery_open;
    demo_widgets_init(&app->widgets);
    app->widgets.open = widgets_open;

    if(dock_open){
        app->widgets.page = WIDGET_DOCK;
    }

    if(sheet_open){
        app->widgets.page = WIDGET_SHEET;
    }

    loop.last_frame = glfwGetTime();
    loop.result = EXIT_SUCCESS;
#ifdef __EMSCRIPTEN__
    glfwSetWindowUserPointer(window, &loop);
    loop.key = glfwSetKeyCallback(window, demo_web_key);
    w95_set_platform(ctx, (s_w95_platform){&loop, demo_web_paste, demo_web_copy});
    demo_web_clip_events(&loop);
    emscripten_set_main_loop_arg(demo_web_frame, &loop, 0, false);
#else
    loop.settle = true;

    while(!glfwWindowShouldClose(window) && demo_step(&loop)){
    }

    demo_cleanup(&loop);
#endif

    return loop.result;
}

/*========================================================================*/

int main(int argc, char **argv){
    int result = demo_run(argc, argv);
#ifdef __EMSCRIPTEN__
    if(result != EXIT_SUCCESS){
        demo_web_state("error");
    }
#endif

    return result;
}
