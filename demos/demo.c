//<----- a self-contained desktop sample. the simulated drive contains generated records.
#ifndef W95_DIAGNOSTICS
#define W95_DIAGNOSTICS
#endif
#define W95_DEMO_SCHEDULER
#define W95_SVG
#define W95_PDF
#define W95_REPORT
#define W95_IMPLEMENTATION
#define W95_GLFW_OPENGL
#include "../w95.h"
#include <inttypes.h>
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
    CMD_COMPUTER = 1,
    CMD_DRIVE,
    CMD_DISPLAY,
    CMD_DETAILS,
    CMD_DARK,
    CMD_ABOUT,
    CMD_EXIT,
    CMD_TEAL,
    CMD_GREY,
    CMD_MARINE,
    CMD_GRID,
    CMD_GALLERY,
    CMD_WIDGETS,
    CMD_ENGINEERING,
    CMD_FONTS,
    CMD_NODES,
    CMD_IMAGE,
    CMD_CASCADE,
    CMD_TILE_H,
    CMD_TILE_V,
    CMD_RESTORE,
    CMD_STYLE_EDITOR,
    CMD_SURFACES,
    CMD_LAB,
    CMD_ATTACH_ALL,
    CMD_RECOVER,
    CMD_DROP_OUTSIDE,
    CMD_DEFAULT,
    CMD_THEME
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
    int theme;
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

/*========================================================================*/

static bool demo_row_begin(s_w95 *ctx, const char *label){
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING, .y = {.preferred = w95_control_height(ctx), .policy = W95_SIZE_FIXED}});

    if(!w95_panel_begin(ctx, label, 0)){
        return false;
    }

    w95_layout_box(ctx, W95_LAYOUT_HBOX);

    return true;
}

#include "demo_gallery.h"
#include "demo_widgets.h"
#include "demo_engineering.h"
#if !defined(W95_NO_APPLICATION) && !defined(W95_NO_STUDIO) && !defined(W95_NO_ANALYSIS)
#define DEMO_LAB
#include "demo_analysis.h"
#include "demo_drawing.h"
#include "demo_studio.h"
#include "demo_framework.h"
#endif
#include "demo_style.h"
#define STYLE_TITLE "Theme and style editor"

#ifndef W95_NO_NODES
#include "demo_nodes.h"
#define NODES_TITLE "Node Editor"
#endif

enum{
    DEMO_SIGNAL,
    DEMO_INSPECTOR,
    DEMO_LAYOUT,
    DEMO_SOURCE,
#ifndef W95_NO_SCENE3
    DEMO_SPINDLE,
#endif
    DEMO_PLOTS,
    DEMO_ENGINEERING,
    DEMO_WIDGETS,
#ifndef W95_NO_NODES
    DEMO_NODES,
#endif
    DEMO_DISPLAY,
    DEMO_DRIVE,
    DEMO_COMPUTER,
    DEMO_STYLES,
#ifdef DEMO_LAB
    DEMO_FRAMEWORK,
#endif
    DEMO_VIEW_COUNT,
    CMD_ACTIVATE = CMD_THEME + W95_THEME_CUSTOM,
    CMD_POPOUT = CMD_ACTIVATE + DEMO_VIEW_COUNT,
    CMD_ATTACH = CMD_POPOUT + DEMO_VIEW_COUNT
};

typedef struct{
    const char *title;
    const char *example;
    bool *open;
    s_w95_window_placement initial;
    s_w95_window_workspace saved;
    bool saved_open;
} s_demo_view;

typedef struct{
    bool open;
    bool signal_open;
    bool inspector_open;
    bool layout_open;
    bool code_open;
#ifndef W95_NO_SCENE3
    bool spindle_open;
    s_w95_view3 *camera;
#endif
    s_w95_range plot_range;
    bool zoom_once;
    bool drop_outside;
    bool running;
    bool warning;
    bool saved;
    int name_width;
    int saved_split;
    double phase;
    double last_time;
    s_demo_layouts signal;
    s_demo_widget_code editor;
    s_demo_widget_arrangement saved_dock;
    s_demo_view views[DEMO_VIEW_COUNT];
    s_w95_column columns[5];
    s_w95_table_state table;
} s_demo_surfaces;

typedef struct{
    GLFWwindow *window;
    s_w95_layout_tree *desktop;
    uint64_t desktop_menu;
    uint64_t desktop_toolbar;
    uint64_t desktop_workspace;
    uint64_t desktop_tasks;
    uint64_t desktop_status;
    s_w95 *ctx;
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
    bool style_open;
    float ui_scale;
    int current_theme;
    s_demo_gallery gallery;
    s_demo_widgets widgets;
    s_demo_engineering engineering;
    s_demo_surfaces surfaces;
#ifdef DEMO_LAB
    s_demo_lab lab;
#endif
#ifndef W95_NO_NODES
    s_demo_nodes nodes;
    bool nodes_open;
    int nodes_tab;
#endif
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
    double frame_ms;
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
    bool engineering_smoke;
    bool themes_smoke;
    bool gallery_smoke;
    bool surfaces_smoke;
    bool lab_smoke;
    const char *capture;
    float requested_scale;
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

static const int demo_file_icons[] = {W95_ICON_FOLDER, W95_ICON_PAGE, W95_ICON_PICTURE, W95_ICON_COMPUTER};
static const char *const demo_kinds[] = {"File folder", "Text document", "Bitmap image", "Application"};
static const char *const demo_patterns[] = {"(None)", "Brick", "Crosshatch", "Dots", "Grid", "Tiles", "Weave", "Wide stripes", "Diagonal", "Fine mesh"};
static const char *const demo_colors[] = {"Windows Standard", "Storm Grey", "Marine Blue", "Spruce", "Plum", "Custom", "Theme desktop"};
static const s_w95_color demo_swatches[] = {0x008080ffu, 0x808080ffu, 0x365880ffu, 0x36715bffu, 0x785978ffu};

enum{
    DEMO_TEAL,
    DEMO_GREY,
    DEMO_MARINE_BLUE,
    DEMO_CUSTOM_COLOR = sizeof(demo_swatches) / sizeof(demo_swatches[0]),
    DEMO_THEME_COLOR
};

/*========================================================================*/

static s_w95_image demo_icon(const s_demo *app, e_w95_stock_icon icon, int size){
    return w95_stock_icon(app->ctx, icon, size, app->scale);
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

#include "demo_surfaces.h"

/*========================================================================*/

static void demo_command(s_demo *app, s_w95 *ctx, int cmd){
    if(cmd >= CMD_ACTIVATE){
        int index = (cmd - CMD_ACTIVATE) % DEMO_VIEW_COUNT;
        const char *title = app->surfaces.views[index].title;

        if(cmd >= CMD_ATTACH){
            w95_window_attach(ctx, title);
        }else if(cmd >= CMD_POPOUT){
            w95_window_detach(ctx, title);
        }else{
            w95_window_raise(ctx, title);
        }

        return;
    }
    if(cmd >= CMD_THEME){
        app->applied.theme = app->staged.theme = cmd - CMD_THEME;

        return;
    }

    switch(cmd){
#ifdef DEMO_LAB
        case CMD_LAB:
            app->lab.open = true;
            w95_window_raise(ctx, DEMO_LAB_TITLE);
            break;
#endif
        case CMD_SURFACES:
            app->surfaces.open = true;
            w95_window_raise(ctx, DEMO_SURFACES_TITLE);
            break;
        case CMD_ATTACH_ALL:
            w95_window_attach_all(ctx);
            break;
        case CMD_RECOVER:
            demo_surfaces_recover(app);
            break;
        case CMD_DROP_OUTSIDE:
            if(w95_detach_on_drop(ctx, !app->surfaces.drop_outside)){
                app->surfaces.drop_outside = !app->surfaces.drop_outside;
            }

            break;
        case CMD_DEFAULT:
            demo_surfaces_restore(app, true);
            break;
        case CMD_STYLE_EDITOR:
            app->style_open = true;
            w95_window_raise(ctx, STYLE_TITLE);
            break;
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
        case CMD_ENGINEERING:
            app->engineering.open = true;
            w95_window_raise(ctx, ENGINEERING_TITLE);
            break;
        case CMD_WIDGETS:
            app->widgets.open = true;
            w95_window_raise(ctx, WIDGETS_TITLE);
            break;
#ifndef W95_NO_TRUETYPE
        case CMD_FONTS:
            app->widgets.open = true;
            app->widgets.page = WIDGET_FONTS;
            w95_window_raise(ctx, WIDGETS_TITLE);
            break;
#endif
#ifndef W95_NO_NODES
        case CMD_NODES:
            app->nodes_open = true;
            w95_window_raise(ctx, NODES_TITLE);
            break;
#endif
#ifdef DEMO_IMAGE_PICKER
        case CMD_IMAGE:
            app->widgets.open = true;
            app->widgets.page = WIDGET_IMAGES;
            w95_window_raise(ctx, WIDGETS_TITLE);
            demo_image_choose(&app->widgets.images);
            break;
#endif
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
        case CMD_DARK:
            app->applied.theme = app->applied.theme == W95_THEME_DARK ? W95_THEME_CLASSIC : W95_THEME_DARK;
            app->staged.theme = app->applied.theme;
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
            snprintf(app->message, sizeof(app->message), "Desktop Explorer\n\nA Windows 95-style desktop built with w95.\nThe drive and its documents are simulated.\nThe image gallery works with local files.");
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

static void demo_chrome(s_w95 *ctx, s_demo *app){
    static const s_w95_menu file_menu[] = {
        {"&Open drive", "Alt+F, O", CMD_DRIVE, 0, NULL, 0},
#ifdef DEMO_IMAGE_PICKER
        {"Open &image...", "Alt+F, I", CMD_IMAGE, 0, NULL, 0},
#endif
        {"Print...", NULL, 0, W95_MENU_DISABLED, NULL, 0},
        {NULL, NULL, 0, W95_MENU_SEPARATOR, NULL, 0}, {"E&xit", "Alt+F, X", CMD_EXIT, 0, NULL, 0}
    };
    s_w95_menu colors[] = {
        {"&Teal", "Alt+V, C, T", CMD_TEAL, app->applied.color == DEMO_TEAL ? W95_MENU_CHECKED : 0, NULL, 0},
        {"&Grey", "Alt+V, C, G", CMD_GREY, app->applied.color == DEMO_GREY ? W95_MENU_CHECKED : 0, NULL, 0},
        {"&Marine Blue", "Alt+V, C, M", CMD_MARINE, app->applied.color == DEMO_MARINE_BLUE ? W95_MENU_CHECKED : 0, NULL, 0}
    };
    s_w95_menu themes[W95_THEME_CUSTOM];

    for(int i = 0; i < W95_THEME_CUSTOM; ++i){
        themes[i] = (s_w95_menu){.label = w95_theme_name(ctx, i), .command = CMD_THEME + i, .flags = app->applied.theme == i ? W95_MENU_CHECKED : 0};
    }

    s_w95_menu view[] = {
        {"Desktop &color", NULL, 0, 0, colors, (int)(sizeof(colors) / sizeof(colors[0]))}, {"&Grid lines", "Alt+V, G", CMD_GRID, app->applied.grid ? W95_MENU_CHECKED : 0, NULL, 0},
        {"&Diagnostics", "Alt+V, D", CMD_DETAILS, app->applied.details ? W95_MENU_CHECKED : 0, NULL, 0},
        {"Dar&k mode", "Alt+V, K", CMD_DARK, app->applied.theme == W95_THEME_DARK ? W95_MENU_CHECKED : 0, NULL, 0},
        {.flags = W95_MENU_SEPARATOR},
        {"&Theme", NULL, 0, 0, themes, W95_THEME_CUSTOM},
        {"&Style editor...", "Alt+V, S", CMD_STYLE_EDITOR, 0, NULL, 0}
    };
    s_w95_menu activate[DEMO_VIEW_COUNT];
    s_w95_menu popout[DEMO_VIEW_COUNT];
    s_w95_menu attach[DEMO_VIEW_COUNT];
    int attached = 0;
    int detached = 0;

    for(int i = 0; i < DEMO_VIEW_COUNT; ++i){
        const s_demo_view *view = &app->surfaces.views[i];

        if(!*view->open){
            continue;
        }

        bool external = w95_window_is_detached(ctx, view->title);
        activate[attached + detached] = (s_w95_menu){.label = view->title, .shortcut = external ? "Detached" : "Attached", .command = CMD_ACTIVATE + i};

        if(external){
            attach[detached++] = (s_w95_menu){.label = view->title, .command = CMD_ATTACH + i};
        }else{
            popout[attached++] = (s_w95_menu){.label = view->title, .command = CMD_POPOUT + i};
        }
    }

    bool can_detach = attached && w95_backend_supports_external_windows(ctx);
    bool can_position = (w95_backend_capabilities(ctx) & W95_BACKEND_POSITION) != 0;
    s_w95_menu windows[] = {
#ifdef DEMO_LAB
        {.label = "&Framework Lab...", .command = CMD_LAB},
#endif
        {.label = "Presentation &surfaces...", .command = CMD_SURFACES},
        {.label = "&Activate", .children = activate, .count = attached + detached, .flags = attached + detached ? 0u : W95_MENU_DISABLED},
        {.label = "Pop &out", .children = popout, .count = attached, .flags = can_detach ? 0u : W95_MENU_DISABLED},
        {.label = "Rea&ttach", .children = attach, .count = detached, .flags = detached ? 0u : W95_MENU_DISABLED},
        {.label = "Reattach all", .command = CMD_ATTACH_ALL, .flags = detached ? 0u : W95_MENU_DISABLED},
        {.label = "Recover off-screen windows", .command = CMD_RECOVER},
        {.label = "Restore default workspace", .command = CMD_DEFAULT},
        {.label = "Detach on drop outside main window", .command = CMD_DROP_OUTSIDE, .flags = !can_position ? W95_MENU_DISABLED : app->surfaces.drop_outside ? W95_MENU_CHECKED : 0u},
        {.flags = W95_MENU_SEPARATOR},
        {"&My Computer", "Alt+W, M", CMD_COMPUTER, 0, NULL, 0}, {"&Local Disk (C:)", "Alt+W, L", CMD_DRIVE, 0, NULL, 0},
        {"&Display Properties", "Alt+W, D", CMD_DISPLAY, 0, NULL, 0}, {"&Plot Gallery", "Alt+W, P", CMD_GALLERY, 0, NULL, 0},
        {"&Engineering and Scientific Visualization", "Alt+W, E", CMD_ENGINEERING, 0, NULL, 0},
        {"&Widget Gallery", "Alt+W, W", CMD_WIDGETS, 0, NULL, 0},
#ifndef W95_NO_TRUETYPE
        {"&Fonts and Icons", "Alt+W, F", CMD_FONTS, 0, NULL, 0},
#endif
#ifndef W95_NO_NODES
        {"&Node Editor", "Alt+W, N", CMD_NODES, 0, NULL, 0},
#endif
        {.flags = W95_MENU_SEPARATOR}, {.label = "&Cascade", .command = CMD_CASCADE}, {.label = "Tile &horizontally", .command = CMD_TILE_H},
        {.label = "Tile &vertically", .command = CMD_TILE_V}, {.label = "&Restore all", .command = CMD_RESTORE}
    };
    static const s_w95_menu help[] = {{"&About Desktop Explorer...", "Alt+H, A", CMD_ABOUT, 0, NULL, 0}};
    s_w95_menu bar[] = {
        {"&File", NULL, 0, 0, file_menu, (int)(sizeof(file_menu) / sizeof(file_menu[0]))}, {"&View", NULL, 0, 0, view, (int)(sizeof(view) / sizeof(view[0]))},
        {"&Window", NULL, 0, 0, windows, (int)(sizeof(windows) / sizeof(windows[0]))}, {"&Help", NULL, 0, 0, help, 1}
    };
    w95_layout_select(ctx, app->desktop, app->desktop_menu);
    int action = w95_menu_bar(ctx, bar, 4);
    demo_command(app, ctx, action);

    const s_w95_tool tools[] = {
        {.action = {.label = "My Computer", .command = CMD_COMPUTER}, .image = demo_icon(app, W95_ICON_COMPUTER, 16), .tooltip = "Open My Computer"},
        {.action = {.label = "Local Disk", .command = CMD_DRIVE}, .image = demo_icon(app, W95_ICON_DRIVE, 16), .tooltip = "Browse drive C:"},
        {.action = {.label = "Properties", .command = CMD_DISPLAY, .children = view, .count = (int)(sizeof(view) / sizeof(view[0]))}, .image = demo_icon(app, W95_ICON_DISPLAY, 16), .tooltip = "Change display properties"},
        {.action = {.flags = W95_MENU_SEPARATOR}},
#ifdef DEMO_IMAGE_PICKER
        {.action = {.label = "Open image...", .command = CMD_IMAGE}, .image = demo_icon(app, W95_ICON_PICTURE, 16), .tooltip = "Load a local PNG or JPEG in the image gallery"},
#endif
#ifdef DEMO_LAB
        {.action = {.label = "Framework Lab", .command = CMD_LAB}, .tooltip = "Application settings, scientific analysis and developer tools"},
#endif
        {.action = {.label = "Plot Gallery", .command = CMD_GALLERY}, .image = demo_icon(app, W95_ICON_CHART, 16), .tooltip = "Open the plot gallery"},
        {.action = {.label = "Widget Gallery", .command = CMD_WIDGETS}, .image = demo_icon(app, W95_ICON_PAGE, 16), .tooltip = "Try widgets and change their properties"},
#ifndef W95_NO_NODES
        {.action = {.label = NODES_TITLE, .command = CMD_NODES}, .image = demo_icon(app, W95_ICON_NETWORK, 16), .tooltip = "Edit a studio patch or inspect the file delivery graph"},
#endif
        {.action = {.flags = W95_MENU_SEPARATOR}},
        {.action = {.label = "Engineering", .command = CMD_ENGINEERING}, .image = demo_icon(app, W95_ICON_CHART, 16), .tooltip = ENGINEERING_TITLE},
        {.action = {.label = "Surfaces", .command = CMD_SURFACES}, .tooltip = "Inspect windows, pop out views and save the workspace"},
        {.action = {.label = "Diagnostics", .command = CMD_DETAILS, .flags = app->applied.details ? W95_MENU_CHECKED : 0u}}
    };
    w95_layout_select(ctx, app->desktop, app->desktop_toolbar);
    demo_command(app, ctx, w95_toolbar(ctx, "Desktop toolbar", tools, (int)(sizeof(tools) / sizeof(tools[0]))));
}

/*========================================================================*/

static void demo_computer(s_w95 *ctx, s_demo *app, s_w95_rect workspace){
    int width = workspace.w < 760 ? 280 : 342;
    s_w95_rect initial = demo_window_initial(workspace, (s_w95_rect){22, 81, width, 239});

    if(!w95_begin_window(ctx, COMPUTER_TITLE, initial, &app->computer, W95_WINDOW_DEFAULT)){
        return;
    }

    s_w95_style *s = w95_style(ctx);
    static const int icons[] = {W95_ICON_DRIVE, W95_ICON_FOLDER, W95_ICON_DISPLAY, W95_ICON_NETWORK, W95_ICON_PAGE, W95_ICON_COMPUTER};
    static const char *const names[] = {"Local Disk (C:)", "Documents", "Control Panel", "Network", "Readme.txt", "System"};

    enum{
        W95_ICON_OPEN = 1,
        W95_ICON_INFO
    };

    static const s_w95_menu actions[] = {{.label = "&Open", .command = W95_ICON_OPEN}, {.label = "&Properties", .command = W95_ICON_INFO}};
    static const char *const types[] = {"Local disk", "File folder", "Settings folder", "Network folder", "Text document", "System settings"};
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING, .y = {.minimum = 64, .preferred = 163, .policy = W95_SIZE_EXPANDING}});

    if(w95_panel_begin(ctx, "desktop icons", 3)){
        s_w95_rect panel = w95_client_rect(ctx);
        w95_fill(ctx, panel, s->field);
        w95_bevel(ctx, panel, true);
        w95_layout_grid(ctx, 3);

        for(int i = 0; i < 6; ++i){
            w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING, .y = {.preferred = 70, .policy = W95_SIZE_EXPANDING}});
            s_w95_rect cell = w95_layout_slot(ctx);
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

            if(command == W95_ICON_INFO){
                snprintf(app->message, sizeof(app->message), "%s\n\nType: %s", names[i], types[i]);
                app->about = true;
            }else if(command == W95_ICON_OPEN || (a.pressed && w95_double_clicked(ctx)) || (a.focused && w95_input(ctx)->key[W95_KEY_ENTER])){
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

        w95_end_container(ctx);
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
            w95_image_label(ctx, demo_icon(app, demo_file_icons[f->kind], 16), f->name, W95_LEFT, 0u);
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

    return (s_w95_icon){file->name, demo_icon(app, demo_file_icons[file->kind], 32)};
}

/*========================================================================*/

static void demo_drive_icons(s_w95 *ctx, s_demo *app){
    int activated;

    if(w95_icon_view(ctx, app->folders[app->folder].label, app->file_count, 96, 60, &app->table.selected_row, app->icon_selection, &activated, demo_file_icon, app)){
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

    const char *locations[] = {"C:\\", app->folders[1].label, app->folders[2].label, app->folders[3].label};
    static const int directories[] = {0, 1, 2, 3};
    s_w95_breadcrumb path[] = {
        {.label = locations[0], .directory = 0, .siblings = locations, .sibling_ids = directories, .sibling_count = 4},
        {.label = locations[app->folder], .directory = app->folder, .siblings = locations + 1, .sibling_ids = directories + 1, .sibling_count = 3}
    };
    if(demo_row_begin(ctx, "drive location and view")){
        int directory = w95_breadcrumb_bar(ctx, "Drive location", path, app->folder ? 2 : 1);

        if(directory >= 0 && directory != app->folder){
            app->folder = directory;
            app->folders[0].expanded = true;
            demo_filter_folder(app);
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

        w95_end_container(ctx);
    }

    s_w95_split_region tree, files;
    w95_splitter(ctx, "folder divider", true, &app->folder_width, 68, 160, &tree, &files);

    if(w95_split_region_begin(ctx, "folder pane", tree, 0)){
        int previous = app->folder;
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING, .y.policy = W95_SIZE_EXPANDING});
        w95_tree(ctx, "folders", app->folders, (int)(sizeof(app->folders) / sizeof(app->folders[0])), &app->folder);

        if(previous != app->folder){
            demo_filter_folder(app);
        }

        w95_end_container(ctx);
    }

    if(w95_split_region_begin(ctx, "file pane", files, 0)){
        unsigned flags = W95_TABLE_HEADER | W95_TABLE_FIXED_HEADER | W95_TABLE_SELECT_ROW | W95_TABLE_SORT | W95_TABLE_RESIZE;

        if(app->applied.grid){
            flags |= W95_TABLE_HLINES | W95_TABLE_VLINES;
        }

        if(app->applied.stripes){
            flags |= W95_TABLE_STRIPED;
        }

        bool show_archive = app->applied.archive == 1 || (app->applied.archive == 2 && w95_client_rect(ctx).w >= 460);
        const char *table_id = app->folders[app->folder].label;

        if(app->drive_view){
            demo_drive_icons(ctx, app);
        }else if(w95_table(ctx, table_id, app->columns, show_archive ? 4 : 3, app->file_count, 22, flags, &app->table, demo_cell, app)){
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

static s_w95_color demo_desktop_color(s_w95 *ctx, const s_demo_settings *settings){
    if(settings->color == DEMO_THEME_COLOR){
        s_w95_style preview;

        return w95_theme_get(ctx, settings->theme, &preview) ? preview.desktop : w95_style(ctx)->desktop;
    }

    return settings->color == DEMO_CUSTOM_COLOR ? settings->custom_color : demo_swatches[settings->color];
}

/*========================================================================*/

static void demo_wallpaper(s_w95 *ctx, s_w95_rect area, const s_demo_settings *settings, s_w95_texture texture){
    w95_fill(ctx, area, demo_desktop_color(ctx, settings));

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
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING, .y = {.preferred = 129, .policy = W95_SIZE_FIXED}});
    s_w95_rect outer = w95_layout_slot(ctx);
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
            demo_blit(ctx, app, W95_ICON_FOLDER, (s_w95_rect){icons.x + 4, icons.y + 1, size, size});
            demo_blit(ctx, app, W95_ICON_PAGE, (s_w95_rect){icons.x + 8 + size, icons.y + 1, size, size});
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
           a->pattern != b->pattern || a->theme != b->theme || a->color != b->color || a->custom_color != b->custom_color || a->archive != b->archive || a->spacing != b->spacing ||
           a->intensity != b->intensity || a->zoom != b->zoom || strcmp(a->machine, b->machine) || strcmp(a->note, b->note);
}

/*========================================================================*/

static int demo_custom_theme(s_w95 *ctx){
    s_w95_style spruce;

    if(!w95_theme_get(ctx, W95_THEME_CLASSIC, &spruce)){
        return -1;
    }

    spruce.face = 0xc3d1c9ffu;
    spruce.light = 0xe0ede7ffu;
    spruce.shadow = 0x637b71ffu;
    spruce.dark = 0x162f29ffu;
    spruce.title = spruce.selection = spruce.accent = 0x12574affu;
    spruce.title_end = 0x418572ffu;
    spruce.inactive_title = 0x536960ffu;
    spruce.inactive_text = 0xd7e3deffu;
    spruce.desktop = 0x31564affu;
    spruce.alternate = 0xe6f4eeffu;
    spruce.plot_grid = 0xc1dbceffu;
    spruce.node_background = 0xe7eeedffu;

    return w95_theme_add(ctx, "Spruce", "Classic desktop with evergreen highlights", &spruce);
}

/*========================================================================*/

static void demo_theme_selector(s_w95 *ctx, s_demo *app){
    s_demo_settings *settings = &app->staged;
    int count = w95_theme_count(ctx);
    int index = 0;
    const char **names = demo_style_names(ctx, count, settings->theme, &index);

    if(!names){
        return;
    }

    if(demo_field_begin(ctx, "Theme")){
        if(w95_combo(ctx, "##theme", names, count, &index)){
            settings->theme = w95_theme_id(ctx, index);
        }

        w95_end_container(ctx);
    }

    s_w95_style preview;

    if(!w95_theme_get(ctx, settings->theme, &preview) || !w95_style_push(ctx, &preview)){
        return;
    }

    w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = 50, .policy = W95_SIZE_FIXED}});

    if(w95_panel_begin(ctx, "theme preview", 5)){
        s_w95_rect area = w95_inset(w95_client_rect(ctx), -5);
        w95_fill(ctx, area, preview.face);
        w95_bevel(ctx, area, true);
        w95_layout_grid(ctx, 3);
        w95_label_ex(ctx, "Active title", W95_CENTER, preview.title_text, preview.title, false);
        w95_label_ex(ctx, "Inactive title", W95_CENTER, preview.inactive_text, preview.inactive_title, false);
        w95_label_ex(ctx, "Selection", W95_CENTER, preview.selection_text, preview.selection, false);
        w95_label_ex(ctx, "Text field", W95_CENTER, preview.text, preview.field, false);
        w95_label_ex(ctx, "Control", W95_CENTER, preview.text, preview.face, false);
        w95_label_ex(ctx, "Tooltip", W95_CENTER, preview.text, preview.tip, false);
        w95_end_container(ctx);
    }

    w95_style_pop(ctx);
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

    if(w95_tabs_begin(ctx, "properties", tabs, 4, &app->tab)){
        if(app->tab == 0){
            demo_monitor(ctx, app);

            if(w95_group_begin(ctx, "Wallpaper")){
                w95_label(ctx, "Select a pattern for the desktop.");
                w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = 80, .policy = W95_SIZE_FIXED}});
                w95_listbox(ctx, "##patterns", demo_patterns, 10, &settings->pattern);
                w95_group_end(ctx);
            }

            w95_checkbox(ctx, "Show monitor preview", &settings->preview);
            w95_label(ctx, "Desktop color");

            if(demo_row_begin(ctx, "color scheme")){
                w95_combo(ctx, "##scheme", demo_colors, DEMO_THEME_COLOR + 1, &settings->color);

                s_w95_color color = demo_desktop_color(ctx, settings);

                if(w95_color_picker(ctx, "##desktop-color", &color, false)){
                    settings->color = DEMO_CUSTOM_COLOR;
                    settings->custom_color = color;
                }

                w95_end_container(ctx);
            }
        }else if(app->tab == 1){
            demo_theme_selector(ctx, app);
            w95_checkbox(ctx, "Show window shadows", &settings->window_shadows);

            if(w95_group_begin(ctx, "Directory view")){
                w95_checkbox(ctx, "Show grid lines", &settings->grid);
                w95_checkbox(ctx, "Alternate row colors", &settings->stripes);
                static const char *const archive_modes[] = {"Hidden", "Visible", "Automatic for wide windows"};
                w95_check3(ctx, "Archive column", &settings->archive);
                w95_label(ctx, archive_modes[settings->archive]);
                w95_group_end(ctx);
            }

            if(demo_field_begin(ctx, "Pattern contrast")){
                w95_slider(ctx, "##contrast", &settings->intensity, 0.0f, 1.0f);
                char contrast[16];
                snprintf(contrast, sizeof(contrast), "%.0f%%", 100.0 * settings->intensity);
                w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = w95_text_width(ctx, "100%") + 2, .policy = W95_SIZE_FIXED}});
                w95_value_label(ctx, contrast, W95_RIGHT, s->text, 1);
                w95_end_container(ctx);
            }

            w95_progress(ctx, settings->intensity);
            int preset = settings->zoom == 1.0f ? 0 : settings->zoom == 2.0f ? 1 : -1;

            if(demo_field_begin(ctx, "Preview scale")){
                if(w95_radio(ctx, "Normal", &preset, 0)){
                    settings->zoom = 1.0f;
                }

                if(w95_radio(ctx, "Large", &preset, 1)){
                    settings->zoom = 2.0f;
                }

                w95_end_container(ctx);
            }

            int size = (int)(16.0f * settings->zoom + 0.5f);
            w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = 32, .policy = W95_SIZE_FIXED}});
            w95_image_label(ctx, demo_icon(app, W95_ICON_DISPLAY, size), "Desktop monitor", W95_LEFT, 0u);
        }else if(app->tab == 2){
            if(w95_group_begin(ctx, "Computer")){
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

            if(demo_row_begin(ctx, "diagnostics")){
                w95_toggle(ctx, "Show diagnostics", &settings->details);

                w95_set_disabled(ctx, true);
                w95_button(ctx, "Detect hardware...");
                w95_set_disabled(ctx, false);
                w95_end_container(ctx);
            }

            if(!settings->extra_tab && w95_button_ex(ctx, "Reopen Notes", W95_BUTTON_TEXT)){
                settings->extra_tab = true;
            }
        }else{
            w95_label(ctx, "System notes");
            w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = 175, .policy = W95_SIZE_FIXED}});
            w95_edit(ctx, "##notes", settings->note, sizeof(settings->note), true);

            if(w95_button_ex(ctx, "About Desktop Explorer...", W95_BUTTON_TEXT)){
                demo_command(app, ctx, CMD_ABOUT);
            }
        }

        w95_tabs_end(ctx);
    }

    bool ok = false;
    bool cancel = false;
    bool apply = false;

    if(demo_row_begin(ctx, "properties actions")){
        const s_w95_layout_hint fill = {.x.policy = W95_SIZE_EXPANDING};
        w95_layout_next_hint(ctx, fill);
        ok = w95_button_ex(ctx, "OK", W95_BUTTON_DEFAULT);
        w95_layout_next_hint(ctx, fill);
        cancel = w95_button(ctx, "Cancel");
        w95_set_disabled(ctx, !demo_settings_changed(&app->applied, settings));
        w95_layout_next_hint(ctx, fill);
        apply = w95_button(ctx, "Apply");
        w95_set_disabled(ctx, false);
        w95_end_container(ctx);
    }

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

#ifndef W95_NO_NODES

/*========================================================================*/

static void demo_nodes_window(s_w95 *ctx, s_demo *app, s_w95_rect workspace){
    if(!app->nodes_open){
        return;
    }

    s_w95_rect initial = demo_window_initial(workspace, (s_w95_rect){workspace.x + 12, workspace.y + 8, (int)fmin(1100, workspace.w - 24), (int)fmin(620, workspace.h - 16)});

    if(!w95_begin_window(ctx, NODES_TITLE, initial, &app->nodes_open, W95_WINDOW_DEFAULT)){
        return;
    }

    s_demo_nodes *nodes = &app->nodes;

    if(!nodes->patch && !demo_nodes_init(ctx, nodes, true)){
        demo_nodes_destroy(nodes);
        *nodes = (s_demo_nodes){0};
        app->nodes_open = false;
        snprintf(app->status, sizeof(app->status), "Could not initialize the node editor.");
        w95_end_window(ctx);
        return;
    }

    static const s_w95_tab tabs[] = {{.label = "Studio patch"}, {.label = "File delivery (read only)"}};

    if(w95_tabs_begin(ctx, "Diagrams", tabs, 2, &app->nodes_tab)){
        if(app->nodes_tab == 0){
            demo_nodes_toolbar(ctx, nodes, NULL);

            if(w95_window_client(ctx).h >= 340 || nodes->notice){
                demo_nodes_status(ctx, nodes);
            }

            w95_node_editor(ctx, "Studio", nodes->patch);
        }else{
            if(demo_row_begin(ctx, "View")){
                demo_nodes_zoom_buttons(ctx, nodes->reference);
                w95_end_container(ctx);
            }

            w95_status(ctx, "Drag the background to pan.  Wheel to zoom.  Click a node to select it.");
            demo_nodes_delivery(ctx, nodes);
        }

        w95_tabs_end(ctx);
    }

    w95_end_window(ctx);
}
#endif

/*========================================================================*/

static void demo_frame(s_w95 *ctx, s_demo *app, int h){
    s_w95_style *s = w95_style(ctx);
    if(app->current_theme != app->applied.theme && w95_theme_apply(ctx, app->applied.theme)){
        app->current_theme = app->applied.theme;
        app->staged.window_shadows = app->applied.window_shadows = s->window_shadows;
    }

    s->window_shadows = app->applied.window_shadows;
    int row = w95_control_height(ctx);
    int bar = s->menu_h ? s->menu_h : 22;
    int text = w95_type_line(ctx, W95_TYPE_MENU) + 2 * (s->menu_padding.y < 0 ? 1 : s->menu_padding.y) + 2;
    w95_layout_set_hint(app->desktop, app->desktop_menu, (s_w95_layout_hint){.y = {.preferred = bar > text ? bar : text, .policy = W95_SIZE_FIXED}});
    w95_layout_set_hint(app->desktop, app->desktop_toolbar, (s_w95_layout_hint){.y = {.preferred = row > 30 ? row + 4 : 34, .policy = W95_SIZE_FIXED}});
    w95_layout_set_hint(app->desktop, app->desktop_tasks, (s_w95_layout_hint){.y = {.preferred = row + 4, .policy = W95_SIZE_FIXED}});
    w95_layout_set_hint(app->desktop, app->desktop_status, (s_w95_layout_hint){.y = {.preferred = row > 23 ? row + 4 : 27, .policy = W95_SIZE_FIXED}});
    w95_layout_bind(ctx, app->desktop);
    s_w95_rect workspace = w95_layout_geometry(app->desktop, app->desktop_workspace);
    w95_workspace(ctx, workspace);
    demo_wallpaper(ctx, workspace, &app->applied, app->patterns);
#if !defined(W95_NO_TRUETYPE) && !defined(__EMSCRIPTEN__)
    s_demo_fonts *fonts = &app->widgets.fonts;

    if(fonts->picker.open){
        fonts->pending = demo_image_picker_dialog(ctx, &fonts->picker, demo_icon(app, W95_ICON_FOLDER, 24), demo_icon(app, W95_ICON_PAGE, 24)) != NULL;
    }
#endif
#if defined(DEMO_IMAGE_PICKER) && !defined(__EMSCRIPTEN__)
    s_demo_images *images = &app->widgets.images;
    const char *path = demo_image_picker_dialog(ctx, &images->picker, demo_icon(app, W95_ICON_FOLDER, 24), demo_icon(app, W95_ICON_PICTURE, 24));

    if(path){
        demo_image_load(images, path);
    }
#endif
    demo_widget_file_dialog(ctx, &app->widgets.files, demo_icon(app, W95_ICON_FOLDER, 24), demo_icon(app, W95_ICON_PAGE, 24));
    w95_message_box(ctx, "Desktop Explorer", app->message, &app->about);
    const char *notice = w95_backend_capabilities(ctx) & W95_BACKEND_BROWSER ?
        "The separate window is unavailable. Your view remains here. Allow pop-ups for this site and try again." :
        "The system could not keep a separate window open. Your view remains in the workspace.";
    w95_message_box(ctx, "Presentation surfaces##error", notice, &app->surfaces.warning);
    demo_chrome(ctx, app);
    demo_computer(ctx, app, workspace);
    demo_drive(ctx, app, workspace, h);
    demo_properties(ctx, app, workspace);
    demo_gallery(ctx, &app->gallery, workspace, demo_icon(app, W95_ICON_CHART, 32), app->fps, app->render_ms);
    app->widgets.hierarchy.folder_image = demo_icon(app, W95_ICON_FOLDER, 16);
    app->widgets.hierarchy.file_image = demo_icon(app, W95_ICON_PAGE, 16);
#ifndef W95_NO_TRUETYPE
    //<----- keep the scale selector reachable after zooming into a smaller desktop.
    bool overflow = s->window_overflow;
    s->window_overflow = overflow && app->widgets.page != WIDGET_FONTS;
#endif
    demo_widgets(ctx, &app->widgets, workspace, demo_icon(app, W95_ICON_COMPUTER, 16));
#ifndef W95_NO_TRUETYPE
    s->window_overflow = overflow;
#endif
#ifndef W95_NO_NODES
    demo_nodes_window(ctx, app, workspace);
#endif
    demo_engineering(ctx, &app->engineering, workspace);
#ifdef DEMO_LAB
    demo_lab(ctx, &app->lab, workspace, &app->gallery.diagnostics);
#endif

    if(app->gallery.diagnostics){
        s_w95_rect initial = {workspace.x + workspace.w - 370, workspace.y + 154, 360, 312};
        w95_diagnostics_window(ctx, &app->gallery.diagnostics, demo_window_initial(workspace, initial), app->frame_ms, app->gui_ms, app->render_ms);
    }

    if(app->style_open){
        bool allow_overflow = s->window_overflow;
        s->window_overflow = false;
        s_w95_rect initial = demo_window_initial(workspace, (s_w95_rect){workspace.x + 8, workspace.y + 6, 1120, 690});

        if(w95_begin_window(ctx, STYLE_TITLE, initial, &app->style_open, W95_WINDOW_DEFAULT)){
            s->window_overflow = allow_overflow;
#ifndef W95_NO_TRUETYPE
            float previous = app->ui_scale;
#endif
            demo_style(ctx, &app->ui_scale);
            w95_end_window(ctx);

#ifndef W95_NO_TRUETYPE
            if(previous != app->ui_scale){
                app->widgets.fonts.scale = 0;
            }
#endif

            if(app->current_theme != w95_theme_current(ctx)){
                app->current_theme = app->applied.theme = app->staged.theme = w95_theme_current(ctx);
            }

            if(app->applied.window_shadows != s->window_shadows){
                app->applied.window_shadows = app->staged.window_shadows = s->window_shadows;
            }
        }else{
            s->window_overflow = allow_overflow;
        }
    }

    demo_surfaces_frame(app, workspace);
    w95_layout_select(ctx, app->desktop, app->desktop_tasks);
    w95_task_strip(ctx, "Open windows");
    w95_layout_select(ctx, app->desktop, app->desktop_status);

    if(!w95_panel_begin(ctx, "desktop status", 3)){
        return;
    }

    w95_layout_box(ctx, W95_LAYOUT_HBOX);
    w95_fill(ctx, w95_client_rect(ctx), s->face);
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING});

    if(app->applied.details){
        char metrics[200];
        snprintf(metrics, sizeof(metrics), "%.1f FPS    GUI %.2f ms    Draw %.2f ms    %zu batches    %zu vertices    %zu indices    %zu KiB",
                 app->fps, app->gui_ms, app->render_ms, app->last.command_count, app->last.vertex_count, app->last.index_count, w95_memory_used(ctx) / 1024u);
        w95_status(ctx, metrics);
    }else{
        w95_status(ctx, app->status);
    }

    w95_status(ctx, app->applied.machine);
    w95_end_container(ctx);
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
    float scale = app->ui_scale;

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
    bool continuous = loop->smoke || app->gallery.diagnostics || (app->engineering.open && app->engineering.page == DEMO_GIZMO) || widget_animation || app->applied.details || gallery_animating(&app->gallery) || glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;

    double delay = -1;
#ifndef W95_NO_APPLICATION
    delay = w95_frame_delay(ctx, glfwGetTime());
#endif

    if(continuous || loop->settle || delay == 0){
        glfwPollEvents();
    }else if(demo_signal_animating(app)){
        glfwWaitEventsTimeout(delay > 0 ? fmin(delay, 1.0 / 30.0) : 1.0 / 30.0);
    }else if(loop->hover_deadline > 0){
        double remaining = loop->hover_deadline - glfwGetTime();

        if(remaining > 0){
            glfwWaitEventsTimeout(delay > 0 ? fmin(delay, remaining) : remaining);
        }

        if(glfwGetTime() >= loop->hover_deadline){
            loop->hover_deadline = 0;
        }
    }else if(delay > 0){
        glfwWaitEventsTimeout(delay);
    }else{
        glfwWaitEvents();
    }
#endif

#ifndef W95_NO_TRUETYPE
    s_demo_fonts *fonts = &app->widgets.fonts;
#ifndef __EMSCRIPTEN__
    //<----- report load errors in the gallery before starting the next frame.
    if(fonts->pending){
        demo_font_loaded(fonts, w95_font_load_file(ctx, fonts->picker.selection, NULL, 0));
        fonts->pending = false;
    }
#endif
    scale = demo_font_scale(fonts, scale);
#endif

    if(loop->surfaces_smoke && !demo_surfaces_smoke(loop)){
        return false;
    }

#ifdef DEMO_LAB
    if(loop->lab_smoke){
        int frame = loop->frames / 4;
        int n = LAB_COUNT + 5 + 6;
        int view = frame % n;

        if(frame == n * W95_THEME_CUSTOM * 2){
            puts("Rendered Framework Lab across themes and scales.");

            return false;
        }

        app->applied.theme = (frame / n) % W95_THEME_CUSTOM;
        scale = frame >= n * W95_THEME_CUSTOM ? 1.5f : 1.0f;
        app->lab.page = view < LAB_COUNT ? view : view < LAB_COUNT + 5 ? LAB_ANALYSIS : LAB_STUDIO;
        GLOB_ANALYSIS.page = view >= LAB_COUNT && view < LAB_COUNT + 5 ? view - LAB_COUNT + 1 : 0;
        demo_studio_state.page = view >= LAB_COUNT + 5 ? view - LAB_COUNT - 4 : 0;
    }
#endif

    if(loop->themes_smoke){
        int pass = loop->frames / (4 * W95_THEME_CUSTOM);

        if(pass == 6){
            printf("Rendered %d themes at six scales.\n", W95_THEME_CUSTOM);

            return false;
        }

        app->applied.theme = (loop->frames / 4) % W95_THEME_CUSTOM;
        scale = (pass + 3) * 0.25f;
    }

    if(loop->widgets_smoke){
        int pass = loop->frames / (2 * WIDGET_FAMILY_COUNT);

        if(pass == 2){
            puts("Rendered every widget family at both test scales.");
            return false;
        }

        app->scale = pass + 1;
        app->widgets.page = (loop->frames / 2) % WIDGET_FAMILY_COUNT;
#ifndef W95_NO_TRUETYPE
        fonts->tab = pass ? DEMO_FONT_INSPECTOR : DEMO_FONT_BUTTONS;
#endif
#ifndef W95_NO_IMAGES
        if(app->widgets.page == WIDGET_IMAGES && loop->frames % 2 == 0){
            app->widgets.images.format = pass;
            app->widgets.images.refresh = true;
        }
#endif
        app->widgets.hierarchy.variable = pass != 0;
        app->widgets.focus.phone = pass != 0;
        app->widgets.focus.reverse = pass != 0;
        app->widgets.focus.notes_open = app->widgets.page == WIDGET_FOCUS && pass;
        app->widgets.focus.reset_open = app->widgets.page == WIDGET_FOCUS && !pass;
        app->widgets.layouts.tab = pass;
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

    if(loop->engineering_smoke){
        int pass = loop->frames / (3 * DEMO_ENGINEERING_COUNT);

        if(pass == 2 * W95_THEME_CUSTOM){
            printf("Rendered all engineering tabs in %d themes at both test scales.\n", W95_THEME_CUSTOM);

            return false;
        }

        app->engineering.page = (loop->frames / 3) % DEMO_ENGINEERING_COUNT;
        app->applied.theme = pass % W95_THEME_CUSTOM;
        app->scale = 1 + pass / W95_THEME_CUSTOM;
    }

    if(loop->widgets_smoke || loop->gallery_smoke || loop->engineering_smoke){
        scale = (float)app->scale;
    }

#ifndef W95_NO_TRUETYPE
    if(loop->smoke && !loop->widgets_smoke && !loop->gallery_smoke && app->widgets.page == WIDGET_FONTS){
        fonts->tab = loop->frames / 3;
        fonts->atlas = 2;
    }
#endif

    double start = glfwGetTime();

    if(loop->frames > 0 && start > loop->last_frame){
        app->frame_ms = (start - loop->last_frame) * 1000;
    }

#ifndef __EMSCRIPTEN__
    int old_x = w95_input(ctx)->mx, old_y = w95_input(ctx)->my;
    s_w95_id old_widget = w95_focused_widget(ctx);
    s_w95_id old_window = w95_focused_window(ctx);
#endif
    w95_glfw_begin_scaled(backend, scale);
    scale = w95_pixel_scale(ctx);
    app->scale = (int)ceilf(scale);
    s_w95_rect desktop = w95_client_rect(ctx);
#ifndef __EMSCRIPTEN__
    //<----- widgets can consume input edges while drawing the frame.
    loop->settle = !loop->frames || demo_input_changed(w95_input(ctx), old_x, old_y) || desktop.w != app->last.width || desktop.h != app->last.height;
#endif
#ifdef DEMO_LAB
    demo_lab_begin(ctx, &app->lab);
#endif
    demo_frame(ctx, app, desktop.h);
    w95_end_frame(ctx);
#ifndef __EMSCRIPTEN__
    loop->settle |= w95_layout_pending(ctx) || old_widget != w95_focused_widget(ctx) || old_window != w95_focused_window(ctx);

    if(loop->settle || continuous){
        //<----- paint the interaction result on the next frame and the delayed tooltip after a stationary hover.
        loop->hover_deadline = glfwGetTime() + 0.52;
    }
#endif

    double rendered_at = glfwGetTime();
    w95_glfw_render(backend);
#ifndef W95_NO_IMAGES
#ifndef W95_NO_IMAGE_FILES
    if(loop->capture && loop->frames == 5){
        s_w95_bitmap frame = {0};
        const char *error = NULL;
        bool ok = w95_glfw_capture(backend, &frame, NULL, &error) && w95_image_save(loop->capture, W95_IMAGE_PNG, &frame, NULL, &error);
        w95_bitmap_free(&frame);

        if(!ok){
            fprintf(stderr, "Capture failed. %s\n", error ? error : "Unknown error");
            loop->result = EXIT_FAILURE;
        }

        return false;
    }
#endif
    if(app->gallery.export_plot){
        s_w95_bitmap frame = {0};
        s_w95_image_buffer encoded = {0};
        const char *error = NULL;
        bool jpeg = app->gallery.export_plot == 2;
        app->gallery.export_plot = 0;
        s_w95_rect plot = app->gallery.bounds;
        const s_w95_presentation *surface = w95_window_presentation(ctx, GALLERY_TITLE);

        if(surface){
            scale = surface->scale;
        }

        int left = (int)lround(plot.x * (double)scale);
        int top = (int)lround(plot.y * (double)scale);
        s_w95_rect crop = {left, top, (int)lround((plot.x + (double)plot.w) * scale) - left, (int)lround((plot.y + (double)plot.h) * scale) - top};

        if(app->gallery.emitted && w95_glfw_capture_window(backend, GALLERY_TITLE, &frame, NULL, &error) &&
           w95_plot_encode(&frame, crop, 1, jpeg ? W95_IMAGE_JPEG : W95_IMAGE_PNG, &encoded, NULL, &error)){
            s_demo_images download = {0};
            demo_image_export(&download, &encoded, jpeg ? "w95-plot.jpg" : "w95-plot.png");
            snprintf(app->gallery.status, sizeof(app->gallery.status), "%s", download.status);
        }else{
            snprintf(app->gallery.status, sizeof(app->gallery.status), "%s", error ? error : "No visible plot");
        }

        w95_image_buffer_free(&encoded);
        w95_bitmap_free(&frame);
#ifndef __EMSCRIPTEN__
        loop->settle = true;
#endif
    }

    if(app->widgets.images.capture){
        demo_image_screenshot(&app->widgets.images);
#ifndef __EMSCRIPTEN__
        loop->settle = true;
#endif
    }

    if(loop->smoke && app->widgets.page == WIDGET_IMAGES && !app->widgets.images.preview.texture){
        fprintf(stderr, "Image preview failed. %s\n", app->widgets.images.status);
        loop->result = EXIT_FAILURE;
        return false;
    }
#endif
    double end = glfwGetTime();
    app->gui_ms = (rendered_at - start) * 1000.0;
    app->render_ms = (end - rendered_at) * 1000.0;
    app->last = w95_draw_data(ctx);

    if(loop->frames > 0 && start > loop->last_frame){
        double sample = 1.0 / (start - loop->last_frame);
        app->fps = loop->frames == 1 ? sample : 0.9 * app->fps + 0.1 * sample;
    }

    loop->last_frame = start;

    bool check_gallery = loop->gallery_smoke || (loop->smoke && app->gallery.open && !loop->widgets_smoke && loop->frames == 2);

    if(check_gallery && !gallery_smoke_rendered(&app->gallery)){
        fprintf(stderr, "Empty plot in %s / %s at scale %d.\n", gallery_titles[app->gallery.page],
                gallery_examples[app->gallery.page].names[app->gallery.example[app->gallery.page]], app->scale);
        loop->result = EXIT_FAILURE;
        return false;
    }

#ifndef W95_NO_NODES
    if(loop->smoke && app->nodes_open && loop->frames == 2 && (!app->nodes.patch || w95_nodes_view(app->nodes.patch)->zoom != 1.0)){
        fprintf(stderr, "Expected the studio patch to open at 100%% zoom.\n");
        loop->result = EXIT_FAILURE;
        return false;
    }
#endif

    if(loop->themes_smoke && (w95_theme_current(ctx) != (loop->frames / 4) % W95_THEME_CUSTOM || scale != (loop->frames / (4 * W95_THEME_CUSTOM) + 3) * 0.25f)){
        fprintf(stderr, "Theme or DPI selection failed at frame %d.\n", loop->frames);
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

    int smoke_frames = 3;
#ifndef W95_NO_TRUETYPE
    if(loop->smoke && !loop->widgets_smoke && !loop->gallery_smoke && app->widgets.page == WIDGET_FONTS){
        smoke_frames = 9;

        if(loop->frames == smoke_frames && !w95_font_stats(ctx).rasterizations){
            fprintf(stderr, "Expected the font showcase to rasterize the sample.\n");
            loop->result = EXIT_FAILURE;
            return false;
        }
    }
#endif

    if(loop->smoke && !loop->capture && !loop->lab_smoke && !loop->widgets_smoke && !loop->gallery_smoke && !loop->engineering_smoke && !loop->themes_smoke && !loop->surfaces_smoke && loop->frames == smoke_frames){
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
        w95_presentation_callback(loop->ctx, NULL, NULL);
#ifdef DEMO_LAB
        w95_file_drop_callback(loop->ctx, NULL, NULL);
        w95_history_destroy(app->lab.history);
        demo_analysis_free();
        demo_studio_destroy();
        demo_drawing_close();
#endif
#ifndef W95_NO_IMAGES
        demo_images_destroy(&app->widgets.images);
#endif
        w95_glfw_delete_texture(backend, app->patterns);
    }

    if(app){
#ifndef W95_NO_TRUETYPE
#ifdef __EMSCRIPTEN__
        demo_web_files(NULL, 0, true);
#else
        demo_image_picker_destroy(&app->widgets.fonts.picker);
#endif
#endif
#ifndef W95_NO_NODES
        demo_nodes_destroy(&app->nodes);
#endif
        w95_layout_destroy(app->desktop);
        w95_layout_destroy(app->surfaces.signal.channels);
        demo_widget_code_destroy(&app->surfaces.editor);
        w95_layout_destroy(app->gallery.signals);
        w95_layout_destroy(app->widgets.layouts.channels);
        demo_widget_hierarchy_destroy(&app->widgets.hierarchy);
        demo_widget_code_destroy(&app->widgets.code);
        w95_sheet_destroy(app->widgets.sheet.orders);
#ifndef W95_NO_SCENE3
        free(app->gallery.cloud);
#endif
#ifndef W95_NO_RESAMPLE
        demo_scientific_cleanup();
        w95_image_viewer_free(&app->engineering.image);
#endif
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
        delete Module['w95ClipboardEvent'];
        return;
    }

    const canvas = Module['canvas'];
    const listeners = new AbortController();
    Module['w95ClipListeners'] = listeners;
    const keys = {copy: 67, cut: 88, paste: 86};
    Module['w95ClipboardEvent'] = event => {
        if(!event.clipboardData){
            return;
        }

        const type = event.type;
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
    };

    for(const type of Object.keys(keys)){
        document.addEventListener(type, event => {
            if(document.activeElement === canvas){
                Module['w95ClipboardEvent'](event);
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
#ifndef W95_NO_SCENE3
    int scene = 0;
    bool stress = false;
#endif
    bool engineering_open = false;
    bool gallery_open = false, widgets_open = false, sheet_open = false, dock_open = false;
#ifndef W95_NO_NODES
    bool nodes_open = false;
#endif
    bool layouts_open = false, focus_open = false;
    bool styles_open = false;
    bool surfaces_open = false;
#ifdef DEMO_LAB
    int lab_page = -1;
#endif
    int theme = W95_THEME_CLASSIC;
#ifndef W95_NO_TRUETYPE
    bool fonts_open = false;
    const char *font_path = NULL;
#endif
#ifndef W95_NO_IMAGES
    bool images_open = false;
#ifndef W95_NO_IMAGE_FILES
    const char *image_path = NULL;
#endif
#endif

    for(int i = 1; i < argc; ++i){
        if(!strcmp(argv[i], "--smoke")){
            loop.smoke = true;
        }else if(!strcmp(argv[i], "--dark")){
            theme = W95_THEME_DARK;
        }else if(!strcmp(argv[i], "--theme") && i + 1 < argc){
            const char *value = argv[++i];

            if(value[0] < '0' || value[0] >= '0' + W95_THEME_CUSTOM || value[1]){
                fprintf(stderr, "Expected a theme number from 0 to %d.\n", W95_THEME_CUSTOM - 1);

                return EXIT_FAILURE;
            }

            theme = value[0] - '0';
#if !defined(W95_NO_IMAGES) && !defined(W95_NO_IMAGE_FILES)
        }else if(!strcmp(argv[i], "--capture") && i + 1 < argc){
            loop.capture = argv[++i];
            loop.smoke = true;
#endif
#ifdef DEMO_LAB
        }else if(!strcmp(argv[i], "--lab")){
            lab_page = LAB_SETTINGS;
        }else if(!strcmp(argv[i], "--lab-smoke")){
            lab_page = LAB_SETTINGS;
            loop.lab_smoke = loop.smoke = true;
        }else if(!strcmp(argv[i], "--studio")){
            lab_page = LAB_STUDIO;
            demo_studio_state.page = 0;
        }else if(!strcmp(argv[i], "--wizard")){
            lab_page = LAB_STUDIO;
            demo_studio_state.page = 1;
        }else if(!strcmp(argv[i], "--timeline")){
            lab_page = LAB_STUDIO;
            demo_studio_state.page = 2;
        }else if(!strcmp(argv[i], "--curves")){
            lab_page = LAB_STUDIO;
            demo_studio_state.page = 3;
        }else if(!strcmp(argv[i], "--assets")){
            lab_page = LAB_STUDIO;
            demo_studio_state.page = 4;
        }else if(!strcmp(argv[i], "--console")){
            lab_page = LAB_STUDIO;
            demo_studio_state.page = 5;
        }else if(!strcmp(argv[i], "--merge")){
            lab_page = LAB_STUDIO;
            demo_studio_state.page = 6;
        }else if(!strcmp(argv[i], "--report")){
            lab_page = LAB_REPORT;
        }else if(!strcmp(argv[i], "--inspect")){
            lab_page = LAB_INSPECT;
        }else if(!strcmp(argv[i], "--analysis") || !strcmp(argv[i], "--volume")){
            lab_page = LAB_ANALYSIS;
            GLOB_ANALYSIS.page = !strcmp(argv[i], "--volume") ? 3 : 0;
#endif
        }else if(!strcmp(argv[i], "--styles")){
            styles_open = true;
        }else if(!strcmp(argv[i], "--surfaces")){
            surfaces_open = true;
        }else if(!strcmp(argv[i], "--surfaces-smoke")){
            loop.surfaces_smoke = loop.smoke = surfaces_open = true;
        }else if(!strcmp(argv[i], "--themes-smoke")){
            loop.themes_smoke = loop.smoke = styles_open = true;
        }else if(!strcmp(argv[i], "--engineering")){
            engineering_open = true;
        }else if(!strcmp(argv[i], "--engineering-smoke")){
            loop.engineering_smoke = engineering_open = loop.smoke = true;
        }else if(!strcmp(argv[i], "--gallery")){
            gallery_open = true;
#ifndef W95_NO_SCENE3
        }else if(!strcmp(argv[i], "--stress")){
            stress = gallery_open = true;
        }else if(!strcmp(argv[i], "--scene") || !strcmp(argv[i], "--axes")){
            gallery_open = true;
            scene = !strcmp(argv[i], "--axes") ? GALLERY_AXES : GALLERY_SURVEY;
#endif
#ifndef W95_NO_NODES
        }else if(!strcmp(argv[i], "--nodes")){
            nodes_open = true;
#endif
        }else if(!strcmp(argv[i], "--sheet")){
            widgets_open = sheet_open = true;
        }else if(!strcmp(argv[i], "--widgets")){
            widgets_open = true;
        }else if(!strcmp(argv[i], "--focus")){
            focus_open = widgets_open = true;
        }else if(!strcmp(argv[i], "--layouts")){
            layouts_open = widgets_open = true;
        }else if(!strcmp(argv[i], "--workspace")){
            dock_open = widgets_open = true;
#ifndef W95_NO_TRUETYPE
        }else if(!strcmp(argv[i], "--fonts")){
            fonts_open = widgets_open = true;
        }else if(!strcmp(argv[i], "--font") && i + 1 < argc){
            fonts_open = widgets_open = true;
            font_path = argv[++i];
#endif
#ifndef W95_NO_IMAGES
        }else if(!strcmp(argv[i], "--images")){
            images_open = widgets_open = true;
#ifndef W95_NO_IMAGE_FILES
        }else if(!strcmp(argv[i], "--image") && i + 1 < argc){
            images_open = widgets_open = true;
            image_path = argv[++i];
#endif
#endif
        }else if(!strcmp(argv[i], "--widgets-smoke")){
            loop.widgets_smoke = widgets_open = loop.smoke = true;
        }else if(!strcmp(argv[i], "--gallery-smoke")){
            loop.smoke = gallery_open = loop.gallery_smoke = true;
        }else if(!strcmp(argv[i], "--scale") && i + 1 < argc){
            char *end;
            loop.requested_scale = strtof(argv[++i], &end);

            if(*end || !(loop.requested_scale >= 0.75f && loop.requested_scale <= 8)){
                fprintf(stderr, "Expected a scale between 0.75 and 8.\n");
                return EXIT_FAILURE;
            }
        }else{
            fprintf(stderr, "Usage: %s [--scale 0.75..8] [--dark] [--theme 0..%d] [--lab|--studio|--wizard|--timeline|--curves|--assets|--console|--merge|--analysis|--volume|--report|--inspect|--lab-smoke] [--capture PNG] [--styles] [--surfaces] [--surfaces-smoke] [--themes-smoke] [--smoke] [--gallery] [--stress] [--scene] [--axes] [--gallery-smoke] [--engineering] [--engineering-smoke] [--widgets] [--focus] [--nodes] [--sheet] [--workspace] [--layouts] [--images] [--image PATH] [--fonts] [--font PATH] [--widgets-smoke]\n", argv[0], W95_THEME_CUSTOM - 1);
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
    int window_width = 960;
    int window_height = 652;

#if defined(DEMO_LAB) && !defined(__EMSCRIPTEN__)
    if(lab_page >= 0){
        window_width = 1120;
        window_height = 812;
    }
#endif

    GLFWwindow *window = glfwCreateWindow(window_width, window_height, "Desktop Explorer", NULL, NULL);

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

    app->desktop = w95_layout_create(W95_LAYOUT_VBOX);
    app->desktop_menu = w95_layout_add_widget(app->desktop, (s_w95_cell){0}, (s_w95_layout_hint){.y = {.preferred = 22, .policy = W95_SIZE_FIXED}});
    app->desktop_toolbar = w95_layout_add_widget(app->desktop, (s_w95_cell){0}, (s_w95_layout_hint){.y = {.preferred = 34, .policy = W95_SIZE_FIXED}});
    app->desktop_workspace = w95_layout_add_widget(app->desktop, (s_w95_cell){0}, (s_w95_layout_hint){.y.policy = W95_SIZE_EXPANDING});
    app->desktop_tasks = w95_layout_add_widget(app->desktop, (s_w95_cell){0}, (s_w95_layout_hint){.y = {.preferred = w95_style(ctx)->control_h + 4, .policy = W95_SIZE_FIXED}});
    app->desktop_status = w95_layout_add_widget(app->desktop, (s_w95_cell){0}, (s_w95_layout_hint){.y = {.preferred = 27, .policy = W95_SIZE_FIXED}});

    if(!app->desktop_menu || !app->desktop_toolbar || !app->desktop_workspace || !app->desktop_tasks || !app->desktop_status){
        fprintf(stderr, "Unable to initialize the desktop layout.\n");
        demo_cleanup(&loop);
        return EXIT_FAILURE;
    }

    app->window = window;
    app->ctx = ctx;
    app->patterns = demo_pattern_atlas(backend);

    if(!app->patterns){
        fprintf(stderr, "Unable to upload demo textures.\n");
        demo_cleanup(&loop);
        return EXIT_FAILURE;
    }

    w95_style(ctx)->window_overflow = true;
    app->computer = app->drive = app->display = true;
    demo_custom_theme(ctx);
    app->style_open = styles_open;
    app->ui_scale = loop.requested_scale;
    app->applied = (s_demo_settings){
        .theme = theme, .color = DEMO_THEME_COLOR, .custom_color = w95_style(ctx)->desktop,
        .preview = true, .extra_tab = true, .archive = 2, .spacing = 3, .intensity = 0.45f, .zoom = 1.0f,
        .window_shadows = w95_style(ctx)->window_shadows
    };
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
    app->engineering.open = engineering_open;
    app->gallery.open = gallery_open;
#ifndef W95_NO_SCENE3
    if(stress){
        app->gallery.page = GALLERY_PERF;
        app->gallery.example[GALLERY_PERF] = GALLERY_ZOOM;
        app->gallery.zoom = 2;
        app->gallery.diagnostics = true;
    }else if(scene){
        app->gallery.page = GALLERY_SPATIAL;
        app->gallery.example[GALLERY_SPATIAL] = scene;
    }
#endif
    demo_widgets_init(&app->widgets);
    app->widgets.open = widgets_open;
#ifndef W95_NO_TRUETYPE
    s_demo_fonts *fonts = &app->widgets.fonts;
    fonts->ctx = ctx;
    fonts->tile = (s_w95_image){app->patterns, PATTERN_SIZE, PATTERN_SIZE, 4.0f / PATTERN_COUNT, 0, 5.0f / PATTERN_COUNT, 1};
#ifdef __EMSCRIPTEN__
    demo_web_files(fonts, W95_FONT_FILE_LIMIT, true);
#endif

    if(fonts_open){
        app->widgets.page = WIDGET_FONTS;

        if(loop.requested_scale){
            w95_set_pixel_scale(ctx, loop.requested_scale);
        }

        demo_fonts_init(ctx, fonts);

        if(font_path){
            if(!demo_font_loaded(fonts, w95_font_load_file(ctx, font_path, NULL, 0))){
                fprintf(stderr, "%s\n", fonts->status);
                demo_cleanup(&loop);
                return EXIT_FAILURE;
            }

            fonts->tab = DEMO_FONT_PREVIEW;
        }
    }
#endif
#ifndef W95_NO_NODES
    app->nodes_open = nodes_open;
#endif

#ifndef W95_NO_IMAGES
    s_demo_images *images = &app->widgets.images;
    images->backend = backend;
    images->options = w95_image_defaults();
    images->options.jpeg_quality = 70;
    images->options.keep_16 = true;
    images->sampling = images->options.subsampling;
    int max_texture = 0;
    glGetIntegerv(GL_MAX_TEXTURE_SIZE, &max_texture);
    images->options.max_width = demo_widget_clamp(max_texture, 1, images->options.max_width);
    images->options.max_height = demo_widget_clamp(max_texture, 1, images->options.max_height);

#ifdef __EMSCRIPTEN__
    demo_web_files(images, images->options.max_bytes, false);
#endif
#ifndef W95_NO_IMAGE_FILES
    if(image_path && !demo_image_load(images, image_path)){
        fprintf(stderr, "%s\n", images->status);
        demo_cleanup(&loop);
        return EXIT_FAILURE;
    }
#endif

    if(images_open){
        app->widgets.page = WIDGET_IMAGES;
    }
#endif

    if(focus_open){
        app->widgets.page = WIDGET_FOCUS;
    }

    if(layouts_open){
        app->widgets.page = WIDGET_LAYOUTS;
    }

    if(dock_open){
        app->widgets.page = WIDGET_DOCK;
    }

    if(sheet_open){
        app->widgets.page = WIDGET_SHEET;
    }

#ifdef DEMO_LAB
    if(lab_page >= 0){
        app->lab.open = true;
        app->lab.page = lab_page;
    }
#endif
    demo_surfaces_init(app, surfaces_open);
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
