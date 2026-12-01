//<----- w95.h | a C99 immediate-mode gui for a classic desktop workspace.
//<----- define W95_IMPLEMENTATION in one translation unit. define W95_GLFW_OPENGL
//<----- before inclusion to enable the bundled adapters. see README.md and API.md.
#ifndef W95_H_INCLUDED
#define W95_H_INCLUDED

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct s_w95 s_w95;
typedef uint64_t s_w95_id;
typedef uintptr_t s_w95_texture;
typedef uint32_t s_w95_color;

typedef struct{
    int x;
    int y;
    int w;
    int h;
} s_w95_rect;

#define W95_RGBA(r, g, b, a) (((uint32_t)(r) << 24) | ((uint32_t)(g) << 16) | ((uint32_t)(b) << 8) | (uint32_t)(a))
#define W95_WHITE_TEXTURE ((s_w95_texture)0)
#define W95_FONT_TEXTURE ((s_w95_texture)1)
#define W95_FONT_WIDTH 256
#define W95_FONT_HEIGHT 256
#define W95_FONT_LINE 15

typedef enum{
    W95_KEY_TAB,
    W95_KEY_ENTER,
    W95_KEY_SPACE,
    W95_KEY_ESCAPE,
    W95_KEY_LEFT,
    W95_KEY_RIGHT,
    W95_KEY_UP,
    W95_KEY_DOWN,
    W95_KEY_HOME,
    W95_KEY_END,
    W95_KEY_PAGE_UP,
    W95_KEY_PAGE_DOWN,
    W95_KEY_BACKSPACE,
    W95_KEY_DELETE,
    W95_KEY_ALT,
    W95_KEY_A,
    W95_KEY_B,
    W95_KEY_C,
    W95_KEY_D,
    W95_KEY_E,
    W95_KEY_F,
    W95_KEY_G,
    W95_KEY_H,
    W95_KEY_I,
    W95_KEY_J,
    W95_KEY_K,
    W95_KEY_L,
    W95_KEY_M,
    W95_KEY_N,
    W95_KEY_O,
    W95_KEY_P,
    W95_KEY_Q,
    W95_KEY_R,
    W95_KEY_S,
    W95_KEY_T,
    W95_KEY_U,
    W95_KEY_V,
    W95_KEY_W,
    W95_KEY_X,
    W95_KEY_Y,
    W95_KEY_Z,
    W95_KEY_COUNT
} e_w95_key;

typedef enum{
    W95_CURSOR_ARROW,
    W95_CURSOR_TEXT,
    W95_CURSOR_HAND,
    W95_CURSOR_SIZE_X,
    W95_CURSOR_SIZE_Y,
    W95_CURSOR_SIZE_NWSE,
    W95_CURSOR_SIZE_NESW,
    W95_CURSOR_COUNT
} e_w95_cursor;

typedef enum{
    W95_MOUSE_LEFT,
    W95_MOUSE_RIGHT,
    W95_MOUSE_MIDDLE,
    W95_MOUSE_COUNT
} e_w95_mouse;

//<----- input uses top-left logical pixels, wheel steps and monotonic seconds.
//<----- pressed, released and key are edges for this frame. down and key_down are levels.
typedef struct{
    int mx;
    int my;
    int wheel_x;
    int wheel_y;
    bool down[W95_MOUSE_COUNT];
    bool pressed[W95_MOUSE_COUNT];
    bool released[W95_MOUSE_COUNT];
    bool key[W95_KEY_COUNT];
    bool key_down[W95_KEY_COUNT];
    bool shift;
    bool ctrl;
    bool alt;
    char text[256];
    double time;
} s_w95_input;

typedef struct{
    s_w95_color face;
    s_w95_color light;
    s_w95_color highlight;
    s_w95_color shadow;
    s_w95_color dark;
    s_w95_color text;
    s_w95_color disabled;
    s_w95_color field;
    s_w95_color selection;
    s_w95_color selection_text;
    s_w95_color title;
    s_w95_color title_text;
    s_w95_color inactive_title;
    s_w95_color inactive_text;
    s_w95_color desktop;
    s_w95_color workspace;
    s_w95_color alternate;
    s_w95_color tip;
    int padding;
    int spacing;
    int control_h;
    int title_h;
    int scrollbar;
    int icon_size;
    int check_size;
    int row_h;
    int min_thumb;
    bool window_shadows;
    bool window_overflow;
} s_w95_style;

typedef struct{
    void *user;
    void *(*alloc)(void *user, size_t bytes);
    void (*free)(void *user, void *ptr);
} s_w95_allocator;

typedef struct{
    void *user;
    const char *(*get_clipboard)(void *user);
    void (*set_clipboard)(void *user, const char *text);
} s_w95_platform;

//<----- commands reference triangle indices in painter's order. colors use straight alpha.
typedef struct{
    float x;
    float y;
    float u;
    float v;
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;
} s_w95_vertex;

typedef struct{
    s_w95_rect clip;
    s_w95_texture texture;
    size_t first;
    size_t count;
    int layer;
} s_w95_command;

typedef struct{
    const s_w95_vertex *vertices;
    const uint32_t *indices;
    const s_w95_command *commands;
    size_t vertex_count;
    size_t index_count;
    size_t command_count;
    int width;
    int height;
} s_w95_draw_data;

typedef struct{
    bool hovered;
    bool pressed;
    bool held;
    bool released;
    bool clicked;
    bool focused;
    bool disabled;
} s_w95_action;

/*========================================================================*/

//<----- contexts own their state and reusable draw buffers. pass NULL for the standard allocator.
s_w95 *w95_create(const s_w95_allocator *allocator);
void w95_destroy(s_w95 *ctx);
s_w95_style *w95_style(s_w95 *ctx);
void w95_set_platform(s_w95 *ctx, s_w95_platform platform);
void w95_begin_frame(s_w95 *ctx, int width, int height, const s_w95_input *input);
void w95_end_frame(s_w95 *ctx);
//<----- after end_frame the returned buffers remain valid until the next frame or destruction.
s_w95_draw_data w95_draw_data(const s_w95 *ctx);
size_t w95_memory_used(const s_w95 *ctx);
const char *w95_error(const s_w95 *ctx);
bool w95_wants_mouse(const s_w95 *ctx);
bool w95_wants_keyboard(const s_w95 *ctx);
e_w95_cursor w95_cursor(const s_w95 *ctx);
const s_w95_input *w95_input(const s_w95 *ctx);
bool w95_double_clicked(const s_w95 *ctx);
void w95_set_cursor(s_w95 *ctx, e_w95_cursor cursor);
//<----- sets the disabled flag for subsequent widgets until changed or the next frame begins.
void w95_set_disabled(s_w95 *ctx, bool disabled);
//<----- repeated labels use a scoped occurrence number. push application keys for reorderable items.
s_w95_id w95_id(s_w95 *ctx, const char *label);
bool w95_push_id(s_w95 *ctx, const char *key);
void w95_pop_id(s_w95 *ctx);
//<----- storage is zeroed on creation and valid until destruction. each id has one size.
void *w95_state(s_w95 *ctx, s_w95_id id, size_t size);
s_w95_action w95_interact(s_w95 *ctx, s_w95_id id, s_w95_rect r, bool focusable);
s_w95_rect w95_intersection(s_w95_rect a, s_w95_rect b);
bool w95_contains(s_w95_rect rect, int x, int y);
s_w95_rect w95_inset(s_w95_rect rect, int amount);
bool w95_push_clip(s_w95 *ctx, s_w95_rect rect);
void w95_pop_clip(s_w95 *ctx);
//<----- container and clip rectangles use desktop coordinates. end only after a successful begin.
bool w95_begin_container(s_w95 *ctx, const char *id, s_w95_rect rect, int padding);
void w95_end_container(s_w95 *ctx);
s_w95_rect w95_available(const s_w95 *ctx);
s_w95_rect w95_place(s_w95 *ctx, int width, int height);
void w95_same_line(s_w95 *ctx);
void w95_horizontal(s_w95 *ctx, bool horizontal);
//<----- a one-item override. next_rect is relative to the padded container origin.
void w95_next_rect(s_w95 *ctx, s_w95_rect local);
void w95_next_size(s_w95 *ctx, int width, int height);
int w95_fraction(const s_w95 *ctx, float fraction);

/*========================================================================*/

//<----- draw into the current surface and clip. packed colors are 0xRRGGBBAA.
void w95_fill(s_w95 *ctx, s_w95_rect rect, s_w95_color color);
void w95_outline(s_w95 *ctx, s_w95_rect rect, s_w95_color color);
void w95_triangle(s_w95 *ctx, int x0, int y0, int x1, int y1, int x2, int y2, s_w95_color color);
void w95_picture(s_w95 *ctx, s_w95_rect rect, s_w95_texture tex, float u0, float v0, float u1, float v1, s_w95_color tint);
void w95_bevel(s_w95 *ctx, s_w95_rect rect, bool sunken);
void w95_focus_ring(s_w95 *ctx, s_w95_rect rect);
int w95_text_width(const s_w95 *ctx, const char *str);
int w95_text_width_n(const s_w95 *ctx, const char *str, size_t bytes);
void w95_text(s_w95 *ctx, int x, int y, const char *str, s_w95_color color);
void w95_text_n(s_w95 *ctx, int x, int y, const char *str, size_t bytes, s_w95_color color);
//<----- write W95_FONT_WIDTH * W95_FONT_HEIGHT top-down alpha bytes into caller-owned storage.
void w95_font_atlas(uint8_t *alpha);

//<----- mdi windows, scrollbars and menus
enum{
    W95_WINDOW_TITLE = 1u << 0,
    W95_WINDOW_BORDER = 1u << 1,
    W95_WINDOW_MOVE = 1u << 2,
    W95_WINDOW_RESIZE = 1u << 3,
    W95_WINDOW_MINIMIZE = 1u << 4,
    W95_WINDOW_MAXIMIZE = 1u << 5,
    W95_WINDOW_CLOSE = 1u << 6,
    W95_WINDOW_SCROLL_X = 1u << 7,
    W95_WINDOW_SCROLL_Y = 1u << 8,
    W95_WINDOW_MODAL = 1u << 9,
    W95_WINDOW_DEFAULT = (1u << 9) - 1u
};

enum{
    W95_MENU_DISABLED = 1u,
    W95_MENU_CHECKED = 2u,
    W95_MENU_SEPARATOR = 4u
};

typedef struct s_w95_menu{
    const char *label;
    const char *shortcut;
    int command;
    unsigned flags;
    const struct s_w95_menu *children;
    int count;
} s_w95_menu;

typedef struct{
    s_w95_rect bounds;
    bool minimized;
    bool maximized;
} s_w95_window_placement;

typedef enum{
    W95_CASCADE,
    W95_TILE_HORIZONTAL,
    W95_TILE_VERTICAL,
    W95_RESTORE_ALL,
    W95_MAXIMIZE_ACTIVE
} e_w95_arrangement;

//<----- set the workspace before submitting its child windows each frame.
void w95_workspace(s_w95 *ctx, s_w95_rect rect);
//<----- initial bounds are in desktop coordinates. call end only when begin returns true.
bool w95_begin_window(s_w95 *ctx, const char *title, s_w95_rect initial, bool *open, unsigned flags);
void w95_end_window(s_w95 *ctx);
//<----- full client rectangle before workspace clipping and content padding. zero outside a window.
s_w95_rect w95_window_client(const s_w95 *ctx);
//<----- zero maximum means unconstrained. limits may be supplied before the first begin.
void w95_window_limits(s_w95 *ctx, const char *title, int min_w, int min_h, int max_w, int max_h);
//<----- optionally enlarge inferred content extents, in logical pixels.
void w95_window_content_size(s_w95 *ctx, int w, int h);
//<----- restore a minimized window, recover an unreachable title bar, and bring it to the foreground.
void w95_window_raise(s_w95 *ctx, const char *title);
//<----- submit after the child windows. choosing a task raises or restores its window.
bool w95_task_strip(s_w95 *ctx, const char *label, s_w95_rect rect);
bool w95_window_get_placement(s_w95 *ctx, const char *title, s_w95_window_placement *placement);
bool w95_window_set_placement(s_w95 *ctx, const char *title, s_w95_window_placement placement);
bool w95_window_is_active(const s_w95 *ctx, const char *title);
void w95_window_arrange(s_w95 *ctx, e_w95_arrangement arrangement);
//<----- content and page are in the same units as offset. returns true on change.
bool w95_scrollbar(s_w95 *ctx, const char *label, s_w95_rect rect, bool vertical, int *offset, int content, int page);
//<----- custom popups use a stable widget id. open on activation, then submit begin each frame.
//<----- a successful begin installs the overlay drawing and input surface, clipped to the returned
//<----- desktop rectangle. open an ordinary container inside it if flow layout is needed.
//<----- balance each successful begin with end, even when a child closes the popup.
bool w95_popup_is_open(s_w95 *ctx, s_w95_id id);
void w95_popup_open(s_w95 *ctx, s_w95_id id);
bool w95_popup_begin(s_w95 *ctx, s_w95_id id, s_w95_rect anchor, int width, int height, s_w95_rect *actual);
void w95_popup_end(s_w95 *ctx);
void w95_popup_close(s_w95 *ctx);
//<----- a label's ampersand introduces its mnemonic. zero is reserved for no action.
int w95_menu_bar(s_w95 *ctx, s_w95_rect rect, const s_w95_menu *entries, int count);
//<----- right-click a visible desktop-coordinate target to choose a command from a menu tree.
int w95_context_menu(s_w95 *ctx, const char *label, s_w95_rect target, const s_w95_menu *entries, int count);
//<----- call each frame with persistent open state. returns true when dismissed.
bool w95_message_box(s_w95 *ctx, const char *title, const char *message, bool *open);

typedef enum{
    W95_DIALOG_NONE,
    W95_DIALOG_YES,
    W95_DIALOG_NO,
    W95_DIALOG_CANCEL
} e_w95_dialog_result;

//<----- returns a choice once and clears open. escape and the title-bar close button cancel.
e_w95_dialog_result w95_confirm_box(s_w95 *ctx, const char *title, const char *message, bool *open);

//<----- widget values, buffers, column descriptions and optional open flags belong to the application.
typedef enum{
    W95_LIGHT_GREEN = 0,
    W95_LIGHT_BLUE = 1,
    W95_LIGHT_RED,
    W95_LIGHT_ORANGE,
    W95_LIGHT_YELLOW,
    W95_LIGHT_INDIGO,
    W95_LIGHT_VIOLET
} e_w95_light;

typedef enum{
    W95_LEFT,
    W95_CENTER,
    W95_RIGHT
} e_w95_align;

typedef enum{
    W95_BUTTON_NORMAL,
    W95_BUTTON_DEFAULT,
    W95_BUTTON_TEXT
} e_w95_button_kind;

typedef struct{
    s_w95_texture texture;
    int width;
    int height;
    float u0;
    float v0;
    float u1;
    float v1;
} s_w95_image;

typedef enum{
    W95_FILE_OPEN,
    W95_FILE_SAVE
} e_w95_file_mode;

typedef struct{
    const char *label;
    int directory;
    const char *const *siblings;
    const int *sibling_ids;
    int sibling_count;
} s_w95_breadcrumb;

typedef struct{
    const char *location;
    int parent;
    int count;
    const char *const *names;
    const int *directories;
    s_w95_image folder_image;
    s_w95_image file_image;
    const s_w95_breadcrumb *breadcrumbs;
    int breadcrumb_count;
} s_w95_file_listing;

//<----- nonnegative ids identify directories. a negative parent means root. a negative entry id means file.
//<----- names and optional parallel directory ids are borrowed until the next provider call.
typedef bool (*w95_files_fn)(void *user, int directory, s_w95_file_listing *listing);

//<----- directory and name are caller-owned drafts. W95_DIALOG_YES accepts the pair for the host to open or save.
e_w95_dialog_result w95_file_dialog(s_w95 *ctx, const char *title, bool *open, e_w95_file_mode mode, int *directory, char *name, size_t capacity, w95_files_fn files, void *user);

void w95_label(s_w95 *ctx, const char *text);
void w95_label_ex(s_w95 *ctx, const char *text, e_w95_align align, s_w95_color foreground, s_w95_color background, bool wrap);
//<----- draw one bold line at the largest fitting integer scale up to max_scale (1 through 16).
void w95_value_label(s_w95 *ctx, const char *text, e_w95_align align, s_w95_color foreground, int max_scale);
void w95_image_label(s_w95 *ctx, s_w95_image image, const char *text, e_w95_align align, s_w95_color background);
bool w95_button(s_w95 *ctx, const char *label);
bool w95_button_ex(s_w95 *ctx, const char *label, e_w95_button_kind kind);
bool w95_toggle(s_w95 *ctx, const char *label, bool *value);
bool w95_image_button(s_w95 *ctx, const char *label, s_w95_image image);
bool w95_checkbox(s_w95 *ctx, const char *label, bool *value);
//<----- states are 0 (clear), 1 (checked) and 2 (mixed).
bool w95_check3(s_w95 *ctx, const char *label, int *value);
bool w95_radio(s_w95 *ctx, const char *label, int *value, int choice);
void w95_separator(s_w95 *ctx);
void w95_progress(s_w95 *ctx, float fraction);
void w95_status_light(s_w95 *ctx, const char *label, e_w95_light color, bool lit);
void w95_status(s_w95 *ctx, const char *text);
void w95_tooltip(s_w95 *ctx, const char *text);
bool w95_slider(s_w95 *ctx, const char *label, float *value, float minimum, float maximum);
//<----- tab between the lower and upper thumbs. each stops at the other thumb or the range limit.
bool w95_range_slider(s_w95 *ctx, const char *label, float *low, float *high, float minimum, float maximum);
//<----- level, thresholds and optional peak are fractions. vertical meters fill from the bottom.
void w95_level_meter(s_w95 *ctx, float level, float warning, float critical, const float *peak, bool vertical);
bool w95_edit(s_w95 *ctx, const char *label, char *buffer, size_t capacity, bool multiline);
bool w95_password(s_w95 *ctx, const char *label, char *buffer, size_t capacity);
bool w95_input_int(s_w95 *ctx, const char *label, int *value);
bool w95_input_float(s_w95 *ctx, const char *label, float *value);
//<----- editable numbers with inclusive bounds, a positive step and up/down arrows.
bool w95_stepper_int(s_w95 *ctx, const char *label, int *value, int minimum, int maximum, int step);
bool w95_stepper_float(s_w95 *ctx, const char *label, float *value, float minimum, float maximum, float step);
//<----- edit packed RGBA through a popup. rgb-only edits preserve the alpha byte.
bool w95_color_picker(s_w95 *ctx, const char *label, s_w95_color *color, bool edit_alpha);
//<----- custom text is published as typed. restricted text commits only a suggestion that fits.
bool w95_edit_combo(s_w95 *ctx, const char *label, char *buffer, size_t capacity, const char *const *items, int count, int *selected, bool allow_custom);
//<----- the main face returns default_command; the arrow opens the supplied command menu.
int w95_split_button(s_w95 *ctx, const char *label, int default_command, const s_w95_menu *entries, int count);

typedef struct{
    s_w95_menu action;
    s_w95_image image;
    const char *tooltip;
    bool icon_only;
    const char *caption;
} s_w95_tool;

//<----- menu flags set disabled, checked or separator state. children supply split-button choices.
int w95_toolbar(s_w95 *ctx, const char *label, s_w95_rect rect, const s_w95_tool *tools, int count);
//<----- pass the path from root to current. returns a chosen directory id, or -1.
int w95_breadcrumb_bar(s_w95 *ctx, const char *label, const s_w95_breadcrumb *path, int count);

typedef struct{
    int year;
    int month;
    int day;
} s_w95_date;

//<----- gregorian dates, years 1 through 9999. NULL bounds are unrestricted; NULL caption displays YYYY-MM-DD.
bool w95_date_picker(s_w95 *ctx, const char *label, s_w95_date *value, const s_w95_date *minimum, const s_w95_date *maximum, const char *caption);
//<----- clock seconds range from 0 to 86399. duration bounds are inclusive and may be negative.
bool w95_time_field(s_w95 *ctx, const char *label, int *seconds_of_day, bool show_seconds);
bool w95_duration_field(s_w95 *ctx, const char *label, int *seconds, int minimum, int maximum, bool show_seconds);
bool w95_listbox(s_w95 *ctx, const char *label, const char *const *items, int count, int *selected);
//<----- selection uses one caller-owned bit per item, least significant bit first in each byte.
bool w95_listbox_multi(s_w95 *ctx, const char *label, const char *const *items, int count, uint8_t *selection);
bool w95_combo(s_w95 *ctx, const char *label, const char *const *items, int count, int *selected);

//<----- supply nodes in preorder, roots at depth zero. a deeper following node marks a branch.
typedef struct{
    const char *label;
    int depth;
    bool expanded;
} s_w95_tree_node;

//<----- selected is a node index or -1. returns true when selection or expansion changes.
bool w95_tree(s_w95 *ctx, const char *label, s_w95_tree_node *nodes, int count, int *selected);
//<----- split a desktop rectangle with a draggable divider. vertical gives left and right panes.
bool w95_splitter(s_w95 *ctx, const char *label, s_w95_rect rect, bool vertical, int *first_size, int min_first, int min_second, s_w95_rect *first, s_w95_rect *second);

//<----- offsets and content dimensions are in logical pixels. end each successful begin.
typedef struct{
    int x;
    int y;
} s_w95_scroll;

bool w95_scroll_panel_begin(s_w95 *ctx, const char *label, int height, int content_w, int content_h, s_w95_scroll *offset);
void w95_scroll_panel_end(s_w95 *ctx);

typedef struct{
    const char *label;
    s_w95_image image;
} s_w95_icon;

typedef s_w95_icon (*w95_icon_fn)(int index, void *user);

//<----- fetch visible tiles only. optional selection is a packed bitset. activated receives the opened index or -1.
bool w95_icon_view(s_w95 *ctx, const char *label, int count, int cell_w, int cell_h, int height, int *current, uint8_t *selection, int *activated, w95_icon_fn item, void *user);

typedef struct{
    int from;
    int to;
} s_w95_list_move;

//<----- returns true for a completed move. the caller moves from its old index to its final index.
bool w95_reorder_list(s_w95 *ctx, const char *label, const char *const *items, int count, int height, int *selected, s_w95_list_move *move);

typedef enum{
    W95_LOG_DEBUG = 1u,
    W95_LOG_INFO = 2u,
    W95_LOG_WARNING = 4u,
    W95_LOG_ERROR = 8u,
    W95_LOG_ALL = 15u
} e_w95_log_level;

typedef struct{
    e_w95_log_level level;
    const char *text;
} s_w95_log_entry;

typedef s_w95_log_entry (*w95_log_fn)(int index, void *user);

typedef struct{
    unsigned levels;
    const char *search;
    bool follow;
    uint64_t revision;
} s_w95_log_filter;

//<----- immutable prefix with optional appends. change revision when editing or replacing existing rows.
//<----- selection uses the source index (-1 for none). ctrl+c copies the selected message.
bool w95_log_view(s_w95 *ctx, const char *label, int count, int height, s_w95_log_filter filter, int *selected, w95_log_fn entry, void *user);
bool w95_group_begin(s_w95 *ctx, const char *label, int height);
void w95_group_end(s_w95 *ctx);

typedef struct{
    const char *label;
    int width;
    bool *open;
} s_w95_tab;

//<----- a successful begin opens the selected page's layout and id scope. end it with w95_tabs_end.
bool w95_tabs_begin(s_w95 *ctx, const char *label, const s_w95_tab *tabs, int count, int *selected, int height);
void w95_tabs_end(s_w95 *ctx);

typedef enum{
    W95_COL_AUTO,
    W95_COL_FIXED,
    W95_COL_WEIGHT
} e_w95_col_size;

typedef struct{
    const char *title;
    e_w95_col_size mode;
    int size;
    int override_width;
} s_w95_column;

enum{
    W95_TABLE_HEADER = 1u << 0,
    W95_TABLE_FIXED_HEADER = 1u << 1,
    W95_TABLE_ROW_HEADER = 1u << 2,
    W95_TABLE_HLINES = 1u << 3,
    W95_TABLE_VLINES = 1u << 4,
    W95_TABLE_STRIPED = 1u << 5,
    W95_TABLE_SELECT_ROW = 1u << 6,
    W95_TABLE_SELECT_CELL = 1u << 7,
    W95_TABLE_RESIZE = 1u << 8,
    W95_TABLE_SORT = 1u << 9,
    W95_TABLE_CHILD_WHEEL = 1u << 10
};

typedef struct{
    int selected_row;
    int selected_column;
    int sort_column;
    bool descending;
} s_w95_table_state;

typedef void (*w95_cell_fn)(s_w95 *ctx, int row, int column, void *user);

//<----- initialize selection and sort indexes to -1. returns true when the requested sort order changes.
//<----- each visible data cell has its own clipped layout and id scope, ready for labels or controls.
bool w95_table(s_w95 *ctx, const char *label, s_w95_column *columns, int column_count, int row_count, int row_height, int height, unsigned flags, s_w95_table_state *state, w95_cell_fn cell, void *user);

typedef struct{
    const char *label;
    bool *expanded;
    bool modified;
} s_w95_property;

typedef bool (*w95_property_fn)(s_w95 *ctx, int index, bool reset, void *user);

//<----- a row with expanded is a category. the editor receives the original property index and a reset request.
bool w95_property_inspector(s_w95 *ctx, const char *label, const s_w95_property *rows, int count, int height, int *name_width, w95_property_fn edit, void *user);

/*========================================================================*/

//<----- plot axes, series submission and interaction
typedef struct{
    double x;
    double y;
} s_w95_point;

typedef struct{
    double min;
    double max;
} s_w95_range;

typedef enum{
    W95_SCALE_LINEAR,
    W95_SCALE_LOG,
    W95_SCALE_SYMLOG,
    W95_SCALE_TIME,
    W95_SCALE_CATEGORY,
    W95_SCALE_CUSTOM
} e_w95_scale;

enum{
    W95_AXIS_MANUAL = 1u,
    W95_AXIS_INVERT = 2u,
    W95_AXIS_LOCK = 4u,
    W95_AXIS_OPPOSITE = 8u,
    W95_AXIS_NO_GRID = 16u,
    W95_AXIS_SCIENTIFIC = 32u,
    W95_AXIS_NO_TICKS = 64u,
    W95_AXIS_NO_LABELS = 128u,
    W95_AXIS_LOCK_MIN = 256u,
    W95_AXIS_LOCK_MAX = 512u,
    W95_AXIS_RANGE_FIT = 1024u
};

enum{
    W95_PLOT_CROSSHAIR = 1u,
    W95_PLOT_COORDS = 2u,
    W95_PLOT_TOOLTIPS = 4u,
    W95_PLOT_EQUAL = 8u,
    W95_PLOT_NO_LEGEND = 16u,
    W95_PLOT_NO_INPUT = 32u,
    W95_PLOT_NO_TITLE = 64u,
    W95_PLOT_NEAREST = 128u
};

enum{
    W95_SERIES_HIDDEN = 1u,
    W95_SERIES_NO_LEGEND = 2u,
    W95_SERIES_NO_FIT = 4u
};

enum{
    W95_DRAG_POINT,
    W95_DRAG_X,
    W95_DRAG_Y,
    W95_DRAG_RECT
};

enum{
    W95_PLOT_SHIFT = 1u,
    W95_PLOT_CTRL = 2u,
    W95_PLOT_ALT = 4u
};

typedef struct{
    const char *label;
    e_w95_scale scale;
    s_w95_range range;
    s_w95_range limits;
    double min_span;
    double max_span;
    unsigned flags;
    s_w95_range *link;
    const double *ticks;
    const char *const *tick_labels;
    size_t tick_count;
    int precision;
    double (*forward)(double value, void *user);
    double (*inverse)(double value, void *user);
    void (*format)(double value, char *out, size_t capacity, void *user);
    void *user;
} s_w95_axis;

typedef struct{
    const char *label;
    s_w95_color color;
    s_w95_color fill;
    float thickness;
    float marker_size;
    float opacity;
    int marker;
    int pattern;
    int x_axis;
    int y_axis;
    int order;
    unsigned flags;
    const char *key;
} s_w95_series;

typedef struct{
    size_t processed;
    size_t visible;
    size_t vertices;
    size_t indices;
    size_t commands;
} s_w95_plot_metrics;

typedef struct{
    unsigned select_mod;
    unsigned x_only_mod;
    unsigned y_only_mod;
    e_w95_key fit_key;
    e_w95_mouse pan_button;
    e_w95_mouse menu_button;
    e_w95_key cancel_key;
} s_w95_plot_bindings;

typedef void (*w95_plot_item_fn)(s_w95 *ctx, const s_w95_series *series, const void *payload, bool fit);

bool w95_plot_begin(s_w95 *ctx, const char *label, int width, int height, unsigned flags);
void w95_plot_end(s_w95 *ctx);
void w95_plot_axis(s_w95 *ctx, bool vertical, int index, s_w95_axis axis);
void w95_plot_axes(s_w95 *ctx, int x_axis, int y_axis);
s_w95_plot_bindings *w95_plot_bindings(s_w95 *ctx);
//<----- copies the item description and payload bytes. referenced data lives through plot end.
bool w95_plot_register(s_w95 *ctx, s_w95_series series, w95_plot_item_fn callback, const void *payload, size_t bytes);
size_t w95_plot_ticks(s_w95_axis axis, s_w95_range range, int target, double *values, size_t capacity);
void w95_plot_fit_value(s_w95 *ctx, bool vertical, double value);
void w95_plot_fit_point(s_w95 *ctx, s_w95_point p);
//<----- query or change an already submitted item's visibility by its key (defaults to the full label).
bool w95_plot_set_visible(s_w95 *ctx, const char *label, bool visible);
bool w95_plot_is_visible(const s_w95 *ctx, const char *label);
//<----- nearest tracking uses a twelve-pixel picking radius and W95_PLOT_NEAREST or W95_PLOT_TOOLTIPS.
//<----- read the result after plot end. the returned label is borrowed until the next plot begins.
bool w95_plot_pick(const s_w95 *ctx, s_w95_point *point, const char **label);
void w95_plot_nearest(s_w95 *ctx, s_w95_point p);
s_w95_rect w95_plot_area(const s_w95 *ctx);
s_w95_range w95_plot_range(const s_w95 *ctx, bool vertical, int index);
bool w95_plot_pixels(const s_w95 *ctx, s_w95_point p, double *px, double *py);
bool w95_plot_coords(const s_w95 *ctx, double px, double py, s_w95_point *p);
bool w95_plot_mouse(const s_w95 *ctx, s_w95_point *p);
bool w95_plot_selection(const s_w95 *ctx, s_w95_point *a, s_w95_point *b);
s_w95_plot_metrics w95_plot_metrics(const s_w95 *ctx);
bool w95_plot_drag(s_w95 *ctx, const char *label, int kind, s_w95_point *a, s_w95_point *b, s_w95_color color);
void w95_plot_annotation(s_w95 *ctx, const char *text, s_w95_point p, s_w95_color color);
void w95_plot_tag(s_w95 *ctx, bool vertical, double value, const char *text, s_w95_color color);

/*========================================================================*/

//<----- plot appearance, data-space geometry and subplot layout
enum{
    W95_MARKER_NONE,
    W95_MARKER_CIRCLE,
    W95_MARKER_SQUARE,
    W95_MARKER_DIAMOND,
    W95_MARKER_UP,
    W95_MARKER_DOWN,
    W95_MARKER_LEFT,
    W95_MARKER_RIGHT,
    W95_MARKER_CROSS,
    W95_MARKER_PLUS,
    W95_MARKER_ASTERISK
};

enum{
    W95_PATTERN_SOLID,
    W95_PATTERN_DASH,
    W95_PATTERN_DOT
};

enum{
    W95_LEGEND_TOP_RIGHT,
    W95_LEGEND_TOP_LEFT,
    W95_LEGEND_BOTTOM_RIGHT,
    W95_LEGEND_BOTTOM_LEFT
};

enum{
    W95_MAP_CATEGORICAL,
    W95_MAP_SEQUENTIAL,
    W95_MAP_DIVERGING
};

typedef struct{
    const s_w95_color *colors;
    size_t count;
    bool discrete;
} s_w95_colormap;

typedef struct{
    s_w95_color background;
    s_w95_color axis;
    s_w95_color grid;
    s_w95_color selection;
    float thickness;
    float marker_size;
    int padding;
    int tick_length;
    int legend_position;
    bool antialias;
    s_w95_colormap colormap;
    s_w95_colormap palette;
} s_w95_plot_style;

s_w95_plot_style *w95_plot_style(s_w95 *ctx);
s_w95_colormap w95_colormap(int kind);
s_w95_color w95_plot_color(s_w95 *ctx, double fraction);
s_w95_color w95_plot_palette(s_w95 *ctx, size_t index);
void *w95_plot_scratch(s_w95 *ctx, size_t size);
void w95_color_scale(s_w95 *ctx, const char *label, double minimum, double maximum, int height);
void w95_plot_segment(s_w95 *ctx, s_w95_point a, s_w95_point b, s_w95_color color, float thickness, int pattern);
void w95_plot_rectangle(s_w95 *ctx, s_w95_point a, s_w95_point b, s_w95_color color);
void w95_plot_triangle(s_w95 *ctx, s_w95_point a, s_w95_point b, s_w95_point c, s_w95_color color);
void w95_plot_marker(s_w95 *ctx, s_w95_point p, s_w95_color color, float size, int marker);

enum{
    W95_SUBPLOT_LINK_X = 1u,
    W95_SUBPLOT_LINK_Y = 2u,
    W95_SUBPLOT_CROSSHAIR = 4u,
    W95_SUBPLOT_LEGEND = 8u,
    W95_SUBPLOT_RESIZE = 16u
};

bool w95_subplots_begin(s_w95 *ctx, const char *label, int rows, int cols, int height, int gap, float *row_weights, float *col_weights, unsigned flags);
bool w95_subplot_cell(s_w95 *ctx, int row, int col);
void w95_subplots_end(s_w95 *ctx);

/*========================================================================*/

//<----- numeric views borrow their source until plot submission finishes.
typedef enum{
    W95_F64,
    W95_F32,
    W95_I8,
    W95_U8,
    W95_I16,
    W95_U16,
    W95_I32,
    W95_U32,
    W95_I64,
    W95_U64
} e_w95_number;

typedef double (*w95_value_fn)(const void *user, size_t index);

typedef struct{
    const void *data;
    size_t count;
    size_t stride;
    size_t offset;
    e_w95_number type;
    w95_value_fn get;
    size_t capacity;
} s_w95_values;

typedef struct{
    s_w95_values x;
    s_w95_values y;
    double x_start;
    double x_step;
} s_w95_xy;

s_w95_values w95_values(const double *data, size_t count);
double w95_value_at(s_w95_values view, size_t i);
s_w95_xy w95_xy(const double *x, const double *y, size_t count);
s_w95_point w95_xy_at(s_w95_xy data, size_t i);

typedef enum{
    W95_LINE,
    W95_SCATTER,
    W95_STAIRS,
    W95_SHADED,
    W95_BARS,
    W95_STEMS,
    W95_ERRORS,
    W95_REFERENCE,
    W95_DIGITAL,
    W95_BUBBLES,
    W95_POLYGON,
    W95_CANDLES,
    W95_BOXES,
    W95_VOLUME,
    W95_POLAR,
    W95_RADAR
} e_w95_plot_kind;

enum{
    W95_DATA_SORTED = 1u,
    W95_DATA_LOD = 2u,
    W95_DATA_HORIZONTAL = 4u,
    W95_DATA_PRE_STEP = 8u,
    W95_DATA_SEGMENTS = 16u,
    W95_DATA_LOOP = 32u,
    W95_DATA_FILL = 64u,
    W95_DATA_CONCAVE = 128u,
    W95_DATA_SKIP_NAN = 256u,
    W95_DATA_MARKER_OVERHANG = 512u
};

typedef void (*w95_sample_style_fn)(void *user, size_t index, s_w95_series *style);

typedef struct{
    double baseline;
    double width;
    s_w95_values a;
    s_w95_values b;
    s_w95_values c;
    s_w95_values d;
    unsigned flags;
    s_w95_color down_color;
    w95_sample_style_fn style_at;
    void *user;
} s_w95_plot_options;

//<----- shaded: a=lower curve; errors: a/b=negative/positive amounts; bubbles: a=radius.
//<----- candles: y=open, a=high, b=low, c=close; boxes: y=median, a/b=quartiles, c/d=whiskers.
//<----- polar: x=angle in radians, y=radius; radar uses evenly spaced angular spokes.
bool w95_plot_series(s_w95 *ctx, e_w95_plot_kind kind, s_w95_series series, s_w95_xy data, s_w95_plot_options options);
bool w95_plot_bar_groups(s_w95 *ctx, const s_w95_series *series, const s_w95_xy *groups, size_t count, double width, bool stacked, bool horizontal);

typedef void (*w95_plot_label_fn)(double value, char *text, size_t size, void *user);

typedef struct{
    w95_plot_label_fn format;
    void *user;
    s_w95_color color;
} s_w95_value_labels;

enum{
    W95_PIE_FRACTIONS = 1u,
    W95_PIE_IGNORE_HIDDEN = 2u,
    W95_PIE_EXPLODE = 4u,
    W95_PIE_BORDER = 8u
};

bool w95_plot_pie_ex(s_w95 *ctx, const s_w95_series *slices, s_w95_values values, s_w95_point center, double outer_radius, double inner_radius, double start_radians, unsigned flags, s_w95_value_labels labels);
bool w95_plot_pie(s_w95 *ctx, const s_w95_series *slices, s_w95_values values, s_w95_point center, double outer_radius, double inner_radius, double start_radians);
bool w95_plot_image(s_w95 *ctx, s_w95_series series, s_w95_point low, s_w95_point high, s_w95_image image);
bool w95_plot_text_ex(s_w95 *ctx, s_w95_series series, s_w95_point anchor, const char *text, int dx, int dy, bool vertical);
bool w95_plot_text(s_w95 *ctx, s_w95_series series, s_w95_point anchor, const char *text);
bool w95_plot_dummy(s_w95 *ctx, s_w95_series series);
bool w95_plot_heatmap_ex(s_w95 *ctx, s_w95_series series, s_w95_values cells, size_t rows, size_t cols, s_w95_point low, s_w95_point high, s_w95_range colors, bool column_major, s_w95_value_labels labels);
bool w95_plot_heatmap(s_w95 *ctx, s_w95_series series, s_w95_values cells, size_t rows, size_t cols, s_w95_point low, s_w95_point high, s_w95_range colors, bool column_major);

enum{
    W95_HIST_DENSITY = 1u,
    W95_HIST_CUMULATIVE = 2u,
    W95_HIST_HORIZONTAL = 4u,
    W95_HIST_INCLUDE_OUTLIERS = 8u
};

enum{
    W95_BINS_STURGES = 0,
    W95_BINS_SQRT = -1,
    W95_BINS_RICE = -2,
    W95_BINS_SCOTT = -3
};

bool w95_plot_histogram(s_w95 *ctx, s_w95_series series, s_w95_values values, int bins, s_w95_range domain, unsigned flags);
bool w95_plot_histogram2d(s_w95 *ctx, s_w95_series series, s_w95_xy data, int xbins, int ybins, s_w95_range x, s_w95_range y, unsigned flags);
bool w95_plot_control(s_w95 *ctx, s_w95_series series, s_w95_xy data, double center, s_w95_range control, s_w95_range specification);
bool w95_plot_pareto(s_w95 *ctx, s_w95_series bars, s_w95_series cumulative, s_w95_values values);
bool w95_sparkline(s_w95 *ctx, const char *label, s_w95_xy data, int width, int height, s_w95_color color);

typedef struct{
    size_t count;
    double min;
    double max;
    double mean;
    double deviation;
} s_w95_summary;

s_w95_summary w95_summarize(s_w95_values values);
int w95_hist_bin(double value, s_w95_range domain, int bins);

/*========================================================================*/

//<----- optional platform and graphics adapters

#if defined(W95_GLFW) || defined(W95_GLFW_OPENGL)
#if defined(W95_GLFW) && !defined(W95_GLFW_OPENGL) && !defined(GLFW_INCLUDE_NONE)
#define GLFW_INCLUDE_NONE
#define W95_UNDEF_GLFW_INCLUDE_NONE
#endif
#include <GLFW/glfw3.h>
#ifdef W95_UNDEF_GLFW_INCLUDE_NONE
#undef GLFW_INCLUDE_NONE
#undef W95_UNDEF_GLFW_INCLUDE_NONE
#endif

typedef struct s_w95_glfw s_w95_glfw;

//<----- attach to a live window on the glfw main thread, preserving its user pointer and chaining existing callbacks.
s_w95_glfw *w95_glfw_attach(GLFWwindow *window, s_w95 *ctx);
void w95_glfw_detach(s_w95_glfw *backend);
//<----- poll or wait for events before beginning the frame. scale is measured in framebuffer pixels per gui pixel.
void w95_glfw_begin(s_w95_glfw *backend, int scale);
void w95_glfw_cursor(s_w95_glfw *backend);
#endif

#if defined(W95_OPENGL) || defined(W95_GLFW_OPENGL)
typedef struct s_w95_gl s_w95_gl;

typedef void (*w95_gl_proc)(void);

typedef w95_gl_proc (*w95_gl_loader)(const char *name);

//<----- requires a current desktop opengl 3.3 context for creation, drawing, texture management and destruction.
s_w95_gl *w95_gl_create(s_w95 *ctx, w95_gl_loader load);
void w95_gl_destroy(s_w95_gl *renderer);
void w95_gl_render(s_w95_gl *renderer, s_w95_draw_data draw, int framebuffer_width, int framebuffer_height);
//<----- images use top-to-bottom rgba8 rows. release application textures before destroying their graphics context.
s_w95_texture w95_gl_texture(s_w95_gl *renderer, int width, int height, const uint8_t *rgba);
void w95_gl_delete_texture(s_w95_gl *renderer, s_w95_texture texture);
#endif

#ifdef W95_GLFW_OPENGL
//<----- combined adapter. the application owns glfw initialization, its window, event loop and buffer swaps.
s_w95_glfw *w95_glfw_create(GLFWwindow *window, s_w95 *ctx);
void w95_glfw_destroy(s_w95_glfw *backend);
void w95_glfw_render(s_w95_glfw *backend);
s_w95_texture w95_glfw_texture(s_w95_glfw *backend, int width, int height, const uint8_t *rgba);
void w95_glfw_delete_texture(s_w95_glfw *backend, s_w95_texture texture);
#endif
#endif

#if defined(W95_IMPLEMENTATION) && !defined(W95_IMPLEMENTED)
#define W95_IMPLEMENTED
#include <assert.h>
#include <float.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef W95_ASSERT
#define W95_ASSERT(condition) assert(condition)
#endif
#ifndef W95_DEPTH
#define W95_DEPTH 64
#endif
#if W95_DEPTH < 2
#error W95_DEPTH must be at least 2
#endif

typedef struct{
    s_w95_rect bounds;
    s_w95_rect last;
    s_w95_rect next;
    s_w95_scroll *panel_scroll;
    int row_bottom;
    int extent_x;
    int extent_y;
    int width;
    int height;
    bool horizontal;
    bool same_line;
    bool placed;
    bool has_next;
    bool sized;
    bool selected_cell;
} s_w95_layout;

typedef struct s_w95_storage{
    struct s_w95_storage *next;
    s_w95_id id;
    size_t size;
    union { long double ld; void *ptr; uint64_t u64; } align;
} s_w95_storage;

typedef struct{
    s_w95_id id;
    size_t count;
    uint64_t epoch;
} s_w95_occurrence;

typedef struct{
    s_w95_id id;
    s_w95_id owner;
} s_w95_focus_entry;

typedef struct s_w95_log_cache{
    struct s_w95_log_cache *next;
    int *rows;
    int scanned;
    int matches;
    int first;
    size_t row_cap;
    size_t search_cap;
    char *search;
    unsigned levels;
    uint64_t revision;
    w95_log_fn entry;
    void *user;
    bool linked;
    bool follow;
} s_w95_log_cache;
#ifndef W95_MAX_WINDOWS
#define W95_MAX_WINDOWS 48
#endif
#ifndef W95_MENU_DEPTH
#define W95_MENU_DEPTH 8
#endif
#if W95_MAX_WINDOWS < 1 || W95_MENU_DEPTH < 1
#error window and menu capacities must be positive
#endif
#if W95_MAX_WINDOWS < 1 || W95_MENU_DEPTH < 1
#error window and menu capacities must be positive
#endif

typedef struct{
    s_w95_id id;
    s_w95_id return_focus;
    s_w95_id return_owner;
    uint64_t seen;
    char *caption;
    size_t caption_size;
    size_t title_bg_start;
    size_t title_bg_end;
    size_t title_text_start;
    size_t title_text_end;
    s_w95_rect bounds;
    s_w95_rect visible;
    s_w95_rect client;
    unsigned flags;
    int min_w;
    int min_h;
    int max_w;
    int max_h;
    int content_w;
    int content_h;
    int scroll_x;
    int scroll_y;
    bool initialized;
    bool has_placement;
    bool minimized;
    bool maximized;
    bool title_active;
} s_w95_window_state;

typedef struct{
    s_w95_id owner;
    s_w95_rect clip;
    int layer;
} s_w95_surface;

typedef struct{
    s_w95_window_state windows[W95_MAX_WINDOWS];
    int order[W95_MAX_WINDOWS];
    int count;
    int current;
    uint64_t frame;
    s_w95_rect workspace;
    s_w95_rect desktop;
    s_w95_id hit;
    s_w95_id modal;
    s_w95_id front;
    s_w95_id drag_id;
    s_w95_rect drag_bounds;
    int drag_x;
    int drag_y;
    int drag_edges;
    s_w95_surface window_surface;
    s_w95_surface popup_surface;
    s_w95_surface tip_surface;
    s_w95_id popup;
    s_w95_id popup_parent;
    s_w95_id popup_focus;
    s_w95_id popup_focus_owner;
    s_w95_rect popup_rect;
    s_w95_rect popup_anchor;
    s_w95_rect menu_bar;
    s_w95_rect menu_rects[W95_MENU_DEPTH];
    int menu_top;
    int menu_depth;
    int menu_hit;
    int menu_items[W95_MENU_DEPTH];
    int menu_first[W95_MENU_DEPTH];
    int scroll_grab;
    int scroll_part;
    double scroll_repeat;
    int content_w;
    int content_h;
    bool in_popup;
    bool popup_seen;
    bool menu;
    bool context_menu;
    bool discard_mouse;
    bool menu_keyboard;
    bool alt_pending;
    int menu_mouse_x;
    int menu_mouse_y;
} s_w95_wm;

/*========================================================================*/

//<----- embedded 12-pixel gui font derived from Liberation Sans Regular; one bit per pixel.
/*
Digitized data copyright (c) 2010 Google Corporation
	with Reserved Font Arimo, Tinos and Cousine.
Copyright (c) 2012 Red Hat, Inc.
	with Reserved Font Name Liberation.
This Font Software is licensed under the SIL Open Font License,
Version 1.1.

This license is copied below, and is also available with a FAQ at:
http://scripts.sil.org/OFL

SIL OPEN FONT LICENSE Version 1.1 - 26 February 2007

PREAMBLE The goals of the Open Font License (OFL) are to stimulate
worldwide development of collaborative font projects, to support the font
creation efforts of academic and linguistic communities, and to provide
a free and open framework in which fonts may be shared and improved in
partnership with others.

The OFL allows the licensed fonts to be used, studied, modified and
redistributed freely as long as they are not sold by themselves.
The fonts, including any derivative works, can be bundled, embedded,
redistributed and/or sold with any software provided that any reserved
names are not used by derivative works.  The fonts and derivatives,
however, cannot be released under any other type of license.  The
requirement for fonts to remain under this license does not apply to
any document created using the fonts or their derivatives.



DEFINITIONS
"Font Software" refers to the set of files released by the Copyright
Holder(s) under this license and clearly marked as such.
This may include source files, build scripts and documentation.

"Reserved Font Name" refers to any names specified as such after the
copyright statement(s).

"Original Version" refers to the collection of Font Software components
as distributed by the Copyright Holder(s).

"Modified Version" refers to any derivative made by adding to, deleting,
or substituting ? in part or in whole ?
any of the components of the Original Version, by changing formats or
by porting the Font Software to a new environment.

"Author" refers to any designer, engineer, programmer, technical writer
or other person who contributed to the Font Software.


PERMISSION & CONDITIONS

Permission is hereby granted, free of charge, to any person obtaining a
copy of the Font Software, to use, study, copy, merge, embed, modify,
redistribute, and sell modified and unmodified copies of the Font
Software, subject to the following conditions:

1) Neither the Font Software nor any of its individual components,in
   Original or Modified Versions, may be sold by itself.

2) Original or Modified Versions of the Font Software may be bundled,
   redistributed and/or sold with any software, provided that each copy
   contains the above copyright notice and this license. These can be
   included either as stand-alone text files, human-readable headers or
   in the appropriate machine-readable metadata fields within text or
   binary files as long as those fields can be easily viewed by the user.

3) No Modified Version of the Font Software may use the Reserved Font
   Name(s) unless explicit written permission is granted by the
   corresponding Copyright Holder. This restriction only applies to the
   primary font name as presented to the users.

4) The name(s) of the Copyright Holder(s) or the Author(s) of the Font
   Software shall not be used to promote, endorse or advertise any
   Modified Version, except to acknowledge the contribution(s) of the
   Copyright Holder(s) and the Author(s) or with their explicit written
   permission.

5) The Font Software, modified or unmodified, in part or in whole, must
   be distributed entirely under this license, and must not be distributed
   under any other license. The requirement for fonts to remain under
   this license does not apply to any document created using the Font
   Software.



TERMINATION
This license becomes null and void if any of the above conditions are not met.



DISCLAIMER
THE FONT SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO ANY WARRANTIES OF
MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT
OF COPYRIGHT, PATENT, TRADEMARK, OR OTHER RIGHT.  IN NO EVENT SHALL THE
COPYRIGHT HOLDER BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY,
INCLUDING ANY GENERAL, SPECIAL, INDIRECT, INCIDENTAL, OR CONSEQUENTIAL
DAMAGES, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
FROM, OUT OF THE USE OR INABILITY TO USE THE FONT SOFTWARE OR FROM OTHER
DEALINGS IN THE FONT SOFTWARE.
*/

static const uint16_t w95_glyph_offsets[] = {
    0, 3, 6, 10, 17, 24, 35, 43, 45, 49, 53, 58, 65, 68,
    72, 75, 78, 85, 92, 99, 106, 113, 120, 127, 134, 141, 148, 151,
    154, 161, 168, 175, 182, 194, 201, 209, 218, 227, 235, 242, 251, 260,
    263, 269, 277, 284, 293, 302, 311, 319, 328, 337, 345, 352, 361, 368,
    379, 386, 393, 400, 403, 406, 409, 414, 421, 425, 432, 439, 445, 452,
    459, 462, 469, 476, 479, 482, 488, 491, 502, 509, 516, 523, 530, 534,
    541, 544, 551, 556, 565, 570, 575, 580, 584, 587, 591, 598, 601, 604,
    611, 618, 625, 632, 635, 642, 646, 655, 659, 666, 673, 677, 686, 693,
    698, 705, 709, 713, 717, 724, 730, 734, 738, 742, 746, 753, 763, 773,
    783, 790, 797, 804, 811, 818, 825, 832, 844, 853, 861, 869, 877, 885,
    888, 892, 896, 900, 909, 918, 927, 936, 945, 954, 963, 970, 979, 988,
    997, 1006, 1015, 1022, 1030, 1038, 1045, 1052, 1059, 1066, 1073, 1080, 1091, 1097,
    1104, 1111, 1118, 1125, 1128, 1131, 1135, 1138, 1145, 1152, 1159, 1166, 1173, 1180,
    1187, 1194, 1201, 1208, 1215, 1222, 1229, 1234, 1241, 1246, 1258, 1269, 1277, 1284,
    1291, 1298, 1303, 1310, 1314, 1318, 1325, 1337, 1340, 1343, 1346, 1350, 1354, 1358,
    1365, 1372, 1376, 1388, 1399, 1403, 1407, 1414, 1426, 1435,
};

static const uint16_t w95_glyph_columns[] = {
    0x0000, 0x0000, 0x0000, 0x0000, 0x0bf8, 0x0000, 0x0000, 0x0038, 0x0000, 0x0038, 0x0220, 0x0f20,
    0x02f8, 0x0220, 0x0fa0, 0x0278, 0x0220, 0x0400, 0x0c78, 0x08c8, 0x1ffc, 0x0888, 0x0d98, 0x0700,
    0x0030, 0x00c8, 0x0088, 0x0cf8, 0x0300, 0x0080, 0x0060, 0x0f98, 0x0880, 0x0d80, 0x0200, 0x0200,
    0x0d80, 0x08f0, 0x09c8, 0x0a48, 0x0630, 0x0980, 0x0800, 0x0000, 0x0038, 0x0000, 0x0fe0, 0x3018,
    0x2000, 0x0000, 0x3018, 0x0fe0, 0x0000, 0x0010, 0x0050, 0x0038, 0x0050, 0x0010, 0x0000, 0x0080,
    0x0080, 0x03e0, 0x0080, 0x0080, 0x0000, 0x0000, 0x3800, 0x0000, 0x0000, 0x0100, 0x0100, 0x0000,
    0x0000, 0x0800, 0x0000, 0x0c00, 0x03e0, 0x0018, 0x07f0, 0x0c08, 0x0b08, 0x0888, 0x0868, 0x07f0,
    0x0000, 0x0000, 0x0810, 0x0808, 0x0ff8, 0x0800, 0x0800, 0x0000, 0x0000, 0x0c10, 0x0a08, 0x0908,
    0x0888, 0x0870, 0x0000, 0x0000, 0x0410, 0x0808, 0x0888, 0x0888, 0x0770, 0x0000, 0x0200, 0x0380,
    0x0240, 0x0230, 0x0ff8, 0x0200, 0x0200, 0x0000, 0x0cf8, 0x0848, 0x0848, 0x0848, 0x0788, 0x0000,
    0x0000, 0x07f0, 0x0848, 0x0848, 0x0848, 0x0790, 0x0000, 0x0000, 0x0008, 0x0c08, 0x0388, 0x0068,
    0x0018, 0x0000, 0x0000, 0x0770, 0x0888, 0x0888, 0x0888, 0x0770, 0x0000, 0x0000, 0x04f0, 0x0908,
    0x0908, 0x0908, 0x07f0, 0x0000, 0x0000, 0x0820, 0x0000, 0x0000, 0x3820, 0x0000, 0x0000, 0x0080,
    0x0140, 0x0140, 0x0140, 0x0220, 0x0000, 0x0000, 0x0240, 0x0240, 0x0240, 0x0240, 0x0240, 0x0000,
    0x0000, 0x0220, 0x0140, 0x0140, 0x0140, 0x0080, 0x0000, 0x0000, 0x0010, 0x0008, 0x0b08, 0x0188,
    0x00f0, 0x0020, 0x0000, 0x0fc0, 0x1020, 0x2390, 0x2448, 0x2428, 0x2228, 0x27c8, 0x1468, 0x0610,
    0x03e0, 0x0000, 0x0c00, 0x0780, 0x0170, 0x0108, 0x0170, 0x0780, 0x0c00, 0x0000, 0x0ff8, 0x0888,
    0x0888, 0x0888, 0x08d8, 0x0770, 0x0000, 0x0000, 0x03f0, 0x0410, 0x0808, 0x0808, 0x0808, 0x0808,
    0x0410, 0x0000, 0x0000, 0x0ff8, 0x0808, 0x0808, 0x0808, 0x0808, 0x0410, 0x03f0, 0x0000, 0x0000,
    0x0ff8, 0x0888, 0x0888, 0x0888, 0x0888, 0x0888, 0x0000, 0x0000, 0x0ff8, 0x0088, 0x0088, 0x0088,
    0x0088, 0x0008, 0x0000, 0x07f0, 0x0418, 0x0808, 0x0808, 0x0888, 0x0c98, 0x0790, 0x0000, 0x0000,
    0x0ff8, 0x0080, 0x0080, 0x0080, 0x0080, 0x0080, 0x0ff8, 0x0000, 0x0000, 0x0ff8, 0x0000, 0x0400,
    0x0c00, 0x0808, 0x0808, 0x07f8, 0x0000, 0x0000, 0x0ff8, 0x0080, 0x00c0, 0x0120, 0x0610, 0x0c08,
    0x0000, 0x0000, 0x0ff8, 0x0800, 0x0800, 0x0800, 0x0800, 0x0800, 0x0000, 0x0ff8, 0x0078, 0x0380,
    0x0c00, 0x0380, 0x0070, 0x0ff8, 0x0000, 0x0000, 0x0ff8, 0x0018, 0x0060, 0x0080, 0x0300, 0x0c00,
    0x0ff8, 0x0000, 0x0000, 0x07f0, 0x0c18, 0x0808, 0x0808, 0x0808, 0x0c18, 0x07f0, 0x0000, 0x0000,
    0x0ff8, 0x0108, 0x0108, 0x0108, 0x0108, 0x00f0, 0x0000, 0x0000, 0x07f0, 0x0c18, 0x0808, 0x1808,
    0x3808, 0x2c18, 0x07f0, 0x0000, 0x0000, 0x0ff8, 0x0088, 0x0088, 0x0088, 0x0188, 0x0688, 0x0c70,
    0x0000, 0x0000, 0x0470, 0x0848, 0x0848, 0x0888, 0x0888, 0x0790, 0x0000, 0x0008, 0x0008, 0x0008,
    0x0ff8, 0x0008, 0x0008, 0x0008, 0x0000, 0x07f8, 0x0c00, 0x0800, 0x0800, 0x0800, 0x0c00, 0x07f8,
    0x0000, 0x0008, 0x00f0, 0x0780, 0x0800, 0x0780, 0x00f0, 0x0008, 0x0018, 0x01f0, 0x0f00, 0x0e00,
    0x01e0, 0x0018, 0x01e0, 0x0e00, 0x0f00, 0x01f0, 0x0018, 0x0000, 0x0c18, 0x0360, 0x00c0, 0x0360,
    0x0c18, 0x0000, 0x0000, 0x0018, 0x0060, 0x0f80, 0x0060, 0x0018, 0x0000, 0x0800, 0x0e08, 0x0b08,
    0x08c8, 0x0868, 0x0818, 0x0800, 0x0000, 0x3ff8, 0x2008, 0x0018, 0x03e0, 0x0c00, 0x2008, 0x3ff8,
    0x0000, 0x0040, 0x0030, 0x0008, 0x0030, 0x0040, 0x4000, 0x4000, 0x4000, 0x4000, 0x4000, 0x4000,
    0x4000, 0x0000, 0x0004, 0x0008, 0x0000, 0x0000, 0x0f40, 0x0920, 0x0920, 0x0520, 0x0fc0, 0x0800,
    0x0000, 0x0ff8, 0x0820, 0x0820, 0x0820, 0x0fe0, 0x0000, 0x0000, 0x07c0, 0x0820, 0x0820, 0x0c60,
    0x0440, 0x0000, 0x0fe0, 0x0820, 0x0820, 0x0820, 0x0ff8, 0x0000, 0x0000, 0x07c0, 0x0920, 0x0920,
    0x0920, 0x05c0, 0x0000, 0x0020, 0x0ff8, 0x0028, 0x0000, 0x2fe0, 0x2820, 0x2820, 0x2460, 0x1fe0,
    0x0000, 0x0000, 0x0ff8, 0x0020, 0x0020, 0x0020, 0x0fe0, 0x0000, 0x0000, 0x0fe8, 0x0000, 0x2000,
    0x3fe8, 0x0000, 0x0000, 0x0ff8, 0x0100, 0x03c0, 0x0c60, 0x0800, 0x0000, 0x0ff8, 0x0000, 0x0000,
    0x0fe0, 0x0040, 0x0020, 0x0020, 0x0fe0, 0x0040, 0x0020, 0x0020, 0x0fe0, 0x0000, 0x0000, 0x0fe0,
    0x0020, 0x0020, 0x0020, 0x0fe0, 0x0000, 0x0000, 0x07c0, 0x0820, 0x0820, 0x0820, 0x07c0, 0x0000,
    0x0000, 0x3fe0, 0x0820, 0x0820, 0x0820, 0x0fe0, 0x0000, 0x0000, 0x0fe0, 0x0820, 0x0820, 0x0820,
    0x3fe0, 0x0000, 0x0000, 0x0fe0, 0x0020, 0x0020, 0x0400, 0x0ce0, 0x0920, 0x0920, 0x0920, 0x0f60,
    0x0000, 0x0020, 0x0ff8, 0x0820, 0x0000, 0x0fe0, 0x0800, 0x0800, 0x0800, 0x0fe0, 0x0000, 0x0060,
    0x0780, 0x0800, 0x0780, 0x0060, 0x0060, 0x0780, 0x0800, 0x07c0, 0x0020, 0x07c0, 0x0800, 0x0780,
    0x0060, 0x0820, 0x06e0, 0x0100, 0x0ee0, 0x0820, 0x2060, 0x23c0, 0x1c00, 0x0380, 0x0060, 0x0800,
    0x0e20, 0x09a0, 0x08e0, 0x0800, 0x0100, 0x1ef0, 0x3018, 0x2008, 0x0000, 0x7ff8, 0x0000, 0x2008,
    0x3018, 0x1ef0, 0x0100, 0x0000, 0x0040, 0x0040, 0x00c0, 0x0080, 0x0080, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x3fa0, 0x0000, 0x0000, 0x03e0, 0x0420, 0x0ff0, 0x0420, 0x0240, 0x0000, 0x0880,
    0x0fe0, 0x09f8, 0x0888, 0x0888, 0x0818, 0x0400, 0x0000, 0x03e0, 0x0220, 0x0220, 0x0220, 0x03e0,
    0x0000, 0x0008, 0x0290, 0x02e0, 0x0f80, 0x02e0, 0x0290, 0x0008, 0x0000, 0x7cf8, 0x0000, 0x0000,
    0x19b0, 0x1268, 0x1248, 0x1248, 0x1dd0, 0x0000, 0x0010, 0x0000, 0x0000, 0x0010, 0x01c0, 0x0630,
    0x05d0, 0x0a28, 0x0a28, 0x0a28, 0x0410, 0x0630, 0x01c0, 0x00e0, 0x00a8, 0x00a8, 0x00d0, 0x0000,
    0x0380, 0x0440, 0x0100, 0x0280, 0x0440, 0x0000, 0x0000, 0x0080, 0x0080, 0x0080, 0x0080, 0x0380,
    0x0000, 0x0000, 0x0100, 0x0100, 0x0000, 0x01c0, 0x0630, 0x0410, 0x0be8, 0x08a8, 0x0be8, 0x0410,
    0x0630, 0x01c0, 0x0004, 0x0004, 0x0004, 0x0004, 0x0004, 0x0004, 0x0004, 0x0000, 0x0038, 0x0028,
    0x0038, 0x0000, 0x0880, 0x0880, 0x0880, 0x0be0, 0x0880, 0x0880, 0x0880, 0x0080, 0x00c8, 0x00a8,
    0x0090, 0x0088, 0x00a8, 0x00a8, 0x0050, 0x0000, 0x000c, 0x0004, 0x0000, 0x0000, 0x3fe0, 0x0800,
    0x0800, 0x0400, 0x0fe0, 0x0800, 0x0020, 0x00f8, 0x3ff8, 0x0008, 0x3ff8, 0x0008, 0x0000, 0x0100,
    0x0000, 0x0000, 0x0000, 0x5000, 0x7000, 0x0000, 0x0080, 0x0088, 0x00f0, 0x0080, 0x0070, 0x0088,
    0x0088, 0x0070, 0x0000, 0x0440, 0x0280, 0x0100, 0x0440, 0x0380, 0x0000, 0x0080, 0x00f8, 0x0880,
    0x0680, 0x0100, 0x00c0, 0x0430, 0x0608, 0x0580, 0x0600, 0x0080, 0x00f8, 0x0880, 0x0680, 0x0100,
    0x00c0, 0x0830, 0x0c88, 0x0a80, 0x0900, 0x0000, 0x0088, 0x08a8, 0x04d8, 0x0300, 0x00c0, 0x0430,
    0x0608, 0x0580, 0x0600, 0x0000, 0x1e00, 0x2300, 0x21a0, 0x2000, 0x1000, 0x0000, 0x0c00, 0x0780,
    0x0171, 0x010a, 0x0170, 0x0780, 0x0c00, 0x0c00, 0x0780, 0x0170, 0x0108, 0x0173, 0x0781, 0x0c00,
    0x0c00, 0x0780, 0x0172, 0x0109, 0x0171, 0x0782, 0x0c00, 0x0c00, 0x0780, 0x0173, 0x0109, 0x0172,
    0x0783, 0x0c00, 0x0c00, 0x0780, 0x0172, 0x0108, 0x0170, 0x0782, 0x0c00, 0x0c00, 0x0780, 0x0174,
    0x010a, 0x017e, 0x0780, 0x0c00, 0x0800, 0x0e00, 0x0180, 0x0170, 0x0118, 0x0108, 0x0ff8, 0x0888,
    0x0888, 0x0888, 0x0888, 0x0000, 0x0000, 0x03f0, 0x0410, 0x0808, 0x5808, 0x3808, 0x0808, 0x0410,
    0x0000, 0x0000, 0x0ff8, 0x0888, 0x0889, 0x088a, 0x0888, 0x0888, 0x0000, 0x0000, 0x0ff8, 0x0888,
    0x0888, 0x088b, 0x0889, 0x0888, 0x0000, 0x0000, 0x0ff8, 0x088a, 0x0889, 0x0889, 0x088a, 0x0888,
    0x0000, 0x0000, 0x0ff8, 0x088a, 0x0888, 0x0888, 0x088a, 0x0888, 0x0000, 0x0001, 0x0ff9, 0x0002,
    0x0000, 0x0ffa, 0x0001, 0x0000, 0x0002, 0x0ff9, 0x0003, 0x0000, 0x0002, 0x0ff8, 0x0000, 0x0002,
    0x0080, 0x0ff8, 0x0888, 0x0888, 0x0888, 0x0808, 0x0410, 0x03f0, 0x0000, 0x0000, 0x0ff8, 0x001a,
    0x0061, 0x0083, 0x0302, 0x0c01, 0x0ff8, 0x0000, 0x0000, 0x07f0, 0x0c18, 0x0808, 0x0809, 0x080a,
    0x0c18, 0x07f0, 0x0000, 0x0000, 0x07f0, 0x0c18, 0x0808, 0x080a, 0x0809, 0x0c18, 0x07f0, 0x0000,
    0x0000, 0x07f0, 0x0c18, 0x080a, 0x0809, 0x080b, 0x0c18, 0x07f0, 0x0000, 0x0000, 0x07f0, 0x0c1a,
    0x0809, 0x0809, 0x080a, 0x0c19, 0x07f0, 0x0000, 0x0000, 0x07f0, 0x0c18, 0x080a, 0x0808, 0x0808,
    0x0c1a, 0x07f0, 0x0000, 0x0000, 0x0220, 0x0140, 0x0080, 0x0140, 0x0220, 0x0000, 0x0000, 0x0ff0,
    0x0e18, 0x0b08, 0x0888, 0x0868, 0x0c38, 0x07f8, 0x0000, 0x0000, 0x07f8, 0x0c00, 0x0801, 0x0801,
    0x0802, 0x0c00, 0x07f8, 0x0000, 0x0000, 0x07f8, 0x0c00, 0x0800, 0x0803, 0x0801, 0x0c00, 0x07f8,
    0x0000, 0x0000, 0x07f8, 0x0c00, 0x0803, 0x0801, 0x0802, 0x0c00, 0x07f8, 0x0000, 0x0000, 0x07f8,
    0x0c00, 0x0802, 0x0800, 0x0802, 0x0c00, 0x07f8, 0x0000, 0x0000, 0x0018, 0x0062, 0x0f83, 0x0061,
    0x0018, 0x0000, 0x0000, 0x0ff8, 0x0220, 0x0220, 0x0220, 0x0220, 0x01c0, 0x0000, 0x0000, 0x0ff0,
    0x0008, 0x0808, 0x08c8, 0x0978, 0x0f10, 0x0000, 0x0000, 0x0f40, 0x0924, 0x0928, 0x0520, 0x0fc0,
    0x0800, 0x0000, 0x0f40, 0x0920, 0x092c, 0x0524, 0x0fc0, 0x0800, 0x0000, 0x0f40, 0x092c, 0x0924,
    0x0528, 0x0fc0, 0x0800, 0x0000, 0x0f48, 0x0924, 0x0928, 0x0528, 0x0fc4, 0x0800, 0x0000, 0x0f40,
    0x0928, 0x0920, 0x0528, 0x0fc0, 0x0800, 0x0000, 0x0f40, 0x092e, 0x092a, 0x0524, 0x0fc0, 0x0800,
    0x0600, 0x0f60, 0x0920, 0x0920, 0x0520, 0x07c0, 0x0920, 0x0920, 0x0920, 0x05c0, 0x0000, 0x0000,
    0x07c0, 0x4820, 0x5820, 0x2c60, 0x0440, 0x0000, 0x07c0, 0x0924, 0x0928, 0x0920, 0x05c0, 0x0000,
    0x0000, 0x07c0, 0x0920, 0x0928, 0x0924, 0x05c0, 0x0000, 0x0000, 0x07c0, 0x092c, 0x0924, 0x0928,
    0x05c0, 0x0000, 0x0000, 0x07c0, 0x0928, 0x0920, 0x0928, 0x05c0, 0x0000, 0x0004, 0x0fec, 0x0000,
    0x0000, 0x0fe8, 0x0004, 0x0008, 0x0fe4, 0x000c, 0x0000, 0x0008, 0x0fe0, 0x0008, 0x0000, 0x0780,
    0x0858, 0x0850, 0x0868, 0x07c0, 0x0300, 0x0000, 0x0fe8, 0x0044, 0x0028, 0x0028, 0x0fe4, 0x0000,
    0x0000, 0x07c0, 0x0824, 0x0828, 0x0820, 0x07c0, 0x0000, 0x0000, 0x07c0, 0x0820, 0x082c, 0x0824,
    0x07c0, 0x0000, 0x0000, 0x07c0, 0x082c, 0x0824, 0x0828, 0x07c0, 0x0000, 0x0000, 0x07c8, 0x0824,
    0x0828, 0x0828, 0x07c4, 0x0000, 0x0000, 0x07c0, 0x0828, 0x0820, 0x0828, 0x07c0, 0x0000, 0x0080,
    0x0080, 0x0080, 0x02a0, 0x0080, 0x0080, 0x0080, 0x0000, 0x0fc0, 0x0a20, 0x0920, 0x08a0, 0x07e0,
    0x0000, 0x0000, 0x0fe0, 0x0804, 0x080c, 0x0800, 0x0fe0, 0x0000, 0x0000, 0x0fe0, 0x0800, 0x080c,
    0x0804, 0x0fe0, 0x0000, 0x0000, 0x0fe0, 0x080c, 0x0804, 0x0808, 0x0fe0, 0x0000, 0x0000, 0x0fe0,
    0x0808, 0x0800, 0x0808, 0x0fe0, 0x0000, 0x2060, 0x23c0, 0x1c08, 0x0384, 0x0060, 0x0000, 0x3ff8,
    0x0820, 0x0820, 0x0820, 0x0fe0, 0x0000, 0x2060, 0x23c8, 0x1c00, 0x0380, 0x0068, 0x0000, 0x07f0,
    0x0418, 0x0808, 0x0808, 0x0ff8, 0x0ff8, 0x0888, 0x0888, 0x0888, 0x0888, 0x0000, 0x0100, 0x07c0,
    0x0820, 0x0820, 0x0820, 0x07c0, 0x0d60, 0x0920, 0x0920, 0x0dc0, 0x0000, 0x0000, 0x0470, 0x0849,
    0x084a, 0x088a, 0x0889, 0x0790, 0x0000, 0x0400, 0x0ce0, 0x0924, 0x0928, 0x0928, 0x0f64, 0x0000,
    0x0000, 0x0018, 0x0062, 0x0f80, 0x0060, 0x001a, 0x0000, 0x0800, 0x0e08, 0x0b09, 0x08ca, 0x086a,
    0x0819, 0x0800, 0x0800, 0x0e24, 0x09a8, 0x08e8, 0x0804, 0x0000, 0x6000, 0x3f40, 0x00f0, 0x0048,
    0x0008, 0x0000, 0x0010, 0x0008, 0x0008, 0x0010, 0x0018, 0x0008, 0x0010, 0x0018, 0x0100, 0x0100,
    0x0100, 0x0100, 0x0100, 0x0100, 0x0100, 0x0100, 0x0100, 0x0100, 0x0100, 0x0100, 0x0100, 0x0100,
    0x0100, 0x0100, 0x0100, 0x0100, 0x0100, 0x0000, 0x0038, 0x0000, 0x0000, 0x0038, 0x0000, 0x0000,
    0x3800, 0x0000, 0x0030, 0x0028, 0x0038, 0x0020, 0x0008, 0x0038, 0x0028, 0x0018, 0x0800, 0x3800,
    0x2800, 0x1800, 0x0000, 0x0020, 0x0020, 0x1ff8, 0x0020, 0x0020, 0x0000, 0x0000, 0x0420, 0x0420,
    0x1ff8, 0x0420, 0x0420, 0x0000, 0x0080, 0x03c0, 0x03c0, 0x0080, 0x0000, 0x0000, 0x0800, 0x0000,
    0x0000, 0x0800, 0x0800, 0x0000, 0x0000, 0x0800, 0x0000, 0x0000, 0x0070, 0x0888, 0x06f8, 0x0180,
    0x0760, 0x0890, 0x0f88, 0x0000, 0x0f80, 0x0880, 0x0700, 0x0000, 0x0380, 0x0440, 0x0000, 0x0000,
    0x0440, 0x0380, 0x0000, 0x0140, 0x03e0, 0x0d58, 0x0948, 0x0948, 0x0808, 0x0410, 0x0000, 0x0008,
    0x00f8, 0x0008, 0x0008, 0x0000, 0x00f8, 0x0060, 0x00e0, 0x0018, 0x00f8, 0x0000, 0x0000, 0x0ff8,
    0x0808, 0x0808, 0x0808, 0x0808, 0x0808, 0x0ff8, 0x0000,
};

//<----- indices below 191 are consecutive ascii and latin-1 glyphs.
static const uint16_t w95_glyph_extra[] = {
    0x0152, 0x0153, 0x0160, 0x0161, 0x0178, 0x017d, 0x017e, 0x0192,
    0x02c6, 0x02dc, 0x2013, 0x2014, 0x2018, 0x2019, 0x201a, 0x201c,
    0x201d, 0x201e, 0x2020, 0x2021, 0x2022, 0x2026, 0x2030, 0x2039,
    0x203a, 0x20ac, 0x2122, 0xfffd,
};

/*========================================================================*/

static int w95_font_index(uint32_t cp){
    if(cp >= 32u && cp <= 126u){
        return (int)cp - 32;
    }
    if(cp >= 160u && cp <= 255u){
        return (int)cp - 160 + 95;
    }

    for(size_t i = 0; i < sizeof(w95_glyph_extra) / sizeof(w95_glyph_extra[0]); ++i){
        if(cp == w95_glyph_extra[i]){
            return 191 + (int)i;
        }
    }

    return (int)(sizeof(w95_glyph_offsets) / sizeof(w95_glyph_offsets[0])) - 2;
}

/*========================================================================*/

static int w95_font_advance(uint32_t cp){
    int i = w95_font_index(cp);

    return w95_glyph_offsets[i + 1] - w95_glyph_offsets[i];
}

/*========================================================================*/

static void w95_font_glyph(uint32_t cp, int *x, int *y, int *w, int *h){
    int i = w95_font_index(cp);
    *x = (i % 16) * 16;
    *y = (i / 16) * 16;
    *w = w95_glyph_offsets[i + 1] - w95_glyph_offsets[i];
    *h = W95_FONT_LINE;
}

/*========================================================================*/

void w95_font_atlas(uint8_t *alpha){
    if(!alpha){
        return;
    }

    memset(alpha, 0, W95_FONT_WIDTH * W95_FONT_HEIGHT);

    for(size_t i = 0; i + 1 < sizeof(w95_glyph_offsets) / sizeof(w95_glyph_offsets[0]); ++i){
        size_t origin = ((i / 16) * W95_FONT_WIDTH + i % 16) * 16;

        for(uint16_t col = w95_glyph_offsets[i]; col < w95_glyph_offsets[i + 1]; ++col){
            uint16_t bits = w95_glyph_columns[col];
            size_t pos = origin + col - w95_glyph_offsets[i];

            for(int y = 0; y < W95_FONT_LINE; ++y){
                alpha[pos + (size_t)y * W95_FONT_WIDTH] = (bits & (1u << y)) ? 255u : 0u;
            }
        }
    }

    //<----- the top-left texel doubles as a white brush for solid geometry.
    alpha[0] = 255u;
}

typedef struct{
    s_w95_axis spec;
    s_w95_range fit;
    s_w95_range scaled;
    int side_offset;
    int label_space;
    bool enabled;
    bool fitting;
} s_w95_plot_axis;

typedef struct{
    s_w95_range range[6];
    s_w95_range manual[6];
    s_w95_range drag_range[6];
    e_w95_scale scale[6];
    bool ever_fit[6];
    bool frozen[6];
    bool had_manual[6];
    bool selected;
    bool selecting;
    int drag_x;
    int drag_y;
    int menu_x;
    int menu_y;
    int legend_scroll;
    int label_space[6];
    unsigned axes_mask;
    unsigned toggles;
    s_w95_point select_a;
    s_w95_point select_b;
} s_w95_plot_view;

typedef struct{
    bool initialized;
    bool hidden;
} s_w95_series_view;

typedef struct{
    s_w95_series series;
    w95_plot_item_fn callback;
    s_w95_id id;
    s_w95_series_view *view;
    size_t name;
    size_t key;
    size_t payload;
} s_w95_plot_item;

typedef union { long double number; void *pointer; uint64_t integer; } u_w95_plot_align;

typedef struct{
    s_w95_rect outer;
    s_w95_rect area;
    s_w95_rect legend;
    s_w95_plot_view *view;
    s_w95_plot_item *items;
    size_t *order;
    size_t order_cap;
    s_w95_series_view unlisted[2];
    size_t count;
    size_t cap;
    size_t used;
    size_t arena_cap;
    uint8_t *arena;
    s_w95_id id;
    s_w95_id legend_hover;
    const char *title;
    s_w95_plot_axis axes[6];
    s_w95_plot_metrics metrics;
    s_w95_plot_bindings bindings;
    unsigned flags;
    int x_axis;
    int y_axis;
    int nearest_x_axis;
    int nearest_y_axis;
    double nearest_d;
    double digital_top;
    s_w95_point nearest;
    const char *nearest_name;
    const char *item_name;
    bool active;
    bool replay;
    bool bindings_set;
    bool hovered;
    bool picking;
} s_w95_plot_engine;

typedef struct{
    s_w95_range x;
    s_w95_range y;
    s_w95_range union_fit[2];
    s_w95_range display[2];
    bool fixed[2];
    s_w95_point cross;
    uint64_t cross_frame;
    int legend_first;
    int margins[4];
    int next_margins[4];
} s_w95_grid_view;

typedef struct{
    size_t name;
    s_w95_series_view *view;
    s_w95_color color;
    s_w95_id id;
    bool interactive;
} s_w95_grid_entry;

typedef struct{
    s_w95_grid_view *view;
    s_w95_id id;
    s_w95_rect area;
    s_w95_rect legend;
    int rows;
    int cols;
    int gap_x;
    int gap_y;
    unsigned flags;
    bool cell_scope;
    float *rows_weight;
    float *cols_weight;
    s_w95_grid_entry *entries;
    char *names;
    size_t entry_cap;
    size_t count;
    size_t name_cap;
    size_t used;
} s_w95_grid;

struct s_w95{
    s_w95_plot_engine plot;
    s_w95_grid grid;
    s_w95_plot_style plot_style;
    bool plot_style_ready;
    void *plot_work;
    size_t plot_work_cap;
    e_w95_mouse active_button;
    s_w95_allocator allocator;
    s_w95_platform platform;
    s_w95_style style;
    s_w95_input input;
    const char *error;
    size_t memory;
    int width;
    int height;
    int layer;
    int id_depth;
    int layout_depth;
    int clip_depth;
    bool in_frame;
    bool disabled;
    bool double_click;
    bool last_hovered;
    bool capture_mouse;
    bool focus_seen;
    bool active_seen;
    bool unordered;
    s_w95_rect clip;
    s_w95_rect clips[W95_DEPTH];
    s_w95_id owner;
    s_w95_id focus_owner;
    s_w95_id active;
    s_w95_id focus;
    s_w95_id hovered;
    s_w95_id previous_hover;
    double hover_since;
    double last_click;
    int click_x;
    int click_y;
    e_w95_cursor cursor;
    uint64_t frame;
    s_w95_layout layouts[W95_DEPTH];
    s_w95_id path[W95_DEPTH];
    s_w95_occurrence *occurrences;
    size_t occurrence_cap;
    size_t occurrence_count;
    s_w95_storage *storage[257];
    s_w95_focus_entry *focus_list;
    size_t focus_count;
    size_t focus_cap;
    int *tree_rows;
    size_t tree_row_cap;
    int *combo_rows;
    s_w95_menu *toolbar_menu;
    const char **path_names;
    size_t toolbar_menu_cap;
    size_t path_names_cap;
    size_t combo_row_cap;
    size_t combo_draft_cap;
    char *combo_draft;
    s_w95_id combo_editor;
    s_w95_vertex *vertices;
    uint32_t *indices;
    s_w95_command *commands;
    s_w95_command *scratch;
    size_t vertex_count;
    size_t index_count;
    size_t command_count;
    size_t vertex_cap;
    size_t index_cap;
    size_t command_cap;
    size_t scratch_cap;
    s_w95_wm wm;
    s_w95_log_cache *logs;
};

static void w95_plot_cleanup(s_w95 *ctx);
static void w95_wm_begin(s_w95 *ctx);
static void w95_wm_end(s_w95 *ctx);
static bool w95_wm_hit(s_w95 *ctx);
static bool w95_wm_keys(s_w95 *ctx);

/*========================================================================*/

static int w95_max(int a, int b){ return a > b ? a : b; }

/*========================================================================*/

static int w95_min(int a, int b){ return a < b ? a : b; }

/*========================================================================*/

static int w95_clamp(int v, int lo, int hi){ return w95_max(lo, w95_min(hi, v)); }

/*========================================================================*/

static int w95_coord(int64_t v){ return (int)(v < INT_MIN ? INT_MIN : v > INT_MAX ? INT_MAX : v); }

/*========================================================================*/

bool w95_contains(s_w95_rect r, int x, int y){
    return x >= r.x && y >= r.y && (int64_t)x < (int64_t)r.x + r.w && (int64_t)y < (int64_t)r.y + r.h;
}

/*========================================================================*/

s_w95_rect w95_intersection(s_w95_rect a, s_w95_rect b){
    int x = w95_max(a.x, b.x), y = w95_max(a.y, b.y);
    int right = w95_min(w95_coord((int64_t)a.x + a.w), w95_coord((int64_t)b.x + b.w));
    int bottom = w95_min(w95_coord((int64_t)a.y + a.h), w95_coord((int64_t)b.y + b.h));

    return (s_w95_rect){x, y, w95_max(0, w95_coord((int64_t)right - x)), w95_max(0, w95_coord((int64_t)bottom - y))};
}

/*========================================================================*/

s_w95_rect w95_inset(s_w95_rect r, int n){
    return (s_w95_rect){w95_coord((int64_t)r.x + n), w95_coord((int64_t)r.y + n), w95_max(0, w95_coord(r.w - 2LL * n)), w95_max(0, w95_coord(r.h - 2LL * n))};
}

/*========================================================================*/

//<----- allocations and retained state
static void *w95_default_alloc(void *user, size_t bytes){
    (void)user;
    return malloc(bytes);
}

/*========================================================================*/

static void w95_default_free(void *user, void *ptr){
    (void)user;
    free(ptr);
}

/*========================================================================*/

static void *w95_allocate(s_w95 *ctx, size_t bytes){
    void *ptr = ctx->allocator.alloc(ctx->allocator.user, bytes);

    if(ptr){
        ctx->memory += bytes;
    }else{
        ctx->error = "allocation failed";
    }

    return ptr;
}

/*========================================================================*/

static void w95_release(s_w95 *ctx, void *ptr, size_t bytes){
    if(ptr){
        ctx->allocator.free(ctx->allocator.user, ptr);
        ctx->memory -= bytes;
    }
}

/*========================================================================*/

static void *w95_grow(s_w95 *ctx, void *ptr, size_t count, size_t *capacity, size_t element){
    if(count <= *capacity){
        return ptr;
    }

    size_t next = *capacity ? *capacity : 32u;

    while(next < count && next <= SIZE_MAX / 2u){
        next *= 2u;
    }

    if(next < count || next > SIZE_MAX / element){
        ctx->error = "buffer capacity exceeded";
        return ptr;
    }

    void *resized = w95_allocate(ctx, next * element);

    if(resized){
        if(ptr){
            memcpy(resized, ptr, *capacity * element);
            w95_release(ctx, ptr, *capacity * element);
        }

        *capacity = next;
        return resized;
    }

    return ptr;
}

/*========================================================================*/

void *w95_state(s_w95 *ctx, s_w95_id id, size_t size){
    if(!ctx || !id || !size || size > SIZE_MAX - sizeof(s_w95_storage)){
        return NULL;
    }

    size_t bucket = id % 257u;
    s_w95_storage *entry = ctx->storage[bucket];

    while(entry){
        if(entry->id == id){
            if(entry->size != size){
                ctx->error = "state size mismatch";
                return NULL;
            }

            return entry + 1;
        }

        entry = entry->next;
    }

    entry = w95_allocate(ctx, sizeof(*entry) + size);

    if(!entry){
        return NULL;
    }

    entry->id = id;
    entry->size = size;
    entry->next = ctx->storage[bucket];
    ctx->storage[bucket] = entry;
    memset(entry + 1, 0, size);

    return entry + 1;
}

/*========================================================================*/

s_w95 *w95_create(const s_w95_allocator *allocator){
    s_w95_allocator a = allocator ? *allocator : (s_w95_allocator){NULL, w95_default_alloc, w95_default_free};

    if(!a.alloc || !a.free){
        return NULL;
    }

    s_w95 *ctx = a.alloc(a.user, sizeof(*ctx));

    if(!ctx){
        return NULL;
    }

    memset(ctx, 0, sizeof(*ctx));
    ctx->allocator = a;
    ctx->memory = sizeof(*ctx);
    ctx->last_click = -1.0;
    ctx->style = (s_w95_style){
        .face = 0xc0c0c0ffu, .light = 0xdfdfdfffu, .highlight = 0xffffffffu,
        .shadow = 0x808080ffu, .dark = 0x000000ffu, .text = 0x000000ffu,
        .disabled = 0x808080ffu, .field = 0xffffffffu, .selection = 0x000080ffu,
        .selection_text = 0xffffffffu, .title = 0x000080ffu, .title_text = 0xffffffffu,
        .inactive_title = 0x808080ffu, .inactive_text = 0xc0c0c0ffu, .desktop = 0x365880ffu,
        .workspace = 0x808080ffu, .alternate = 0xf1f1f1ffu, .tip = 0xffffe1ffu,
        .padding = 6, .spacing = 4, .control_h = 23, .title_h = 19, .scrollbar = 16,
        .icon_size = 16, .check_size = 13, .row_h = 18, .min_thumb = 10, .window_shadows = false
    };

    return ctx;
}

/*========================================================================*/

void w95_destroy(s_w95 *ctx){
    if(!ctx){
        return;
    }

    for(int i = 0; i < ctx->wm.count; ++i){
        w95_release(ctx, ctx->wm.windows[i].caption, ctx->wm.windows[i].caption_size);
    }

    for(s_w95_log_cache *log = ctx->logs; log; log = log->next){
        w95_release(ctx, log->rows, log->row_cap * sizeof(*log->rows));
        w95_release(ctx, log->search, log->search_cap);
    }

    for(size_t i = 0; i < 257u; ++i){
        s_w95_storage *node = ctx->storage[i];

        while(node){
            s_w95_storage *next = node->next;
            ctx->allocator.free(ctx->allocator.user, node);
            node = next;
        }
    }

    w95_plot_cleanup(ctx);
    w95_release(ctx, ctx->plot_work, ctx->plot_work_cap);
    w95_release(ctx, ctx->grid.entries, ctx->grid.entry_cap * sizeof(*ctx->grid.entries));
    w95_release(ctx, ctx->grid.names, ctx->grid.name_cap);
    w95_release(ctx, ctx->occurrences, ctx->occurrence_cap * sizeof(*ctx->occurrences));
    w95_release(ctx, ctx->focus_list, ctx->focus_cap * sizeof(*ctx->focus_list));
    w95_release(ctx, ctx->tree_rows, ctx->tree_row_cap * sizeof(*ctx->tree_rows));
    w95_release(ctx, ctx->combo_rows, ctx->combo_row_cap * sizeof(*ctx->combo_rows));
    w95_release(ctx, ctx->toolbar_menu, ctx->toolbar_menu_cap * sizeof(*ctx->toolbar_menu));
    w95_release(ctx, ctx->path_names, ctx->path_names_cap * sizeof(*ctx->path_names));
    w95_release(ctx, ctx->combo_draft, ctx->combo_draft_cap);
    w95_release(ctx, ctx->vertices, ctx->vertex_cap * sizeof(*ctx->vertices));
    w95_release(ctx, ctx->indices, ctx->index_cap * sizeof(*ctx->indices));
    w95_release(ctx, ctx->commands, ctx->command_cap * sizeof(*ctx->commands));
    w95_release(ctx, ctx->scratch, ctx->scratch_cap * sizeof(*ctx->scratch));
    ctx->allocator.free(ctx->allocator.user, ctx);
}

/*========================================================================*/

s_w95_style *w95_style(s_w95 *ctx){ return &ctx->style; }

/*========================================================================*/

void w95_set_platform(s_w95 *ctx, s_w95_platform platform){ ctx->platform = platform; }

/*========================================================================*/

size_t w95_memory_used(const s_w95 *ctx){ return ctx->memory; }

/*========================================================================*/

const char *w95_error(const s_w95 *ctx){ return ctx->error; }

/*========================================================================*/

const s_w95_input *w95_input(const s_w95 *ctx){ return &ctx->input; }

/*========================================================================*/

bool w95_double_clicked(const s_w95 *ctx){ return ctx->double_click; }

/*========================================================================*/

void w95_set_disabled(s_w95 *ctx, bool disabled){ ctx->disabled = disabled; }

/*========================================================================*/

void w95_set_cursor(s_w95 *ctx, e_w95_cursor cursor){ ctx->cursor = cursor; }

/*========================================================================*/

e_w95_cursor w95_cursor(const s_w95 *ctx){ return ctx->cursor; }

/*========================================================================*/

bool w95_wants_mouse(const s_w95 *ctx){ return ctx->capture_mouse || ctx->active || ctx->wm.hit || ctx->wm.modal || ctx->wm.popup || ctx->wm.discard_mouse; }

/*========================================================================*/

bool w95_wants_keyboard(const s_w95 *ctx){ return ctx->focus || ctx->wm.modal || ctx->wm.popup; }

/*========================================================================*/

//<----- scoped identities and duplicate label occurrences
static s_w95_id w95_mix(s_w95_id v){
    v ^= v >> 30;
    v *= UINT64_C(0xbf58476d1ce4e5b9);
    v ^= v >> 27;
    v *= UINT64_C(0x94d049bb133111eb);
    v ^= v >> 31;

    return v ? v : 1u;
}

/*========================================================================*/

static s_w95_id w95_hash(s_w95_id seed, const char *s){
    s_w95_id h = seed ^ UINT64_C(14695981039346656037);

    while(s && *s){
        h = (h ^ (unsigned char)*s++) * UINT64_C(1099511628211);
    }

    return w95_mix(h);
}

/*========================================================================*/

static size_t w95_visible(const char *label){
    const char *hidden = strstr(label, "##");

    return hidden ? (size_t)(hidden - label) : strlen(label);
}

/*========================================================================*/

static s_w95_occurrence *w95_occ_slot(s_w95_occurrence *slots, size_t cap, s_w95_id id, uint64_t frame){
    size_t i = (size_t)id & (cap - 1u);

    while(slots[i].epoch == frame && slots[i].id != id){
        i = (i + 1u) & (cap - 1u);
    }

    return slots + i;
}

/*========================================================================*/

s_w95_id w95_id(s_w95 *ctx, const char *label){
    s_w95_id id = w95_hash(ctx->path[ctx->id_depth - 1], label);

    if(ctx->occurrence_count >= ctx->occurrence_cap / 2u){
        size_t cap = ctx->occurrence_cap ? ctx->occurrence_cap * 2u : 64u;

        if(cap <= ctx->occurrence_cap || cap > SIZE_MAX / sizeof(*ctx->occurrences)){
            ctx->error = "identity capacity exceeded";
            return 0;
        }

        s_w95_occurrence *slots = w95_allocate(ctx, cap * sizeof(*slots));

        if(!slots){
            return 0;
        }

        memset(slots, 0, cap * sizeof(*slots));

        for(size_t i = 0; i < ctx->occurrence_cap; ++i){
            s_w95_occurrence old = ctx->occurrences[i];

            if(old.epoch == ctx->frame){
                *w95_occ_slot(slots, cap, old.id, ctx->frame) = old;
            }
        }

        w95_release(ctx, ctx->occurrences, ctx->occurrence_cap * sizeof(*slots));
        ctx->occurrences = slots;
        ctx->occurrence_cap = cap;
    }

    s_w95_occurrence *slot = w95_occ_slot(ctx->occurrences, ctx->occurrence_cap, id, ctx->frame);

    if(slot->epoch != ctx->frame){
        *slot = (s_w95_occurrence){id, 0, ctx->frame};
        ++ctx->occurrence_count;
    }

    return w95_mix(id + slot->count++);
}

/*========================================================================*/

bool w95_push_id(s_w95 *ctx, const char *key){
    if(ctx->id_depth >= W95_DEPTH){
        ctx->error = "id nesting limit exceeded";
        return false;
    }

    ctx->path[ctx->id_depth] = w95_hash(ctx->path[ctx->id_depth - 1], key);
    ++ctx->id_depth;

    return true;
}

/*========================================================================*/

void w95_pop_id(s_w95 *ctx){
    if(ctx->id_depth <= 1){
        ctx->error = "unbalanced id scope";
        return;
    }

    --ctx->id_depth;
}

/*========================================================================*/

//<----- geometry, nested clipping and flow layout
bool w95_push_clip(s_w95 *ctx, s_w95_rect rect){
    if(ctx->clip_depth == W95_DEPTH){
        ctx->error = "clip nesting limit exceeded";
        return false;
    }

    ctx->clips[ctx->clip_depth++] = ctx->clip;
    ctx->clip = w95_intersection(ctx->clip, rect);

    return true;
}

/*========================================================================*/

void w95_pop_clip(s_w95 *ctx){
    if(ctx->clip_depth <= 0){
        ctx->error = "unbalanced clip scope";
        return;
    }

    ctx->clip = ctx->clips[--ctx->clip_depth];
}

/*========================================================================*/

bool w95_begin_container(s_w95 *ctx, const char *id, s_w95_rect rect, int padding){
    if(ctx->layout_depth == W95_DEPTH){
        ctx->error = "layout nesting limit exceeded";
        return false;
    }
    if(!w95_push_id(ctx, id)){
        return false;
    }
    if(!w95_push_clip(ctx, rect)){
        w95_pop_id(ctx);
        return false;
    }

    s_w95_rect b = w95_inset(rect, padding);
    ctx->layouts[ctx->layout_depth++] = (s_w95_layout){.bounds = b, .row_bottom = b.y, .extent_x = b.x, .extent_y = b.y};

    return true;
}

/*========================================================================*/

void w95_end_container(s_w95 *ctx){
    if(ctx->layout_depth <= 1){
        ctx->error = "unbalanced layout scope";
        return;
    }

    --ctx->layout_depth;
    w95_pop_clip(ctx);
    w95_pop_id(ctx);
}

/*========================================================================*/

s_w95_rect w95_available(const s_w95 *ctx){
    const s_w95_layout *l = &ctx->layouts[ctx->layout_depth - 1];
    int x = l->bounds.x, y = l->bounds.y;

    if(l->placed){
        if(l->same_line || l->horizontal){
            x = l->last.x + l->last.w + ctx->style.spacing;
            y = l->last.y;
        }else{
            y = l->row_bottom + ctx->style.spacing;
        }
    }

    return (s_w95_rect){x, y, w95_max(0, l->bounds.x + l->bounds.w - x), w95_max(0, l->bounds.y + l->bounds.h - y)};
}

/*========================================================================*/

s_w95_rect w95_place(s_w95 *ctx, int width, int height){
    s_w95_layout *l = &ctx->layouts[ctx->layout_depth - 1];
    s_w95_rect r = w95_available(ctx);

    if(l->sized){
        width = l->width;

        if(l->height > 0){
            height = l->height;
        }
    }

    r.w = width > 0 ? width : r.w;
    r.h = height > 0 ? height : ctx->style.control_h;

    if(l->has_next){
        r = l->next;
        r.x += l->bounds.x;
        r.y += l->bounds.y;
    }

    l->row_bottom = w95_max(l->row_bottom, r.y + r.h);
    l->extent_x = w95_max(l->extent_x, r.x + r.w);
    l->extent_y = w95_max(l->extent_y, r.y + r.h);
    l->last = r;
    l->placed = true;
    l->same_line = l->sized = l->has_next = false;

    return r;
}

/*========================================================================*/

void w95_same_line(s_w95 *ctx){ ctx->layouts[ctx->layout_depth - 1].same_line = true; }

/*========================================================================*/

void w95_horizontal(s_w95 *ctx, bool horizontal){ ctx->layouts[ctx->layout_depth - 1].horizontal = horizontal; }

/*========================================================================*/

void w95_next_rect(s_w95 *ctx, s_w95_rect local){
    s_w95_layout *l = &ctx->layouts[ctx->layout_depth - 1];
    l->next = local;
    l->has_next = true;
}

/*========================================================================*/

void w95_next_size(s_w95 *ctx, int width, int height){
    s_w95_layout *l = &ctx->layouts[ctx->layout_depth - 1];
    l->sized = true;
    l->width = width;
    l->height = height;
}

/*========================================================================*/

int w95_fraction(const s_w95 *ctx, float fraction){
    return (int)(w95_available(ctx).w * (fraction > 1.0f ? 1.0f : fraction > 0.0f ? fraction : 0.0f));
}

/*========================================================================*/

//<----- input routing and frame lifecycle
static void w95_tab_focus(s_w95 *ctx){
    if(!ctx->input.key[W95_KEY_TAB] || !ctx->focus_count){
        return;
    }

    size_t index = ctx->input.shift ? 0u : ctx->focus_count - 1u;

    for(size_t i = 0; i < ctx->focus_count; ++i){
        if(ctx->focus_list[i].id == ctx->focus){
            index = i;
            break;
        }
    }

    for(size_t i = 0; i < ctx->focus_count; ++i){
        index = ctx->input.shift ? (index + ctx->focus_count - 1u) % ctx->focus_count : (index + 1u) % ctx->focus_count;
        s_w95_focus_entry entry = ctx->focus_list[index];
        ctx->owner = entry.owner;

        if(w95_wm_keys(ctx)){
            ctx->focus = entry.id;
            ctx->focus_owner = entry.owner;
            break;
        }
    }

    ctx->owner = 0;
}

/*========================================================================*/

static s_w95_action w95_interact_button(s_w95 *ctx, s_w95_id id, s_w95_rect r, bool focusable, e_w95_mouse button){
    s_w95_action a = {.disabled = ctx->disabled};
    s_w95_rect visible = w95_intersection(r, ctx->clip);
    bool under_mouse = w95_contains(visible, ctx->input.mx, ctx->input.my) && w95_wm_hit(ctx);
    ctx->last_hovered = false;

    if(!id){
        return a;
    }

    if(under_mouse){
        ctx->capture_mouse = true;
    }

    if(ctx->disabled){
        if(ctx->active == id){
            ctx->active = 0;
        }

        return a;
    }

    if(focusable && visible.w > 0 && visible.h > 0){
        ctx->focus_list = w95_grow(ctx, ctx->focus_list, ctx->focus_count + 1u, &ctx->focus_cap, sizeof(*ctx->focus_list));

        if(ctx->focus_count < ctx->focus_cap){
            ctx->focus_list[ctx->focus_count++] = (s_w95_focus_entry){id, ctx->owner};
        }
    }

    a.hovered = under_mouse && (!ctx->active || ctx->active == id);

    if(a.hovered){
        ctx->last_hovered = true;
        ctx->hovered = id;

        if(id != ctx->previous_hover){
            ctx->hover_since = ctx->input.time;
        }

        if(ctx->input.pressed[button] && !ctx->active){
            ctx->active = id;
            ctx->active_button = button;
            a.pressed = true;

            if(focusable){
                ctx->focus = id;
                ctx->focus_owner = ctx->owner;
            }
        }
    }

    if(ctx->active == id){
        ctx->active_seen = true;
        a.held = ctx->input.down[button];

        if(ctx->input.released[button]){
            a.released = true;
            a.clicked = a.hovered;
            ctx->active = 0;
            ctx->input.pressed[button] = false;
        }
    }

    if(ctx->focus == id && w95_wm_keys(ctx)){
        ctx->focus_seen = true;
        a.focused = true;

        if(focusable && (ctx->input.key[W95_KEY_ENTER] || ctx->input.key[W95_KEY_SPACE])){
            a.clicked = true;
        }
    }

    return a;
}

/*========================================================================*/

s_w95_action w95_interact(s_w95 *ctx, s_w95_id id, s_w95_rect r, bool focusable){
    return w95_interact_button(ctx, id, r, focusable, W95_MOUSE_LEFT);
}

/*========================================================================*/

void w95_begin_frame(s_w95 *ctx, int width, int height, const s_w95_input *input){
    W95_ASSERT(ctx && !ctx->in_frame);
    ctx->in_frame = true;
    ctx->error = NULL;
    ++ctx->frame;
    ctx->input = input ? *input : (s_w95_input){0};
    ctx->input.text[sizeof(ctx->input.text) - 1u] = '\0';
    ctx->width = w95_max(0, width);
    ctx->height = w95_max(0, height);
    ctx->clip = (s_w95_rect){0, 0, ctx->width, ctx->height};
    ctx->clip_depth = 0;
    ctx->layout_depth = ctx->id_depth = 1;
    ctx->layouts[0] = (s_w95_layout){.bounds = ctx->clip};
    ctx->path[0] = 1u;
    ctx->layer = 0;
    ctx->owner = 0;
    ctx->cursor = W95_CURSOR_ARROW;
    ctx->occurrence_count = ctx->vertex_count = ctx->index_count = ctx->command_count = 0;
    ctx->previous_hover = ctx->hovered;
    ctx->hovered = 0;
    ctx->capture_mouse = ctx->last_hovered = ctx->focus_seen = ctx->active_seen = false;
    ctx->disabled = ctx->double_click = ctx->unordered = false;

    if(ctx->input.pressed[W95_MOUSE_LEFT]){
        double interval = ctx->input.time - ctx->last_click;
        int64_t dx = (int64_t)ctx->input.mx - ctx->click_x, dy = (int64_t)ctx->input.my - ctx->click_y;
        ctx->double_click = ctx->last_click >= 0 && interval >= 0 && interval <= 0.40 && dx >= -4 && dx <= 4 && dy >= -4 && dy <= 4;
        ctx->last_click = ctx->double_click ? -1.0 : ctx->input.time;
        ctx->click_x = ctx->input.mx;
        ctx->click_y = ctx->input.my;
    }

    w95_wm_begin(ctx);
    w95_tab_focus(ctx);
    ctx->focus_count = 0;
}

/*========================================================================*/

//<----- equal layers retain submission order, including separated runs of popup commands.
static void w95_sort_commands(s_w95 *ctx){
    size_t n = ctx->command_count;
    ctx->scratch = w95_grow(ctx, ctx->scratch, n, &ctx->scratch_cap, sizeof(*ctx->scratch));

    if(ctx->scratch_cap < n){
        return;
    }

    s_w95_command *src = ctx->commands, *dst = ctx->scratch;

    for(size_t width = 1u; width < n; width *= 2u){
        for(size_t start = 0; start < n; start += 2u * width){
            size_t mid = start + width < n ? start + width : n;
            size_t end = mid + width < n ? mid + width : n;
            size_t a = start, b = mid;

            for(size_t k = start; k < end; ++k){
                if(a < mid && (b == end || src[a].layer <= src[b].layer)){
                    dst[k] = src[a++];
                }else{
                    dst[k] = src[b++];
                }
            }
        }

        s_w95_command *swap = src;
        src = dst;
        dst = swap;
    }

    if(src != ctx->commands){
        memcpy(ctx->commands, src, n * sizeof(*src));
    }
}

/*========================================================================*/

void w95_end_frame(s_w95 *ctx){
    W95_ASSERT(ctx && ctx->in_frame);
    w95_wm_end(ctx);
    ctx->plot.active = false;
    ctx->grid.view = NULL;
    ctx->grid.cell_scope = false;

    if(ctx->layout_depth != 1 || ctx->id_depth != 1 || ctx->clip_depth != 0){
        ctx->error = "unclosed container, clip or id scope";
    }

    if(!ctx->focus_seen){
        ctx->focus = 0;
    }

    if(!ctx->active_seen || !ctx->input.down[ctx->active_button]){
        ctx->active = 0;
    }

    if(ctx->unordered){
        w95_sort_commands(ctx);
    }

    ctx->in_frame = false;
}

/*========================================================================*/

s_w95_draw_data w95_draw_data(const s_w95 *ctx){
    return (s_w95_draw_data){ctx->vertices, ctx->indices, ctx->commands, ctx->vertex_count, ctx->index_count, ctx->command_count, ctx->width, ctx->height};
}

/*========================================================================*/

//<----- reserve a short batch of quads, or one triangle when the quad count is zero.
static s_w95_vertex *w95_mesh(s_w95 *ctx, s_w95_texture texture, unsigned quads){
    size_t nv = quads ? (size_t)quads * 4u : 3u, ni = quads ? (size_t)quads * 6u : 3u;
    s_w95_command *cmd = ctx->command_count ? &ctx->commands[ctx->command_count - 1u] : NULL;
    bool new_cmd = !cmd || cmd->texture != texture || cmd->layer != ctx->layer || cmd->clip.x != ctx->clip.x || cmd->clip.y != ctx->clip.y || cmd->clip.w != ctx->clip.w || cmd->clip.h != ctx->clip.h;

    if(ctx->clip.w <= 0 || ctx->clip.h <= 0){
        return NULL;
    }
    if(ctx->vertex_count > UINT32_MAX - nv || ctx->index_count > SIZE_MAX - ni){
        ctx->error = "mesh capacity exceeded";
        return NULL;
    }

    ctx->vertices = w95_grow(ctx, ctx->vertices, ctx->vertex_count + nv, &ctx->vertex_cap, sizeof(*ctx->vertices));
    ctx->indices = w95_grow(ctx, ctx->indices, ctx->index_count + ni, &ctx->index_cap, sizeof(*ctx->indices));

    if(ctx->vertex_count + nv > ctx->vertex_cap || ctx->index_count + ni > ctx->index_cap){
        return NULL;
    }

    if(new_cmd){
        ctx->commands = w95_grow(ctx, ctx->commands, ctx->command_count + 1u, &ctx->command_cap, sizeof(*ctx->commands));

        if(ctx->command_count >= ctx->command_cap){
            return NULL;
        }

        if(ctx->command_count && ctx->layer < ctx->commands[ctx->command_count - 1u].layer){
            ctx->unordered = true;
        }

        cmd = &ctx->commands[ctx->command_count++];
        *cmd = (s_w95_command){ctx->clip, texture, ctx->index_count, 0, ctx->layer};
    }

    uint32_t base = (uint32_t)ctx->vertex_count;
    uint32_t *indices = ctx->indices + ctx->index_count;
    if(quads){
        for(unsigned i = 0; i < quads; ++i){
            indices[0] = base;
            indices[1] = base + 1u;
            indices[2] = base + 2u;
            indices[3] = base;
            indices[4] = base + 2u;
            indices[5] = base + 3u;
            base += 4u;
            indices += 6;
        }
    }else{
        indices[0] = base;
        indices[1] = base + 1u;
        indices[2] = base + 2u;
    }

    s_w95_vertex *v = ctx->vertices + ctx->vertex_count;
    ctx->vertex_count += nv;
    ctx->index_count += ni;
    cmd->count += ni;

    return v;
}

/*========================================================================*/

static s_w95_vertex w95_vertex(int x, int y, float u, float v, s_w95_color color){
    return (s_w95_vertex){(float)x, (float)y, u, v, (uint8_t)(color >> 24), (uint8_t)(color >> 16), (uint8_t)(color >> 8), (uint8_t)color};
}

/*========================================================================*/

static void w95_picture_vertices(s_w95_vertex *v, s_w95_rect r, float u0, float v0, float u1, float v1, s_w95_color color){
    int right = w95_coord((int64_t)r.x + r.w), bottom = w95_coord((int64_t)r.y + r.h);
    v[0] = w95_vertex(r.x, r.y, u0, v0, color);
    v[1] = w95_vertex(right, r.y, u1, v0, color);
    v[2] = w95_vertex(right, bottom, u1, v1, color);
    v[3] = w95_vertex(r.x, bottom, u0, v1, color);
}

/*========================================================================*/

void w95_picture(s_w95 *ctx, s_w95_rect r, s_w95_texture tex, float u0, float v0, float u1, float v1, s_w95_color color){
    s_w95_rect visible = w95_intersection(r, ctx->clip);

    if(visible.w <= 0 || visible.h <= 0 || !(color & 255u)){
        return;
    }

    s_w95_vertex *v = w95_mesh(ctx, tex, 1u);

    if(v){
        w95_picture_vertices(v, r, u0, v0, u1, v1, color);
    }
}

/*========================================================================*/

void w95_fill(s_w95 *ctx, s_w95_rect rect, s_w95_color color){
    float u = 0.5f / W95_FONT_WIDTH, v = 0.5f / W95_FONT_HEIGHT;
    w95_picture(ctx, rect, W95_FONT_TEXTURE, u, v, u, v, color);
}

/*========================================================================*/

void w95_triangle(s_w95 *ctx, int x0, int y0, int x1, int y1, int x2, int y2, s_w95_color color){
    if(!(color & 255u)){
        return;
    }

    s_w95_vertex *v = w95_mesh(ctx, W95_FONT_TEXTURE, 0u);
    float u = 0.5f / W95_FONT_WIDTH, t = 0.5f / W95_FONT_HEIGHT;

    if(v){
        v[0] = w95_vertex(x0, y0, u, t, color);
        v[1] = w95_vertex(x1, y1, u, t, color);
        v[2] = w95_vertex(x2, y2, u, t, color);
    }
}

/*========================================================================*/

static void w95_border(s_w95 *ctx, s_w95_rect r, s_w95_color tl, s_w95_color br){
    if(r.w <= 0 || r.h <= 0){
        return;
    }

    w95_fill(ctx, (s_w95_rect){r.x, r.y, r.w - 1, 1}, tl);
    w95_fill(ctx, (s_w95_rect){r.x, r.y + 1, 1, r.h - 1}, tl);
    w95_fill(ctx, (s_w95_rect){r.x + r.w - 1, r.y, 1, r.h}, br);
    w95_fill(ctx, (s_w95_rect){r.x, r.y + r.h - 1, r.w, 1}, br);
}

/*========================================================================*/

void w95_outline(s_w95 *ctx, s_w95_rect r, s_w95_color color){
    w95_border(ctx, r, color, color);
}

/*========================================================================*/

void w95_bevel(s_w95 *ctx, s_w95_rect r, bool sunken){
    s_w95_style *s = &ctx->style;
    w95_border(ctx, r, sunken ? s->shadow : s->highlight, sunken ? s->highlight : s->dark);
    w95_border(ctx, w95_inset(r, 1), sunken ? s->dark : s->light, sunken ? s->light : s->shadow);
}

/*========================================================================*/

void w95_focus_ring(s_w95 *ctx, s_w95_rect r){
    for(int x = 0; x < r.w; x += 2){
        w95_fill(ctx, (s_w95_rect){r.x + x, r.y, 1, 1}, ctx->style.text);
        w95_fill(ctx, (s_w95_rect){r.x + x, r.y + r.h - 1, 1, 1}, ctx->style.text);
    }

    for(int y = 2; y < r.h - 1; y += 2){
        w95_fill(ctx, (s_w95_rect){r.x, r.y + y, 1, 1}, ctx->style.text);
        w95_fill(ctx, (s_w95_rect){r.x + r.w - 1, r.y + y, 1, 1}, ctx->style.text);
    }
}

/*========================================================================*/

//<----- invalid encodings consume one byte and produce the replacement glyph.
static size_t w95_decode(const char *s, size_t n, uint32_t *cp){
    *cp = 0xfffdu;

    if(!n){
        return 0;
    }

    unsigned char a = (unsigned char)s[0];

    if(a < 128u){
        *cp = a;
        return 1;
    }

    size_t len = a >= 0xc2u && a <= 0xdfu ? 2u : a >= 0xe0u && a <= 0xefu ? 3u : a >= 0xf0u && a <= 0xf4u ? 4u : 0u;

    if(!len || n < len){
        return 1;
    }

    uint32_t value = a & (127u >> len);

    for(size_t i = 1; i < len; ++i){
        unsigned char b = (unsigned char)s[i];

        if((b & 0xc0u) != 0x80u){
            return 1;
        }

        value = (value << 6) | (b & 63u);
    }

    if((len == 3u && value < 0x800u) || (len == 4u && value < 0x10000u) || (value >= 0xd800u && value <= 0xdfffu) || value > 0x10ffffu){
        return 1;
    }

    *cp = value;
    return len;
}

typedef struct{
    int x;
    int y;
    int glyph;
    int width;
} s_w95_text_quad;

/*========================================================================*/

static void w95_text_quads(s_w95 *ctx, const s_w95_text_quad *glyphs, unsigned count, s_w95_color color, int scale){
    s_w95_vertex *vertices = w95_mesh(ctx, W95_FONT_TEXTURE, count);

    if(!vertices){
        return;
    }

    for(unsigned i = 0; i < count; ++i){
        const s_w95_text_quad *g = &glyphs[i];
        int sx = (g->glyph % 16) * 16, sy = (g->glyph / 16) * 16;
        s_w95_rect r = {g->x, g->y, g->width * scale, W95_FONT_LINE * scale};
        w95_picture_vertices(vertices + i * 4u, r, (float)sx / W95_FONT_WIDTH, (float)sy / W95_FONT_HEIGHT, (float)(sx + g->width) / W95_FONT_WIDTH, (float)(sy + W95_FONT_LINE) / W95_FONT_HEIGHT, color);
    }
}

/*========================================================================*/

static int w95_run_text(s_w95 *draw, int x, int y, const char *str, size_t n, s_w95_color color, int scale){
    s_w95_text_quad batch[32];
    unsigned count = 0;
    int width = 0, widest = 0;

    for(size_t i = 0; i < n && str[i]; ){
        uint32_t cp;
        i += w95_decode(str + i, n - i, &cp);

        if(cp == '\n'){
            widest = w95_max(widest, width);
            width = 0;
            y = w95_coord((int64_t)y + W95_FONT_LINE * scale);
            continue;
        }

        if(cp == '\r'){
            continue;
        }

        if(cp == '\t'){
            int tab = 4 * w95_font_advance(' ');
            width = w95_coord((int64_t)width + tab - width % tab);
            continue;
        }

        int glyph = w95_font_index(cp);
        int advance = w95_glyph_offsets[glyph + 1] - w95_glyph_offsets[glyph];

        if(draw && cp != ' ' && cp != 160u && (color & 255u)){
            int left = w95_coord(x + (int64_t)width * scale);
            s_w95_rect visible = w95_intersection((s_w95_rect){left, y, advance * scale, W95_FONT_LINE * scale}, draw->clip);

            if(visible.w > 0 && visible.h > 0){
                batch[count++] = (s_w95_text_quad){left, y, glyph, advance};

                if(count == sizeof(batch) / sizeof(batch[0])){
                    w95_text_quads(draw, batch, count, color, scale);
                    count = 0;
                }
            }
        }

        width = w95_coord((int64_t)width + advance);
    }

    if(count){
        w95_text_quads(draw, batch, count, color, scale);
    }

    return w95_max(width, widest);
}

/*========================================================================*/

int w95_text_width_n(const s_w95 *ctx, const char *str, size_t bytes){
    (void)ctx;
    return str ? w95_run_text(NULL, 0, 0, str, bytes, 0, 1) : 0;
}

/*========================================================================*/

int w95_text_width(const s_w95 *ctx, const char *str){
    return str ? w95_text_width_n(ctx, str, strlen(str)) : 0;
}

/*========================================================================*/

void w95_text_n(s_w95 *ctx, int x, int y, const char *str, size_t n, s_w95_color color){
    if(str){
        w95_run_text(ctx, x, y, str, n, color, 1);
    }
}

/*========================================================================*/

void w95_text(s_w95 *ctx, int x, int y, const char *str, s_w95_color color){
    if(str){
        w95_text_n(ctx, x, y, str, strlen(str), color);
    }
}

/*========================================================================*/

//<----- window ordering and surfaces
static s_w95_surface w95_surface_save(const s_w95 *ctx){
    return (s_w95_surface){ctx->owner, ctx->clip, ctx->layer};
}

/*========================================================================*/

static void w95_surface_set(s_w95 *ctx, s_w95_surface surface){
    ctx->owner = surface.owner;
    ctx->clip = surface.clip;
    ctx->layer = surface.layer;
}

/*========================================================================*/

static int w95_window_slot(s_w95 *ctx, s_w95_id id, bool create){
    s_w95_wm *wm = &ctx->wm;

    for(int i = 0; i < wm->count; ++i){
        if(wm->windows[i].id == id){
            return i;
        }
    }

    if(!create){
        return -1;
    }

    if(wm->count >= W95_MAX_WINDOWS){
        for(int i = 0; i < wm->count; ++i){
            s_w95_window_state *win = &wm->windows[i];

            if(win->initialized && (!win->seen || win->seen + 1 < wm->frame)){
                w95_release(ctx, win->caption, win->caption_size);
                *win = (s_w95_window_state){.id = id};
                return i;
            }
        }

        return -1;
    }

    int slot = wm->count++;
    wm->order[slot] = slot;
    wm->windows[slot].id = id;

    return slot;
}

/*========================================================================*/

static int w95_window_rank(const s_w95_wm *wm, int slot){
    for(int i = 0; i < wm->count; ++i){
        if(wm->order[i] == slot){
            return i;
        }
    }

    return 0;
}

/*========================================================================*/

static void w95_window_front(s_w95 *ctx, int slot){
    s_w95_wm *wm = &ctx->wm;
    int rank = w95_window_rank(wm, slot);

    for(int i = rank + 1; i < wm->count; ++i){
        wm->order[i - 1] = wm->order[i];
    }

    wm->order[wm->count - 1] = slot;
    wm->front = wm->windows[slot].id;
}

/*========================================================================*/

static bool w95_window_overflows(const s_w95 *ctx, const s_w95_window_state *win){
    return ctx->style.window_overflow && !(win->flags & W95_WINDOW_MODAL);
}

/*========================================================================*/

static s_w95_rect w95_window_confine(s_w95_rect r, s_w95_rect area){
    r.x = w95_clamp(r.x, area.x, area.x + area.w - r.w);
    r.y = w95_clamp(r.y, area.y, area.y + area.h - r.h);

    return r;
}

/*========================================================================*/

static s_w95_rect w95_window_display(s_w95 *ctx, int slot){
    s_w95_wm *wm = &ctx->wm;
    s_w95_window_state *win = &wm->windows[slot];
    s_w95_rect area = wm->workspace;

    if(win->minimized){
        int preceding = 0;

        for(int i = 0; i < slot; ++i){
            if(wm->windows[i].minimized && wm->windows[i].seen + 1 >= wm->frame){
                ++preceding;
            }
        }

        int width = w95_min(154, area.w);
        int height = w95_min(ctx->style.title_h + 4, area.h);
        int per_line = w95_max(1, area.w / w95_max(1, width + 2));

        return (s_w95_rect){area.x + (preceding % per_line) * (width + 2), w95_max(area.y, area.y + area.h - (preceding / per_line + 1) * (height + 2)), width, height};
    }

    if(win->maximized){
        return area;
    }

    s_w95_rect r = win->bounds;
    r.w = w95_min(area.w, w95_clamp(r.w, win->min_w, w95_max(win->min_w, win->max_w)));
    r.h = w95_min(area.h, w95_clamp(r.h, win->min_h, w95_max(win->min_h, win->max_h)));

    return w95_window_overflows(ctx, win) ? r : w95_window_confine(r, area);
}

/*========================================================================*/

static bool w95_wm_hit(s_w95 *ctx){
    s_w95_wm *wm = &ctx->wm;

    if(wm->discard_mouse){
        return false;
    }
    if(wm->popup){
        return wm->in_popup && ctx->owner == wm->popup;
    }
    if(wm->modal && ctx->owner != wm->modal){
        return false;
    }

    return ctx->owner == wm->hit;
}

/*========================================================================*/

static bool w95_wm_keys(s_w95 *ctx){
    s_w95_wm *wm = &ctx->wm;

    if(wm->popup){
        return ctx->owner == wm->popup;
    }
    if(wm->modal){
        return ctx->owner == wm->modal;
    }

    return ctx->owner == (ctx->focus && !ctx->focus_owner ? 0 : wm->front);
}

/*========================================================================*/

bool w95_popup_is_open(s_w95 *ctx, s_w95_id id){
    return id && ctx->wm.popup == id;
}

/*========================================================================*/

void w95_popup_close(s_w95 *ctx){
    s_w95_wm *wm = &ctx->wm;

    if(wm->popup){
        ctx->focus = wm->popup_focus;
        ctx->focus_owner = wm->popup_focus_owner;
        ctx->focus_seen = ctx->focus != 0;
        wm->popup = 0;
        wm->menu = false;
        wm->context_menu = false;
        wm->menu_depth = 0;
        wm->menu_keyboard = false;
    }
}

/*========================================================================*/

void w95_popup_open(s_w95 *ctx, s_w95_id id){
    s_w95_wm *wm = &ctx->wm;

    if(!id || wm->in_popup || (wm->modal && ctx->owner != wm->modal) || wm->popup == id){
        return;
    }

    w95_popup_close(ctx);
    wm->popup = id;
    wm->popup_parent = ctx->owner;
    wm->popup_focus = ctx->focus;
    wm->popup_focus_owner = ctx->focus_owner;
    wm->popup_seen = true;
    wm->popup_anchor = (s_w95_rect){0};
    wm->popup_rect = (s_w95_rect){0};
}

/*========================================================================*/

static s_w95_rect w95_popup_place(s_w95_rect area, s_w95_rect anchor, int width, int height, bool submenu){
    int w = w95_clamp(width, 0, area.w);
    int h = w95_clamp(height, 0, area.h);
    int x = submenu ? anchor.x + anchor.w - 2 : anchor.x;
    int y = submenu ? anchor.y - 2 : anchor.y + anchor.h;

    if(submenu && x + w > area.x + area.w){
        x = anchor.x - w + 2;
    }

    if(!submenu){
        int above = w95_clamp(anchor.y - area.y, 0, area.h);
        int below = w95_clamp(area.y + area.h - y, 0, area.h);

        if(h > below && above > below){
            h = w95_min(h, above);
            y = anchor.y - h;
        }else{
            h = w95_min(h, below);
        }
    }

    return (s_w95_rect){w95_clamp(x, area.x, area.x + area.w - w), w95_clamp(y, area.y, area.y + area.h - h), w, h};
}

/*========================================================================*/

bool w95_popup_begin(s_w95 *ctx, s_w95_id id, s_w95_rect anchor, int width, int height, s_w95_rect *actual){
    s_w95_wm *wm = &ctx->wm;

    if(!w95_popup_is_open(ctx, id) || wm->in_popup || ctx->owner != wm->popup_parent){
        return false;
    }

    wm->popup_anchor = anchor;
    wm->popup_rect = w95_popup_place(wm->desktop, anchor, width, height, false);
    wm->popup_seen = true;
    wm->popup_surface = w95_surface_save(ctx);
    wm->in_popup = true;
    w95_surface_set(ctx, (s_w95_surface){id, wm->popup_rect, 3 * W95_MAX_WINDOWS + 2});
    if(actual){
        *actual = wm->popup_rect;
    }

    return true;
}

/*========================================================================*/

void w95_popup_end(s_w95 *ctx){
    if(!ctx->wm.in_popup){
        ctx->error = "unbalanced popup scope";
        return;
    }

    ctx->wm.in_popup = false;
    w95_surface_set(ctx, ctx->wm.popup_surface);
}

/*========================================================================*/

static void w95_overlay_begin(s_w95 *ctx, s_w95_rect rect){
    ctx->wm.tip_surface = w95_surface_save(ctx);
    w95_surface_set(ctx, (s_w95_surface){ctx->owner, w95_intersection(ctx->wm.desktop, rect), 3 * W95_MAX_WINDOWS + W95_MENU_DEPTH + 4});
}

/*========================================================================*/

static void w95_overlay_end(s_w95 *ctx){
    w95_surface_set(ctx, ctx->wm.tip_surface);
}

/*========================================================================*/

static void w95_wm_begin(s_w95 *ctx){
    s_w95_wm *wm = &ctx->wm;
    const s_w95_input *in = &ctx->input;
    s_w95_id previous_modal = wm->modal;
    ++wm->frame;
    wm->desktop = (s_w95_rect){0, 0, ctx->width, ctx->height};
    wm->workspace = wm->desktop;
    wm->popup_seen = false;
    wm->discard_mouse = false;
    wm->current = -1;
    wm->modal = 0;
    wm->front = 0;
    wm->hit = 0;

    for(int rank = wm->count - 1; rank >= 0; --rank){
        s_w95_window_state *win = &wm->windows[wm->order[rank]];

        if(!win->initialized || win->seen != wm->frame - 1){
            continue;
        }

        if(!wm->modal && (win->flags & W95_WINDOW_MODAL)){
            wm->modal = win->id;
        }

        if(!wm->front){
            wm->front = win->id;
        }

        if(!wm->hit && w95_contains(win->visible, in->mx, in->my)){
            wm->hit = win->id;
        }
    }

    if(previous_modal && previous_modal != wm->modal && (!ctx->focus || ctx->focus_owner == previous_modal)){
        int slot = w95_window_slot(ctx, previous_modal, false);

        if(slot >= 0){
            ctx->focus = wm->windows[slot].return_focus;
            ctx->focus_owner = wm->windows[slot].return_owner;
        }
    }

    if(wm->modal){
        int slot = w95_window_slot(ctx, wm->modal, false);
        wm->hit = w95_contains(wm->windows[slot].visible, in->mx, in->my) ? wm->modal : 0;
        wm->front = wm->modal;
    }

    if(wm->popup){
        bool inside = w95_contains(wm->popup_rect, in->mx, in->my);
        wm->menu_hit = -1;

        if(wm->menu){
            inside = w95_contains(wm->menu_bar, in->mx, in->my);

            for(int i = 0; i < wm->menu_depth; ++i){
                if(w95_contains(wm->menu_rects[i], in->mx, in->my)){
                    inside = true;
                    wm->menu_hit = i;
                }
            }
        }

        if(in->pressed[W95_MOUSE_LEFT] && !inside){
            w95_popup_close(ctx);
            wm->discard_mouse = true;
        }else if(wm->context_menu && in->pressed[W95_MOUSE_RIGHT] && !inside){
            w95_popup_close(ctx);
        }else if(in->key[W95_KEY_ESCAPE] && (!wm->menu || wm->menu_depth == 1)){
            w95_popup_close(ctx);
            ctx->input.key[W95_KEY_ESCAPE] = false;
        }
    }

    if(!wm->popup && !wm->discard_mouse && wm->hit && in->pressed[W95_MOUSE_LEFT] && !ctx->active){
        int slot = w95_window_slot(ctx, wm->hit, false);

        if(ctx->focus_owner != wm->hit){
            ctx->focus = 0;
            ctx->focus_owner = wm->hit;
        }

        w95_window_front(ctx, slot);
    }
}

/*========================================================================*/

static void w95_window_recolor(s_w95 *ctx, size_t first, size_t end, s_w95_color color){
    for(size_t i = first; i < end; ++i){
        s_w95_vertex *v = &ctx->vertices[i];
        v->r = (uint8_t)(color >> 24);
        v->g = (uint8_t)(color >> 16);
        v->b = (uint8_t)(color >> 8);
        v->a = (uint8_t)color;
    }
}

/*========================================================================*/

static void w95_wm_end(s_w95 *ctx){
    s_w95_wm *wm = &ctx->wm;

    if(wm->in_popup){
        ctx->error = "unclosed popup scope";
        w95_popup_end(ctx);
    }

    if(wm->popup && !wm->popup_seen){
        w95_popup_close(ctx);
    }

    if(!ctx->input.down[W95_MOUSE_LEFT]){
        wm->drag_id = 0;
    }

    //<----- a later submission can change which earlier window is active or in front.
    int ranks[W95_MAX_WINDOWS];
    bool reordered = false;

    for(int i = 0; i < wm->count; ++i){
        int slot = wm->order[i];
        ranks[slot] = i;
        reordered |= slot != i;
        s_w95_window_state *win = &wm->windows[slot];
        bool active = wm->front == win->id;

        if(win->seen == wm->frame && (win->flags & W95_WINDOW_TITLE) && win->title_active != active){
            w95_window_recolor(ctx, win->title_bg_start, win->title_bg_end, active ? ctx->style.title : ctx->style.inactive_title);
            w95_window_recolor(ctx, win->title_text_start, win->title_text_end, active ? ctx->style.title_text : ctx->style.inactive_text);
        }
    }

    if(reordered){
        int previous = 0;

        for(size_t i = 0; i < ctx->command_count; ++i){
            s_w95_command *cmd = &ctx->commands[i];

            if(cmd->layer > 0 && cmd->layer <= 2 * W95_MAX_WINDOWS){
                int base = cmd->layer > W95_MAX_WINDOWS ? W95_MAX_WINDOWS : 0;
                cmd->layer = 1 + base + ranks[cmd->layer - base - 1];
            }

            if(cmd->layer < previous){
                ctx->unordered = true;
            }

            previous = cmd->layer;
        }
    }
}

/*========================================================================*/

void w95_workspace(s_w95 *ctx, s_w95_rect rect){
    ctx->wm.workspace = w95_intersection(ctx->wm.desktop, rect);
}

/*========================================================================*/

static s_w95_id w95_window_id(const char *title){
    return w95_hash(UINT64_C(1469598103934665603), title);
}

/*========================================================================*/

void w95_window_limits(s_w95 *ctx, const char *title, int min_w, int min_h, int max_w, int max_h){
    int slot = w95_window_slot(ctx, w95_window_id(title), true);

    if(slot < 0){
        ctx->error = "window capacity exceeded";
        return;
    }

    s_w95_window_state *win = &ctx->wm.windows[slot];
    win->min_w = w95_max(1, min_w);
    win->min_h = w95_max(1, min_h);
    win->max_w = max_w > 0 ? w95_max(min_w, max_w) : INT_MAX;
    win->max_h = max_h > 0 ? w95_max(min_h, max_h) : INT_MAX;
}

/*========================================================================*/

bool w95_window_get_placement(s_w95 *ctx, const char *title, s_w95_window_placement *placement){
    if(!title || !placement){
        return false;
    }

    int slot = w95_window_slot(ctx, w95_window_id(title), false);

    if(slot < 0){
        return false;
    }

    const s_w95_window_state *win = &ctx->wm.windows[slot];

    if(!win->initialized && !win->has_placement){
        return false;
    }

    *placement = (s_w95_window_placement){win->bounds, win->minimized, win->maximized};

    return true;
}

/*========================================================================*/

bool w95_window_set_placement(s_w95 *ctx, const char *title, s_w95_window_placement placement){
    if(!title || placement.bounds.w < 1 || placement.bounds.h < 1){
        return false;
    }

    int slot = w95_window_slot(ctx, w95_window_id(title), true);

    if(slot < 0){
        return false;
    }

    s_w95_window_state *win = &ctx->wm.windows[slot];
    win->bounds = placement.bounds;
    win->minimized = placement.minimized;
    win->maximized = placement.maximized;
    win->has_placement = true;

    return true;
}

/*========================================================================*/

bool w95_window_is_active(const s_w95 *ctx, const char *title){
    return title && ctx->wm.front == w95_window_id(title);
}

/*========================================================================*/

void w95_window_arrange(s_w95 *ctx, e_w95_arrangement arrangement){
    s_w95_wm *wm = &ctx->wm;
    s_w95_rect area = wm->workspace;
    int slots[W95_MAX_WINDOWS], count = 0;

    if(wm->modal || !area.w || !area.h){
        return;
    }

    for(int rank = 0; rank < wm->count; ++rank){
        int slot = wm->order[rank];
        s_w95_window_state *win = &wm->windows[slot];

        if(!win->initialized || !win->seen || win->seen + 1 < wm->frame || (win->flags & W95_WINDOW_MODAL)){
            continue;
        }

        if(arrangement == W95_RESTORE_ALL){
            win->minimized = win->maximized = false;
        }else if(arrangement == W95_MAXIMIZE_ACTIVE){
            if(win->id == wm->front && (win->flags & W95_WINDOW_MAXIMIZE)){
                win->minimized = false;
                win->maximized = true;
            }
        }else if(!win->minimized && (win->flags & W95_WINDOW_MOVE) && (win->flags & W95_WINDOW_RESIZE)){
            slots[count++] = slot;
        }
    }

    for(int i = 0; i < count; ++i){
        s_w95_window_state *win = &wm->windows[slots[i]];
        s_w95_rect bounds = area;

        if(arrangement == W95_CASCADE){
            int layers = w95_max(1, w95_min(8, w95_min(w95_min(area.w, area.h) / 64, count)));
            int step = ctx->style.title_h + 4;
            int offset = (i % layers) * step;
            bounds.x += offset;
            bounds.y += offset;
            bounds.w -= (layers - 1) * step;
            bounds.h -= (layers - 1) * step;
        }else if(arrangement == W95_TILE_HORIZONTAL){
            int start = (int)((int64_t)area.h * i / count);
            bounds.y += start;
            bounds.h = (int)((int64_t)area.h * (i + 1) / count) - start;
        }else if(arrangement == W95_TILE_VERTICAL){
            int start = (int)((int64_t)area.w * i / count);
            bounds.x += start;
            bounds.w = (int)((int64_t)area.w * (i + 1) / count) - start;
        }else{
            continue;
        }

        win->maximized = false;
        win->bounds = bounds;
    }
}

/*========================================================================*/

s_w95_rect w95_window_client(const s_w95 *ctx){
    if(!ctx || ctx->wm.current < 0){
        return (s_w95_rect){0};
    }

    return ctx->wm.windows[ctx->wm.current].client;
}

/*========================================================================*/

void w95_window_content_size(s_w95 *ctx, int width, int height){
    ctx->wm.content_w = w95_max(ctx->wm.content_w, width);
    ctx->wm.content_h = w95_max(ctx->wm.content_h, height);
}

/*========================================================================*/

//<----- shared scrollbar geometry, paging and thumb capture
static s_w95_rect w95_scroll_segment(s_w95_rect r, bool vertical, int start, int len){
    if(vertical){
        r.y += start;
        r.h = len;
    }else{
        r.x += start;
        r.w = len;
    }

    return r;
}

/*========================================================================*/

static void w95_arrow(s_w95 *ctx, s_w95_rect r, int dx, int dy, s_w95_color color){
    int x = r.x + r.w / 2;
    int y = r.y + r.h / 2;

    if(dx){
        w95_triangle(ctx, x - 2 * dx, y - 4, x - 2 * dx, y + 4, x + 2 * dx, y, color);
    }else{
        w95_triangle(ctx, x - 4, y - 2 * dy, x + 4, y - 2 * dy, x, y + 2 * dy, color);
    }
}

/*========================================================================*/

bool w95_scrollbar(s_w95 *ctx, const char *label, s_w95_rect r, bool vertical, int *offset, int content, int page){
    if(!offset || r.w <= 0 || r.h <= 0){
        return false;
    }

    s_w95_wm *wm = &ctx->wm;
    int before = *offset;
    int total = vertical ? r.h : r.w;
    int arrow = w95_min(vertical ? r.w : r.h, total / 2);
    int track = total - arrow * 2;
    int limit = w95_max(0, w95_max(0, content) - w95_max(0, page));
    int thumb = content > 0 ? (int)((int64_t)track * w95_clamp(page, 0, content) / content) : track;
    thumb = w95_clamp(thumb, w95_min(track, ctx->style.min_thumb), track);
    *offset = w95_clamp(*offset, 0, limit);
    int travel = track - thumb;
    int pos = limit ? (int)((int64_t)*offset * travel / limit) : 0;
    int at = vertical ? ctx->input.my - r.y : ctx->input.mx - r.x;
    int part = at < arrow ? -1 : at >= total - arrow ? 1 : at < arrow + pos ? -2 : at >= arrow + pos + thumb ? 2 : 0;
    s_w95_id id = w95_id(ctx, label);
    s_w95_action action = w95_interact(ctx, id, r, limit > 0);
    int step = w95_max(1, page / 14);

    if(action.pressed){
        wm->scroll_part = part;
        wm->scroll_grab = at - arrow - pos;
        wm->scroll_repeat = ctx->input.time + 0.40;
    }

    if(action.pressed || (action.held && ctx->input.time >= wm->scroll_repeat && part == wm->scroll_part)){
        int jump = wm->scroll_part == -1 ? -step : wm->scroll_part == 1 ? step : wm->scroll_part == -2 ? -page : wm->scroll_part == 2 ? page : 0;
        int64_t target = (int64_t)*offset + jump;
        *offset = target < 0 ? 0 : target > limit ? limit : (int)target;

        if(!action.pressed){
            wm->scroll_repeat = ctx->input.time + 0.06;
        }
    }

    if((action.held || action.released) && !wm->scroll_part && travel > 0){
        *offset = (int)(((int64_t)w95_clamp(at - arrow - wm->scroll_grab, 0, travel) * limit + travel / 2) / travel);
    }

    if(action.focused && w95_wm_keys(ctx) && !action.disabled){
        int delta = (ctx->input.key[vertical ? W95_KEY_DOWN : W95_KEY_RIGHT] - ctx->input.key[vertical ? W95_KEY_UP : W95_KEY_LEFT]) * step;
        int64_t value = (int64_t)*offset + delta + (int64_t)(ctx->input.key[W95_KEY_PAGE_DOWN] - ctx->input.key[W95_KEY_PAGE_UP]) * page;
        *offset = ctx->input.key[W95_KEY_HOME] ? 0 : ctx->input.key[W95_KEY_END] ? limit : value < 0 ? 0 : value > limit ? limit : (int)value;
    }

    pos = limit ? (int)((int64_t)*offset * travel / limit) : 0;
    w95_fill(ctx, r, ctx->style.light);

    for(int i = 0; i < 2; ++i){
        int dir = i ? 1 : -1;
        s_w95_rect button = w95_scroll_segment(r, vertical, i ? total - arrow : 0, arrow);
        w95_fill(ctx, button, ctx->style.face);
        w95_bevel(ctx, button, action.held && wm->scroll_part == dir);
        w95_arrow(ctx, button, vertical ? 0 : dir, vertical ? dir : 0, limit && !action.disabled ? ctx->style.text : ctx->style.shadow);
    }

    if(limit && thumb > 0){
        s_w95_rect handle = w95_scroll_segment(r, vertical, arrow + pos, thumb);
        w95_fill(ctx, handle, ctx->style.face);
        w95_bevel(ctx, handle, false);

        if(action.focused){
            w95_focus_ring(ctx, w95_inset(handle, 3));
        }
    }

    return *offset != before;
}

/*========================================================================*/

//<----- mdi chrome and client layout
enum{
    W95_EDGE_LEFT = 1,
    W95_EDGE_RIGHT = 2,
    W95_EDGE_TOP = 4,
    W95_EDGE_BOTTOM = 8
};

/*========================================================================*/

static int w95_window_button_count(unsigned flags){
    return !!(flags & W95_WINDOW_CLOSE) + !!(flags & W95_WINDOW_MINIMIZE) + !!(flags & W95_WINDOW_MAXIMIZE);
}

/*========================================================================*/

static int w95_window_button_w(s_w95 *ctx){
    return w95_max(10, ctx->style.title_h - 2);
}

/*========================================================================*/

static s_w95_rect w95_window_grip(s_w95 *ctx, const s_w95_window_state *win, s_w95_rect frame){
    s_w95_rect r = w95_inset(frame, (win->flags & W95_WINDOW_BORDER) ? 3 : 0);
    r.h = (win->flags & W95_WINDOW_TITLE) ? w95_min(r.h, ctx->style.title_h) : 0;
    r.w = w95_max(0, r.w - w95_window_button_count(win->flags) * w95_window_button_w(ctx) - 3);

    if((win->flags & W95_WINDOW_RESIZE) && !(win->flags & W95_WINDOW_BORDER) && !win->minimized && !win->maximized){
        return w95_intersection(r, w95_inset(frame, 3));
    }

    return r;
}

/*========================================================================*/

static void w95_window_raise_slot(s_w95 *ctx, int slot){
    if(slot < 0 || (ctx->wm.modal && ctx->wm.windows[slot].id != ctx->wm.modal)){
        return;
    }

    s_w95_window_state *win = &ctx->wm.windows[slot];
    win->minimized = false;
    w95_window_front(ctx, slot);

    if(win->initialized){
        s_w95_rect area = ctx->wm.workspace;
        s_w95_rect r = w95_window_display(ctx, slot);

        if(w95_window_overflows(ctx, win) && !win->maximized && area.w && area.h){
            s_w95_rect grip = (win->flags & W95_WINDOW_TITLE) ? w95_window_grip(ctx, win, r) : r;
            s_w95_rect visible = w95_intersection(grip, area);

            if(!visible.w || !visible.h){
                r = w95_window_confine(r, area);
                win->bounds.x = r.x;
                win->bounds.y = r.y;
            }
        }

        if(w95_contains(area, ctx->input.mx, ctx->input.my) && w95_contains(r, ctx->input.mx, ctx->input.my)){
            ctx->wm.hit = win->id;
        }
    }

    if(ctx->focus_owner != win->id){
        ctx->focus = 0;
        ctx->focus_owner = win->id;
    }
}

/*========================================================================*/

void w95_window_raise(s_w95 *ctx, const char *title){
    if(ctx && title){
        w95_window_raise_slot(ctx, w95_window_slot(ctx, w95_window_id(title), false));
    }
}

/*========================================================================*/

bool w95_task_strip(s_w95 *ctx, const char *label, s_w95_rect rect){
    if(!ctx || !label){
        return false;
    }

    s_w95_wm *wm = &ctx->wm;
    s_w95_tool tasks[W95_MAX_WINDOWS];
    int count = 0;

    for(int i = 0; i < wm->count; ++i){
        const s_w95_window_state *win = &wm->windows[i];

        if(win->initialized && win->seen == wm->frame){
            unsigned flags = win->id == wm->front && !win->minimized ? W95_MENU_CHECKED : 0;

            if(wm->modal && win->id != wm->modal){
                flags |= W95_MENU_DISABLED;
            }

            const char *caption = win->caption && *win->caption ? win->caption : "Untitled";
            tasks[count++] = (s_w95_tool){.action = {.label = caption, .command = i + 1, .flags = flags}, .caption = caption, .tooltip = win->minimized ? "Restore window" : NULL};
        }
    }

    int command = w95_toolbar(ctx, label, rect, tasks, count);

    if(command > 0 && command <= wm->count){
        w95_window_raise_slot(ctx, command - 1);
        return true;
    }

    return false;
}

/*========================================================================*/

static void w95_window_resize_axis(int *origin, int *length, int64_t delta, bool leading, int min_len, int max_len, int area_start, int area_len, bool overflow){
    int64_t end = (int64_t)*origin + *length;
    int limit = area_len;

    if(!overflow){
        limit = w95_coord(leading ? end - area_start : (int64_t)area_start + area_len - *origin);
    }

    *length = w95_min(limit, w95_clamp(w95_coord(*length + (leading ? -delta : delta)), min_len, max_len));

    if(leading){
        *origin = w95_coord(end - *length);
    }
}

/*========================================================================*/

static void w95_window_drag(s_w95 *ctx, int slot, s_w95_rect r){
    s_w95_wm *wm = &ctx->wm;
    s_w95_window_state *win = &wm->windows[slot];
    s_w95_rect hit = {0};
    int x = ctx->input.mx, y = ctx->input.my;
    int edges = 0;

    if(w95_contains(r, x, y) && !win->minimized && !win->maximized && (win->flags & W95_WINDOW_RESIZE)){
        if(x < (int64_t)r.x + 3){
            edges |= W95_EDGE_LEFT;
        }else if(x >= (int64_t)r.x + r.w - 3){
            edges |= W95_EDGE_RIGHT;
        }

        if(y < (int64_t)r.y + 3){
            edges |= W95_EDGE_TOP;
        }else if(y >= (int64_t)r.y + r.h - 3){
            edges |= W95_EDGE_BOTTOM;
        }
    }

    if(edges){
        hit = r;
    }else if(win->flags & (W95_WINDOW_MOVE | W95_WINDOW_MAXIMIZE | W95_WINDOW_MINIMIZE)){
        hit = w95_window_grip(ctx, win, r);
    }

    s_w95_id id = w95_id(ctx, "##frame-drag");
    s_w95_action action = w95_interact(ctx, id, hit, false);

    if(action.pressed){
        wm->drag_id = id;
        wm->drag_bounds = r;
        wm->drag_edges = edges;
        wm->drag_x = x;
        wm->drag_y = y;

        if(!edges && ctx->double_click){
            if(win->minimized){
                win->minimized = false;
            }else if(win->flags & W95_WINDOW_MAXIMIZE){
                win->maximized = !win->maximized;
            }

            wm->drag_id = 0;
        }
    }

    if((action.held || action.released) && wm->drag_id == id && !win->maximized && !win->minimized){
        int64_t dx = (int64_t)x - wm->drag_x, dy = (int64_t)y - wm->drag_y;
        bool overflow = w95_window_overflows(ctx, win);
        r = wm->drag_bounds;
        edges = wm->drag_edges;

        if(!edges && (win->flags & W95_WINDOW_MOVE)){
            r.x = w95_coord(r.x + dx);
            r.y = w95_coord(r.y + dy);
        }

        if(edges & (W95_EDGE_LEFT | W95_EDGE_RIGHT)){
            w95_window_resize_axis(&r.x, &r.w, dx, (edges & W95_EDGE_LEFT) != 0, win->min_w, win->max_w, wm->workspace.x, wm->workspace.w, overflow);
        }

        if(edges & (W95_EDGE_TOP | W95_EDGE_BOTTOM)){
            w95_window_resize_axis(&r.y, &r.h, dy, (edges & W95_EDGE_TOP) != 0, win->min_h, win->max_h, wm->workspace.y, wm->workspace.h, overflow);
        }

        win->bounds = r;
        win->bounds = w95_window_display(ctx, slot);
    }

    if(edges && (action.hovered || action.held)){
        bool horizontal = (edges & (W95_EDGE_LEFT | W95_EDGE_RIGHT)) != 0;
        bool vertical = (edges & (W95_EDGE_TOP | W95_EDGE_BOTTOM)) != 0;

        if(horizontal && vertical){
            ctx->cursor = edges == (W95_EDGE_LEFT | W95_EDGE_TOP) || edges == (W95_EDGE_RIGHT | W95_EDGE_BOTTOM) ? W95_CURSOR_SIZE_NWSE : W95_CURSOR_SIZE_NESW;
        }else{
            ctx->cursor = horizontal ? W95_CURSOR_SIZE_X : W95_CURSOR_SIZE_Y;
        }
    }
}

/*========================================================================*/

static void w95_window_icon(s_w95 *ctx, s_w95_rect r, int kind, bool pressed){
    int x = r.x + (r.w - 8) / 2 + (int)pressed;
    int y = r.y + (r.h - 8) / 2 + (int)pressed;
    s_w95_color ink = ctx->style.text;
    w95_fill(ctx, r, ctx->style.face);
    w95_bevel(ctx, r, pressed);

    if(kind == 0){
        for(int i = 0; i < 7; ++i){
            w95_fill(ctx, (s_w95_rect){x + i, y + i, 2, 1}, ink);
            w95_fill(ctx, (s_w95_rect){x + 6 - i, y + i, 2, 1}, ink);
        }
    }else if(kind == 1){
        w95_outline(ctx, (s_w95_rect){x, y, 9, 8}, ink);
        w95_fill(ctx, (s_w95_rect){x, y + 1, 9, 1}, ink);
    }else if(kind == 2){
        w95_fill(ctx, (s_w95_rect){x, y + 6, 7, 2}, ink);
    }else{
        w95_outline(ctx, (s_w95_rect){x + 2, y, 7, 6}, ink);
        w95_fill(ctx, (s_w95_rect){x, y + 2, 7, 6}, ctx->style.face);
        w95_outline(ctx, (s_w95_rect){x, y + 2, 7, 6}, ink);
        w95_fill(ctx, (s_w95_rect){x, y + 3, 7, 1}, ink);
    }
}

/*========================================================================*/

static bool w95_window_title(s_w95 *ctx, s_w95_window_state *win, s_w95_rect r, const char *title, bool *open){
    const unsigned masks[] = {W95_WINDOW_CLOSE, W95_WINDOW_MAXIMIZE, W95_WINDOW_MINIMIZE};
    const char *ids[] = {"##close", "##maximize", "##minimize"};
    bool active = ctx->wm.front == win->id;
    int right = r.x + r.w - 2;
    int size = w95_window_button_w(ctx);
    win->title_active = active;
    win->title_bg_start = ctx->vertex_count;
    w95_fill(ctx, r, active ? ctx->style.title : ctx->style.inactive_title);
    win->title_bg_end = ctx->vertex_count;
    win->title_text_start = win->title_text_end = ctx->vertex_count;

    for(int i = 0; i < 3; ++i){
        if(!(win->flags & masks[i])){
            continue;
        }

        right -= size;
        s_w95_rect button = {right, r.y + 2, size, w95_max(1, r.h - 4)};
        s_w95_action action = w95_interact(ctx, w95_id(ctx, ids[i]), button, false);
        bool restored = (i == 1 && win->maximized) || (i == 2 && win->minimized);
        w95_window_icon(ctx, button, restored ? 3 : i, action.held && action.hovered);

        if(action.clicked){
            if(i == 0 && open){
                *open = false;
                return false;
            }else if(i == 1){
                if(win->minimized){
                    win->minimized = false;
                    win->maximized = true;
                }else{
                    win->maximized = !win->maximized;
                }
            }else if(i == 2){
                win->minimized = !win->minimized;
            }
        }

        if(i == 0){
            --right;
        }
    }

    s_w95_rect icon = {r.x + 3, r.y + (r.h - 11) / 2, 12, 11};
    w95_fill(ctx, icon, ctx->style.light);
    w95_outline(ctx, icon, ctx->style.dark);
    w95_fill(ctx, (s_w95_rect){icon.x + 1, icon.y + 1, 10, 2}, ctx->style.title);
    w95_fill(ctx, (s_w95_rect){icon.x + 2, icon.y + 5, 7, 1}, ctx->style.shadow);
    w95_fill(ctx, (s_w95_rect){icon.x + 2, icon.y + 7, 5, 1}, ctx->style.shadow);

    if(w95_push_clip(ctx, (s_w95_rect){r.x + 17, r.y, w95_max(0, right - r.x - 18), r.h})){
        s_w95_color color = active ? ctx->style.title_text : ctx->style.inactive_text;
        int y = r.y + (r.h - W95_FONT_LINE) / 2;
        win->title_text_start = ctx->vertex_count;
        w95_text_n(ctx, r.x + 18, y, title, w95_visible(title), color);
        w95_text_n(ctx, r.x + 19, y, title, w95_visible(title), color);
        win->title_text_end = ctx->vertex_count;
        w95_pop_clip(ctx);
    }

    return true;
}

/*========================================================================*/

bool w95_begin_window(s_w95 *ctx, const char *title, s_w95_rect initial, bool *open, unsigned flags){
    s_w95_wm *wm = &ctx->wm;

    if(!title || (open && !*open) || wm->current >= 0){
        return false;
    }

    s_w95_id id = w95_window_id(title);
    int slot = w95_window_slot(ctx, id, true);

    if(slot < 0){
        ctx->error = "window capacity exceeded";
        return false;
    }

    s_w95_window_state *win = &wm->windows[slot];
    bool appearing = !win->initialized || win->seen + 1 != wm->frame;

    if(!win->caption){
        size_t length = w95_visible(title);
        win->caption_size = length + 1u;
        win->caption = w95_allocate(ctx, win->caption_size);

        if(win->caption){
            memcpy(win->caption, title, length);
            win->caption[length] = '\0';
        }
    }

    if(!win->initialized){
        if(!win->has_placement){
            win->bounds = initial;
        }

        win->initialized = true;

        if(!win->min_w){
            w95_window_limits(ctx, title, 96, ctx->style.title_h + 12, 0, 0);
        }
    }

    if(!open){
        flags &= ~(unsigned)W95_WINDOW_CLOSE;
    }

    if(flags & W95_WINDOW_MODAL){
        flags &= ~(unsigned)W95_WINDOW_MINIMIZE;
    }

    win->flags = flags;

    if((flags & W95_WINDOW_MODAL) && (appearing || !wm->modal)){
        if(wm->popup && wm->popup_parent != id){
            w95_popup_close(ctx);
        }

        win->return_focus = ctx->focus;
        win->return_owner = ctx->focus_owner;
        wm->modal = id;
        wm->hit = w95_contains(w95_window_display(ctx, slot), ctx->input.mx, ctx->input.my) ? id : 0;
        ctx->active = 0;
        ctx->focus = 0;
        ctx->focus_owner = id;
    }

    if(appearing && (!wm->modal || wm->modal == id)){
        w95_window_front(ctx, slot);
    }

    win->seen = wm->frame;
    wm->window_surface = w95_surface_save(ctx);
    int layer = 1 + slot + ((flags & W95_WINDOW_MODAL) ? W95_MAX_WINDOWS : 0);
    w95_surface_set(ctx, (s_w95_surface){id, wm->workspace, layer});

    win->title_bg_start = win->title_bg_end = 0;
    win->title_text_start = win->title_text_end = 0;

    if(!w95_push_id(ctx, title)){
        w95_surface_set(ctx, wm->window_surface);
        return false;
    }

    int border = (flags & W95_WINDOW_BORDER) ? 3 : 0;
    int title_h = (flags & W95_WINDOW_TITLE) ? ctx->style.title_h : 0;
    s_w95_rect r = w95_window_display(ctx, slot);
    w95_window_drag(ctx, slot, r);
    r = w95_window_display(ctx, slot);
    win->visible = w95_intersection(wm->workspace, r);

    if(ctx->style.window_shadows){
        //<----- draw the two exposed edges on the window's layer while the workspace clip is active.
        int dx = w95_min(3, r.w), dy = w95_min(3, r.h);
        const s_w95_color ink = W95_RGBA(0, 0, 0, 90);
        w95_fill(ctx, (s_w95_rect){w95_coord((int64_t)r.x + r.w), w95_coord((int64_t)r.y + dy), dx, r.h - dy}, ink);
        w95_fill(ctx, (s_w95_rect){w95_coord((int64_t)r.x + dx), w95_coord((int64_t)r.y + r.h), r.w, dy}, ink);
    }

    if(!win->visible.w || !win->visible.h){
        w95_pop_id(ctx);
        w95_surface_set(ctx, wm->window_surface);
        return false;
    }

    ctx->clip = win->visible;
    s_w95_rect inner = w95_inset(r, border);
    s_w95_rect bar = {inner.x, inner.y, inner.w, w95_min(inner.h, title_h)};
    w95_fill(ctx, r, ctx->style.face);

    if(border){
        w95_bevel(ctx, r, false);
    }

    if(title_h && !w95_window_title(ctx, win, bar, title, open)){
        win->seen = 0;
        w95_pop_id(ctx);
        w95_surface_set(ctx, wm->window_surface);
        return false;
    }

    if(win->minimized){
        w95_pop_id(ctx);
        w95_surface_set(ctx, wm->window_surface);
        return false;
    }

    int top = title_h ? bar.h + 1 : 0;
    s_w95_rect client = {inner.x, inner.y + top, inner.w, w95_max(0, inner.h - top)};
    int scroll = ctx->style.scrollbar;
    bool scroll_y = (flags & W95_WINDOW_SCROLL_Y) && win->content_h > client.h;
    bool scroll_x = (flags & W95_WINDOW_SCROLL_X) && win->content_w > client.w - (scroll_y ? scroll : 0);
    scroll_y = (flags & W95_WINDOW_SCROLL_Y) && win->content_h > client.h - (scroll_x ? scroll : 0);
    client.w = w95_max(0, client.w - (scroll_y ? scroll : 0));
    client.h = w95_max(0, client.h - (scroll_x ? scroll : 0));

    if(scroll_y){
        w95_scrollbar(ctx, "##vertical", (s_w95_rect){client.x + client.w, client.y, scroll, client.h}, true, &win->scroll_y, win->content_h, client.h);
    }else{
        win->scroll_y = 0;
    }

    if(scroll_x){
        w95_scrollbar(ctx, "##horizontal", (s_w95_rect){client.x, client.y + client.h, client.w, scroll}, false, &win->scroll_x, win->content_w, client.w);
    }else{
        win->scroll_x = 0;
    }

    win->client = client;
    ctx->clip = w95_intersection(ctx->clip, client);
    s_w95_rect content = {client.x - win->scroll_x, client.y - win->scroll_y, client.w + win->scroll_x, client.h + win->scroll_y};

    if(!w95_begin_container(ctx, "##client", content, ctx->style.padding)){
        w95_pop_id(ctx);
        w95_surface_set(ctx, wm->window_surface);
        return false;
    }

    ctx->layouts[ctx->layout_depth - 1].bounds.w = w95_max(0, client.w - 2 * ctx->style.padding);
    wm->content_w = 0;
    wm->content_h = 0;
    wm->current = slot;

    return true;
}

/*========================================================================*/

void w95_end_window(s_w95 *ctx){
    s_w95_wm *wm = &ctx->wm;

    if(wm->current < 0){
        ctx->error = "unbalanced window scope";
        return;
    }

    s_w95_window_state *win = &wm->windows[wm->current];
    s_w95_layout *layout = &ctx->layouts[ctx->layout_depth - 1];
    win->content_w = w95_max(wm->content_w, layout->extent_x - layout->bounds.x + 2 * ctx->style.padding);
    win->content_h = w95_max(wm->content_h, layout->extent_y - layout->bounds.y + 2 * ctx->style.padding);

    if(w95_wm_hit(ctx) && w95_contains(ctx->clip, ctx->input.mx, ctx->input.my)){
        int limit_x = w95_max(0, win->content_w - win->client.w);
        int limit_y = w95_max(0, win->content_h - win->client.h);
        int step = 3 * ctx->style.row_h;

        if((win->flags & W95_WINDOW_SCROLL_X) && limit_x){
            int64_t wheel = (int64_t)ctx->input.wheel_x + (ctx->input.shift ? ctx->input.wheel_y : 0);
            win->scroll_x = w95_clamp(w95_coord(win->scroll_x - wheel * step), 0, limit_x);
        }

        if((win->flags & W95_WINDOW_SCROLL_Y) && limit_y && !ctx->input.shift){
            win->scroll_y = w95_clamp(w95_coord(win->scroll_y - (int64_t)ctx->input.wheel_y * step), 0, limit_y);
        }
    }

    w95_end_container(ctx);
    w95_pop_id(ctx);
    w95_surface_set(ctx, wm->window_surface);
    wm->current = -1;
}

/*========================================================================*/

//<----- menu tree navigation and popup placement
static bool w95_menu_enabled(const s_w95_menu *item){
    return item->label && !(item->flags & (W95_MENU_DISABLED | W95_MENU_SEPARATOR));
}

/*========================================================================*/

static bool w95_menu_children(const s_w95_menu *item){
    return item->children && item->count > 0;
}

/*========================================================================*/

static int w95_menu_next(const s_w95_menu *items, int count, int current, int direction){
    if(!items || count <= 0){
        return -1;
    }

    for(int i = 0; i < count; ++i){
        current = current < 0 ? (direction > 0 ? 0 : count - 1) : (current + direction + count) % count;

        if(w95_menu_enabled(&items[current])){
            return current;
        }
    }

    return -1;
}

/*========================================================================*/

enum{
    W95_MENU_LITERAL = 1u << 3
};

/*========================================================================*/

static int w95_menu_letter(const s_w95_menu *item){
    const char *text = item->label;

    if(!text || (item->flags & W95_MENU_LITERAL)){
        return -1;
    }

    for(const char *p = text; *p; ++p){
        if(*p == '&'){
            ++p;

            if(*p >= 'A' && *p <= 'Z'){
                return W95_KEY_A + *p - 'A';
            }
            if(*p >= 'a' && *p <= 'z'){
                return W95_KEY_A + *p - 'a';
            }
            if(!*p){
                break;
            }
        }
    }

    return -1;
}

/*========================================================================*/

static int w95_menu_caption(s_w95 *ctx, const s_w95_menu *item, int x, int y, s_w95_color color, bool draw){
    const char *text = item->label;

    if(item->flags & W95_MENU_LITERAL){
        size_t bytes = w95_visible(text);

        if(draw){
            w95_text_n(ctx, x, y, text, bytes, color);
        }

        return w95_text_width_n(ctx, text, bytes);
    }

    int width = 0;
    const char *p = text ? text : "";

    while(*p){
        const char *mark = strchr(p, '&');
        size_t bytes = mark ? (size_t)(mark - p) : strlen(p);

        if(draw){
            w95_text_n(ctx, x + width, y, p, bytes, color);
        }

        width += w95_text_width_n(ctx, p, bytes);

        if(!mark || !mark[1]){
            break;
        }

        p = mark + 1;

        if(*p == '&'){
            if(draw){
                w95_text_n(ctx, x + width, y, p, 1, color);
            }

            width += w95_text_width_n(ctx, p++, 1);
        }else if(draw){
            w95_fill(ctx, (s_w95_rect){x + width, y + W95_FONT_LINE - 2, w95_max(1, w95_text_width_n(ctx, p, 1) - 1), 1}, color);
        }
    }

    return width;
}

/*========================================================================*/

static void w95_menu_select_top(s_w95 *ctx, s_w95_id id, int top, const s_w95_menu *items, bool keyboard){
    s_w95_wm *wm = &ctx->wm;

    if(!w95_popup_is_open(ctx, id)){
        w95_popup_open(ctx, id);
    }

    wm->menu = true;
    wm->menu_top = top;
    wm->menu_depth = 1;
    wm->menu_keyboard = keyboard;
    wm->menu_items[0] = keyboard ? w95_menu_next(items[top].children, items[top].count, -1, 1) : -1;
    wm->menu_first[0] = 0;
    wm->menu_hit = -1;
}

/*========================================================================*/

static bool w95_menu_expand(s_w95_wm *wm, int depth, const s_w95_menu *item, bool keyboard){
    if(depth + 1 >= W95_MENU_DEPTH || !w95_menu_children(item)){
        return false;
    }

    wm->menu_depth = depth + 2;
    wm->menu_items[depth + 1] = keyboard ? w95_menu_next(item->children, item->count, -1, 1) : -1;
    wm->menu_first[depth + 1] = 0;

    return true;
}

/*========================================================================*/

static int w95_menu_keys(s_w95 *ctx, s_w95_id id, const s_w95_menu *roots, int count){
    s_w95_wm *wm = &ctx->wm;
    const s_w95_menu *parent = &roots[wm->menu_top];
    int d = 0;

    while(d + 1 < wm->menu_depth){
        int index = wm->menu_items[d];

        if(index < 0 || index >= parent->count || !w95_menu_children(&parent->children[index])){
            wm->menu_depth = d + 1;
            break;
        }

        parent = &parent->children[index];
        ++d;
    }

    const s_w95_menu *items = parent->children;
    int n = parent->count;
    int *pick = &wm->menu_items[d];

    if(*pick >= n || (*pick >= 0 && !w95_menu_enabled(&items[*pick]))){
        *pick = -1;
    }

    if(ctx->input.key[W95_KEY_ESCAPE] && d > 0){
        --wm->menu_depth;
        ctx->input.key[W95_KEY_ESCAPE] = false;
        return 0;
    }

    bool commit = ctx->input.key[W95_KEY_ENTER] || ctx->input.key[W95_KEY_SPACE];

    if(!ctx->input.alt){
        for(int i = 0; i < n; ++i){
            int mnemonic = w95_menu_letter(&items[i]);

            if(mnemonic >= 0 && ctx->input.key[mnemonic] && w95_menu_enabled(&items[i])){
                *pick = i;
                commit = true;
                ctx->input.key[mnemonic] = false;
                break;
            }
        }
    }

    int direction = ctx->input.key[W95_KEY_DOWN] - ctx->input.key[W95_KEY_UP];

    if(direction){
        *pick = w95_menu_next(items, n, *pick, direction);
        wm->menu_keyboard = true;
    }

    if(ctx->input.key[W95_KEY_HOME] || ctx->input.key[W95_KEY_END]){
        *pick = w95_menu_next(items, n, -1, ctx->input.key[W95_KEY_HOME] ? 1 : -1);
        wm->menu_keyboard = true;
    }

    int lateral = ctx->input.key[W95_KEY_RIGHT] - ctx->input.key[W95_KEY_LEFT];

    if((commit || lateral > 0) && *pick >= 0 && w95_menu_children(&items[*pick])){
        w95_menu_expand(wm, d, &items[*pick], true);
        wm->menu_keyboard = true;
    }else if(commit && *pick >= 0){
        int command = items[*pick].command;
        ctx->input.key[W95_KEY_ENTER] = false;
        ctx->input.key[W95_KEY_SPACE] = false;
        w95_popup_close(ctx);
        return command;
    }else if(lateral < 0 && d > 0){
        --wm->menu_depth;
    }else if(lateral){
        int top = w95_menu_next(roots, count, wm->menu_top, lateral);

        if(top >= 0 && w95_menu_children(&roots[top])){
            w95_menu_select_top(ctx, id, top, roots, true);
        }
    }

    return 0;
}

/*========================================================================*/

static int w95_menu_item_h(s_w95 *ctx, const s_w95_menu *item){
    return (item->flags & W95_MENU_SEPARATOR) ? w95_max(5, ctx->style.spacing + 3) : ctx->style.row_h;
}

/*========================================================================*/

static void w95_menu_check(s_w95 *ctx, int x, int y, s_w95_color color){
    for(int i = 0; i < 3; ++i){
        w95_fill(ctx, (s_w95_rect){x + i, y + i, 1, 3}, color);
    }

    for(int i = 0; i < 5; ++i){
        w95_fill(ctx, (s_w95_rect){x + i + 3, y + 1 - i, 1, 3}, color);
    }
}

/*========================================================================*/

static void w95_menu_paint_row(s_w95 *ctx, s_w95_rect r, const s_w95_menu *item, bool selected){
    int mid = r.y + r.h / 2;

    if(item->flags & W95_MENU_SEPARATOR){
        w95_fill(ctx, (s_w95_rect){r.x + 2, mid - 1, r.w - 4, 1}, ctx->style.shadow);
        w95_fill(ctx, (s_w95_rect){r.x + 2, mid, r.w - 4, 1}, ctx->style.highlight);
        return;
    }

    if(selected){
        w95_fill(ctx, r, ctx->style.selection);
    }

    bool disabled = (item->flags & W95_MENU_DISABLED) != 0;
    s_w95_color fg = disabled ? ctx->style.disabled : selected ? ctx->style.selection_text : ctx->style.text;
    int x = r.x + ctx->style.icon_size + ctx->style.padding;
    int y = mid - W95_FONT_LINE / 2;

    if(disabled && !selected){
        w95_menu_caption(ctx, item, x + 1, y + 1, ctx->style.highlight, true);
    }

    w95_menu_caption(ctx, item, x, y, fg, true);

    if(item->shortcut){
        int shortcut_x = r.x + r.w - w95_text_width(ctx, item->shortcut) - ctx->style.icon_size;
        w95_text(ctx, shortcut_x, y, item->shortcut, fg);
    }

    if(item->flags & W95_MENU_CHECKED){
        w95_menu_check(ctx, r.x + 4, mid, fg);
    }

    if(w95_menu_children(item)){
        w95_arrow(ctx, (s_w95_rect){r.x + r.w - 13, r.y, 12, r.h}, 1, 0, fg);
    }
}

/*========================================================================*/

static int w95_menu_panels(s_w95 *ctx, const s_w95_menu *roots, s_w95_rect anchor){
    s_w95_wm *wm = &ctx->wm;
    const s_w95_menu *parent = &roots[wm->menu_top];
    bool pointer = ctx->input.mx != wm->menu_mouse_x || ctx->input.my != wm->menu_mouse_y || ctx->input.pressed[W95_MOUSE_LEFT] || ctx->input.released[W95_MOUSE_LEFT];
    s_w95_surface saved = w95_surface_save(ctx);
    int command = 0;
    wm->in_popup = true;
    wm->popup_seen = true;

    for(int d = 0; d < wm->menu_depth; ++d){
        const s_w95_menu *items = parent->children;
        int count = parent->count;
        int max_caption = 0, max_shortcut = 0, h = 4;

        if(!items || count <= 0){
            wm->menu_depth = d;
            break;
        }

        for(int i = 0; i < count; ++i){
            max_caption = w95_max(max_caption, w95_menu_caption(ctx, &items[i], 0, 0, 0, false));
            max_shortcut = w95_max(max_shortcut, items[i].shortcut ? w95_text_width(ctx, items[i].shortcut) : 0);
            h += w95_menu_item_h(ctx, &items[i]);
        }

        int width = max_caption + max_shortcut + 2 * ctx->style.icon_size + 3 * ctx->style.padding;
        s_w95_rect panel = w95_popup_place(wm->desktop, anchor, width, h, d != 0);
        wm->menu_rects[d] = panel;
        w95_surface_set(ctx, (s_w95_surface){wm->popup, panel, 3 * W95_MAX_WINDOWS + 2 + d});
        w95_fill(ctx, panel, ctx->style.face);
        w95_bevel(ctx, panel, false);
        int first = w95_clamp(wm->menu_first[d], 0, count - 1);
        int selected = wm->menu_items[d];
        bool hit = wm->menu_hit == d && w95_contains(panel, ctx->input.mx, ctx->input.my);

        if(hit && ctx->input.wheel_y && h > panel.h){
            first = w95_clamp(first - ctx->input.wheel_y, 0, count - 1);
            ctx->input.wheel_y = 0;
            wm->menu_keyboard = false;
        }

        if(wm->menu_keyboard && selected >= 0 && selected < count){
            first = w95_min(first, selected);
            int visible_h = 0;

            for(int i = first; i <= selected; ++i){
                visible_h += w95_menu_item_h(ctx, &items[i]);
            }

            while(first < selected && visible_h > panel.h - 4){
                visible_h -= w95_menu_item_h(ctx, &items[first++]);
            }
        }

        wm->menu_first[d] = first;
        int y = panel.y + 2;
        bool next = false;

        for(int i = first; i < count && y < panel.y + panel.h - 2; ++i){
            int row_h = w95_menu_item_h(ctx, &items[i]);
            s_w95_rect row = {panel.x + 2, y, w95_max(0, panel.w - 4), w95_min(row_h, panel.y + panel.h - 2 - y)};
            y += row_h;
            bool over = hit && w95_contains(row, ctx->input.mx, ctx->input.my);

            if(over && pointer && w95_menu_enabled(&items[i])){
                if(wm->menu_items[d] != i){
                    wm->menu_items[d] = i;
                    wm->menu_depth = d + 1;
                }

                wm->menu_keyboard = false;

                if(w95_menu_children(&items[i]) && wm->menu_depth == d + 1){
                    w95_menu_expand(wm, d, &items[i], false);
                }else if(ctx->input.released[W95_MOUSE_LEFT] && !w95_menu_children(&items[i])){
                    command = items[i].command;
                    w95_popup_close(ctx);
                }
            }

            bool picked = wm->menu_items[d] == i;
            w95_menu_paint_row(ctx, row, &items[i], picked);

            if(picked && w95_menu_children(&items[i])){
                anchor = row;
                parent = &items[i];
                next = true;
            }
        }

        if(!next || !wm->popup){
            break;
        }
    }

    wm->in_popup = false;
    w95_surface_set(ctx, saved);
    wm->menu_mouse_x = ctx->input.mx;
    wm->menu_mouse_y = ctx->input.my;

    return command;
}

/*========================================================================*/

int w95_menu_bar(s_w95 *ctx, s_w95_rect r, const s_w95_menu *items, int count){
    if(!items || count <= 0){
        return 0;
    }

    s_w95_wm *wm = &ctx->wm;
    s_w95_id id = w95_id(ctx, "##menu-bar");
    bool opened = w95_popup_is_open(ctx, id);
    bool eligible = !ctx->disabled && (!wm->modal || wm->modal == ctx->owner) && (!wm->popup || opened);
    bool keys = eligible && (ctx->owner == 0 || opened || w95_wm_keys(ctx));
    bool hit = eligible && !ctx->active && !wm->discard_mouse && (opened || w95_wm_hit(ctx)) && w95_contains(ctx->clip, ctx->input.mx, ctx->input.my);
    int x = r.x + 2;
    int command = 0;
    s_w95_rect anchor = {0};
    w95_fill(ctx, r, ctx->style.face);

    if(opened && (!eligible || wm->menu_top < 0 || wm->menu_top >= count || !w95_menu_enabled(&items[wm->menu_top]) || !w95_menu_children(&items[wm->menu_top]))){
        w95_popup_close(ctx);
        opened = false;
    }

    if(keys && ctx->input.key[W95_KEY_ALT]){
        wm->alt_pending = true;
    }

    if(wm->alt_pending){
        for(int k = 0; k < W95_KEY_COUNT; ++k){
            if(k != W95_KEY_ALT && ctx->input.key[k]){
                wm->alt_pending = false;
                break;
            }
        }
    }

    bool alt_tap = wm->alt_pending && !ctx->input.alt && !ctx->input.key_down[W95_KEY_ALT];

    if(keys && (ctx->input.alt || alt_tap)){
        int pick = -1;

        for(int i = 0; i < count; ++i){
            int key = w95_menu_letter(&items[i]);

            if(key >= 0 && w95_menu_enabled(&items[i]) && ctx->input.key[key]){
                pick = i;
                ctx->input.key[key] = false;
                break;
            }
        }

        if(pick < 0 && alt_tap){
            wm->alt_pending = false;

            if(opened){
                w95_popup_close(ctx);
            }else{
                pick = w95_menu_next(items, count, -1, 1);
            }
        }

        if(pick >= 0 && w95_menu_children(&items[pick])){
            w95_menu_select_top(ctx, id, pick, items, true);
        }
    }

    if(w95_popup_is_open(ctx, id) && keys){
        command = w95_menu_keys(ctx, id, items, count);
    }

    for(int i = 0; i < count; ++i){
        int width = w95_menu_caption(ctx, &items[i], 0, 0, 0, false) + 2 * ctx->style.padding + 2;
        s_w95_rect button = {x, r.y + 1, width, w95_max(0, r.h - 2)};
        bool over = hit && w95_contains(r, ctx->input.mx, ctx->input.my) && w95_contains(button, ctx->input.mx, ctx->input.my);
        bool moved = ctx->input.mx != wm->menu_mouse_x || ctx->input.my != wm->menu_mouse_y;
        bool select = ctx->input.pressed[W95_MOUSE_LEFT] || (w95_popup_is_open(ctx, id) && wm->menu_top != i && moved);

        if(over && w95_menu_enabled(&items[i]) && select){
            if(ctx->input.pressed[W95_MOUSE_LEFT] && w95_popup_is_open(ctx, id) && wm->menu_top == i){
                w95_popup_close(ctx);
                wm->discard_mouse = true;
            }else if(w95_menu_children(&items[i])){
                w95_menu_select_top(ctx, id, i, items, false);
            }else if(ctx->input.pressed[W95_MOUSE_LEFT]){
                command = items[i].command;
                w95_popup_close(ctx);
            }
        }

        bool selected = w95_popup_is_open(ctx, id) && wm->menu_top == i;

        if(selected){
            anchor = button;
            w95_bevel(ctx, button, true);
        }

        int y = button.y + (button.h - W95_FONT_LINE) / 2 + (int)selected;
        int text_x = x + ctx->style.padding + (int)selected;
        bool disabled = (items[i].flags & W95_MENU_DISABLED) != 0;

        if(disabled){
            w95_menu_caption(ctx, &items[i], text_x + 1, y + 1, ctx->style.highlight, true);
        }

        w95_menu_caption(ctx, &items[i], text_x, y, disabled ? ctx->style.disabled : ctx->style.text, true);
        x += width;
    }

    if(w95_popup_is_open(ctx, id)){
        wm->menu_bar = w95_intersection(ctx->clip, r);
        command = w95_menu_panels(ctx, items, anchor);
    }

    return command;
}

/*========================================================================*/

int w95_context_menu(s_w95 *ctx, const char *label, s_w95_rect target, const s_w95_menu *entries, int count){
    if(!ctx || !label || ctx->wm.in_popup){
        return 0;
    }

    s_w95_wm *wm = &ctx->wm;
    s_w95_id id = w95_id(ctx, label);
    bool opened = w95_popup_is_open(ctx, id);

    if(!entries || count <= 0 || ctx->disabled){
        if(opened){
            w95_popup_close(ctx);
        }

        return 0;
    }

    s_w95_menu root = {.children = entries, .count = count};
    s_w95_rect visible = w95_intersection(target, ctx->clip);

    if(!opened && ctx->input.pressed[W95_MOUSE_RIGHT] && !ctx->active && w95_wm_hit(ctx) && w95_contains(visible, ctx->input.mx, ctx->input.my)){
        w95_menu_select_top(ctx, id, 0, &root, false);
        wm->context_menu = true;
        wm->menu_bar = (s_w95_rect){0};
        wm->popup_anchor = (s_w95_rect){ctx->input.mx, ctx->input.my, 1, 1};
    }

    if(!w95_popup_is_open(ctx, id) || ctx->owner != wm->popup_parent){
        return 0;
    }

    int command = w95_menu_keys(ctx, id, &root, 1);

    if(w95_popup_is_open(ctx, id)){
        command = w95_menu_panels(ctx, &root, wm->popup_anchor);
    }

    return command;
}

/*========================================================================*/

static int w95_label_height(s_w95 *ctx, const char *text, size_t n, int width, bool wrap);

/*========================================================================*/

static e_w95_dialog_result w95_dialog_box(s_w95 *ctx, const char *title, const char *message, bool *open, bool confirm){
    if(!ctx || !title || !open || !*open){
        return W95_DIALOG_NONE;
    }

    const char *text = message ? message : "";
    int slot = w95_window_slot(ctx, w95_window_id(title), false);
    bool initialized = slot >= 0 && ctx->wm.windows[slot].initialized;
    bool appearing = !initialized || ctx->wm.windows[slot].seen + 1 != ctx->wm.frame;
    s_w95_rect initial = {0};

    if(!initialized){
        s_w95_rect area = ctx->wm.workspace;
        int width = w95_min(area.w, w95_clamp(w95_coord((int64_t)w95_text_width(ctx, text) + 52), 248, 460));
        int inner = w95_max(1, width - 6 - 2 * ctx->style.padding);
        int text_h = w95_label_height(ctx, text, strlen(text), inner, true);
        int height = w95_min(area.h, w95_coord((int64_t)text_h + ctx->style.title_h + ctx->style.control_h + 2 * ctx->style.padding + ctx->style.spacing + 12));
        initial = (s_w95_rect){area.x + (area.w - width) / 2, area.y + (area.h - height) / 2, width, height};
    }

    unsigned flags = W95_WINDOW_MODAL | W95_WINDOW_TITLE | W95_WINDOW_BORDER | W95_WINDOW_MOVE | W95_WINDOW_CLOSE | W95_WINDOW_SCROLL_Y;
    e_w95_dialog_result result = W95_DIALOG_NONE;

    if(w95_begin_window(ctx, title, initial, open, flags)){
        s_w95_rect room = w95_available(ctx);
        w95_label_ex(ctx, text, W95_LEFT, ctx->style.text, 0, true);
        int y = w95_max(w95_available(ctx).y - room.y, room.h - ctx->style.control_h - 2);
        int gap = w95_min(ctx->style.spacing, room.w / 6);
        int button_w = confirm ? w95_min(75, (room.w - 2 * gap) / 3) : 75;
        int row_w = confirm ? 3 * button_w + 2 * gap : button_w;
        s_w95_rect button = {w95_max(0, (room.w - row_w) / 2), y, button_w, ctx->style.control_h};
        w95_next_rect(ctx, button);
        bool yes = w95_button_ex(ctx, confirm ? "Yes" : "OK", W95_BUTTON_DEFAULT);
        bool no = false, cancel = false;

        if(confirm){
            button.x += button_w + gap;
            w95_next_rect(ctx, button);
            no = w95_button(ctx, "No");
            button.x += button_w + gap;
            w95_next_rect(ctx, button);
            cancel = w95_button(ctx, "Cancel");
        }

        if(!appearing && w95_wm_keys(ctx)){
            if(ctx->input.key[W95_KEY_ESCAPE] || cancel){
                result = W95_DIALOG_CANCEL;
            }else if(no){
                result = W95_DIALOG_NO;
            }else if(yes || ctx->input.key[W95_KEY_ENTER]){
                result = W95_DIALOG_YES;
            }
        }

        if(result != W95_DIALOG_NONE){
            ctx->input.key[W95_KEY_ESCAPE] = false;
            ctx->input.key[W95_KEY_ENTER] = false;
            ctx->input.key[W95_KEY_SPACE] = false;
            *open = false;
            ctx->wm.windows[ctx->wm.current].seen = 0;
        }

        w95_end_window(ctx);
    }

    if(!*open && result == W95_DIALOG_NONE){
        result = W95_DIALOG_CANCEL;
    }

    return result;
}

/*========================================================================*/

bool w95_message_box(s_w95 *ctx, const char *title, const char *message, bool *open){
    return w95_dialog_box(ctx, title, message, open, false) != W95_DIALOG_NONE;
}

/*========================================================================*/

e_w95_dialog_result w95_confirm_box(s_w95 *ctx, const char *title, const char *message, bool *open){
    return w95_dialog_box(ctx, title, message, open, true);
}
#include <errno.h>

/*========================================================================*/

//<----- shared widget geometry and text layout
static size_t w95_widget_next(const char *s, size_t n, size_t pos){
    if(pos >= n){
        return n;
    }

    uint32_t cp = 0;
    size_t consumed = w95_decode(s + pos, n - pos, &cp);

    return pos + (consumed ? consumed : 1);
}

/*========================================================================*/

static size_t w95_widget_prev(const char *s, size_t pos){
    if(pos){
        --pos;

        while(pos && ((unsigned char)s[pos] & 0xc0u) == 0x80u){
            --pos;
        }
    }

    return pos;
}

/*========================================================================*/

static void w95_widget_run(s_w95 *ctx, s_w95_rect r, const char *text, size_t n, e_w95_align align, s_w95_color color, bool disabled){
    if(!text || !n || !w95_push_clip(ctx, r)){
        return;
    }

    int width = align == W95_LEFT ? 0 : w95_text_width_n(ctx, text, n);
    int x = r.x;
    int y = r.y + (r.h - W95_FONT_LINE) / 2;

    if(align == W95_CENTER){
        x += (r.w - width) / 2;
    }else if(align == W95_RIGHT){
        x += r.w - width;
    }

    if(disabled){
        w95_text_n(ctx, x + 1, y + 1, text, n, ctx->style.highlight);
        color = ctx->style.disabled;
    }

    w95_text_n(ctx, x, y, text, n, color);
    w95_pop_clip(ctx);
}

/*========================================================================*/

static void w95_widget_caption(s_w95 *ctx, s_w95_rect r, const char *label, e_w95_align align, bool disabled){
    w95_widget_run(ctx, r, label, w95_visible(label), align, ctx->style.text, disabled);
}

/*========================================================================*/

static size_t w95_label_line(s_w95 *ctx, const char *s, size_t n, int limit, bool wrap, size_t *next){
    if(!wrap){
        const char *end = memchr(s, '\n', n);
        size_t count = end ? (size_t)(end - s) : n;
        *next = count + (end != NULL);
        return count;
    }

    size_t i = 0, word_end = 0;
    int width = 0;

    while(i < n && s[i] != '\n'){
        size_t j = w95_widget_next(s, n, i);
        int glyph = w95_text_width_n(ctx, s + i, j - i);

        if(i && glyph > limit - width){
            if(word_end){
                size_t start = word_end;

                while(start < n && s[start] == ' '){
                    ++start;
                }

                *next = start;
                return word_end;
            }

            *next = i;
            return i;
        }

        if(s[i] == ' ' && i && s[i - 1] != ' '){
            word_end = i;
        }

        width += glyph;
        i = j;
    }

    *next = i + (i < n);
    return i;
}

/*========================================================================*/

static int w95_label_height(s_w95 *ctx, const char *text, size_t n, int width, bool wrap){
    size_t pos = 0, consumed = 0;
    int lines = 1, line_h = W95_FONT_LINE + 1;

    while(pos < n){
        w95_label_line(ctx, text + pos, n - pos, width, wrap, &consumed);
        pos += consumed;

        if(pos < n || (n && text[n - 1] == '\n')){
            if(lines < INT_MAX / line_h){
                ++lines;
            }
        }
    }

    return lines * line_h;
}

/*========================================================================*/

void w95_label_ex(s_w95 *ctx, const char *text, e_w95_align align, s_w95_color foreground, s_w95_color background, bool wrap){
    if(!ctx || !text){
        return;
    }

    size_t n = strlen(text), pos = 0, consumed = 0;
    int line_h = W95_FONT_LINE + 1;
    const s_w95_layout *layout = &ctx->layouts[ctx->layout_depth - 1];
    int width = layout->has_next ? layout->next.w : layout->sized && layout->width > 0 ? layout->width : w95_available(ctx).w;

    int height = w95_label_height(ctx, text, n, width, wrap);
    s_w95_rect r = w95_place(ctx, 0, height);

    if(background & 255u){
        w95_fill(ctx, r, background);
    }
    if(!w95_push_clip(ctx, r)){
        return;
    }

    int y = r.y + (height == line_h ? (r.h - line_h) / 2 : 0);

    while(pos < n && y < r.y + r.h){
        size_t bytes = w95_label_line(ctx, text + pos, n - pos, r.w, wrap, &consumed);
        w95_widget_run(ctx, (s_w95_rect){r.x, y, r.w, line_h}, text + pos, bytes, align, foreground, ctx->disabled);
        pos += consumed;
        y += line_h;
    }

    w95_pop_clip(ctx);
}

/*========================================================================*/

void w95_label(s_w95 *ctx, const char *text){
    if(ctx){
        s_w95_color color = ctx->layouts[ctx->layout_depth - 1].selected_cell ? ctx->style.selection_text : ctx->style.text;
        w95_label_ex(ctx, text, W95_LEFT, color, 0u, false);
    }
}

/*========================================================================*/

void w95_value_label(s_w95 *ctx, const char *text, e_w95_align align, s_w95_color foreground, int max_scale){
    if(!ctx || !text){
        return;
    }

    max_scale = w95_clamp(max_scale, 1, 16);
    s_w95_rect r = w95_place(ctx, 0, W95_FONT_LINE * max_scale);
    size_t bytes = strcspn(text, "\r\n");

    if(!bytes || r.w <= 0 || r.h <= 0 || !w95_push_clip(ctx, r)){
        return;
    }

    int width = w95_text_width_n(ctx, text, bytes);
    int scale = w95_clamp((r.w - 1) / w95_max(1, width), 1, max_scale);
    scale = w95_min(scale, w95_max(1, r.h / W95_FONT_LINE));
    int spare = w95_coord((int64_t)r.w - (int64_t)width * scale - 1);
    int x = r.x;
    int y = w95_coord((int64_t)r.y + (r.h - W95_FONT_LINE * scale) / 2);

    if(align == W95_CENTER){
        x = w95_coord((int64_t)x + spare / 2);
    }else if(align == W95_RIGHT){
        x = w95_coord((int64_t)x + spare);
    }

    int shadow_x = w95_coord((int64_t)x + 1);

    if(ctx->disabled){
        w95_run_text(ctx, shadow_x, w95_coord((int64_t)y + 1), text, bytes, ctx->style.highlight, scale);
        foreground = ctx->style.disabled;
    }

    w95_run_text(ctx, x, y, text, bytes, foreground, scale);
    w95_run_text(ctx, shadow_x, y, text, bytes, foreground, scale);
    w95_pop_clip(ctx);
}

/*========================================================================*/

static void w95_widget_image(s_w95 *ctx, s_w95_rect r, s_w95_image image, const char *label, size_t n, e_w95_align align, s_w95_color fg, bool disabled){
    if(!w95_push_clip(ctx, r)){
        return;
    }

    int text_w = n ? w95_text_width_n(ctx, label, n) : 0;
    int gap = n ? ctx->style.spacing : 0;
    int iw = w95_max(0, image.width), ih = w95_max(0, image.height);
    int max_w = r.w;

    if(iw > max_w && iw > 0){
        int fit = max_w > 0 ? max_w : 0;
        ih = (int)((int64_t)ih * fit / iw);
        iw = fit;
    }

    if(ih > r.h && ih > 0){
        iw = (int)((int64_t)iw * r.h / ih);
        ih = r.h;
    }

    int extra = w95_max(0, r.w - iw - text_w - gap);
    int x = r.x + (align == W95_RIGHT ? extra : align == W95_CENTER ? extra / 2 : 0);

    if(image.texture && iw > 0 && ih > 0){
        w95_picture(ctx, (s_w95_rect){x, r.y + (r.h - ih) / 2, iw, ih}, image.texture, image.u0, image.v0, image.u1, image.v1, 0xffffffffu);
    }

    x += iw + gap;
    w95_widget_run(ctx, (s_w95_rect){x, r.y, w95_min(text_w, w95_max(0, r.x + r.w - x)), r.h}, label, n, W95_LEFT, fg, disabled);
    w95_pop_clip(ctx);
}

/*========================================================================*/

void w95_image_label(s_w95 *ctx, s_w95_image image, const char *text, e_w95_align align, s_w95_color background){
    if(!ctx){
        return;
    }

    int height = image.height > W95_FONT_LINE ? image.height : W95_FONT_LINE;
    s_w95_rect r = w95_place(ctx, 0, height);

    if(background & 255u){
        w95_fill(ctx, r, background);
    }

    w95_widget_image(ctx, r, image, text, text ? strlen(text) : 0, align, ctx->layouts[ctx->layout_depth - 1].selected_cell ? ctx->style.selection_text : ctx->style.text, ctx->disabled);
}

/*========================================================================*/

//<----- push buttons and choices
static bool w95_widget_button(s_w95 *ctx, const char *label, e_w95_button_kind kind, bool latched, const s_w95_image *image){
    if(!ctx || !label){
        return false;
    }

    size_t n = w95_visible(label);
    int width = w95_text_width_n(ctx, label, n) + 2 * ctx->style.padding + 6;
    int height = ctx->style.control_h;

    if(image){
        width += image->width + (n ? ctx->style.spacing : 0);
        height = height > image->height + 6 ? height : image->height + 6;
    }

    s_w95_rect r = w95_place(ctx, width, height);
    s_w95_action a = w95_interact(ctx, w95_id(ctx, label), r, true);
    bool down = latched || (a.held && a.hovered);

    if(kind == W95_BUTTON_DEFAULT){
        w95_outline(ctx, r, ctx->style.dark);
        r = w95_inset(r, 1);
    }

    if(kind != W95_BUTTON_TEXT || down){
        w95_fill(ctx, r, ctx->style.face);
        w95_bevel(ctx, r, down);
    }

    if(a.focused){
        w95_focus_ring(ctx, w95_inset(r, 3));
    }

    r = w95_inset(r, 3);
    r.x += down;
    r.y += down;

    if(image){
        w95_widget_image(ctx, r, *image, label, n, W95_CENTER, ctx->style.text, a.disabled);
    }else{
        w95_widget_caption(ctx, r, label, W95_CENTER, a.disabled);
    }

    return a.clicked;
}

/*========================================================================*/

bool w95_button(s_w95 *ctx, const char *label){
    return w95_widget_button(ctx, label, W95_BUTTON_NORMAL, false, NULL);
}

/*========================================================================*/

bool w95_button_ex(s_w95 *ctx, const char *label, e_w95_button_kind kind){
    return w95_widget_button(ctx, label, kind, false, NULL);
}

/*========================================================================*/

bool w95_image_button(s_w95 *ctx, const char *label, s_w95_image image){
    return w95_widget_button(ctx, label, W95_BUTTON_NORMAL, false, &image);
}

/*========================================================================*/

bool w95_toggle(s_w95 *ctx, const char *label, bool *value){
    if(value && w95_widget_button(ctx, label, W95_BUTTON_NORMAL, *value, NULL)){
        *value = !*value;
        return true;
    }

    return false;
}

/*========================================================================*/

static void w95_widget_round_well(s_w95 *ctx, s_w95_rect r, s_w95_color lens){
    int d = r.w;
    int half = d / 2;
    int64_t radius = (int64_t)d * d;

    for(int y = 0; y < d; ++y){
        int dy = 2 * y + 1 - d, start = 0;

        while(start < half && (int64_t)(2 * start + 1 - d) * (2 * start + 1 - d) + (int64_t)dy * dy > radius){
            ++start;
        }

        int span = d - 2 * start;
        s_w95_color edge = y < half ? ctx->style.shadow : ctx->style.light;
        w95_fill(ctx, (s_w95_rect){r.x + start, r.y + y, span, 1}, edge);

        if(y > 1 && y + 2 < d && span > 4){
            w95_fill(ctx, (s_w95_rect){r.x + start + 2, r.y + y, span - 4, 1}, lens);
        }
    }
}

/*========================================================================*/

static void w95_widget_radio_mark(s_w95 *ctx, s_w95_rect r, bool selected, bool disabled){
    int half = r.w / 2;
    w95_widget_round_well(ctx, r, disabled ? ctx->style.face : ctx->style.field);

    if(selected){
        s_w95_color ink = disabled ? ctx->style.shadow : ctx->style.text;
        w95_fill(ctx, (s_w95_rect){r.x + half - 1, r.y + half - 2, 3, 5}, ink);
        w95_fill(ctx, (s_w95_rect){r.x + half - 2, r.y + half - 1, 5, 3}, ink);
    }
}

/*========================================================================*/

static bool w95_widget_choice(s_w95 *ctx, const char *label, int value, bool radio){
    if(!ctx || !label){
        return false;
    }

    int d = ctx->style.check_size;
    int tw = w95_text_width_n(ctx, label, w95_visible(label));
    int h = ctx->style.control_h;
    s_w95_rect r = w95_place(ctx, tw + d + ctx->style.spacing + 3, h);
    s_w95_action a = w95_interact(ctx, w95_id(ctx, label), r, true);
    s_w95_rect mark = {r.x, r.y + (r.h - d) / 2, d, d};
    s_w95_color ink = a.disabled ? ctx->style.shadow : ctx->style.text;

    if(radio){
        w95_widget_radio_mark(ctx, mark, value != 0, a.disabled);
    }else{
        w95_fill(ctx, mark, a.disabled || a.held ? ctx->style.face : ctx->style.field);
        w95_bevel(ctx, mark, true);

        if(value == 2){
            w95_fill(ctx, w95_inset(mark, 3), ctx->style.shadow);
        }else if(value){
            int x = mark.x + (d - 7) / 2, y = mark.y + (d - 8) / 2;

            for(int i = 0; i < 7; ++i){
                int dy = i < 3 ? i + 2 : 6 - i;
                w95_fill(ctx, (s_w95_rect){x + i, y + dy, 1, 3}, ink);
            }
        }
    }

    r.x += d + ctx->style.spacing;
    r.w -= d + ctx->style.spacing;
    w95_widget_caption(ctx, r, label, W95_LEFT, a.disabled);

    if(a.focused){
        s_w95_rect focus = {r.x - 1, r.y + (r.h - W95_FONT_LINE) / 2 - 1, tw + 3, W95_FONT_LINE + 3};
        w95_focus_ring(ctx, focus);
    }

    return a.clicked;
}

/*========================================================================*/

bool w95_checkbox(s_w95 *ctx, const char *label, bool *value){
    if(value && w95_widget_choice(ctx, label, *value, false)){
        *value = !*value;
        return true;
    }

    return false;
}

/*========================================================================*/

bool w95_check3(s_w95 *ctx, const char *label, int *value){
    if(value && w95_widget_choice(ctx, label, *value, false)){
        *value = (*value >= 0 && *value < 2) ? *value + 1 : 0;
        return true;
    }

    return false;
}

/*========================================================================*/

bool w95_radio(s_w95 *ctx, const char *label, int *value, int choice){
    if(value && w95_widget_choice(ctx, label, *value == choice, true) && *value != choice){
        *value = choice;
        return true;
    }

    return false;
}

/*========================================================================*/

void w95_separator(s_w95 *ctx){
    s_w95_rect r = w95_place(ctx, 0, 2);
    int y = r.y + r.h / 2 - 1;
    w95_fill(ctx, (s_w95_rect){r.x, y, r.w, 1}, ctx->style.shadow);
    w95_fill(ctx, (s_w95_rect){r.x, y + 1, r.w, 1}, ctx->style.light);
}

/*========================================================================*/

void w95_progress(s_w95 *ctx, float fraction){
    s_w95_rect r = w95_place(ctx, 0, ctx->style.control_h - 4);
    w95_fill(ctx, r, ctx->style.face);
    w95_bevel(ctx, r, true);
    r = w95_inset(r, 3);
    int extent = fraction >= 1.0f ? r.w : fraction > 0.0f ? (int)(r.w * fraction) : 0;
    int chunk = w95_max(3, 2 * r.h / 3);

    for(int x = 0; x < extent; x += chunk + 2){
        w95_fill(ctx, (s_w95_rect){r.x + x, r.y, w95_min(chunk, extent - x), r.h}, ctx->style.selection);
    }
}

/*========================================================================*/

void w95_status_light(s_w95 *ctx, const char *label, e_w95_light color, bool lit){
    if(!ctx){
        return;
    }

    const char *caption = label ? label : "";
    int gap = *caption ? ctx->style.spacing : 0;
    int width = ctx->style.check_size + gap + w95_text_width_n(ctx, caption, w95_visible(caption));
    s_w95_rect r = w95_place(ctx, width, ctx->style.control_h);
    int d = w95_min(ctx->style.check_size, w95_min(r.w, r.h));
    s_w95_rect lamp = {r.x, r.y + (r.h - d) / 2, d, d};
    s_w95_color lens = ctx->style.shadow;

    if(lit){
        static const s_w95_color colors[] = {
            [W95_LIGHT_RED] = 0xe43935ffu,    [W95_LIGHT_ORANGE] = 0xff8c20ffu,
            [W95_LIGHT_YELLOW] = 0xffda28ffu, [W95_LIGHT_GREEN] = 0x21ce48ffu,
            [W95_LIGHT_BLUE] = 0x307bffffu,   [W95_LIGHT_INDIGO] = 0x5538b5ffu,
            [W95_LIGHT_VIOLET] = 0xb852ebffu
        };
        lens = colors[(unsigned)color < sizeof(colors) / sizeof(colors[0]) ? (unsigned)color : W95_LIGHT_GREEN];
    }

    w95_widget_round_well(ctx, lamp, lens);

    if(lit && d >= 8){
        w95_fill(ctx, (s_w95_rect){lamp.x + d / 3, lamp.y + d / 3, 2, 1}, 0xffffffffu);
    }

    r.x += d + gap;
    r.w -= d + gap;
    w95_widget_caption(ctx, r, caption, W95_LEFT, ctx->disabled);
}

/*========================================================================*/

void w95_status(s_w95 *ctx, const char *text){
    s_w95_rect r = w95_place(ctx, 0, ctx->style.control_h);
    w95_fill(ctx, r, ctx->style.face);
    w95_outline(ctx, r, ctx->style.light);
    w95_fill(ctx, (s_w95_rect){r.x, r.y, r.w, 1}, ctx->style.shadow);
    w95_fill(ctx, (s_w95_rect){r.x, r.y, 1, r.h}, ctx->style.shadow);
    w95_widget_run(ctx, w95_inset(r, 3), text, text ? strlen(text) : 0, W95_LEFT, ctx->style.text, false);
}

/*========================================================================*/

void w95_tooltip(s_w95 *ctx, const char *text){
    if(!text || !ctx->last_hovered || ctx->input.time - ctx->hover_since < 0.5 || ctx->input.down[W95_MOUSE_LEFT]){
        return;
    }

    int w = w95_min(ctx->width, w95_text_width(ctx, text) + 2 * ctx->style.padding);
    int h = W95_FONT_LINE + ctx->style.padding;
    int x = w95_clamp(ctx->input.mx + 10, 0, ctx->width - w);
    int y = ctx->input.my + 17;

    if(y + h > ctx->height){
        y = w95_max(0, ctx->input.my - h - 2);
    }

    s_w95_rect r = {x, y, w, h};
    w95_overlay_begin(ctx, r);
    w95_fill(ctx, r, ctx->style.tip);
    w95_outline(ctx, r, ctx->style.dark);
    w95_widget_run(ctx, r, text, strlen(text), W95_CENTER, ctx->style.text, false);
    w95_overlay_end(ctx);
}

/*========================================================================*/

bool w95_slider(s_w95 *ctx, const char *label, float *value, float minimum, float maximum){
    if(!value || !(maximum > minimum)){
        return false;
    }

    s_w95_rect r = w95_place(ctx, 0, ctx->style.control_h);
    s_w95_action a = w95_interact(ctx, w95_id(ctx, label), r, true);
    int thumb = w95_min(r.w, w95_max(6, ctx->style.check_size - 2));
    int span = w95_max(1, r.w - thumb);
    double range = (double)maximum - minimum;
    double pos = ((double)*value - minimum) / range;
    float old = *value;

    if(!(pos >= 0)){
        pos = 0;
    }else if(pos > 1){
        pos = 1;
    }

    if(a.pressed || a.held){
        pos = (double)w95_clamp(ctx->input.mx - r.x - thumb / 2, 0, span) / span;
    }else if(a.focused && !a.disabled){
        if(ctx->input.key[W95_KEY_LEFT] || ctx->input.key[W95_KEY_DOWN]){
            pos -= 0.01;
        }else if(ctx->input.key[W95_KEY_RIGHT] || ctx->input.key[W95_KEY_UP]){
            pos += 0.01;
        }else if(ctx->input.key[W95_KEY_HOME]){
            pos = 0;
        }else if(ctx->input.key[W95_KEY_END]){
            pos = 1;
        }
    }

    pos = pos < 0 ? 0 : pos > 1 ? 1 : pos;
    *value = (float)(minimum + range * pos);
    s_w95_rect track = {r.x + thumb / 2, r.y + r.h / 2 - 2, span, 4};
    s_w95_rect knob = {r.x + (int)(pos * span + 0.5), r.y + 2, thumb, w95_max(0, r.h - 4)};
    w95_bevel(ctx, track, true);
    w95_fill(ctx, knob, ctx->style.face);
    w95_bevel(ctx, knob, false);

    if(a.focused){
        w95_focus_ring(ctx, r);
    }

    return old != *value;
}

/*========================================================================*/

bool w95_range_slider(s_w95 *ctx, const char *label, float *low, float *high, float minimum, float maximum){
    if(!ctx || !label || !low || !high || low == high || !isfinite(minimum) || !isfinite(maximum) || !(minimum < maximum)){
        return false;
    }
    if(!w95_push_id(ctx, label)){
        return false;
    }

    s_w95_rect r = w95_place(ctx, 0, ctx->style.control_h);
    int thumb = w95_min(r.w, w95_max(6, ctx->style.check_size - 2));
    int span = r.w - thumb;
    double range = (double)maximum - minimum;
    float a = fminf(maximum, fmaxf(minimum, *low));
    float b = fmaxf(minimum, fminf(maximum, *high));
    float values[2] = {fminf(a, b), fmaxf(a, b)};
    int offsets[2];

    for(int i = 0; i < 2; ++i){
        offsets[i] = (int)(((double)values[i] - minimum) / range * span + 0.5);
    }

    //<----- partition the track at the midpoint so clicks choose the nearer thumb, even when they overlap.
    int split = thumb / 2 + offsets[0] + (offsets[1] - offsets[0]) / 2;
    s_w95_rect zones[] = {{r.x, r.y, split, r.h}, {w95_coord((int64_t)r.x + split), r.y, r.w - split, r.h}};
    int focused = -1;

    for(int i = 0; i < 2; ++i){
        s_w95_action action = w95_interact(ctx, w95_id(ctx, i ? "upper" : "lower"), zones[i], true);
        double next = values[i];

        if((action.pressed || action.held || action.released) && span > 0){
            double pos = fmax(0.0, fmin(1.0, ((double)ctx->input.mx - r.x - thumb / 2) / span));
            next = minimum * (1.0 - pos) + maximum * pos;
        }else if(action.focused){
            if(ctx->input.key[W95_KEY_HOME]){
                next = minimum;
            }else if(ctx->input.key[W95_KEY_END]){
                next = maximum;
            }else if(ctx->input.key[W95_KEY_LEFT] || ctx->input.key[W95_KEY_DOWN]){
                next -= range * 0.01;
            }else if(ctx->input.key[W95_KEY_RIGHT] || ctx->input.key[W95_KEY_UP]){
                next += range * 0.01;
            }
        }

        values[i] = (float)fmin(i ? maximum : values[1], fmax(i ? values[0] : minimum, next));
        offsets[i] = (int)(((double)values[i] - minimum) / range * span + 0.5);

        if(action.focused){
            focused = i;
        }
    }

    s_w95_rect track = {w95_coord((int64_t)r.x + thumb / 2), r.y + r.h / 2 - 2, span, 4};
    w95_bevel(ctx, track, true);
    w95_fill(ctx, (s_w95_rect){w95_coord((int64_t)track.x + offsets[0]), track.y + 1, offsets[1] - offsets[0], 2}, ctx->disabled ? ctx->style.shadow : ctx->style.selection);

    for(int draw = 0; draw < 2; ++draw){
        int i = focused == 0 ? 1 - draw : draw;
        s_w95_rect knob = {w95_coord((int64_t)r.x + offsets[i]), r.y + 2, thumb, w95_max(0, r.h - 4)};
        w95_fill(ctx, knob, ctx->style.face);
        w95_bevel(ctx, knob, false);

        if(i == focused){
            w95_focus_ring(ctx, w95_inset(knob, 2));
        }
    }

    w95_pop_id(ctx);
    bool changed = !ctx->disabled && (*low != values[0] || *high != values[1]);

    if(changed){
        *low = values[0];
        *high = values[1];
    }

    return changed;
}

/*========================================================================*/

static void w95_meter_band(s_w95 *ctx, s_w95_rect area, bool vertical, int start, int end, s_w95_color color){
    if(vertical){
        area.y = w95_coord((int64_t)area.y + area.h - end);
        area.h = end - start;
    }else{
        area.x = w95_coord((int64_t)area.x + start);
        area.w = end - start;
    }

    w95_fill(ctx, area, color);
}

/*========================================================================*/

void w95_level_meter(s_w95 *ctx, float level, float warning, float critical, const float *peak, bool vertical){
    if(!ctx){
        return;
    }

    int height = ctx->style.control_h;
    s_w95_rect r = w95_place(ctx, vertical ? height : 0, vertical ? w95_coord(4LL * height) : height);
    w95_fill(ctx, r, ctx->style.dark);
    w95_bevel(ctx, r, true);
    s_w95_rect area = w95_inset(r, 2);
    int span = vertical ? area.h : area.w;

    if(area.w <= 0 || area.h <= 0){
        return;
    }

    int filled = (int)(span * fmin(1.0, fmax(0.0, level)) + 0.5);
    int warn = w95_min(filled, (int)(span * fmin(1.0, fmax(0.0, warning)) + 0.5));
    int danger = w95_clamp((int)(span * fmin(1.0, fmax(0.0, critical)) + 0.5), warn, filled);
    w95_meter_band(ctx, area, vertical, 0, warn, ctx->disabled ? ctx->style.shadow : 0x21ce48ffu);
    w95_meter_band(ctx, area, vertical, warn, danger, ctx->disabled ? ctx->style.shadow : 0xffda28ffu);
    w95_meter_band(ctx, area, vertical, danger, filled, ctx->disabled ? ctx->style.shadow : 0xe43935ffu);

    if(peak && isfinite(*peak)){
        int marker = (int)((span - 1) * fmin(1.0, fmax(0.0, *peak)) + 0.5);
        w95_meter_band(ctx, area, vertical, marker, marker + 1, ctx->style.highlight);
    }
}

/*========================================================================*/

bool w95_group_begin(s_w95 *ctx, const char *label, int height){
    s_w95_rect r = w95_place(ctx, 0, height);
    size_t n = label ? w95_visible(label) : 0;
    int top = n ? W95_FONT_LINE / 2 : 1;
    s_w95_rect border = {r.x, r.y + top, r.w - 1, r.h - top - 1};
    s_w95_rect shine = {border.x + 1, border.y + 1, border.w, border.h};
    w95_outline(ctx, shine, ctx->style.light);
    w95_outline(ctx, border, ctx->style.shadow);

    if(n){
        int width = w95_text_width_n(ctx, label, n) + 6;
        s_w95_rect title = {r.x + ctx->style.padding, r.y, w95_min(width, w95_max(0, r.w - 2 * ctx->style.padding)), W95_FONT_LINE};
        w95_fill(ctx, title, ctx->style.face);
        w95_widget_run(ctx, title, label, n, W95_CENTER, ctx->style.text, false);
    }

    top = n ? W95_FONT_LINE : 2;
    r.y += top;
    r.h = w95_max(0, r.h - top);

    return w95_begin_container(ctx, label ? label : "group", r, ctx->style.padding);
}

/*========================================================================*/

void w95_group_end(s_w95 *ctx){
    w95_end_container(ctx);
}

/*========================================================================*/

static bool w95_widget_arrow_button(s_w95 *ctx, const char *id, s_w95_rect r, int dx, int dy){
    s_w95_action a = w95_interact(ctx, w95_id(ctx, id), r, false);
    w95_fill(ctx, r, ctx->style.face);
    w95_bevel(ctx, r, a.held);
    r.x += a.held;
    r.y += a.held;
    w95_arrow(ctx, r, dx, dy, a.disabled ? ctx->style.disabled : ctx->style.text);

    return a.clicked;
}

/*========================================================================*/

static int w95_widget_tab_width(s_w95 *ctx, const s_w95_tab *tab){
    if(tab->width > 0){
        return tab->width;
    }

    int text = w95_text_width_n(ctx, tab->label, w95_visible(tab->label));

    return text + 2 * ctx->style.padding + 4 + (tab->open ? ctx->style.check_size : 0);
}

/*========================================================================*/

static bool w95_widget_tab_open(const s_w95_tab *tab){
    return !tab->open || *tab->open;
}

/*========================================================================*/

static int w95_widget_next_tab(const s_w95_tab *tabs, int count, int from, int step){
    for(int i = from + step; i >= 0 && i < count; i += step){
        if(w95_widget_tab_open(&tabs[i])){
            return i;
        }
    }

    return -1;
}

/*========================================================================*/

bool w95_tabs_begin(s_w95 *ctx, const char *label, const s_w95_tab *tabs, int count, int *selected, int height){
    if(!tabs || count < 1 || !selected || !w95_push_id(ctx, label)){
        return false;
    }

    int *first = w95_state(ctx, w95_id(ctx, "overflow"), sizeof(*first));
    s_w95_rect r = w95_place(ctx, 0, height);

    if(!first){
        w95_pop_id(ctx);
        return false;
    }

    if(*selected < 0 || *selected >= count || !w95_widget_tab_open(&tabs[*selected])){
        *selected = w95_widget_next_tab(tabs, count, -1, 1);
    }

    int h = ctx->style.control_h;
    s_w95_rect body = {r.x, r.y + h, r.w, w95_max(0, r.h - h)};
    w95_bevel(ctx, body, false);
    int64_t total = 0;

    for(int i = 0; i < count; ++i){
        if(w95_widget_tab_open(&tabs[i])){
            total += w95_widget_tab_width(ctx, &tabs[i]);
        }
    }

    *first = w95_clamp(*first, 0, count - 1);
    int limit = r.x + r.w - 2;

    if(total + 4 > r.w){
        int arrow = ctx->style.scrollbar;
        limit -= 2 * arrow;
        s_w95_rect left = {limit, r.y + h - arrow, arrow, arrow};
        s_w95_rect right = {limit + arrow, left.y, arrow, arrow};

        if(w95_widget_arrow_button(ctx, "prev", left, -1, 0)){
            int prev = w95_widget_next_tab(tabs, count, *first, -1);
            *first = prev < 0 ? *first : prev;
        }

        if(w95_widget_arrow_button(ctx, "next", right, 1, 0)){
            int next = w95_widget_next_tab(tabs, count, *first, 1);
            *first = next < 0 ? *first : next;
        }
    }else{
        *first = 0;
    }

    int x = r.x + 2;
    for(int i = *first; i < count && x < limit; ++i){
        if(!w95_widget_tab_open(&tabs[i])){
            continue;
        }

        char tab_id[24];
        snprintf(tab_id, sizeof(tab_id), "tab %d", i);

        if(!w95_push_id(ctx, tab_id)){
            break;
        }

        bool active = *selected == i;
        int w = w95_min(w95_widget_tab_width(ctx, &tabs[i]), limit - x);
        s_w95_rect tab = {x, r.y + (active ? 0 : 2), w, h + (active ? 2 : -2)};
        w95_fill(ctx, tab, ctx->style.face);
        w95_bevel(ctx, tab, false);

        if(active){
            w95_fill(ctx, (s_w95_rect){x + 2, body.y - 1, w - 4, 3}, ctx->style.face);
        }

        s_w95_rect target = tab;
        if(tabs[i].open && w > ctx->style.check_size + 4){
            target.w -= ctx->style.check_size;
            s_w95_rect close = {target.x + target.w - 1, tab.y + (tab.h - ctx->style.check_size) / 2, ctx->style.check_size, ctx->style.check_size};
            s_w95_action a = w95_interact(ctx, w95_id(ctx, "close"), close, false);
            w95_widget_run(ctx, close, "x", 1, W95_CENTER, ctx->style.text, a.disabled);

            if(a.clicked){
                *tabs[i].open = false;
                if(active){
                    *selected = w95_widget_next_tab(tabs, count, -1, 1);
                }
            }
        }

        s_w95_action a = w95_interact(ctx, w95_id(ctx, "choose"), target, true);
        w95_widget_caption(ctx, w95_inset(target, 2), tabs[i].label, W95_CENTER, a.disabled);

        if(a.focused){
            w95_focus_ring(ctx, w95_inset(target, 3));
        }

        if(a.clicked){
            *selected = i;
        }

        w95_pop_id(ctx);
        x += w;
    }

    char page_id[24];
    snprintf(page_id, sizeof(page_id), "page %d", *selected);

    if(*selected < 0 || !w95_begin_container(ctx, page_id, w95_inset(body, 2), ctx->style.padding)){
        w95_pop_id(ctx);
        return false;
    }

    return true;
}

/*========================================================================*/

void w95_tabs_end(s_w95 *ctx){
    w95_end_container(ctx);
    w95_pop_id(ctx);
}

/*========================================================================*/

//<----- lists and drop-down selection
typedef struct{
    int first;
    int candidate;
    int anchor;
} s_w95_list_view;

/*========================================================================*/

static bool w95_widget_under_mouse(s_w95 *ctx, s_w95_rect r){
    return !ctx->disabled && w95_wm_hit(ctx) && w95_contains(ctx->clip, ctx->input.mx, ctx->input.my) && w95_contains(r, ctx->input.mx, ctx->input.my);
}

/*========================================================================*/

static int w95_widget_list_key(s_w95 *ctx, int current, int count, int page){
    const bool *key = ctx->input.key;
    int next = current;

    if(key[W95_KEY_HOME]){
        next = 0;
    }else if(key[W95_KEY_END]){
        next = count - 1;
    }else if(key[W95_KEY_DOWN]){
        next = w95_coord((int64_t)current + 1);
    }else if(key[W95_KEY_UP]){
        next = w95_coord((int64_t)current - 1);
    }else if(key[W95_KEY_PAGE_DOWN]){
        next = w95_coord((int64_t)current + page);
    }else if(key[W95_KEY_PAGE_UP]){
        next = w95_coord((int64_t)current - page);
    }else{
        return current;
    }

    return w95_clamp(next, 0, count - 1);
}

/*========================================================================*/

static void w95_widget_reveal(int *first, int selected, int page, int count){
    if(selected < *first){
        *first = selected;
    }else if(selected >= *first + (int64_t)page){
        *first = selected - page + 1;
    }

    *first = w95_clamp(*first, 0, count - page);
}

/*========================================================================*/

//<----- replace or extend the set by whole bytes. preserve unused bits in the last byte.
static bool w95_list_range(uint8_t *bits, int count, int lo, int hi, bool extend){
    int first = lo / 8, last = hi / 8, end = (count - 1) / 8;
    int stop = extend ? last : end;
    bool changed = false;

    for(int i = extend ? first : 0; i <= stop; ++i){
        unsigned mask = i >= first && i <= last ? 255u : 0u;

        if(i == first){
            mask &= 255u << (lo % 8);
        }

        if(i == last){
            mask &= 255u >> (7 - hi % 8);
        }

        unsigned keep = extend ? 255u : 0u;

        if(i == end && count % 8){
            keep |= 255u << (count % 8);
        }

        uint8_t next = (uint8_t)((bits[i] & keep) | mask);
        changed |= bits[i] != next;
        bits[i] = next;
    }

    return changed;
}

/*========================================================================*/

static bool w95_list_select(const s_w95_input *in, s_w95_list_view *view, uint8_t *bits, int count, bool keys, bool click, bool navigate){
    int cursor = view->candidate;

    if(keys && in->ctrl && in->key[W95_KEY_A]){
        return w95_list_range(bits, count, 0, count - 1, false);
    }

    bool activate = click || (keys && in->key[W95_KEY_SPACE]);

    if(!activate && (!navigate || (in->ctrl && !in->shift))){
        return false;
    }

    if(in->shift){
        return w95_list_range(bits, count, w95_min(view->anchor, cursor), w95_max(view->anchor, cursor), in->ctrl);
    }

    view->anchor = cursor;

    if(in->ctrl){
        bits[cursor / 8] ^= (uint8_t)(1u << (cursor % 8));
        return true;
    }

    return w95_list_range(bits, count, cursor, cursor, false);
}

/*========================================================================*/

static bool w95_widget_list(s_w95 *ctx, s_w95_rect r, s_w95_id id, const char *const *items, const int *rows, int count, int *selected, s_w95_list_view *view, uint8_t *bits, bool popup, bool new_popup){
    int row_h = w95_max(1, ctx->style.row_h);
    w95_fill(ctx, r, ctx->style.field);

    if(popup){
        w95_outline(ctx, r, ctx->style.dark);
    }else{
        w95_bevel(ctx, r, true);
    }

    s_w95_rect area = w95_inset(r, popup ? 1 : 2);
    int page = w95_max(1, area.h / row_h);
    int old = *selected;
    view->first = w95_clamp(view->first, 0, count - page);

    if(count > page){
        if(w95_widget_under_mouse(ctx, r) && ctx->input.wheel_y){
            view->first = w95_clamp(w95_coord((int64_t)view->first - 3LL * ctx->input.wheel_y), 0, count - page);
            ctx->input.wheel_y = 0;
        }

        int bar_w = w95_min(area.w, ctx->style.scrollbar);
        area.w -= bar_w;
        w95_scrollbar(ctx, "list-scroll", (s_w95_rect){area.x + area.w, area.y, bar_w, area.h}, true, &view->first, count, page);
    }

    s_w95_action a = w95_interact(ctx, id, area, !popup);
    bool keys = popup ? !new_popup && w95_wm_keys(ctx) : a.focused && !a.disabled;
    int pointed = -1;

    if(a.hovered){
        pointed = w95_coord((int64_t)view->first + ((int64_t)ctx->input.my - area.y) / row_h);

        if(pointed >= count){
            pointed = -1;
        }
    }

    if(keys && count){
        *selected = w95_widget_list_key(ctx, *selected, count, page);
    }

    bool click = a.released && a.hovered && pointed >= 0;

    if(click){
        *selected = pointed;
    }

    bool navigate = keys && (ctx->input.key[W95_KEY_HOME] || ctx->input.key[W95_KEY_END] || ctx->input.key[W95_KEY_UP] || ctx->input.key[W95_KEY_DOWN] || ctx->input.key[W95_KEY_PAGE_UP] || ctx->input.key[W95_KEY_PAGE_DOWN]);
    bool changed = bits && count && (keys || click) && w95_list_select(&ctx->input, view, bits, count, keys, click, navigate);

    if(*selected != old || new_popup){
        w95_widget_reveal(&view->first, *selected, page, count);
    }

    if(w95_push_clip(ctx, area)){
        int skip = w95_max(0, w95_coord((int64_t)ctx->clip.y - area.y)) / row_h;
        int first = w95_coord((int64_t)view->first + skip);
        int64_t bottom = (int64_t)ctx->clip.y + ctx->clip.h;

        for(int row = first; row < count && ctx->clip.w && ctx->clip.h; ++row){
            int64_t top = area.y + (int64_t)(row - view->first) * row_h;

            if(top >= bottom){
                break;
            }

            bool highlight = bits ? (bits[row / 8] & (1u << (row % 8))) != 0 : row == *selected || (popup && row == pointed);
            s_w95_rect line = {area.x, w95_coord(top), area.w, row_h};

            if(highlight){
                w95_fill(ctx, line, ctx->style.selection);
            }

            if(a.focused && !popup && row == *selected){
                w95_focus_ring(ctx, line);
            }

            line.x += 3;
            line.w -= 6;
            int index = rows ? rows[row] : row;
            const char *item = items[index] ? items[index] : "";
            w95_widget_run(ctx, line, item, strlen(item), W95_LEFT, highlight ? ctx->style.selection_text : ctx->style.text, a.disabled);
        }

        w95_pop_clip(ctx);
    }

    return bits ? changed : click || (keys && (ctx->input.key[W95_KEY_ENTER] || ctx->input.key[W95_KEY_SPACE]));
}

/*========================================================================*/

static bool w95_listbox_items(s_w95 *ctx, const char *label, const char *const *items, int count, int *selected, uint8_t *bits){
    if(!ctx || count < 0 || (count && !items) || !w95_push_id(ctx, label)){
        return false;
    }

    s_w95_id id = w95_id(ctx, selected ? "list" : "multi");
    s_w95_list_view *view = w95_state(ctx, id, sizeof(*view));
    s_w95_rect r = w95_place(ctx, 0, 4 + 4 * ctx->style.row_h);
    bool changed = false;

    if(view){
        if(selected){
            int old = *selected;
            w95_widget_list(ctx, r, id, items, NULL, count, selected, view, NULL, false, false);
            changed = *selected != old;
        }else{
            view->candidate = w95_clamp(view->candidate, 0, w95_max(0, count - 1));
            view->anchor = w95_clamp(view->anchor, 0, w95_max(0, count - 1));
            changed = w95_widget_list(ctx, r, id, items, NULL, count, &view->candidate, view, bits, false, false) && count > 0;
        }
    }

    w95_pop_id(ctx);

    return changed;
}

/*========================================================================*/

bool w95_listbox(s_w95 *ctx, const char *label, const char *const *items, int count, int *selected){
    return selected && w95_listbox_items(ctx, label, items, count, selected, NULL);
}

/*========================================================================*/

bool w95_listbox_multi(s_w95 *ctx, const char *label, const char *const *items, int count, uint8_t *selection){
    return (!count || selection) && w95_listbox_items(ctx, label, items, count, NULL, selection);
}

/*========================================================================*/

bool w95_combo(s_w95 *ctx, const char *label, const char *const *items, int count, int *selected){
    if(count < 0 || (count && !items) || !selected || !w95_push_id(ctx, label)){
        return false;
    }

    s_w95_id id = w95_id(ctx, "combo");
    s_w95_list_view *view = w95_state(ctx, id, sizeof(*view));
    s_w95_rect r = w95_place(ctx, 0, ctx->style.control_h);
    s_w95_action a = w95_interact(ctx, id, r, true);
    int old = *selected;
    bool open = w95_popup_is_open(ctx, id);
    bool new_popup = false;

    if(!view){
        w95_pop_id(ctx);
        return false;
    }

    if((a.disabled || !count) && open){
        w95_popup_close(ctx);
        open = false;
    }else if(!open && count){
        if(a.clicked || (a.focused && !a.disabled && ctx->input.alt && ctx->input.key[W95_KEY_DOWN])){
            view->candidate = *selected;
            w95_popup_open(ctx, id);
            new_popup = true;
            open = true;
        }else if(a.focused && !a.disabled){
            *selected = w95_widget_list_key(ctx, *selected, count, 6);
        }
    }

    w95_fill(ctx, r, a.disabled ? ctx->style.face : ctx->style.field);
    w95_bevel(ctx, r, true);
    s_w95_rect field = w95_inset(r, 2);
    int arrow_w = w95_min(field.w, ctx->style.scrollbar);
    field.w -= arrow_w;
    s_w95_rect arrow = {field.x + field.w, field.y, arrow_w, field.h};
    w95_fill(ctx, arrow, ctx->style.face);
    w95_bevel(ctx, arrow, a.held);
    w95_arrow(ctx, arrow, 0, 1, a.disabled ? ctx->style.disabled : ctx->style.text);

    if(a.focused && !open){
        w95_fill(ctx, field, ctx->style.selection);
        w95_focus_ring(ctx, field);
    }

    if(*selected >= 0 && *selected < count && items[*selected]){
        const char *item = items[*selected];
        w95_widget_run(ctx, w95_inset(field, 2), item, strlen(item), W95_LEFT, a.focused && !open ? ctx->style.selection_text : ctx->style.text, a.disabled);
    }

    s_w95_rect popup;
    if(open && w95_popup_begin(ctx, id, r, r.w, 2 + w95_min(8, count) * ctx->style.row_h, &popup)){
        bool commit = w95_widget_list(ctx, popup, w95_id(ctx, "choices"), items, NULL, count, &view->candidate, view, NULL, true, new_popup);
        w95_popup_end(ctx);

        if(commit){
            *selected = view->candidate;
            w95_popup_close(ctx);
        }
    }

    w95_pop_id(ctx);
    return *selected != old;
}

/*========================================================================*/

//<----- index only visible rows; all trees in a context reuse this workspace.
static int w95_tree_rows(s_w95 *ctx, const s_w95_tree_node *nodes, int count, int selected, int *selection_row){
    int visible = 0;
    *selection_row = -1;

    for(int i = 0; i < count; ){
        if((size_t)visible == ctx->tree_row_cap){
            ctx->tree_rows = w95_grow(ctx, ctx->tree_rows, (size_t)visible + 1u, &ctx->tree_row_cap, sizeof(*ctx->tree_rows));

            if((size_t)visible == ctx->tree_row_cap){
                return -1;
            }
        }

        if(i <= selected){
            *selection_row = visible;
        }

        ctx->tree_rows[visible++] = i;
        int parent = i++;

        if(!nodes[parent].expanded){
            while(i < count && nodes[i].depth > nodes[parent].depth){
                ++i;
            }
        }
    }

    return visible;
}

/*========================================================================*/

static bool w95_tree_branch(const s_w95_tree_node *nodes, int count, int i){
    return i + 1 < count && nodes[i + 1].depth > nodes[i].depth;
}

/*========================================================================*/

static int w95_tree_indent(const s_w95_tree_node *node, int width){
    return w95_clamp(w95_coord(2 + 14LL * node->depth), 0, width);
}

/*========================================================================*/

bool w95_tree(s_w95 *ctx, const char *label, s_w95_tree_node *nodes, int count, int *selected){
    if(!ctx || !label || !selected || count < 0 || (count && !nodes) || !w95_push_id(ctx, label)){
        return false;
    }

    int row_h = w95_max(ctx->style.row_h, 1);
    s_w95_rect rect = w95_place(ctx, 0, w95_coord(4 + 8LL * row_h));
    s_w95_rect area = w95_inset(rect, 2);
    int page = w95_max(1, area.h / row_h);
    s_w95_id id = w95_id(ctx, "tree");
    int *first = w95_state(ctx, id, sizeof(*first));
    int old = *selected, row = -1;
    int visible = w95_tree_rows(ctx, nodes, count, old >= count ? -1 : old, &row);

    if(!first || visible < 0){
        w95_pop_id(ctx);
        return false;
    }

    *selected = row >= 0 ? ctx->tree_rows[row] : -1;
    *first = w95_clamp(*first, 0, visible - page);
    int bar_w = w95_clamp(ctx->style.scrollbar, 0, area.w);
    s_w95_rect body = area;

    if(visible > page){
        body.w -= bar_w;
    }

    s_w95_action action = w95_interact(ctx, id, body, true);
    int toggle = -1;

    if(action.pressed){
        int pointed = w95_coord((int64_t)*first + ((int64_t)ctx->input.my - area.y) / row_h);

        if(pointed >= 0 && pointed < visible){
            row = pointed;
            int index = ctx->tree_rows[row];
            int indent = w95_tree_indent(&nodes[index], body.w);
            int64_t x = (int64_t)ctx->input.mx - area.x - indent;

            if(w95_tree_branch(nodes, count, index) && ((x >= 0 && x < 12) || w95_double_clicked(ctx))){
                toggle = index;
            }
        }
    }else if(action.focused && !action.disabled && visible){
        const bool *key = ctx->input.key;
        int index = *selected;
        bool branch = index >= 0 && w95_tree_branch(nodes, count, index);

        if(key[W95_KEY_LEFT] && index >= 0){
            if(branch && nodes[index].expanded){
                toggle = index;
            }else{
                for(int parent = row - 1; parent >= 0; --parent){
                    if(nodes[ctx->tree_rows[parent]].depth < nodes[index].depth){
                        row = parent;
                        break;
                    }
                }
            }
        }else if(key[W95_KEY_RIGHT] && branch){
            if(nodes[index].expanded){
                ++row;
            }else{
                toggle = index;
            }
        }else if(branch && (key[W95_KEY_ENTER] || key[W95_KEY_SPACE])){
            toggle = index;
        }else{
            row = w95_widget_list_key(ctx, row, visible, page);
        }
    }

    *selected = row >= 0 ? ctx->tree_rows[row] : -1;

    if(toggle >= 0){
        nodes[toggle].expanded = !nodes[toggle].expanded;
        visible = w95_tree_rows(ctx, nodes, count, *selected, &row);

        if(visible < 0){
            w95_pop_id(ctx);
            return true;
        }
    }

    if(row >= 0 && (*selected != old || toggle >= 0)){
        w95_widget_reveal(first, row, page, visible);
    }

    w95_fill(ctx, rect, ctx->style.field);
    w95_bevel(ctx, rect, true);
    body = area;
    *first = w95_clamp(*first, 0, visible - page);

    if(visible > page){
        if(w95_widget_under_mouse(ctx, rect) && ctx->input.wheel_y){
            *first = w95_clamp(w95_coord((int64_t)*first - 3LL * ctx->input.wheel_y), 0, visible - page);
            ctx->input.wheel_y = 0;
        }

        body.w -= bar_w;
        w95_scrollbar(ctx, "tree-scroll", (s_w95_rect){body.x + body.w, body.y, bar_w, body.h}, true, first, visible, page);
    }

    if(w95_push_clip(ctx, body)){
        s_w95_rect clip = ctx->clip;
        int skip = w95_max(0, w95_coord((int64_t)clip.y - body.y)) / row_h;
        int begin = w95_coord((int64_t)*first + skip);

        for(int i = begin; i < visible && clip.h && clip.w; ++i){
            int y = w95_coord((int64_t)body.y + (int64_t)(i - *first) * row_h);

            if(y >= (int64_t)clip.y + clip.h){
                break;
            }

            int index = ctx->tree_rows[i];
            s_w95_rect line = {body.x, y, body.w, row_h};
            int indent = w95_tree_indent(&nodes[index], body.w);
            s_w95_color ink = i == row ? ctx->style.selection_text : ctx->style.text;

            if(i == row){
                w95_fill(ctx, line, ctx->style.selection);

                if(action.focused){
                    w95_focus_ring(ctx, line);
                }
            }

            if(w95_tree_branch(nodes, count, index)){
                s_w95_rect box = {w95_coord((int64_t)line.x + indent), w95_coord((int64_t)y + (row_h - 9) / 2), 9, 9};
                w95_fill(ctx, box, ctx->style.field);
                w95_outline(ctx, box, ctx->style.shadow);
                w95_fill(ctx, (s_w95_rect){box.x + 2, box.y + 4, 5, 1}, ctx->style.text);

                if(!nodes[index].expanded){
                    w95_fill(ctx, (s_w95_rect){box.x + 4, box.y + 2, 1, 5}, ctx->style.text);
                }
            }

            const char *caption = nodes[index].label ? nodes[index].label : "";
            int text_offset = w95_min(body.w, w95_coord((int64_t)indent + 13));
            line.x = w95_coord((int64_t)line.x + text_offset);
            line.w -= text_offset;
            w95_widget_run(ctx, line, caption, w95_visible(caption), W95_LEFT, ink, action.disabled);
        }

        w95_pop_clip(ctx);
    }

    w95_pop_id(ctx);

    return *selected != old || toggle >= 0;
}

/*========================================================================*/

bool w95_splitter(s_w95 *ctx, const char *label, s_w95_rect rect, bool vertical, int *first_size, int min_first, int min_second, s_w95_rect *first, s_w95_rect *second){
    if(!ctx || !label || !first_size || !first || !second){
        return false;
    }

    rect.w = w95_max(0, rect.w);
    rect.h = w95_max(0, rect.h);
    int length = vertical ? rect.w : rect.h;
    int gap = w95_min(length, 5);
    int space = length - gap;
    int low = w95_clamp(min_first, 0, space);
    int high = w95_max(low, space - w95_clamp(min_second, 0, space));
    int old = *first_size;
    int size = w95_clamp(old, low, high);
    int origin = vertical ? rect.x : rect.y;
    s_w95_id id = w95_id(ctx, label);
    int *grab = w95_state(ctx, id, sizeof(*grab));
    s_w95_rect divider = w95_scroll_segment(rect, !vertical, size, gap);
    s_w95_action action = w95_interact(ctx, id, divider, true);

    if(action.hovered || action.held){
        w95_set_cursor(ctx, vertical ? W95_CURSOR_SIZE_X : W95_CURSOR_SIZE_Y);
    }

    if(grab){
        int pointer = vertical ? ctx->input.mx : ctx->input.my;

        if(action.pressed){
            *grab = w95_coord((int64_t)pointer - origin - size);
        }

        if(action.held || action.released){
            size = w95_clamp(w95_coord((int64_t)pointer - origin - *grab), low, high);
        }else if(action.focused && !action.disabled){
            int delta = ctx->input.key[vertical ? W95_KEY_RIGHT : W95_KEY_DOWN] - ctx->input.key[vertical ? W95_KEY_LEFT : W95_KEY_UP];
            size = w95_clamp(w95_coord((int64_t)size + delta * (ctx->input.shift ? 8 : 1)), low, high);

            if(ctx->input.key[W95_KEY_HOME]){
                size = low;
            }else if(ctx->input.key[W95_KEY_END]){
                size = high;
            }
        }
    }

    *first_size = size;
    *first = w95_scroll_segment(rect, !vertical, 0, size);
    *second = w95_scroll_segment(rect, !vertical, size + gap, space - size);
    divider = w95_scroll_segment(rect, !vertical, size, gap);

    if(divider.w > 0 && divider.h > 0){
        w95_fill(ctx, divider, ctx->style.face);
        w95_bevel(ctx, divider, false);

        if(action.focused){
            w95_focus_ring(ctx, w95_inset(divider, 1));
        }
    }

    return size != old;
}

/*========================================================================*/

bool w95_scroll_panel_begin(s_w95 *ctx, const char *label, int height, int content_w, int content_h, s_w95_scroll *offset){
    if(!ctx || !label || !offset){
        return false;
    }

    s_w95_rect frame = w95_place(ctx, 0, height);
    w95_fill(ctx, frame, ctx->style.field);
    w95_bevel(ctx, frame, true);
    s_w95_rect area = w95_inset(frame, 2);

    if(!w95_begin_container(ctx, label, area, 0)){
        return false;
    }

    int bar = w95_max(1, ctx->style.scrollbar);
    bool horizontal = content_w > area.w;
    bool vertical = content_h > area.h - (horizontal ? bar : 0);
    horizontal |= content_w > area.w - (vertical ? bar : 0);
    int bar_w = vertical ? w95_min(area.w, bar) : 0;
    int bar_h = horizontal ? w95_min(area.h, bar) : 0;
    area.w -= bar_w;
    area.h -= bar_h;
    content_w = w95_max(area.w, w95_min(content_w, INT_MAX - w95_max(0, area.x)));
    content_h = w95_max(area.h, w95_min(content_h, INT_MAX - w95_max(0, area.y)));
    offset->x = w95_clamp(offset->x, 0, content_w - area.w);
    offset->y = w95_clamp(offset->y, 0, content_h - area.h);

    if(horizontal){
        w95_scrollbar(ctx, "horizontal", (s_w95_rect){area.x, area.y + area.h, area.w, bar_h}, false, &offset->x, content_w, area.w);
    }

    if(vertical){
        w95_scrollbar(ctx, "vertical", (s_w95_rect){area.x + area.w, area.y, bar_w, area.h}, true, &offset->y, content_h, area.h);
    }

    if(horizontal && vertical){
        w95_fill(ctx, (s_w95_rect){area.x + area.w, area.y + area.h, bar_w, bar_h}, ctx->style.face);
    }

    ctx->layouts[ctx->layout_depth - 1].bounds = area;
    ctx->clip = w95_intersection(ctx->clip, area);
    s_w95_rect canvas = {w95_coord((int64_t)area.x - offset->x), w95_coord((int64_t)area.y - offset->y), content_w, content_h};

    if(!ctx->clip.w || !ctx->clip.h || !w95_begin_container(ctx, "content", canvas, 0)){
        w95_end_container(ctx);
        return false;
    }

    ctx->layouts[ctx->layout_depth - 1].panel_scroll = offset;

    return true;
}

/*========================================================================*/

void w95_scroll_panel_end(s_w95 *ctx){
    if(!ctx){
        return;
    }
    if(ctx->layout_depth < 3 || !ctx->layouts[ctx->layout_depth - 1].panel_scroll){
        ctx->error = "unbalanced scroll panel scope";
        return;
    }

    s_w95_layout *layout = &ctx->layouts[ctx->layout_depth - 1];
    s_w95_scroll *offset = layout->panel_scroll;
    s_w95_rect area = ctx->layouts[ctx->layout_depth - 2].bounds;

    if(w95_widget_under_mouse(ctx, area)){
        //<----- a nested panel at its limit leaves wheel input for its parent.
        int64_t step = w95_coord(3LL * ctx->style.row_h);
        int *wheel_x = ctx->input.shift && !ctx->input.wheel_x ? &ctx->input.wheel_y : &ctx->input.wheel_x;
        int next_x = w95_clamp(w95_coord(offset->x - (int64_t)*wheel_x * step), 0, layout->bounds.w - area.w);
        int next_y = w95_clamp(w95_coord(offset->y - (int64_t)ctx->input.wheel_y * step), 0, layout->bounds.h - area.h);

        if(next_x != offset->x){
            offset->x = next_x;
            *wheel_x = 0;
        }

        if(!ctx->input.shift && next_y != offset->y){
            offset->y = next_y;
            ctx->input.wheel_y = 0;
        }
    }

    w95_end_container(ctx);
    w95_end_container(ctx);
}

typedef struct{
    s_w95_list_view list;
    int last_click_plus_one;
    double last_press;
} s_w95_icon_view;

/*========================================================================*/

static void w95_icon_tile(s_w95 *ctx, s_w95_rect tile, s_w95_icon icon, bool selected, bool focused){
    if(selected){
        w95_fill(ctx, tile, ctx->style.selection);
    }

    if(focused){
        w95_focus_ring(ctx, tile);
    }

    tile = w95_inset(tile, 2);

    if(icon.image.texture && icon.image.width > 0 && icon.image.height > 0){
        int label_h = icon.label && *icon.label ? w95_min(tile.h, W95_FONT_LINE + 2) : 0;
        s_w95_rect image = {tile.x, tile.y, tile.w, tile.h - label_h};
        w95_widget_image(ctx, image, icon.image, NULL, 0, W95_CENTER, ctx->style.text, ctx->disabled);
        tile.y += image.h;
        tile.h = label_h;
    }

    w95_widget_run(ctx, tile, icon.label, icon.label ? strlen(icon.label) : 0u, W95_CENTER, selected ? ctx->style.selection_text : ctx->style.text, ctx->disabled);
}

/*========================================================================*/

bool w95_icon_view(s_w95 *ctx, const char *label, int count, int cell_w, int cell_h, int height, int *current, uint8_t *selection, int *activated, w95_icon_fn item, void *user){
    if(activated){
        *activated = -1;
    }

    if(!ctx || !label || !current || cell_w < 1 || cell_h < 1 || count < 0 || (count && !item) || !w95_push_id(ctx, label)){
        return false;
    }

    s_w95_id id = w95_id(ctx, "icons");
    s_w95_icon_view *view = w95_state(ctx, id, sizeof(*view));
    s_w95_rect frame = w95_place(ctx, 0, height);
    w95_fill(ctx, frame, ctx->style.field);
    w95_bevel(ctx, frame, true);
    s_w95_rect area = w95_inset(frame, 2);
    int old = *current;
    *current = w95_clamp(old, -1, count - 1);

    if(!view || !area.w || !area.h){
        w95_pop_id(ctx);
        return old != *current;
    }

    int columns = w95_max(1, area.w / cell_w);
    int rows = count ? 1 + (count - 1) / columns : 0;
    int page = w95_max(1, area.h / cell_h);

    if(rows > page){
        int bar = w95_min(area.w, ctx->style.scrollbar);
        area.w -= bar;
        columns = w95_max(1, area.w / cell_w);
        rows = 1 + (count - 1) / columns;
        view->list.first = w95_clamp(view->list.first, 0, rows - page);
        w95_scrollbar(ctx, "rows", (s_w95_rect){area.x + area.w, area.y, bar, area.h}, true, &view->list.first, rows, page);

        if(w95_widget_under_mouse(ctx, area) && ctx->input.wheel_y){
            int next = w95_clamp(w95_coord(view->list.first - 3LL * ctx->input.wheel_y), 0, rows - page);

            if(next != view->list.first){
                view->list.first = next;
                ctx->input.wheel_y = 0;
            }
        }
    }else{
        view->list.first = 0;
    }

    cell_w = w95_max(1, w95_min(cell_w, area.w));
    s_w95_action a = w95_interact(ctx, id, area, true);
    bool keys = a.focused && !a.disabled && count;
    bool clicked = false, navigated = false, changed = false;
    int target = *current;

    if(a.pressed && a.hovered){
        int column = (int)(((int64_t)ctx->input.mx - area.x) / cell_w);
        int64_t row = view->list.first + ((int64_t)ctx->input.my - area.y) / cell_h;
        int64_t index = row * columns + column;

        if(column < columns && index < count){
            target = (int)index;
            clicked = true;

            if(activated && ctx->double_click && view->last_click_plus_one == target + 1 && ctx->input.time - view->last_press <= 0.4){
                *activated = target;
            }

            view->last_click_plus_one = target + 1;
            view->last_press = ctx->input.time;
        }else{
            view->last_click_plus_one = 0;
        }
    }

    if(keys){
        const bool *key = ctx->input.key;
        int dx = (int)key[W95_KEY_RIGHT] - (int)key[W95_KEY_LEFT];
        int64_t dy = (int)key[W95_KEY_DOWN] - (int)key[W95_KEY_UP] + (int64_t)page * ((int)key[W95_KEY_PAGE_DOWN] - (int)key[W95_KEY_PAGE_UP]);
        navigated = dx || dy || key[W95_KEY_HOME] || key[W95_KEY_END];

        if(navigated){
            int64_t next = target < 0 ? 0 : target + (int64_t)dy * columns + dx;
            target = key[W95_KEY_HOME] ? 0 : key[W95_KEY_END] ? count - 1 : w95_clamp(w95_coord(next), 0, count - 1);
        }else if(target < 0 && (key[W95_KEY_SPACE] || (ctx->input.ctrl && key[W95_KEY_A]))){
            target = 0;
        }

        if(activated && key[W95_KEY_ENTER]){
            *activated = target;
        }
    }

    if(count && target >= 0){
        view->list.candidate = target;
        view->list.anchor = w95_clamp(view->list.anchor, 0, count - 1);

        if(selection && (keys || clicked)){
            changed = w95_list_select(&ctx->input, &view->list, selection, count, keys, clicked, navigated);
        }

        if(clicked || navigated){
            w95_widget_reveal(&view->list.first, target / columns, page, rows);
        }
    }

    *current = target;

    if(w95_push_clip(ctx, area)){
        s_w95_rect visible = ctx->clip;

        if(visible.w && visible.h){
            int first_col = (int)(((int64_t)visible.x - area.x) / cell_w);
            int last_col = w95_min(columns, 1 + (int)(((int64_t)visible.x + visible.w - 1 - area.x) / cell_w));
            int first_row = w95_coord(view->list.first + ((int64_t)visible.y - area.y) / cell_h);
            int64_t bottom = (int64_t)visible.y + visible.h;

            for(int row = first_row; row < rows; ++row){
                int64_t y = area.y + (int64_t)(row - view->list.first) * cell_h;

                if(y >= bottom){
                    break;
                }

                for(int col = first_col; col < last_col; ++col){
                    int64_t index = (int64_t)row * columns + col;

                    if(index >= count){
                        break;
                    }

                    int i = (int)index;
                    s_w95_rect tile = {w95_coord(area.x + (int64_t)col * cell_w), (int)y, cell_w, cell_h};
                    bool selected = selection ? (selection[i / 8] & (1u << (i % 8))) != 0 : i == target;
                    w95_icon_tile(ctx, tile, item(i, user), selected, a.focused && i == target);
                }
            }
        }

        w95_pop_clip(ctx);
    }

    w95_pop_id(ctx);

    return changed || *current != old;
}

/*========================================================================*/

typedef struct{
    s_w95_list_view list;
    int source;
    int press_y;
    double scroll_at;
} s_w95_reorder_view;

/*========================================================================*/

bool w95_reorder_list(s_w95 *ctx, const char *label, const char *const *items, int count, int height, int *selected, s_w95_list_move *move){
    if(!move){
        return false;
    }

    *move = (s_w95_list_move){-1, -1};

    if(!ctx || !label || !selected || count < 0 || (count && !items) || !w95_push_id(ctx, label)){
        return false;
    }

    s_w95_id id = w95_id(ctx, "queue");
    s_w95_reorder_view *view = w95_state(ctx, id, sizeof(*view));

    if(!view){
        w95_pop_id(ctx);
        return false;
    }

    s_w95_rect frame = w95_place(ctx, 0, height);
    s_w95_rect area = w95_inset(frame, 2);
    int row_h = w95_max(1, ctx->style.row_h), page = w95_max(1, area.h / row_h);
    *selected = w95_clamp(*selected, -1, count - 1);
    int previous = *selected;
    bool captured = ctx->active == id;

    if(count > page){
        area.w -= w95_min(area.w, ctx->style.scrollbar);
    }

    if(!captured || ctx->disabled || view->source >= count || ctx->input.key[W95_KEY_ESCAPE]){
        view->source = -1;
    }

    bool over = w95_widget_under_mouse(ctx, area);
    bool activate = w95_widget_list(ctx, frame, id, items, NULL, count, selected, &view->list, NULL, false, false);
    int pointed = over ? w95_coord(view->list.first + ((int64_t)ctx->input.my - area.y) / row_h) : -1;

    if(pointed >= count){
        pointed = -1;
    }

    if(ctx->active == id && ctx->input.pressed[W95_MOUSE_LEFT] && pointed >= 0){
        view->source = pointed;
        view->press_y = ctx->input.my;
        *selected = pointed;
        view->scroll_at = ctx->input.time + 0.4;
    }else if(captured && view->source >= 0 && ctx->input.released[W95_MOUSE_LEFT]){
        if(activate && *selected >= 0 && *selected != view->source){
            *move = (s_w95_list_move){view->source, *selected};
        }

        view->source = -1;
    }else if(ctx->focus == id && w95_wm_keys(ctx) && !ctx->disabled && ctx->input.ctrl && (ctx->input.key[W95_KEY_UP] || ctx->input.key[W95_KEY_DOWN]) && previous >= 0 && *selected != previous){
        *move = (s_w95_list_move){previous, *selected};
    }

    if(ctx->active == id && view->source >= 0 && pointed >= 0 && ctx->input.down[W95_MOUSE_LEFT]){
        if(pointed != view->source){
            int after = pointed > view->source;
            int y = w95_coord(area.y + ((int64_t)pointed - view->list.first + after) * row_h - after);
            w95_fill(ctx, w95_intersection(area, (s_w95_rect){area.x, y, area.w, 2}), ctx->style.text);
        }

        if(ctx->input.time >= view->scroll_at && (pointed != view->source || llabs((int64_t)ctx->input.my - view->press_y) >= 3)){
            int edge = w95_min(row_h / 2, area.h / 4);
            int delta = (ctx->input.my >= (int64_t)area.y + area.h - edge) - (ctx->input.my < (int64_t)area.y + edge);
            view->list.first = w95_clamp(w95_coord((int64_t)view->list.first + delta), 0, count - page);
            view->scroll_at = ctx->input.time + 0.1;
        }
    }

    w95_pop_id(ctx);

    return move->from >= 0;
}

/*========================================================================*/

static bool w95_combo_prefix(const char *item, const char *prefix);

/*========================================================================*/

static bool w95_log_match(const char *text, const char *search){
    if(!*search){
        return true;
    }

    for(; *text; ++text){
        if(w95_combo_prefix(text, search)){
            return true;
        }
    }

    return false;
}

/*========================================================================*/

static bool w95_log_update(s_w95 *ctx, s_w95_log_cache *cache, int count, const s_w95_log_filter *filter, w95_log_fn entry, void *user, bool *rebuild){
    const char *search = filter->search ? filter->search : "";
    unsigned levels = filter->levels & W95_LOG_ALL;
    bool new_search = strcmp(search, cache->search ? cache->search : "") != 0;
    *rebuild = new_search || cache->levels != levels || cache->revision != filter->revision || cache->entry != entry || cache->user != user || count < cache->scanned;

    if(new_search){
        size_t bytes = strlen(search) + 1u;
        cache->search = w95_grow(ctx, cache->search, bytes, &cache->search_cap, 1);

        if(cache->search_cap < bytes){
            return false;
        }

        memcpy(cache->search, search, bytes);
    }

    if(*rebuild){
        cache->scanned = cache->matches = cache->first = 0;
        cache->levels = levels;
        cache->revision = filter->revision;
        cache->entry = entry;
        cache->user = user;
    }

    if(!levels || (levels == W95_LOG_ALL && !*search)){
        cache->scanned = count;
        cache->matches = levels ? count : 0;
        return true;
    }

    while(cache->scanned < count){
        s_w95_log_entry row = entry(cache->scanned, user);

        if((levels & (unsigned)row.level) && w95_log_match(row.text ? row.text : "", cache->search ? cache->search : "")){
            size_t needed = (size_t)cache->matches + 1u;
            cache->rows = w95_grow(ctx, cache->rows, needed, &cache->row_cap, sizeof(*cache->rows));

            if(cache->row_cap < needed){
                return false;
            }

            cache->rows[cache->matches++] = cache->scanned;
        }

        ++cache->scanned;
    }

    return true;
}

/*========================================================================*/

static int w95_log_find_row(const int *rows, int count, int source){
    if(!rows || source < 0){
        return source >= 0 && source < count ? source : -1;
    }

    int lo = 0, hi = count;

    while(lo < hi){
        int mid = lo + (hi - lo) / 2;

        if(rows[mid] < source){
            lo = mid + 1;
        }else{
            hi = mid;
        }
    }

    return lo < count && rows[lo] == source ? lo : -1;
}

/*========================================================================*/

static void w95_log_draw_row(s_w95 *ctx, s_w95_rect line, s_w95_log_entry row, bool selected, bool focused){
    const char *level = "Info";

    switch(row.level){
        case W95_LOG_DEBUG: level = "Debug"; break;
        case W95_LOG_WARNING: level = "Warning"; break;
        case W95_LOG_ERROR: level = "Error"; break;
        default: break;
    }

    if(selected){
        w95_fill(ctx, line, ctx->style.selection);

        if(focused){
            w95_focus_ring(ctx, line);
        }
    }

    s_w95_color ink = selected ? ctx->style.selection_text : ctx->style.text;
    int gap = w95_text_width(ctx, "Warning") + ctx->style.spacing;
    line.x += 3;
    line.w -= 6;
    w95_widget_run(ctx, line, level, strlen(level), W95_LEFT, ink, ctx->disabled);
    line.x += gap;
    line.w -= gap;
    const char *message = row.text ? row.text : "";
    w95_widget_run(ctx, line, message, strcspn(message, "\r\n"), W95_LEFT, ink, ctx->disabled);
}

/*========================================================================*/

bool w95_log_view(s_w95 *ctx, const char *label, int count, int height, s_w95_log_filter filter, int *selected, w95_log_fn entry, void *user){
    if(!ctx || !label || count < 0 || !selected || (!entry && count) || !w95_push_id(ctx, label)){
        return false;
    }

    s_w95_id id = w95_id(ctx, "log rows");
    s_w95_log_cache *cache = w95_state(ctx, id, sizeof(*cache));

    if(!cache){
        w95_pop_id(ctx);
        return false;
    }

    if(!cache->linked){
        cache->next = ctx->logs;
        ctx->logs = cache;
        cache->linked = true;
    }

    s_w95_rect frame = w95_place(ctx, 0, height);
    w95_fill(ctx, frame, ctx->style.field);
    w95_bevel(ctx, frame, true);
    int old_matches = cache->matches;
    bool rebuild = false;

    if(!w95_log_update(ctx, cache, count, &filter, entry, user, &rebuild)){
        w95_pop_id(ctx);
        return false;
    }

    const int *rows = cache->levels == W95_LOG_ALL && (!cache->search || !*cache->search) ? NULL : cache->rows;
    s_w95_rect area = w95_inset(frame, 2);
    int row_h = w95_max(1, ctx->style.row_h);
    int page = w95_max(1, area.h / row_h);
    int last = w95_max(0, cache->matches - page);
    int old = *selected, picked = w95_log_find_row(rows, cache->matches, old);

    if(filter.follow && (!cache->follow || old_matches != cache->matches || rebuild)){
        cache->first = last;
    }

    cache->follow = filter.follow;
    cache->first = w95_clamp(cache->first, 0, last);

    if(last){
        if(w95_widget_under_mouse(ctx, frame) && ctx->input.wheel_y){
            int next = w95_clamp(w95_coord(cache->first - 3LL * ctx->input.wheel_y), 0, last);

            if(next != cache->first){
                cache->first = next;
                ctx->input.wheel_y = 0;
            }
        }

        int bar = w95_min(area.w, ctx->style.scrollbar);
        area.w -= bar;
        w95_scrollbar(ctx, "rows", (s_w95_rect){area.x + area.w, area.y, bar, area.h}, true, &cache->first, cache->matches, page);
    }

    s_w95_action action = w95_interact(ctx, id, area, true);
    int next = picked;

    if(action.released && action.hovered){
        int row = w95_coord((int64_t)cache->first + ((int64_t)ctx->input.my - area.y) / row_h);
        next = row < cache->matches ? row : -1;
    }else if(action.focused && cache->matches){
        next = w95_widget_list_key(ctx, picked, cache->matches, page);
    }

    if(next >= 0 && next != picked){
        w95_widget_reveal(&cache->first, next, page, cache->matches);
    }

    *selected = next < 0 ? -1 : rows ? rows[next] : next;

    if(action.focused && ctx->input.ctrl && ctx->input.key[W95_KEY_C] && *selected >= 0 && ctx->platform.set_clipboard){
        s_w95_log_entry row = entry(*selected, user);
        ctx->platform.set_clipboard(ctx->platform.user, row.text ? row.text : "");
    }

    if(w95_push_clip(ctx, area)){
        int skip = w95_max(0, w95_coord((int64_t)ctx->clip.y - area.y)) / row_h;
        int64_t bottom = (int64_t)ctx->clip.y + ctx->clip.h;

        for(int i = w95_coord((int64_t)cache->first + skip); i < cache->matches && ctx->clip.w && ctx->clip.h; ++i){
            int64_t y = area.y + (int64_t)(i - cache->first) * row_h;

            if(y >= bottom){
                break;
            }

            w95_log_draw_row(ctx, (s_w95_rect){area.x, (int)y, area.w, row_h}, entry(rows ? rows[i] : i, user), i == next, action.focused);
        }

        w95_pop_clip(ctx);
    }

    w95_pop_id(ctx);

    return *selected != old;
}

/*========================================================================*/

//<----- UTF-8 edit fields keep byte offsets at code point boundaries.
typedef struct{
    size_t caret;
    size_t anchor;
    int x_scroll;
    int first_line;
} s_w95_edit_view;

/*========================================================================*/

static size_t w95_edit_line_start(const char *text, size_t pos){
    while(pos && text[pos - 1] != '\n'){
        --pos;
    }

    return pos;
}

/*========================================================================*/

static size_t w95_edit_line_end(const char *text, size_t n, size_t pos){
    const char *end = memchr(text + pos, '\n', n - pos);

    return end ? (size_t)(end - text) : n;
}

/*========================================================================*/

static size_t w95_edit_find_line(const char *text, size_t n, int row){
    size_t pos = 0;

    while(row-- > 0 && pos < n){
        pos = w95_edit_line_end(text, n, pos);

        if(pos < n){
            ++pos;
        }
    }

    return pos;
}

/*========================================================================*/

static int w95_edit_count_lines(const char *text, size_t n){
    int lines = 1;

    for(size_t i = 0; i < n && lines < INT_MAX; ++i){
        if(text[i] == '\n'){
            ++lines;
        }
    }

    return lines;
}

/*========================================================================*/

static size_t w95_edit_pick_x(s_w95 *ctx, const char *text, size_t n, size_t start, int x){
    size_t pos = start;

    while(pos < n && text[pos] != '\n'){
        size_t next = w95_widget_next(text, n, pos);
        int glyph = w95_text_width_n(ctx, text + pos, next - pos);

        if(x < (glyph + 1) / 2){
            break;
        }

        x -= glyph;
        pos = next;
    }

    return pos;
}

/*========================================================================*/

static size_t w95_edit_copy(const char *src, size_t len, char *dst, size_t room, bool multiline){
    size_t n = 0, i = 0;

    while(i < len){
        size_t j = w95_widget_next(src, len, i);
        unsigned char c = (unsigned char)src[i];
        size_t bytes = j - i;

        if(c >= 32 || (c == '\n' && multiline)){
            if(bytes > room - n){
                break;
            }

            if(dst){
                memcpy(dst + n, src + i, bytes);
            }

            n += bytes;
        }

        i = j;
    }

    return n;
}

/*========================================================================*/

static bool w95_edit_replace(char *buf, size_t capacity, size_t *len, s_w95_edit_view *v, const char *src, size_t bytes, bool multiline){
    size_t lo = v->caret < v->anchor ? v->caret : v->anchor;
    size_t hi = v->caret > v->anchor ? v->caret : v->anchor;
    size_t room = capacity - 1 - (*len - (hi - lo));
    size_t insert = w95_edit_copy(src, bytes, NULL, room, multiline);

    if((bytes && !insert) || (!insert && lo == hi)){
        return false;
    }

    memmove(buf + lo + insert, buf + hi, *len - hi + 1);
    w95_edit_copy(src, bytes, buf + lo, insert, multiline);
    *len = *len - (hi - lo) + insert;
    v->caret = v->anchor = lo + insert;

    return true;
}

/*========================================================================*/

static void w95_edit_move(s_w95 *ctx, const char *buf, size_t n, s_w95_edit_view *v){
    size_t cursor = v->caret;
    const bool *key = ctx->input.key;

    if(key[W95_KEY_LEFT]){
        if(!ctx->input.shift && v->anchor != cursor){
            cursor = v->anchor < cursor ? v->anchor : cursor;
        }else{
            cursor = w95_widget_prev(buf, cursor);
        }
    }else if(key[W95_KEY_RIGHT]){
        if(!ctx->input.shift && v->anchor != cursor){
            cursor = v->anchor > cursor ? v->anchor : cursor;
        }else{
            cursor = w95_widget_next(buf, n, cursor);
        }
    }else if(key[W95_KEY_HOME]){
        cursor = ctx->input.ctrl ? 0 : w95_edit_line_start(buf, cursor);
    }else if(key[W95_KEY_END]){
        cursor = ctx->input.ctrl ? n : w95_edit_line_end(buf, n, cursor);
    }else if(key[W95_KEY_UP] || key[W95_KEY_DOWN]){
        size_t line = w95_edit_line_start(buf, cursor);
        int column = w95_text_width_n(ctx, buf + line, cursor - line);
        size_t next = w95_edit_line_end(buf, n, cursor);
        size_t target = key[W95_KEY_UP] ? (line ? w95_edit_line_start(buf, line - 1) : 0) : (next < n ? next + 1 : line);
        cursor = w95_edit_pick_x(ctx, buf, n, target, column);
    }else{
        return;
    }

    v->caret = cursor;

    if(!ctx->input.shift){
        v->anchor = cursor;
    }
}

/*========================================================================*/

static bool w95_edit_keys(s_w95 *ctx, char *buf, size_t capacity, size_t *len, s_w95_edit_view *v, bool multiline, bool masked){
    const bool *key = ctx->input.key;
    w95_edit_move(ctx, buf, *len, v);

    if(ctx->input.ctrl){
        if(key[W95_KEY_A]){
            v->anchor = 0;
            v->caret = *len;
        }else if(!masked && (key[W95_KEY_C] || key[W95_KEY_X]) && ctx->platform.set_clipboard && v->anchor != v->caret){
            size_t lo = v->caret < v->anchor ? v->caret : v->anchor;
            size_t hi = v->caret > v->anchor ? v->caret : v->anchor;
            char save = buf[hi];
            buf[hi] = 0;
            ctx->platform.set_clipboard(ctx->platform.user, buf + lo);
            buf[hi] = save;

            if(key[W95_KEY_X]){
                return w95_edit_replace(buf, capacity, len, v, "", 0, multiline);
            }
        }else if(key[W95_KEY_V] && ctx->platform.get_clipboard){
            const char *clip = ctx->platform.get_clipboard(ctx->platform.user);

            if(clip && *clip){
                return w95_edit_replace(buf, capacity, len, v, clip, strlen(clip), multiline);
            }
        }

        return false;
    }

    if(key[W95_KEY_BACKSPACE] || key[W95_KEY_DELETE]){
        if(v->caret == v->anchor){
            v->anchor = key[W95_KEY_BACKSPACE] ? w95_widget_prev(buf, v->caret) : w95_widget_next(buf, *len, v->caret);
        }

        return w95_edit_replace(buf, capacity, len, v, "", 0, multiline);
    }

    bool changed = false;

    if(ctx->input.text[0]){
        changed = w95_edit_replace(buf, capacity, len, v, ctx->input.text, strlen(ctx->input.text), multiline);
    }

    if(multiline && key[W95_KEY_ENTER] && !strchr(ctx->input.text, '\n')){
        changed |= w95_edit_replace(buf, capacity, len, v, "\n", 1, true);
    }

    return changed;
}

/*========================================================================*/

static void w95_edit_draw(s_w95 *ctx, s_w95_rect r, const char *buf, size_t n, s_w95_edit_view *v, s_w95_action a, bool multiline){
    if(!w95_push_clip(ctx, r)){
        return;
    }

    int line_h = W95_FONT_LINE + 1;
    int x = r.x - v->x_scroll;
    int y = r.y + (multiline ? 0 : (r.h - W95_FONT_LINE) / 2);
    size_t start = w95_edit_find_line(buf, n, v->first_line);
    size_t lo = v->caret < v->anchor ? v->caret : v->anchor;
    size_t hi = v->caret > v->anchor ? v->caret : v->anchor;

    while(y < r.y + r.h){
        size_t end = w95_edit_line_end(buf, n, start);
        size_t sel0 = lo < start ? start : lo;
        size_t sel1 = hi > end ? end : hi;
        bool selected = a.focused && lo < hi && sel0 <= sel1 && (sel0 < sel1 || hi > end);
        s_w95_color ink = a.disabled ? ctx->style.disabled : ctx->style.text;

        if(selected){
            int before = w95_text_width_n(ctx, buf + start, sel0 - start);
            int width = w95_text_width_n(ctx, buf + sel0, sel1 - sel0);
            w95_fill(ctx, (s_w95_rect){x + before, y, width + (hi > end ? 3 : 0), line_h}, ctx->style.selection);
            w95_text_n(ctx, x, y, buf + start, sel0 - start, ink);
            w95_text_n(ctx, x + before, y, buf + sel0, sel1 - sel0, ctx->style.selection_text);
            w95_text_n(ctx, x + before + width, y, buf + sel1, end - sel1, ink);
        }else{
            w95_text_n(ctx, x, y, buf + start, end - start, ink);
        }

        if(a.focused && v->caret >= start && v->caret <= end && !a.disabled){
            int caret_x = x + w95_text_width_n(ctx, buf + start, v->caret - start);
            w95_fill(ctx, (s_w95_rect){caret_x, y, 1, W95_FONT_LINE}, ctx->style.text);
        }

        if(end >= n || !multiline){
            break;
        }

        start = end + 1;
        y += line_h;
    }

    w95_pop_clip(ctx);
}

/*========================================================================*/

static int w95_password_width(const char *buf, size_t bytes, int advance){
    int64_t width = 0;

    for(size_t i = 0; i < bytes; i = w95_widget_next(buf, bytes, i)){
        width += advance;
    }

    return w95_coord(width);
}

/*========================================================================*/

static size_t w95_password_pick(const char *buf, size_t bytes, int advance, int x){
    size_t pos = 0;

    while(pos < bytes && x >= (advance + 1) / 2){
        pos = w95_widget_next(buf, bytes, pos);
        x -= advance;
    }

    return pos;
}

/*========================================================================*/

static void w95_password_draw(s_w95 *ctx, s_w95_rect r, const char *buf, size_t bytes, const s_w95_edit_view *v, s_w95_action a, int advance){
    if(!w95_push_clip(ctx, r)){
        return;
    }

    int x = r.x - v->x_scroll;
    int y = r.y + (r.h - W95_FONT_LINE) / 2;
    size_t lo = v->caret < v->anchor ? v->caret : v->anchor;
    size_t hi = v->caret > v->anchor ? v->caret : v->anchor;

    for(size_t i = 0; i < bytes && x < r.x + r.w; i = w95_widget_next(buf, bytes, i)){
        bool selected = a.focused && i >= lo && i < hi;

        if(x + advance > r.x){
            if(selected){
                w95_fill(ctx, (s_w95_rect){x, y, advance, W95_FONT_LINE}, ctx->style.selection);
            }

            w95_text(ctx, x, y, "*", selected ? ctx->style.selection_text : a.disabled ? ctx->style.disabled : ctx->style.text);
        }

        x += advance;
    }

    if(a.focused && !a.disabled){
        x = r.x - v->x_scroll + w95_password_width(buf, v->caret, advance);
        w95_fill(ctx, (s_w95_rect){x, y, 1, W95_FONT_LINE}, ctx->style.text);
    }

    w95_pop_clip(ctx);
}

/*========================================================================*/

static bool w95_widget_edit(s_w95 *ctx, s_w95_id id, char *buf, size_t capacity, bool multiline, bool masked, bool *focused){
    s_w95_edit_view *v = w95_state(ctx, id, sizeof(*v));
    if(!v || !buf || !capacity){
        return false;
    }

    char *end = memchr(buf, '\0', capacity);
    size_t n = end ? (size_t)(end - buf) : capacity - 1;
    buf[n] = 0;
    int line_h = W95_FONT_LINE + 1;
    s_w95_rect r = w95_place(ctx, 0, multiline ? 4 * line_h + 6 : ctx->style.control_h);
    w95_fill(ctx, r, ctx->disabled ? ctx->style.face : ctx->style.field);
    w95_bevel(ctx, r, true);
    r = w95_inset(r, 3);
    int lines = multiline ? w95_edit_count_lines(buf, n) : 1;
    int page = w95_max(1, r.h / line_h);
    v->first_line = w95_clamp(v->first_line, 0, lines - page);

    if(multiline && lines > page){
        int scrollbar = w95_min(r.w, ctx->style.scrollbar);
        r.w -= scrollbar;

        if(w95_widget_under_mouse(ctx, r) && ctx->input.wheel_y){
            v->first_line = w95_clamp(w95_coord((int64_t)v->first_line - 3LL * ctx->input.wheel_y), 0, lines - page);
            ctx->input.wheel_y = 0;
        }

        w95_scrollbar(ctx, "edit-scroll", (s_w95_rect){r.x + r.w, r.y, scrollbar, r.h}, true, &v->first_line, lines, page);
    }

    s_w95_action a = w95_interact(ctx, id, r, true);
    *focused = a.focused;
    v->caret = v->caret > n ? n : v->caret;
    v->anchor = v->anchor > n ? n : v->anchor;

    while(v->caret && ((unsigned char)buf[v->caret] & 0xc0u) == 0x80u){
        --v->caret;
    }

    while(v->anchor && ((unsigned char)buf[v->anchor] & 0xc0u) == 0x80u){
        --v->anchor;
    }

    size_t previous = v->caret;
    int advance = masked ? w95_max(1, w95_text_width(ctx, "*")) : 0;
    if(a.hovered){
        w95_set_cursor(ctx, W95_CURSOR_TEXT);
    }

    if(a.pressed || a.held){
        int row = multiline ? w95_clamp(v->first_line + (ctx->input.my - r.y) / line_h, 0, lines - 1) : 0;
        size_t start = w95_edit_find_line(buf, n, row);
        int x = ctx->input.mx - r.x + v->x_scroll;
        size_t pos = masked ? w95_password_pick(buf, n, advance, x) : w95_edit_pick_x(ctx, buf, n, start, x);

        if(a.pressed && ctx->double_click){
            size_t left = pos, right = pos;

            while(left && (unsigned char)buf[left - 1] > 32){
                left = w95_widget_prev(buf, left);
            }

            while(right < n && (unsigned char)buf[right] > 32){
                right = w95_widget_next(buf, n, right);
            }

            v->anchor = left;
            v->caret = right;
        }else if(a.pressed || ctx->input.mx != ctx->click_x || ctx->input.my != ctx->click_y){
            v->caret = pos;

            if(a.pressed && !ctx->input.shift){
                v->anchor = pos;
            }
        }
    }

    bool changed = a.focused && !a.disabled && w95_edit_keys(ctx, buf, capacity, &n, v, multiline, masked);

    if(a.focused && (a.pressed || changed || previous != v->caret)){
        size_t start = w95_edit_line_start(buf, v->caret);
        int x = masked ? w95_password_width(buf, v->caret, advance) : w95_text_width_n(ctx, buf + start, v->caret - start);
        v->x_scroll = w95_clamp(v->x_scroll, w95_max(0, x - r.w + 2), x);
        int row = multiline ? w95_edit_count_lines(buf, start) - 1 : 0;
        lines = multiline ? w95_edit_count_lines(buf, n) : 1;
        w95_widget_reveal(&v->first_line, row, page, lines);
    }

    if(masked){
        w95_password_draw(ctx, r, buf, n, v, a, advance);
    }else{
        w95_edit_draw(ctx, r, buf, n, v, a, multiline);
    }

    return changed;
}

/*========================================================================*/

bool w95_edit(s_w95 *ctx, const char *label, char *buffer, size_t capacity, bool multiline){
    bool focused = false;

    return w95_widget_edit(ctx, w95_id(ctx, label), buffer, capacity, multiline, false, &focused);
}

/*========================================================================*/

bool w95_password(s_w95 *ctx, const char *label, char *buffer, size_t capacity){
    bool focused = false;

    return w95_widget_edit(ctx, w95_id(ctx, label), buffer, capacity, false, true, &focused);
}

typedef struct{
    char text[64];
    bool editing;
} s_w95_number_view;

/*========================================================================*/

static bool w95_widget_number(s_w95 *ctx, s_w95_id id, int *integer, float *real, bool refresh){
    s_w95_number_view *v = w95_state(ctx, w95_mix(id ^ UINT64_C(0xb71a)), sizeof(*v));

    if(!v){
        return false;
    }

    if(refresh || !v->editing || ctx->focus != id){
        if(integer){
            snprintf(v->text, sizeof(v->text), "%d", *integer);
        }else{
            snprintf(v->text, sizeof(v->text), "%.9g", (double)*real);
        }
    }

    bool changed = w95_widget_edit(ctx, id, v->text, sizeof(v->text), false, false, &v->editing);
    if(!changed){
        return false;
    }

    char *end = NULL;
    int saved_errno = errno;
    errno = 0;

    if(integer){
        long result = strtol(v->text, &end, 10);
        bool valid = !errno && end != v->text && !*end && result >= INT_MIN && result <= INT_MAX;
        errno = saved_errno;

        if(valid && *integer != (int)result){
            *integer = (int)result;
            return true;
        }
    }else{
        float result = strtof(v->text, &end);
        bool valid = !errno && isfinite(result) && end != v->text && !*end;
        errno = saved_errno;

        if(valid && *real != result){
            *real = result;
            return true;
        }
    }

    return false;
}

/*========================================================================*/

bool w95_input_int(s_w95 *ctx, const char *label, int *value){
    return ctx && value && w95_widget_number(ctx, w95_id(ctx, label), value, NULL, false);
}

/*========================================================================*/

bool w95_input_float(s_w95 *ctx, const char *label, float *value){
    return ctx && value && w95_widget_number(ctx, w95_id(ctx, label), NULL, value, false);
}

/*========================================================================*/

static int w95_stepper_arrows(s_w95 *ctx, s_w95_id id, s_w95_rect r, int arrow_width){
    int top = r.h / 2;
    s_w95_rect up = {w95_coord((int64_t)r.x + r.w - arrow_width), r.y, arrow_width, top};
    s_w95_rect down = {up.x, w95_coord((int64_t)r.y + top), arrow_width, r.h - top};
    bool plus = w95_widget_arrow_button(ctx, "increment", up, 0, -1);
    bool minus = w95_widget_arrow_button(ctx, "decrement", down, 0, 1);
    int direction = (int)plus - (int)minus;

    if(direction){
        ctx->focus = id;
        ctx->focus_owner = ctx->owner;
    }else if(!ctx->disabled && ctx->focus == id && w95_wm_keys(ctx)){
        direction = (int)ctx->input.key[W95_KEY_UP] - (int)ctx->input.key[W95_KEY_DOWN];
    }

    return direction;
}

/*========================================================================*/

static bool w95_widget_stepper(s_w95 *ctx, const char *label, int *integer, float *real, double minimum, double maximum, double step){
    if(!ctx || !label || (!integer && !real) || !(step > 0) || minimum > maximum || !isfinite(minimum) || !isfinite(maximum) || !isfinite(step)){
        return false;
    }

    s_w95_rect r = w95_place(ctx, 0, ctx->style.control_h);

    if(!w95_begin_container(ctx, label, r, 0)){
        return false;
    }

    s_w95_id id = w95_id(ctx, "number");
    int arrow_width = w95_min(r.w / 2, ctx->style.scrollbar);
    int direction = w95_stepper_arrows(ctx, id, r, arrow_width);
    double before = integer ? (double)*integer : (double)*real;

    if(!ctx->disabled){
        double current = fmin(maximum, fmax(minimum, before));
        double next = fmin(maximum, fmax(minimum, current + direction * step));

        if(integer){
            *integer = (int)next;
        }else{
            *real = (float)next;
        }
    }

    w95_next_rect(ctx, (s_w95_rect){0, 0, r.w - arrow_width, r.h});

    if(w95_widget_number(ctx, id, integer, real, direction != 0)){
        if(integer){
            *integer = w95_clamp(*integer, (int)minimum, (int)maximum);
        }else{
            *real = (float)fmin(maximum, fmax(minimum, *real));
        }
    }

    w95_end_container(ctx);

    return !ctx->disabled && before != (integer ? (double)*integer : (double)*real);
}

/*========================================================================*/

bool w95_stepper_int(s_w95 *ctx, const char *label, int *value, int minimum, int maximum, int step){
    return w95_widget_stepper(ctx, label, value, NULL, minimum, maximum, step);
}

/*========================================================================*/

bool w95_stepper_float(s_w95 *ctx, const char *label, float *value, float minimum, float maximum, float step){
    return w95_widget_stepper(ctx, label, NULL, value, minimum, maximum, step);
}

/*========================================================================*/

bool w95_color_picker(s_w95 *ctx, const char *label, s_w95_color *color, bool edit_alpha){
    if(!ctx || !label || !color || !w95_push_id(ctx, label)){
        return false;
    }

    static const char *const names[] = {"Red", "Green", "Blue", "Alpha"};
    static const s_w95_color presets[] = {0x000000ffu, 0xffffffffu, 0x808080ffu, 0x800000ffu, 0x008000ffu, 0x000080ffu, 0x008080ffu, 0x800080ffu};
    s_w95_color before = *color;
    s_w95_id id = w95_id(ctx, "picker");
    s_w95_rect r = w95_place(ctx, 0, ctx->style.control_h);
    s_w95_action a = w95_interact(ctx, id, r, true);
    bool open = w95_popup_is_open(ctx, id);

    if(open && ctx->disabled){
        w95_popup_close(ctx);
    }else if(!open && a.clicked){
        w95_popup_open(ctx, id);
    }

    w95_fill(ctx, r, ctx->style.face);
    w95_bevel(ctx, r, a.held || open);
    s_w95_rect content = w95_inset(r, 4);
    int side = w95_min(content.h, content.w);
    s_w95_rect swatch = {content.x, content.y, side, side};
    w95_fill(ctx, swatch, ctx->style.light);
    w95_fill(ctx, swatch, edit_alpha ? *color : *color | 255u);
    w95_outline(ctx, swatch, ctx->style.shadow);
    content.x += side + ctx->style.spacing;
    content.w = w95_max(0, content.w - side - ctx->style.spacing);
    char hex[12];
    snprintf(hex, sizeof(hex), edit_alpha ? "#%08lX" : "#%06lX", (unsigned long)(edit_alpha ? *color : *color >> 8));
    w95_widget_run(ctx, content, hex, strlen(hex), W95_LEFT, ctx->style.text, ctx->disabled);

    if(a.focused && !open){
        w95_focus_ring(ctx, w95_inset(r, 2));
    }

    int h = ctx->style.control_h, gap = ctx->style.spacing, pad = ctx->style.padding;
    int count = edit_alpha ? 4 : 3;
    s_w95_rect panel;

    if(w95_popup_begin(ctx, id, r, 254, 2 * pad + 4 * h + 3 * gap, &panel)){
        w95_fill(ctx, panel, ctx->style.face);
        w95_bevel(ctx, panel, false);

        if(w95_begin_container(ctx, "color controls", panel, pad)){
            s_w95_rect colors = w95_place(ctx, 0, h);
            int preset_count = (int)(sizeof(presets) / sizeof(presets[0]));

            for(int i = 0; i < preset_count; ++i){
                int left = colors.w * i / preset_count, right = colors.w * (i + 1) / preset_count;
                s_w95_rect box = {colors.x + left, colors.y, right - left, h};
                s_w95_action preset = w95_interact(ctx, w95_id(ctx, "preset"), box, true);
                w95_fill(ctx, box, ctx->style.face);
                w95_bevel(ctx, box, preset.held);
                w95_fill(ctx, w95_inset(box, 4), presets[i]);

                if(preset.focused){
                    w95_focus_ring(ctx, w95_inset(box, 2));
                }

                if(preset.clicked){
                    *color = (presets[i] & 0xffffff00u) | (*color & 255u);
                }
            }

            int width = w95_available(ctx).w;

            for(int i = 0; i < count; ++i){
                int left = width * i / count, span = width * (i + 1) / count - left;
                int shift = 24 - 8 * i;
                int channel = (int)((*color >> shift) & 255u);
                w95_next_rect(ctx, (s_w95_rect){left, h + gap, span, h});
                w95_label(ctx, names[i]);
                w95_next_rect(ctx, (s_w95_rect){left, 2 * (h + gap), w95_max(0, span - 2), h});

                if(w95_stepper_int(ctx, names[i], &channel, 0, 255, 1)){
                    *color = (*color & ~(0xffu << shift)) | ((s_w95_color)channel << shift);
                }
            }

            if(w95_button(ctx, "Done")){
                w95_popup_close(ctx);
            }

            w95_end_container(ctx);
        }

        w95_popup_end(ctx);
    }

    w95_pop_id(ctx);
    return before != *color;
}

typedef struct{
    s_w95_list_view list;
    bool filter;
    bool was_open;
} s_w95_edit_combo_view;

/*========================================================================*/

static bool w95_combo_prefix(const char *item, const char *prefix){
    while(*prefix){
        unsigned char a = (unsigned char)*item++, b = (unsigned char)*prefix++;
        a = a >= 'A' && a <= 'Z' ? (unsigned char)(a + 'a' - 'A') : a;
        b = b >= 'A' && b <= 'Z' ? (unsigned char)(b + 'a' - 'A') : b;

        if(a != b){
            return false;
        }
    }

    return true;
}

/*========================================================================*/

bool w95_edit_combo(s_w95 *ctx, const char *label, char *buffer, size_t capacity, const char *const *items, int count, int *selected, bool allow_custom){
    if(!ctx || !label || !buffer || !capacity || !selected || count < 0 || (count && !items)){
        return false;
    }

    s_w95_rect r = w95_place(ctx, 0, ctx->style.control_h);

    if(!w95_begin_container(ctx, label, r, 0)){
        return false;
    }

    s_w95_id id = w95_id(ctx, "suggestions"), edit = w95_id(ctx, "editor");
    s_w95_edit_combo_view *view = w95_state(ctx, id, sizeof(*view));

    if(!view){
        w95_end_container(ctx);
        return false;
    }

    int old = *selected;
    bool open = w95_popup_is_open(ctx, id);
    bool focus = false, changed = false;
    int arrow_w = w95_min(r.w, ctx->style.scrollbar);
    s_w95_rect arrow = {r.x + r.w - arrow_w, r.y, arrow_w, r.h};
    s_w95_rect field = {r.x, r.y, r.w - arrow_w, r.h};
    bool editing = ctx->focus == edit || open || (ctx->input.pressed[W95_MOUSE_LEFT] && w95_widget_under_mouse(ctx, field));
    char *text = buffer;

    if(!memchr(buffer, 0, capacity)){
        buffer[capacity - 1] = 0;
    }

    if(*selected < 0 || *selected >= count || !items[*selected] || strlen(items[*selected]) >= capacity){
        *selected = -1;
    }

    if(!allow_custom){
        const char *accepted = *selected >= 0 ? items[*selected] : "";

        if(strcmp(buffer, accepted)){
            memmove(buffer, accepted, strlen(accepted) + 1u);
            changed = true;
        }

        if(editing && !ctx->disabled){
            ctx->combo_draft = w95_grow(ctx, ctx->combo_draft, capacity, &ctx->combo_draft_cap, 1);

            if(ctx->combo_draft_cap < capacity){
                w95_end_container(ctx);
                return changed;
            }

            text = ctx->combo_draft;

            if(ctx->combo_editor != edit || (view->was_open && !open)){
                memcpy(text, buffer, strlen(buffer) + 1u);
                ctx->combo_editor = edit;
            }

            text[capacity - 1] = 0;
        }else if(ctx->combo_editor == edit){
            ctx->combo_editor = 0;
        }
    }

    bool arrow_clicked = w95_widget_arrow_button(ctx, "open", arrow, 0, 1);
    s_w95_id parent = ctx->owner;

    if(open){
        //<----- route typing to the anchor editor while the suggestion panel owns keyboard input.
        ctx->owner = id;
    }

    w95_next_rect(ctx, (s_w95_rect){0, 0, field.w, field.h});
    bool typed = w95_widget_edit(ctx, edit, text, capacity, false, false, &focus);
    ctx->owner = parent;
    bool open_keys = focus && ctx->input.key[W95_KEY_DOWN];
    bool opened = !open && (typed || arrow_clicked || open_keys) && count && !ctx->disabled && !ctx->wm.in_popup;

    if(allow_custom && (typed || (*selected >= 0 && strcmp(buffer, items[*selected])))){
        *selected = -1;
        changed |= typed;
    }

    if(opened){
        ctx->focus = edit;
        ctx->focus_owner = parent;
        w95_popup_open(ctx, id);
        open = w95_popup_is_open(ctx, id);
        view->filter = typed;
    }

    if(typed){
        view->filter = true;
    }

    if(open && (ctx->disabled || !count)){
        w95_popup_close(ctx);
        open = false;
    }

    if(open){
        int matches = 0, current = -1;
        ctx->combo_rows = w95_grow(ctx, ctx->combo_rows, (size_t)count, &ctx->combo_row_cap, sizeof(*ctx->combo_rows));

        if((size_t)count <= ctx->combo_row_cap){
            for(int i = 0; i < count; ++i){
                if(items[i] && (!view->filter || w95_combo_prefix(items[i], text)) && strlen(items[i]) < capacity){
                    if(i == *selected || (typed && !strcmp(items[i], text))){
                        current = matches;
                    }

                    ctx->combo_rows[matches++] = i;
                }
            }
        }

        if(typed || opened){
            view->list.candidate = current >= 0 ? current : !allow_custom && matches ? 0 : -1;
            view->list.first = w95_max(0, view->list.candidate - 7);
        }

        view->list.candidate = w95_clamp(view->list.candidate, -1, matches - 1);
        s_w95_rect panel;
        int height = 2 + w95_max(1, w95_min(matches, 8)) * ctx->style.row_h;

        if(!matches && allow_custom){
            w95_popup_close(ctx);
        }else if(w95_popup_begin(ctx, id, r, r.w, height, &panel)){
            //<----- spaces belong to the editor. enter or a list click accepts the highlighted row.
            bool space = ctx->input.key[W95_KEY_SPACE];
            ctx->input.key[W95_KEY_SPACE] = false;
            bool commit = w95_widget_list(ctx, panel, w95_id(ctx, "matches"), items, ctx->combo_rows, matches, &view->list.candidate, &view->list, NULL, true, opened);
            ctx->input.key[W95_KEY_SPACE] = space;

            if(!matches){
                w95_widget_caption(ctx, w95_inset(panel, 2), "No matches", W95_LEFT, true);
            }

            w95_popup_end(ctx);

            if(commit){
                if(view->list.candidate >= 0){
                    *selected = ctx->combo_rows[view->list.candidate];
                    const char *item = items[*selected];
                    changed |= strcmp(buffer, item) != 0;
                    memmove(buffer, item, strlen(item) + 1u);
                }

                ctx->input.key[W95_KEY_ENTER] = false;
                w95_popup_close(ctx);
                ctx->combo_editor = 0;
            }
        }
    }

    view->was_open = w95_popup_is_open(ctx, id);
    w95_end_container(ctx);

    return changed || *selected != old;
}

/*========================================================================*/

static int w95_command_menu(s_w95 *ctx, s_w95_id id, s_w95_rect anchor, const s_w95_menu *entries, int count, bool request, bool keyboard){
    bool open = w95_popup_is_open(ctx, id);

    if(!entries || count <= 0 || ctx->disabled){
        if(open){
            w95_popup_close(ctx);
        }

        return 0;
    }
    if(!open && (!request || ctx->wm.in_popup)){
        return 0;
    }

    s_w95_menu root = {.children = entries, .count = count};
    int command = 0;

    if(!open){
        w95_menu_select_top(ctx, id, 0, &root, keyboard);
        ctx->wm.context_menu = true;
    }else{
        command = w95_menu_keys(ctx, id, &root, 1);
    }

    if(w95_popup_is_open(ctx, id)){
        ctx->wm.menu_bar = (s_w95_rect){0};
        command = w95_menu_panels(ctx, &root, anchor);
    }

    return command;
}

/*========================================================================*/

static int w95_command_button(s_w95 *ctx, s_w95_rect rect, const s_w95_tool *tool, bool split, bool key_by_command){
    const s_w95_menu *item = &tool->action;
    const char *caption = tool->caption ? tool->caption : item->label;

    if(!item->label || !w95_push_id(ctx, item->label)){
        return 0;
    }

    if(key_by_command){
        ctx->path[ctx->id_depth - 1] = w95_mix(ctx->path[ctx->id_depth - 1] ^ (uint32_t)item->command);
    }

    bool disabled = ctx->disabled;
    ctx->disabled |= (item->flags & W95_MENU_DISABLED) != 0;
    int arrow_w = split ? w95_min(rect.w, ctx->style.scrollbar) : 0;
    s_w95_rect main = {rect.x, rect.y, rect.w - arrow_w, rect.h};
    s_w95_action a = w95_interact(ctx, w95_id(ctx, "default"), main, true);
    w95_fill(ctx, main, ctx->style.face);
    w95_bevel(ctx, main, a.held || (item->flags & W95_MENU_CHECKED));
    s_w95_rect face = w95_inset(main, 3);

    if(tool->image.texture){
        size_t bytes = tool->icon_only ? 0u : w95_visible(caption);
        w95_widget_image(ctx, face, tool->image, caption, bytes, W95_CENTER, ctx->style.text, a.disabled);
    }else{
        w95_widget_caption(ctx, face, caption, W95_CENTER, a.disabled);
    }

    if(a.focused){
        w95_focus_ring(ctx, face);
    }

    w95_tooltip(ctx, tool->tooltip);
    int command = a.clicked ? item->command : 0;

    if(split){
        s_w95_id id = w95_id(ctx, "commands");
        s_w95_rect arrow = {rect.x + main.w, rect.y, arrow_w, rect.h};
        bool has_menu = w95_menu_children(item);
        s_w95_action b = w95_interact(ctx, id, arrow, has_menu);
        w95_fill(ctx, arrow, ctx->style.face);
        w95_bevel(ctx, arrow, b.held || w95_popup_is_open(ctx, id));
        w95_arrow(ctx, arrow, 0, 1, has_menu && !b.disabled ? ctx->style.text : ctx->style.disabled);

        if(b.focused){
            w95_focus_ring(ctx, w95_inset(arrow, 2));
        }

        bool keys = (a.focused || b.focused) && ctx->input.key[W95_KEY_DOWN];
        bool request = b.clicked || keys || (a.clicked && !item->command);
        int chosen = w95_command_menu(ctx, id, rect, item->children, item->count, request, !a.released && !b.released);

        if(chosen){
            command = chosen;
        }
    }

    ctx->disabled = disabled;
    w95_pop_id(ctx);

    return command;
}

/*========================================================================*/

int w95_split_button(s_w95 *ctx, const char *label, int default_command, const s_w95_menu *entries, int count){
    if(!ctx || !label){
        return 0;
    }

    s_w95_tool tool = {.action = {.label = label, .command = default_command, .children = entries, .count = count}};
    int width = w95_text_width_n(ctx, label, w95_visible(label)) + 2 * ctx->style.padding + ctx->style.scrollbar + 6;

    return w95_command_button(ctx, w95_place(ctx, width, ctx->style.control_h), &tool, true, false);
}

/*========================================================================*/

static int w95_toolbar_width(s_w95 *ctx, const s_w95_tool *tool){
    if(tool->action.flags & W95_MENU_SEPARATOR){
        return 7;
    }

    const char *label = tool->caption ? tool->caption : tool->action.label ? tool->action.label : "";
    int64_t width = tool->icon_only && tool->image.texture ? 0 : w95_text_width_n(ctx, label, w95_visible(label));

    if(tool->image.texture){
        width += w95_max(0, tool->image.width) + (width ? (int64_t)ctx->style.spacing : 0);
    }

    return w95_coord(width + 2LL * ctx->style.padding + 6 + (w95_menu_children(&tool->action) ? ctx->style.scrollbar : 0));
}

/*========================================================================*/

static int w95_toolbar_overflow(s_w95 *ctx, s_w95_rect rect, const s_w95_tool *tools, int count){
    s_w95_id id = w95_id(ctx, "overflow");
    s_w95_action a = w95_interact(ctx, id, rect, true);
    w95_fill(ctx, rect, ctx->style.face);
    w95_bevel(ctx, rect, a.held || w95_popup_is_open(ctx, id));
    w95_widget_caption(ctx, rect, ">>", W95_CENTER, a.disabled);

    if(a.focused){
        w95_focus_ring(ctx, w95_inset(rect, 2));
    }

    bool request = a.clicked || (a.focused && ctx->input.key[W95_KEY_DOWN]);

    if(!request && !w95_popup_is_open(ctx, id)){
        return 0;
    }

    //<----- each hidden split retains its default action as the first entry in its submenu.
    size_t needed = (size_t)count;

    for(int i = 0; i < count; ++i){
        const s_w95_menu *item = &tools[i].action;

        if(item->command && w95_menu_children(item)){
            if(item->count > INT_MAX - 2 || (size_t)item->count + 2u > SIZE_MAX - needed){
                ctx->error = "toolbar menu too large";
                return 0;
            }

            needed += (size_t)item->count + 2u;
        }
    }

    ctx->toolbar_menu = w95_grow(ctx, ctx->toolbar_menu, needed, &ctx->toolbar_menu_cap, sizeof(*ctx->toolbar_menu));

    if(ctx->toolbar_menu_cap < needed){
        return 0;
    }

    s_w95_menu *extra = ctx->toolbar_menu + count;

    for(int i = 0; i < count; ++i){
        s_w95_menu item = tools[i].action;

        if(tools[i].caption){
            item.label = tools[i].caption;
            item.flags |= W95_MENU_LITERAL;
        }

        ctx->toolbar_menu[i] = item;

        if(item.command && w95_menu_children(&item)){
            ctx->toolbar_menu[i].children = extra;
            ctx->toolbar_menu[i].count = item.count + 2;
            *extra++ = (s_w95_menu){.label = item.label, .command = item.command, .flags = item.flags};
            *extra++ = (s_w95_menu){.flags = W95_MENU_SEPARATOR};
            memcpy(extra, item.children, (size_t)item.count * sizeof(*extra));
            extra += item.count;
        }
    }

    return w95_command_menu(ctx, id, rect, ctx->toolbar_menu, count, request, !a.released);
}

/*========================================================================*/

int w95_toolbar(s_w95 *ctx, const char *label, s_w95_rect rect, const s_w95_tool *tools, int count){
    if(!ctx || !label || count < 0 || (count && !tools) || !w95_begin_container(ctx, label, rect, 0)){
        return 0;
    }

    w95_fill(ctx, rect, ctx->style.face);
    w95_bevel(ctx, rect, false);
    s_w95_rect row = w95_inset(rect, 3);
    int overflow_w = w95_min(row.w, ctx->style.control_h);
    int64_t total = 0;

    for(int i = 0; i < count && total <= row.w; ++i){
        total += w95_toolbar_width(ctx, &tools[i]);
    }

    int room = total <= row.w ? row.w : row.w - overflow_w;
    int command = 0;

    for(int i = 0; i < count; ++i){
        int width = w95_toolbar_width(ctx, &tools[i]);

        if(width > room){
            row.x += row.w - overflow_w;
            row.w = overflow_w;

            while(i < count && (tools[i].action.flags & W95_MENU_SEPARATOR)){
                ++i;
            }

            if(i < count){
                int pick = w95_toolbar_overflow(ctx, row, tools + i, count - i);

                if(pick){
                    command = pick;
                }
            }

            break;
        }

        s_w95_rect button = {row.x, row.y, width, row.h};

        if(tools[i].action.flags & W95_MENU_SEPARATOR){
            w95_fill(ctx, (s_w95_rect){button.x + 3, button.y + 2, 1, w95_max(0, button.h - 4)}, ctx->style.shadow);
        }else{
            int pick = w95_command_button(ctx, button, &tools[i], w95_menu_children(&tools[i].action), true);

            if(pick){
                command = pick;
            }
        }

        row.x += width;
        row.w -= width;
        room -= width;
    }

    w95_end_container(ctx);

    return command;
}

/*========================================================================*/

static int w95_breadcrumb_choices(s_w95 *ctx, s_w95_rect r, const s_w95_breadcrumb *path, int hidden){
    const s_w95_breadcrumb *part = path;
    s_w95_id id = w95_id(ctx, hidden ? "ancestors" : "siblings");
    s_w95_action a = w95_interact(ctx, id, r, true);
    bool open = w95_popup_is_open(ctx, id);
    bool request = a.clicked || (a.focused && ctx->input.key[W95_KEY_DOWN]);

    if(a.hovered || open || a.held){
        w95_bevel(ctx, r, open || a.held);
    }

    if(hidden){
        w95_widget_caption(ctx, r, "...", W95_CENTER, a.disabled);
    }else{
        w95_arrow(ctx, r, open ? 0 : 1, open ? 1 : 0, a.disabled ? ctx->style.disabled : ctx->style.text);
    }

    if(a.focused){
        w95_focus_ring(ctx, w95_inset(r, 2));
    }

    if(ctx->disabled && open){
        w95_popup_close(ctx);
        return -1;
    }
    if(!open && (!request || ctx->disabled || ctx->wm.in_popup)){
        return -1;
    }

    s_w95_list_view *view = w95_state(ctx, id, sizeof(*view));

    if(!view){
        return -1;
    }

    int count = hidden ? hidden : part->sibling_count;
    const char *const *names = part->siblings;

    if(hidden){
        ctx->path_names = w95_grow(ctx, ctx->path_names, (size_t)hidden, &ctx->path_names_cap, sizeof(*ctx->path_names));

        if(ctx->path_names_cap < (size_t)hidden){
            return -1;
        }

        for(int i = 0; i < hidden; ++i){
            ctx->path_names[i] = path[i].label;
        }

        names = ctx->path_names;
    }

    if(!open){
        view->candidate = 0;
        view->first = 0;

        if(!hidden){
            for(int i = 0; i < count; ++i){
                if(part->sibling_ids[i] == part->directory){
                    view->candidate = i;
                    break;
                }
            }
        }

        w95_popup_open(ctx, id);
    }

    int width = 100;

    for(int i = 0; i < count; ++i){
        width = w95_max(width, w95_coord((int64_t)w95_text_width(ctx, names[i]) + ctx->style.scrollbar + 8));
    }

    s_w95_rect panel;
    view->candidate = w95_clamp(view->candidate, 0, count - 1);

    if(w95_popup_begin(ctx, id, r, width, 2 + w95_min(8, count) * ctx->style.row_h, &panel)){
        bool commit = w95_widget_list(ctx, panel, w95_id(ctx, "choices"), names, NULL, count, &view->candidate, view, NULL, true, !open);
        w95_popup_end(ctx);

        if(commit){
            ctx->input.key[W95_KEY_ENTER] = ctx->input.key[W95_KEY_SPACE] = false;
            w95_popup_close(ctx);
            return hidden ? path[view->candidate].directory : part->sibling_ids[view->candidate];
        }
    }

    return -1;
}

/*========================================================================*/

static int w95_breadcrumb_width(s_w95 *ctx, const s_w95_breadcrumb *part, bool last){
    bool arrow = !last || (part->sibling_count > 0 && part->siblings && part->sibling_ids);

    return w95_coord((int64_t)w95_text_width(ctx, part->label) + 2LL * ctx->style.padding + (arrow ? ctx->style.scrollbar : 0));
}

/*========================================================================*/

int w95_breadcrumb_bar(s_w95 *ctx, const char *label, const s_w95_breadcrumb *path, int count){
    if(!ctx || !label || count < 0 || (count && !path)){
        return -1;
    }

    s_w95_rect r = w95_place(ctx, 0, ctx->style.control_h);

    if(!w95_begin_container(ctx, label, r, 0)){
        return -1;
    }

    w95_fill(ctx, r, ctx->style.field);
    w95_bevel(ctx, r, true);
    s_w95_rect row = w95_inset(r, 2);
    int64_t total = 0;

    for(int i = 0; i < count; ++i){
        total += w95_breadcrumb_width(ctx, &path[i], i == count - 1);
    }

    int first = 0, chosen = -1;
    int more = w95_min(row.w, ctx->style.control_h);

    if(total > row.w && count > 1){
        while(first + 1 < count && total > row.w - more){
            total -= w95_breadcrumb_width(ctx, &path[first++], false);
        }

        chosen = w95_breadcrumb_choices(ctx, (s_w95_rect){row.x, row.y, more, row.h}, path, first);
        row.x += more;
        row.w -= more;
    }

    for(int i = first; i < count && row.w > 0; ++i){
        const s_w95_breadcrumb *part = &path[i];
        int width = w95_min(row.w, w95_breadcrumb_width(ctx, part, i == count - 1));
        bool menu = part->sibling_count > 0 && part->siblings && part->sibling_ids;
        int arrow_w = menu || i + 1 < count ? w95_min(width, ctx->style.scrollbar) : 0;
        s_w95_rect face = {row.x, row.y, width - arrow_w, row.h};
        s_w95_action a = w95_interact(ctx, w95_id(ctx, part->label), face, true);

        if(a.hovered || a.held){
            w95_bevel(ctx, face, a.held);
        }

        const char *caption = part->label ? part->label : "";
        w95_widget_run(ctx, face, caption, strlen(caption), W95_CENTER, ctx->style.text, a.disabled);

        if(a.focused){
            w95_focus_ring(ctx, w95_inset(face, 2));
        }

        if(a.clicked){
            chosen = part->directory;
        }

        s_w95_rect arrow = {row.x + face.w, row.y, arrow_w, row.h};

        if(menu && w95_push_id(ctx, caption)){
            int pick = w95_breadcrumb_choices(ctx, arrow, part, 0);

            if(pick >= 0){
                chosen = pick;
            }

            w95_pop_id(ctx);
        }else if(arrow_w){
            w95_arrow(ctx, arrow, 1, 0, ctx->style.shadow);
        }

        row.x += width;
        row.w -= width;
    }

    w95_end_container(ctx);

    if(chosen >= 0){
        ctx->input.key[W95_KEY_ENTER] = ctx->input.key[W95_KEY_SPACE] = false;
    }

    return chosen;
}

/*========================================================================*/

static int w95_date_days(int year, int month){
    static const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    return days[month - 1] + (month == 2 && year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
}

/*========================================================================*/

static s_w95_date w95_date_normalize(s_w95_date date){
    date.year = w95_clamp(date.year, 1, 9999);
    date.month = w95_clamp(date.month, 1, 12);
    date.day = w95_clamp(date.day, 1, w95_date_days(date.year, date.month));

    return date;
}

/*========================================================================*/

static int w95_date_compare(s_w95_date a, s_w95_date b){
    if(a.year != b.year){
        return a.year < b.year ? -1 : 1;
    }
    if(a.month != b.month){
        return a.month < b.month ? -1 : 1;
    }

    return (a.day > b.day) - (a.day < b.day);
}

/*========================================================================*/

static s_w95_date w95_date_limit(s_w95_date date, s_w95_date lo, s_w95_date hi){
    if(w95_date_compare(date, lo) < 0){
        return lo;
    }
    if(w95_date_compare(date, hi) > 0){
        return hi;
    }

    return date;
}

/*========================================================================*/

static s_w95_date w95_date_month(s_w95_date date, int months){
    int index = w95_clamp((date.year - 1) * 12 + date.month - 1 + months, 0, 9999 * 12 - 1);
    date.year = index / 12 + 1;
    date.month = index % 12 + 1;

    return w95_date_normalize(date);
}

/*========================================================================*/

static s_w95_date w95_date_move(s_w95_date date, int days){
    int last = w95_date_days(date.year, date.month);
    date.day += days;

    if(date.day > last){
        bool at_end = date.year == 9999 && date.month == 12;
        int next = date.day - last;
        date = w95_date_month(date, 1);
        date.day = at_end ? last : next;
    }else if(date.day < 1){
        int back = date.day;
        bool first = date.year == 1 && date.month == 1;
        date = w95_date_month(date, -1);
        date.day = first ? 1 : w95_date_days(date.year, date.month) + back;
    }

    return date;
}

/*========================================================================*/

static int w95_date_weekday(s_w95_date date){
    int y = date.year - 1;
    int days = y * 365 + y / 4 - y / 100 + y / 400;

    for(int month = 1; month < date.month; ++month){
        days += w95_date_days(date.year, month);
    }

    return (days + date.day - 1) % 7;
}

/*========================================================================*/

bool w95_date_picker(s_w95 *ctx, const char *label, s_w95_date *value, const s_w95_date *minimum, const s_w95_date *maximum, const char *caption){
    if(!ctx || !label || !value || !w95_push_id(ctx, label)){
        return false;
    }

    s_w95_date lo = minimum ? w95_date_normalize(*minimum) : (s_w95_date){1, 1, 1};
    s_w95_date hi = maximum ? w95_date_normalize(*maximum) : (s_w95_date){9999, 12, 31};
    s_w95_date old = *value;
    s_w95_id id = w95_id(ctx, "date");
    s_w95_date *cursor = w95_state(ctx, id, sizeof(*cursor));
    s_w95_rect r = w95_place(ctx, 0, ctx->style.control_h);
    bool valid = w95_date_compare(lo, hi) <= 0;
    s_w95_action a = w95_interact(ctx, id, r, valid);
    bool open = w95_popup_is_open(ctx, id);
    bool opened = !open && valid && cursor && !ctx->disabled && !ctx->wm.in_popup && (a.clicked || (a.focused && ctx->input.key[W95_KEY_DOWN]));

    if(valid && !ctx->disabled){
        *value = w95_date_limit(w95_date_normalize(*value), lo, hi);
    }

    if(open && (!valid || ctx->disabled)){
        w95_popup_close(ctx);
    }else if(opened){
        *cursor = *value;
        w95_popup_open(ctx, id);
    }

    char date_text[48];
    snprintf(date_text, sizeof(date_text), "%04d-%02d-%02d", value->year, value->month, value->day);
    w95_fill(ctx, r, ctx->style.face);
    w95_bevel(ctx, r, a.held || open);
    s_w95_rect field = w95_inset(r, 3);
    int arrow = w95_min(field.w, ctx->style.scrollbar);
    field.w -= arrow;
    w95_widget_run(ctx, field, caption ? caption : date_text, strlen(caption ? caption : date_text), W95_LEFT, ctx->style.text, ctx->disabled || !valid);
    w95_arrow(ctx, (s_w95_rect){field.x + field.w, field.y, arrow, field.h}, 0, 1, ctx->style.text);

    if(a.focused){
        w95_focus_ring(ctx, w95_inset(r, 2));
    }

    s_w95_rect panel;
    int h = ctx->style.control_h, row_h = w95_max(1, ctx->style.row_h);

    if(cursor && w95_popup_begin(ctx, id, r, 224, 8 + h + 7 * row_h, &panel)){
        static const char *const months[] = {"January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December"};
        static const char *const days[] = {"Mo", "Tu", "We", "Th", "Fr", "Sa", "Su"};
        bool accept = false;
        w95_fill(ctx, panel, ctx->style.face);
        w95_bevel(ctx, panel, false);
        s_w95_rect body = w95_inset(panel, 3);
        h = w95_min(h, body.h / 4);
        int side = w95_min(h, body.w / 4);
        s_w95_rect prev = {body.x, body.y, side, h}, next = {body.x + body.w - side, body.y, side, h};
        int delta = 0;
        *cursor = w95_date_limit(*cursor, lo, hi);
        w95_set_disabled(ctx, cursor->year == lo.year && cursor->month == lo.month);

        if(w95_widget_arrow_button(ctx, "previous month", prev, -1, 0)){
            --delta;
        }

        w95_set_disabled(ctx, cursor->year == hi.year && cursor->month == hi.month);

        if(w95_widget_arrow_button(ctx, "next month", next, 1, 0)){
            ++delta;
        }

        w95_set_disabled(ctx, false);

        if(!opened){
            const bool *key = ctx->input.key;
            delta += (key[W95_KEY_PAGE_DOWN] - key[W95_KEY_PAGE_UP]) * (ctx->input.ctrl ? 12 : 1);
            int step = key[W95_KEY_RIGHT] - key[W95_KEY_LEFT] + 7 * (key[W95_KEY_DOWN] - key[W95_KEY_UP]);

            if(step){
                *cursor = w95_date_move(*cursor, step);
            }else if(key[W95_KEY_HOME] || key[W95_KEY_END]){
                cursor->day = key[W95_KEY_HOME] ? 1 : w95_date_days(cursor->year, cursor->month);
            }

            accept = key[W95_KEY_ENTER] || key[W95_KEY_SPACE];
        }

        *cursor = w95_date_limit(w95_date_month(*cursor, delta), lo, hi);
        snprintf(date_text, sizeof(date_text), "%s %d", months[cursor->month - 1], cursor->year);
        w95_widget_caption(ctx, (s_w95_rect){body.x + side, body.y, body.w - 2 * side, h}, date_text, W95_CENTER, false);
        int start = w95_date_weekday((s_w95_date){cursor->year, cursor->month, 1});
        int last = w95_date_days(cursor->year, cursor->month);
        int grid = body.h - h;

        for(int i = 0; i < 49; ++i){
            int col = i % 7, row = i / 7;
            int x = body.w * col / 7, y = grid * row / 7;
            s_w95_rect cell = {body.x + x, body.y + h + y, body.w * (col + 1) / 7 - x, grid * (row + 1) / 7 - y};

            if(!row){
                w95_widget_caption(ctx, cell, days[col], W95_CENTER, false);
                continue;
            }

            int day = i - 7 - start + 1;

            if(day < 1 || day > last){
                continue;
            }

            s_w95_date candidate = {cursor->year, cursor->month, day};
            bool enabled = w95_date_compare(lo, candidate) <= 0 && w95_date_compare(candidate, hi) <= 0;
            bool marked = day == cursor->day;
            snprintf(date_text, sizeof(date_text), "%d", day);

            if(marked){
                w95_fill(ctx, cell, ctx->style.selection);
            }

            w95_widget_run(ctx, cell, date_text, strlen(date_text), W95_CENTER, marked ? ctx->style.selection_text : ctx->style.text, !enabled);

            if(enabled && w95_interact(ctx, w95_id(ctx, date_text), cell, false).clicked){
                *cursor = candidate;
                accept = true;
            }
        }

        w95_popup_end(ctx);

        if(accept){
            *value = *cursor;
            ctx->input.key[W95_KEY_ENTER] = ctx->input.key[W95_KEY_SPACE] = false;
            w95_popup_close(ctx);
        }
    }

    w95_pop_id(ctx);

    return w95_date_compare(old, *value) != 0;
}

typedef struct{
    char text[32];
    int last;
    bool focused;
    bool seconds;
} s_w95_time_view;

/*========================================================================*/

static void w95_time_format(s_w95_time_view *view, int value, bool seconds){
    int64_t magnitude = value < 0 ? -(int64_t)value : value;
    int h = (int)(magnitude / 3600), m = (int)(magnitude / 60 % 60), s = (int)(magnitude % 60);
    const char *sign = value < 0 ? "-" : "";

    if(seconds){
        snprintf(view->text, sizeof(view->text), "%s%02d:%02d:%02d", sign, h, m, s);
    }else{
        snprintf(view->text, sizeof(view->text), "%s%02d:%02d", sign, h, m);
    }
}

/*========================================================================*/

static bool w95_time_pair(const char *text, int *out){
    if(text[0] < '0' || text[0] > '5' || text[1] < '0' || text[1] > '9'){
        return false;
    }

    *out = 10 * (text[0] - '0') + text[1] - '0';

    return true;
}

/*========================================================================*/

static bool w95_time_parse(const char *text, bool show_seconds, int hidden_seconds, int minimum, int maximum, int *result){
    bool negative = *text == '-';
    const char *p = text + (negative || *text == '+');
    int hours = 0, minutes = 0, seconds = hidden_seconds;

    if(*p < '0' || *p > '9'){
        return false;
    }

    while(*p >= '0' && *p <= '9'){
        if(hours > INT_MAX / 3600){
            return false;
        }

        hours = hours * 10 + *p++ - '0';
    }

    if(*p++ != ':' || !w95_time_pair(p, &minutes)){
        return false;
    }

    p += 2;

    if(show_seconds){
        if(*p++ != ':' || !w95_time_pair(p, &seconds)){
            return false;
        }

        p += 2;
    }

    int64_t value = (int64_t)hours * 3600 + minutes * 60 + seconds;
    value = negative ? -value : value;

    if(*p || value < minimum || value > maximum){
        return false;
    }

    *result = (int)value;

    return true;
}

/*========================================================================*/

static bool w95_widget_time(s_w95 *ctx, const char *label, int *value, int minimum, int maximum, bool seconds){
    if(!ctx || !label || !value || minimum > maximum){
        return false;
    }

    s_w95_rect r = w95_place(ctx, 0, ctx->style.control_h);

    if(!w95_begin_container(ctx, label, r, 0)){
        return false;
    }

    s_w95_id id = w95_id(ctx, "time");
    s_w95_time_view *view = w95_state(ctx, w95_id(ctx, "draft"), sizeof(*view));

    if(!view){
        w95_end_container(ctx);
        return false;
    }

    int old = *value;

    if(!ctx->disabled){
        *value = w95_clamp(*value, minimum, maximum);
    }

    bool focused = ctx->focus == id && w95_wm_keys(ctx);
    bool refresh = !focused || !view->focused || view->last != *value || view->seconds != seconds;
    int arrow_width = w95_min(r.w / 2, ctx->style.scrollbar);
    int direction = w95_stepper_arrows(ctx, id, r, arrow_width);

    if(direction){
        int unit = seconds ? 1 : 60;
        const s_w95_edit_view *cursor = w95_state(ctx, id, sizeof(*cursor));

        if(cursor && focused){
            const char *first = strchr(view->text, ':');
            const char *second = first ? strchr(first + 1, ':') : NULL;

            if(first && cursor->caret <= (size_t)(first - view->text)){
                unit = 3600;
            }else if(second && cursor->caret <= (size_t)(second - view->text)){
                unit = 60;
            }
        }

        int64_t next = (int64_t)*value + direction * unit;
        *value = next < minimum ? minimum : next > maximum ? maximum : (int)next;
        refresh = true;
    }

    if(refresh || (focused && (ctx->input.key[W95_KEY_ENTER] || ctx->input.key[W95_KEY_ESCAPE]))){
        w95_time_format(view, *value, seconds);
    }

    if(direction && !focused){
        s_w95_edit_view *cursor = w95_state(ctx, id, sizeof(*cursor));

        if(cursor){
            cursor->caret = cursor->anchor = strlen(view->text);
        }
    }

    w95_next_rect(ctx, (s_w95_rect){0, 0, r.w - arrow_width, r.h});

    if(w95_widget_edit(ctx, id, view->text, sizeof(view->text), false, false, &view->focused)){
        int remainder = *value % 60;
        w95_time_parse(view->text, seconds, remainder < 0 ? -remainder : remainder, minimum, maximum, value);
    }

    view->last = *value;
    view->seconds = seconds;
    w95_end_container(ctx);

    return *value != old;
}

/*========================================================================*/

bool w95_time_field(s_w95 *ctx, const char *label, int *seconds_of_day, bool show_seconds){
    return w95_widget_time(ctx, label, seconds_of_day, 0, 86399, show_seconds);
}

/*========================================================================*/

bool w95_duration_field(s_w95 *ctx, const char *label, int *seconds, int minimum, int maximum, bool show_seconds){
    return w95_widget_time(ctx, label, seconds, minimum, maximum, show_seconds);
}

/*========================================================================*/

//<----- tables retain scroll offsets, while the application owns dimensions and sort order.
typedef struct{
    int first;
    int left;
    int drag_x;
    int drag_width;
} s_w95_table_view;

typedef struct{
    int64_t base;
    int64_t weights;
} s_w95_table_widths;

/*========================================================================*/

static int w95_table_base(s_w95 *ctx, const s_w95_column *col){
    if(col->override_width > 0){
        return w95_max(12, col->override_width);
    }
    if(col->mode == W95_COL_FIXED){
        return w95_max(12, col->size);
    }
    if(col->mode == W95_COL_WEIGHT){
        return 24;
    }

    const char *title = col->title ? col->title : "";
    int caption = w95_text_width_n(ctx, title, w95_visible(title));

    return w95_max(24, w95_max(col->size, caption + 2 * ctx->style.padding + 8));
}

/*========================================================================*/

static s_w95_table_widths w95_table_measure(s_w95 *ctx, const s_w95_column *columns, int count){
    s_w95_table_widths widths = {0};

    for(int c = 0; c < count; ++c){
        widths.base += w95_table_base(ctx, &columns[c]);

        if(!columns[c].override_width && columns[c].mode == W95_COL_WEIGHT){
            widths.weights += w95_max(1, columns[c].size);
        }
    }

    return widths;
}

/*========================================================================*/

static int w95_table_col_width(s_w95 *ctx, const s_w95_column *col, int64_t *weight_left, int *extra){
    int width = w95_table_base(ctx, col);

    if(!col->override_width && col->mode == W95_COL_WEIGHT && *weight_left){
        int weight = w95_max(1, col->size);
        int share = (int)((int64_t)*extra * weight / *weight_left);
        *weight_left -= weight;
        *extra -= share;
        width += share;
    }

    return width;
}

/*========================================================================*/

static void w95_table_row_headers(s_w95 *ctx, s_w95_rect body, int width, int height, int first, int end, s_w95_table_state *state){
    s_w95_rect col = {body.x, body.y, width, body.h};

    if(!w95_push_clip(ctx, col)){
        return;
    }

    for(int i = first; i < end; ++i){
        s_w95_rect r = {col.x, col.y + (i - first) * height, width, height};
        bool selected = state && state->selected_row == i;
        w95_fill(ctx, r, ctx->style.face);
        w95_bevel(ctx, r, selected);
        char text[24];
        snprintf(text, sizeof(text), "%d", i + 1);
        w95_widget_run(ctx, r, text, strlen(text), W95_CENTER, ctx->style.text, ctx->disabled);
    }

    w95_pop_clip(ctx);
}

/*========================================================================*/

static bool w95_table_heading(s_w95 *ctx, s_w95_rect r, s_w95_column *col, int index, unsigned flags, s_w95_table_view *view, s_w95_table_state *state){
    bool sort = false;
    w95_fill(ctx, r, ctx->style.face);
    w95_bevel(ctx, r, false);

    if(flags & W95_TABLE_RESIZE){
        s_w95_rect edge = {w95_coord((int64_t)r.x + r.w - 4), r.y, 4, r.h};
        s_w95_action grip = w95_interact(ctx, w95_id(ctx, "grip"), edge, false);

        if(grip.pressed){
            view->drag_width = r.w;
            view->drag_x = ctx->input.mx;
        }

        if(grip.held || grip.released){
            col->override_width = w95_max(12, w95_coord((int64_t)view->drag_width + ctx->input.mx - view->drag_x));
        }

        if(grip.held || grip.hovered){
            w95_set_cursor(ctx, W95_CURSOR_SIZE_X);
        }

        r.w -= 4;
    }

    if(state && (flags & W95_TABLE_SORT)){
        s_w95_action a = w95_interact(ctx, w95_id(ctx, "sort"), r, true);

        if(a.clicked){
            state->descending = state->sort_column == index && !state->descending;
            state->sort_column = index;
            sort = true;
        }

        if(a.focused){
            w95_focus_ring(ctx, w95_inset(r, 2));
        }

        if(state->sort_column == index && r.w > 18){
            s_w95_rect arrow = {r.x + r.w - 12, r.y, 10, r.h};
            w95_arrow(ctx, arrow, 0, state->descending ? 1 : -1, ctx->style.text);
            r.w -= 12;
        }
    }

    w95_widget_caption(ctx, w95_inset(r, 3), col->title ? col->title : "", W95_LEFT, ctx->disabled);
    return sort;
}

/*========================================================================*/

static void w95_table_cells(s_w95 *ctx, s_w95_rect r, int column, int first, int end, unsigned flags, s_w95_table_state *state, w95_cell_fn cell, void *user){
    for(int i = first; i < end; ++i, r.y += r.h){
        s_w95_rect visible = w95_intersection(ctx->clip, r);

        if(visible.h <= 0 || visible.w <= 0){
            continue;
        }

        bool selected = state && state->selected_row == i && ((flags & W95_TABLE_SELECT_ROW) || ((flags & W95_TABLE_SELECT_CELL) && state->selected_column == column));
        s_w95_color bg = selected ? ctx->style.selection : (flags & W95_TABLE_STRIPED) && (i & 1) ? ctx->style.alternate : ctx->style.field;
        w95_fill(ctx, r, bg);

        if(flags & W95_TABLE_HLINES){
            w95_fill(ctx, (s_w95_rect){r.x, r.y + r.h - 1, r.w, 1}, ctx->style.face);
        }

        if(flags & W95_TABLE_VLINES){
            w95_fill(ctx, (s_w95_rect){w95_coord((int64_t)r.x + r.w - 1), r.y, 1, r.h}, ctx->style.face);
        }

        char key[24];
        snprintf(key, sizeof(key), "row %d", i);
        s_w95_rect inner = {r.x + 3, r.y + 1, w95_max(0, r.w - 6), w95_max(0, r.h - 2)};

        if(cell && w95_begin_container(ctx, key, inner, 0)){
            ctx->layouts[ctx->layout_depth - 1].selected_cell = selected;
            cell(ctx, i, column, user);
            w95_end_container(ctx);
        }
    }
}

/*========================================================================*/

static void w95_table_wheel(s_w95 *ctx, s_w95_table_view *view, s_w95_rect r, bool horizontal, bool vertical, int x_limit, int y_limit, int bar){
    if(w95_widget_under_mouse(ctx, r)){
        if(horizontal && (ctx->input.wheel_x || (ctx->input.shift && ctx->input.wheel_y))){
            int delta = ctx->input.wheel_x ? ctx->input.wheel_x : ctx->input.wheel_y;
            view->left = w95_clamp(w95_coord((int64_t)view->left - (int64_t)delta * 3 * bar), 0, x_limit);
            ctx->input.wheel_x = 0;

            if(ctx->input.shift){
                ctx->input.wheel_y = 0;
            }
        }

        if(vertical && ctx->input.wheel_y){
            view->first = w95_clamp(w95_coord((int64_t)view->first - 3LL * ctx->input.wheel_y), 0, y_limit);
            ctx->input.wheel_y = 0;
        }
    }
}

/*========================================================================*/

bool w95_table(s_w95 *ctx, const char *label, s_w95_column *columns, int column_count, int row_count, int row_height, int height, unsigned flags, s_w95_table_state *state, w95_cell_fn cell, void *user){
    if(!columns || column_count < 1 || row_count < 0 || !w95_push_id(ctx, label)){
        return false;
    }

    s_w95_table_view *view = w95_state(ctx, w95_id(ctx, "viewport"), sizeof(*view));
    s_w95_rect r = w95_place(ctx, 0, height > 0 ? height : ctx->style.row_h * 6);
    w95_fill(ctx, r, ctx->style.field);
    w95_bevel(ctx, r, true);
    r = w95_inset(r, 2);

    if(!view || r.w < 1 || r.h < 1){
        w95_pop_id(ctx);
        return false;
    }

    row_height = w95_max(1, row_height > 0 ? row_height : ctx->style.row_h);
    int row_head = 0;
    if(flags & W95_TABLE_ROW_HEADER){
        char last[24];
        snprintf(last, sizeof(last), "%d", w95_max(1, row_count));
        row_head = w95_min(r.w, w95_max(22, w95_text_width(ctx, last) + 8));
    }

    bool header = (flags & W95_TABLE_HEADER) != 0;
    bool fixed = header && (flags & W95_TABLE_FIXED_HEADER);
    int total = w95_coord((int64_t)row_count + (header && !fixed));
    s_w95_table_widths widths = w95_table_measure(ctx, columns, column_count);
    bool vertical = false, horizontal = false;
    int bar = w95_max(1, ctx->style.scrollbar);

    for(int pass = 0; pass < 2; ++pass){
        horizontal |= widths.base + row_head > r.w - (vertical ? bar : 0);
        int h = r.h - (horizontal ? bar : 0) - (fixed ? row_height : 0);
        vertical |= total > w95_max(1, h / row_height);
    }

    s_w95_rect area = {r.x, r.y, w95_max(0, r.w - (vertical ? bar : 0)), w95_max(0, r.h - (horizontal ? bar : 0))};
    int page = w95_max(1, (area.h - (fixed ? row_height : 0)) / row_height);
    int data_w = w95_max(0, area.w - row_head);
    int content_w = w95_coord(widths.base);
    view->first = w95_clamp(view->first, 0, total - page);
    view->left = w95_clamp(view->left, 0, content_w - data_w);

    s_w95_id table_id = w95_id(ctx, "selection");
    bool selectable = state && (flags & (W95_TABLE_SELECT_ROW | W95_TABLE_SELECT_CELL));

    if(selectable && row_count && ctx->focus == table_id && w95_wm_keys(ctx) && !ctx->disabled){
        int row = w95_widget_list_key(ctx, state->selected_row, row_count, page);
        int column = state->selected_column;

        if(ctx->input.key[W95_KEY_LEFT] || ctx->input.key[W95_KEY_RIGHT]){
            int direction = ctx->input.key[W95_KEY_RIGHT] ? 1 : -1;
            column = w95_clamp(w95_coord((int64_t)column + direction), 0, column_count - 1);
            row = w95_clamp(row, 0, row_count - 1);
        }

        if(row != state->selected_row || column != state->selected_column){
            state->selected_row = row;
            state->selected_column = w95_clamp(column, 0, column_count - 1);
            w95_widget_reveal(&view->first, w95_coord((int64_t)row + (header && !fixed)), page, total);

            int64_t pos = 0, weight_left = widths.weights;
            int surplus = w95_max(0, data_w - content_w);

            for(int i = 0; i <= state->selected_column; ++i){
                int w = w95_table_col_width(ctx, &columns[i], &weight_left, &surplus);

                if(i == state->selected_column){
                    int right = w95_coord(pos + w - data_w);
                    view->left = w95_clamp(view->left, w95_min(w95_coord(pos), w95_max(0, right)), w95_coord(pos));
                }

                pos += w;
            }
        }
    }

    if(!(flags & W95_TABLE_CHILD_WHEEL)){
        w95_table_wheel(ctx, view, r, horizontal, vertical, content_w - data_w, total - page, bar);
    }

    if(vertical){
        w95_scrollbar(ctx, "rows", (s_w95_rect){r.x + area.w, r.y, bar, area.h}, true, &view->first, total, page);
    }

    if(horizontal){
        w95_scrollbar(ctx, "columns", (s_w95_rect){r.x, r.y + area.h, area.w, bar}, false, &view->left, content_w, data_w);
    }

    if(horizontal && vertical){
        w95_fill(ctx, (s_w95_rect){r.x + area.w, r.y + area.h, bar, bar}, ctx->style.face);
    }

    bool show_head = header && (fixed || !view->first);
    int head_h = show_head ? w95_min(area.h, row_height) : 0;
    s_w95_rect data = {area.x, area.y + head_h, area.w, area.h - head_h};
    int first = w95_max(0, view->first - (header && !fixed));
    int last = w95_min(row_count, w95_coord((int64_t)first + (data.h + (int64_t)row_height - 1) / row_height));

    if(selectable && ctx->input.pressed[W95_MOUSE_LEFT] && !ctx->active && w95_widget_under_mouse(ctx, data)){
        int pointed = first + (ctx->input.my - data.y) / row_height;
        int64_t wanted = (int64_t)ctx->input.mx - data.x - row_head + view->left;
        int64_t weights_left = widths.weights;
        int surplus = w95_max(0, data_w - content_w);

        if(pointed < row_count){
            for(int c = 0; c < column_count; ++c){
                wanted -= w95_table_col_width(ctx, &columns[c], &weights_left, &surplus);

                if(wanted < 0){
                    state->selected_row = pointed;
                    state->selected_column = c;
                    break;
                }
            }
        }
    }

    if(row_head){
        if(show_head){
            s_w95_rect corner = {area.x, area.y, row_head, head_h};
            w95_fill(ctx, corner, ctx->style.face);
            w95_bevel(ctx, corner, false);
        }

        w95_table_row_headers(ctx, data, row_head, row_height, first, last, state);
    }

    area.x += row_head;
    area.w = data_w;
    int64_t x = (int64_t)area.x - view->left;
    int extra = w95_max(0, data_w - content_w);
    int64_t weights = widths.weights;
    bool sorted = false;

    if(w95_push_clip(ctx, area)){
        for(int c = 0; c < column_count && x < (int64_t)area.x + area.w; ++c){
            s_w95_column *col = &columns[c];
            int width = w95_table_col_width(ctx, col, &weights, &extra);
            int left = w95_coord(x);
            x += width;

            if(x <= area.x){
                continue;
            }

            char key[24];
            snprintf(key, sizeof(key), "col %d", c);

            if(!w95_push_id(ctx, key)){
                break;
            }

            if(show_head){
                sorted |= w95_table_heading(ctx, (s_w95_rect){left, area.y, width, head_h}, col, c, flags, view, state);
            }

            w95_table_cells(ctx, (s_w95_rect){left, data.y, width, row_height}, c, first, last, flags, state, cell, user);
            w95_pop_id(ctx);
        }

        w95_pop_clip(ctx);
    }

    if(flags & W95_TABLE_CHILD_WHEEL){
        w95_table_wheel(ctx, view, r, horizontal, vertical, content_w - data_w, total - page, bar);
    }

    if(selectable){
        w95_interact(ctx, table_id, data, true);
    }

    w95_pop_id(ctx);
    return sorted;
}

/*========================================================================*/

static bool w95_property_category(s_w95 *ctx, s_w95_rect row, const s_w95_property *property){
    s_w95_action a = w95_interact(ctx, w95_id(ctx, "category"), row, true);
    bool expanded = *property->expanded;

    if(a.clicked){
        expanded = !expanded;
    }else if(a.focused && !a.disabled){
        if(ctx->input.key[W95_KEY_LEFT]){
            expanded = false;
        }else if(ctx->input.key[W95_KEY_RIGHT]){
            expanded = true;
        }
    }

    *property->expanded = expanded;
    w95_fill(ctx, row, ctx->style.face);
    int side = w95_min(ctx->style.check_size, row.w);
    w95_arrow(ctx, (s_w95_rect){row.x, row.y, side, row.h}, !expanded, expanded, a.disabled ? ctx->style.disabled : ctx->style.text);

    if(a.focused){
        w95_focus_ring(ctx, w95_inset(row, 2));
    }

    row.x += side;
    row.w -= side;
    w95_widget_caption(ctx, row, property->label ? property->label : "", W95_LEFT, a.disabled);

    return expanded;
}

/*========================================================================*/

bool w95_property_inspector(s_w95 *ctx, const char *label, const s_w95_property *rows, int count, int height, int *name_width, w95_property_fn edit, void *user){
    if(!ctx || !label || !name_width || !edit || count < 0 || (count && !rows)){
        return false;
    }

    s_w95_rect outer = w95_place(ctx, 0, height);

    if(!w95_begin_container(ctx, label, outer, 0)){
        return false;
    }

    s_w95_scroll *offset = w95_state(ctx, w95_id(ctx, "scroll"), sizeof(*offset));
    int row_h = w95_max(1, w95_coord((int64_t)ctx->style.control_h + 2));
    s_w95_rect head = w95_place(ctx, 0, ctx->style.control_h);
    w95_fill(ctx, head, ctx->style.face);
    w95_bevel(ctx, head, false);
    head = w95_inset(head, 2);

    if(*name_width <= 0){
        *name_width = head.w / 3;
    }

    s_w95_rect name, value;
    int minimum = w95_min(36, head.w / 4);
    w95_splitter(ctx, "column divider", head, true, name_width, minimum, minimum, &name, &value);
    w95_widget_caption(ctx, w95_inset(name, 2), "Property", W95_LEFT, ctx->disabled);
    w95_widget_caption(ctx, w95_inset(value, 2), "Value", W95_LEFT, ctx->disabled);
    bool expanded = true, changed = false;
    int visible = 0;

    for(int i = 0; i < count; ++i){
        if(rows[i].expanded){
            expanded = *rows[i].expanded;
            ++visible;
        }else if(expanded){
            ++visible;
        }
    }

    int body_h = w95_available(ctx).h;

    if(offset && body_h > 0 && w95_scroll_panel_begin(ctx, "properties", body_h, 0, w95_coord((int64_t)visible * row_h), offset)){
        s_w95_rect canvas = w95_available(ctx);
        int row_index = 0;
        expanded = true;

        for(int i = 0; i < count; ++i){
            const s_w95_property *p = &rows[i];

            if(p->expanded){
                expanded = *p->expanded;
            }else if(!expanded){
                continue;
            }

            int64_t y = canvas.y + (int64_t)row_index++ * row_h;

            if(y >= (int64_t)ctx->clip.y + ctx->clip.h){
                break;
            }
            if(y + row_h <= ctx->clip.y){
                continue;
            }

            char key[24];
            snprintf(key, sizeof(key), "%d", i);

            if(!w95_push_id(ctx, key)){
                break;
            }

            s_w95_rect row = {canvas.x, (int)y, canvas.w, row_h};

            if(p->expanded){
                expanded = w95_property_category(ctx, row, p);
            }else{
                int split = w95_min(*name_width, row.w);
                s_w95_rect caption = {row.x + 2, row.y, w95_max(0, split - 2), row.h};
                w95_widget_caption(ctx, caption, p->label ? p->label : "", W95_LEFT, ctx->disabled);
                w95_fill(ctx, (s_w95_rect){row.x + split, row.y, 1, row.h}, ctx->style.light);
                int start = w95_min(row.w, split + 5);
                s_w95_rect field = {row.x + start, row.y, row.w - start, row.h - 1};
                bool reset = false;

                if(p->modified){
                    int width = w95_min(field.w / 2, w95_text_width(ctx, "Reset") + 12);
                    s_w95_rect button = {field.x + field.w - width, field.y, width, field.h};
                    field.w -= width;

                    if(w95_begin_container(ctx, "restore", button, 0)){
                        w95_next_size(ctx, 0, button.h);
                        reset = w95_button(ctx, "Reset");
                        w95_end_container(ctx);
                    }
                }

                if(w95_begin_container(ctx, p->label ? p->label : "editor", field, 0)){
                    w95_next_size(ctx, 0, field.h);
                    changed |= edit(ctx, i, reset, user);
                    w95_end_container(ctx);
                }

                w95_fill(ctx, (s_w95_rect){row.x, row.y + row.h - 1, row.w, 1}, ctx->style.light);
            }

            w95_pop_id(ctx);
        }

        w95_scroll_panel_end(ctx);
    }

    w95_end_container(ctx);

    return changed;
}

/*========================================================================*/

typedef struct{
    s_w95_table_state table;
    uint64_t frame;
    s_w95_id replace;
    int directory;
    int suggestion;
    int last_pressed;
    double press_time;
    bool details;
    const char *notice;
} s_w95_file_view;

typedef struct{
    const s_w95_file_listing *listing;
    int pressed;
} s_w95_file_rows;

/*========================================================================*/

static bool w95_file_listing(w95_files_fn files, void *user, int directory, s_w95_file_listing *listing){
    *listing = (s_w95_file_listing){.parent = -1};

    if(files(user, directory, listing) && listing->count >= 0 && (!listing->count || listing->names)){
        return true;
    }

    *listing = (s_w95_file_listing){.parent = -1};

    return false;
}

/*========================================================================*/

static s_w95_icon w95_file_icon(int index, void *user){
    const s_w95_file_listing *listing = user;
    bool folder = listing->directories && listing->directories[index] >= 0;

    return (s_w95_icon){listing->names[index], folder ? listing->folder_image : listing->file_image};
}

/*========================================================================*/

static void w95_file_cell(s_w95 *ctx, int row, int column, void *user){
    s_w95_file_rows *rows = user;
    const s_w95_file_listing *listing = rows->listing;
    bool folder = listing->directories && listing->directories[row] >= 0;

    if(!column){
        w95_label(ctx, listing->names[row]);
    }else{
        w95_label(ctx, folder ? "Folder" : "File");
    }

    if(ctx->input.pressed[W95_MOUSE_LEFT] && w95_widget_under_mouse(ctx, ctx->clip)){
        rows->pressed = row;
    }
}

/*========================================================================*/

static e_w95_dialog_result w95_file_choose(s_w95_file_view *view, const s_w95_file_listing *listing, const char *name, e_w95_file_mode mode, int *next_dir){
    if(!name[0] || !strcmp(name, ".") || !strcmp(name, "..") || strpbrk(name, "/\\")){
        view->notice = "Enter a file name in this folder.";
        return W95_DIALOG_NONE;
    }

    for(int i = 0; i < listing->count; ++i){
        if(strcmp(name, listing->names[i])){
            continue;
        }

        if(listing->directories && listing->directories[i] >= 0){
            *next_dir = listing->directories[i];
            return W95_DIALOG_NONE;
        }

        if(mode == W95_FILE_SAVE){
            s_w95_id key = w95_hash(1u, name);

            if(view->replace != key){
                view->replace = key;
                view->notice = "This file exists. Choose Replace to use this name.";
                return W95_DIALOG_NONE;
            }
        }

        return W95_DIALOG_YES;
    }

    if(mode == W95_FILE_SAVE){
        return W95_DIALOG_YES;
    }

    view->notice = "Choose an existing file.";

    return W95_DIALOG_NONE;
}

/*========================================================================*/

e_w95_dialog_result w95_file_dialog(s_w95 *ctx, const char *title, bool *open, e_w95_file_mode mode, int *directory, char *name, size_t capacity, w95_files_fn files, void *user){
    if(!ctx || !title || !open || !*open || !directory || !name || !capacity || !files){
        return W95_DIALOG_NONE;
    }

    s_w95_rect area = ctx->wm.workspace;
    int width = w95_min(area.w, 430), height = w95_min(area.h, 330);
    s_w95_rect initial = {area.x + (area.w - width) / 2, area.y + (area.h - height) / 2, width, height};
    unsigned flags = W95_WINDOW_MODAL | W95_WINDOW_TITLE | W95_WINDOW_BORDER | W95_WINDOW_MOVE | W95_WINDOW_RESIZE | W95_WINDOW_CLOSE | W95_WINDOW_SCROLL_Y;

    if(!w95_begin_window(ctx, title, initial, open, flags)){
        return *open ? W95_DIALOG_NONE : W95_DIALOG_CANCEL;
    }

    s_w95_file_view *view = w95_state(ctx, w95_id(ctx, "file browser"), sizeof(*view));

    if(!view){
        w95_end_window(ctx);
        return W95_DIALOG_NONE;
    }

    bool appearing = !view->frame || view->frame + 1 != ctx->frame;
    bool had_popup = ctx->wm.popup != 0;

    if(appearing || view->directory != *directory){
        *view = (s_w95_file_view){.directory = *directory, .table.selected_row = -1, .suggestion = -1, .last_pressed = -1, .details = view->details};
    }

    view->frame = ctx->frame;
    s_w95_file_listing listing;
    bool available = w95_file_listing(files, user, *directory, &listing);
    int row = view->table.selected_row;

    //<----- a refreshed directory can put a different entry under the previous row index.
    if(row >= 0 && (row >= listing.count || strcmp(name, listing.names[row]))){
        view->table.selected_row = -1;
        view->suggestion = -1;
        view->last_pressed = -1;
    }

    int next_dir = -1, activated = -1;
    bool disabled = ctx->disabled;
    if(listing.breadcrumbs && listing.breadcrumb_count > 0){
        int pick = w95_breadcrumb_bar(ctx, "Current folder", listing.breadcrumbs, listing.breadcrumb_count);

        if(pick >= 0 && pick != *directory){
            next_dir = pick;
        }
    }else{
        w95_label(ctx, listing.location ? listing.location : "Location");
    }

    w95_set_disabled(ctx, disabled || listing.parent < 0);
    bool up = w95_button(ctx, "Up");
    w95_set_disabled(ctx, disabled);
    w95_same_line(ctx);
    bool switched = w95_toggle(ctx, "Details", &view->details);
    int list_h = w95_max(ctx->style.row_h * 2, w95_available(ctx).h - 2 * ctx->style.control_h - 2 * (W95_FONT_LINE + 1) - 4 * ctx->style.spacing);
    int previous = view->table.selected_row;
    char browser_id[40];
    snprintf(browser_id, sizeof(browser_id), "directory %d", *directory);

    if(view->details){
        s_w95_column columns[] = {{.title = "Name", .mode = W95_COL_WEIGHT, .size = 1}, {.title = "Type", .mode = W95_COL_FIXED, .size = 72}};
        s_w95_file_rows rows = {&listing, -1};
        w95_table(ctx, browser_id, columns, 2, listing.count, ctx->style.row_h, list_h, W95_TABLE_HEADER | W95_TABLE_FIXED_HEADER | W95_TABLE_SELECT_ROW, &view->table, w95_file_cell, &rows);

        if(rows.pressed >= 0){
            if(ctx->double_click && rows.pressed == view->last_pressed && ctx->input.time - view->press_time <= 0.4){
                activated = rows.pressed;
            }

            view->last_pressed = rows.pressed;
            view->press_time = ctx->input.time;
        }
    }else{
        w95_icon_view(ctx, browser_id, listing.count, 100, 54, list_h, &view->table.selected_row, NULL, &activated, w95_file_icon, &listing);
    }

    int selected = activated >= 0 ? activated : view->table.selected_row;

    if(selected >= 0 && selected < listing.count && (previous != selected || activated >= 0)){
        const char *entry = listing.names[selected];
        size_t length = strlen(entry);
        view->notice = NULL;
        view->replace = 0;
        view->suggestion = selected;

        if(length < capacity){
            memcpy(name, entry, length + 1);
        }else{
            name[0] = 0;
            view->suggestion = -1;
            view->notice = "The selected name is too long.";
        }

        if(activated >= 0 && listing.directories && listing.directories[selected] >= 0){
            next_dir = listing.directories[selected];
        }
    }

    w95_label(ctx, "File name");

    if(w95_edit_combo(ctx, "##file name", name, capacity, listing.names, listing.count, &view->suggestion, true)){
        view->table.selected_row = view->suggestion;
        view->notice = NULL;
        view->replace = 0;
    }

    if(view->replace && view->replace != w95_hash(1u, name)){
        view->replace = 0;
        view->notice = NULL;
    }

    w95_set_disabled(ctx, disabled || !available || !name[0]);
    const char *action = mode == W95_FILE_OPEN ? "Open" : view->replace ? "Replace" : "Save";
    bool accept = w95_button_ex(ctx, action, W95_BUTTON_DEFAULT);
    w95_set_disabled(ctx, disabled);
    w95_same_line(ctx);
    bool cancel = w95_button(ctx, "Cancel");
    bool keys = !appearing && !disabled && !had_popup && w95_wm_keys(ctx);
    e_w95_dialog_result result = W95_DIALOG_NONE;

    if(cancel || (keys && ctx->input.key[W95_KEY_ESCAPE])){
        result = W95_DIALOG_CANCEL;
    }else if(up){
        next_dir = listing.parent;
    }else if(next_dir < 0 && available && !disabled && !appearing && (accept || activated >= 0 || (keys && !switched && ctx->input.key[W95_KEY_ENTER]))){
        result = w95_file_choose(view, &listing, name, mode, &next_dir);
    }

    if(next_dir >= 0){
        if(w95_file_listing(files, user, next_dir, &listing)){
            *directory = next_dir;
            name[0] = 0;
            view->frame = 0;
            view->notice = NULL;
        }else{
            view->notice = "Could not open that folder.";
        }
    }

    if(!available || view->notice){
        w95_label(ctx, available ? view->notice : "Could not read this folder.");
    }

    if(result != W95_DIALOG_NONE){
        view->frame = 0;
        *open = false;
        ctx->wm.windows[ctx->wm.current].seen = 0;
        ctx->input.key[W95_KEY_ESCAPE] = false;
        ctx->input.key[W95_KEY_ENTER] = false;
        ctx->input.key[W95_KEY_SPACE] = false;
    }

    w95_end_window(ctx);

    return result;
}

/*========================================================================*/

//<----- logical-pixel geometry uses the font atlas brush to share ordinary gui batches.
s_w95_colormap w95_colormap(int kind){
    static const s_w95_color category[] = {0x003c91ff, 0xad3300ff, 0x00734aff, 0x853d96ff, 0x926500ff, 0x16788cff, 0xaf1b49ff, 0x444444ff};
    static const s_w95_color sequential[] = {0xf2f8ffff, 0xbadce8ff, 0x64aac4ff, 0x2879a2ff, 0x083668ff};
    static const s_w95_color diverging[] = {0x275398ff, 0x9dcae1ff, 0xf7f4e9ff, 0xedab84ff, 0xa7342bff};

    switch(kind){
        case W95_MAP_SEQUENTIAL: return (s_w95_colormap){sequential, 5, false};
        case W95_MAP_DIVERGING: return (s_w95_colormap){diverging, 5, false};
        default: return (s_w95_colormap){category, 8, true};
    }
}

/*========================================================================*/

s_w95_plot_style *w95_plot_style(s_w95 *ctx){
    if(!ctx->plot_style_ready){
        ctx->plot_style = (s_w95_plot_style){.background = ctx->style.field, .axis = ctx->style.text, .grid = 0xd8d8d8ffu,
            .selection = 0x00339945u, .thickness = 1.5f, .marker_size = 4, .padding = 5, .tick_length = 4,
            .colormap = w95_colormap(W95_MAP_SEQUENTIAL), .palette = w95_colormap(W95_MAP_CATEGORICAL)};
        ctx->plot_style_ready = true;
    }

    return &ctx->plot_style;
}

/*========================================================================*/

static s_w95_color w95_map_sample(s_w95_colormap map, double t){
    if(!map.colors || !map.count || !isfinite(t)){
        return 0;
    }
    if(t <= 0 || map.count == 1){
        return map.colors[0];
    }
    if(t >= 1){
        return map.colors[map.count - 1];
    }

    double position = t * (double)(map.discrete ? map.count : map.count - 1);
    size_t i = (size_t)position;

    if(map.discrete || i >= map.count - 1){
        return map.colors[i < map.count ? i : map.count - 1];
    }

    double fraction = position - (double)i;
    s_w95_color value = 0;

    for(int shift = 0; shift <= 24; shift += 8){
        double a = (map.colors[i] >> shift) & 255u;
        double b = (map.colors[i + 1] >> shift) & 255u;
        value |= (uint32_t)(a + (b - a) * fraction + 0.5) << shift;
    }

    return value;
}

/*========================================================================*/

s_w95_color w95_plot_palette(s_w95 *ctx, size_t index){
    s_w95_colormap map = w95_plot_style(ctx)->palette;
    return map.count && map.colors ? map.colors[index % map.count] : ctx->style.text;
}

/*========================================================================*/

s_w95_color w95_plot_color(s_w95 *ctx, double fraction){
    return w95_map_sample(w95_plot_style(ctx)->colormap, fraction);
}

/*========================================================================*/

void *w95_plot_scratch(s_w95 *ctx, size_t size){
    ctx->plot_work = w95_grow(ctx, ctx->plot_work, size, &ctx->plot_work_cap, 1);
    return size <= ctx->plot_work_cap ? ctx->plot_work : NULL;
}

/*========================================================================*/

void w95_color_scale(s_w95 *ctx, const char *label, double minimum, double maximum, int height){
    s_w95_rect r = w95_place(ctx, 0, height > 0 ? height : W95_FONT_LINE + 16);

    if(r.w < 4 || r.h < 4 || !w95_push_clip(ctx, r)){
        return;
    }

    s_w95_rect bar = {r.x, r.y, r.w, w95_max(4, r.h - W95_FONT_LINE)};
    w95_bevel(ctx, bar, true);
    bar = w95_inset(bar, 2);
    int steps = w95_min(bar.w, 128);

    for(int i = 0; i < steps; ++i){
        int x = (int)((int64_t)i * bar.w / steps);
        int right = (int)((int64_t)(i + 1) * bar.w / steps);
        w95_fill(ctx, (s_w95_rect){bar.x + x, bar.y, right - x, bar.h}, w95_plot_color(ctx, (double)i / w95_max(1, steps - 1)));
    }

    char left[40], right[40];
    snprintf(left, sizeof(left), "%.5g", minimum);
    snprintf(right, sizeof(right), "%.5g", maximum);
    int y = bar.y + bar.h + 2;
    w95_text(ctx, r.x, y, left, ctx->style.text);
    w95_text(ctx, r.x + r.w - w95_text_width(ctx, right), y, right, ctx->style.text);

    if(label && r.w > 2 * w95_max(w95_text_width(ctx, left), w95_text_width(ctx, right)) + w95_text_width(ctx, label) + 8){
        w95_text(ctx, r.x + (r.w - w95_text_width(ctx, label)) / 2, y, label, ctx->style.text);
    }

    w95_pop_clip(ctx);
}

/*========================================================================*/

static s_w95_vertex w95_plot_vertex(s_w95_point p, s_w95_color color){
    s_w95_vertex v = w95_vertex(0, 0, 0.5f / W95_FONT_WIDTH, 0.5f / W95_FONT_HEIGHT, color);
    v.x = (float)p.x;
    v.y = (float)p.y;
    return v;
}

/*========================================================================*/

static void w95_plot_face(s_w95 *ctx, const s_w95_point *points, const s_w95_color *colors, bool quad){
    s_w95_vertex *v = w95_mesh(ctx, W95_FONT_TEXTURE, quad ? 1u : 0u);

    if(v){
        for(int i = 0; i < (quad ? 4 : 3); ++i){
            v[i] = w95_plot_vertex(points[i], colors[i]);
        }
    }
}

/*========================================================================*/

//<----- intersect in extended precision before narrowing vertices to the renderer's floats.
static s_w95_point w95_edge_cut(s_w95_point a, s_w95_point b, bool y_axis, double edge){
    long double av = y_axis ? a.y : a.x, bv = y_axis ? b.y : b.x;
    long double scale = fmaxl(1, fmaxl(fabsl(av), fabsl(bv)));
    long double da = fabsl(edge / scale - av / scale), db = fabsl(edge / scale - bv / scale);
    long double other_a = y_axis ? a.x : a.y, other_b = y_axis ? b.x : b.y;
    double other = da + db > 0 ? (double)((db / (da + db)) * other_a + (da / (da + db)) * other_b) : (double)other_a;

    return y_axis ? (s_w95_point){other, edge} : (s_w95_point){edge, other};
}

/*========================================================================*/

static bool w95_plot_clip_segment(s_w95_point *a, s_w95_point *b, s_w95_rect r, double margin){
    double edges[] = {r.x - margin, (double)r.x + r.w + margin, r.y - margin, (double)r.y + r.h + margin};

    for(int i = 0; i < 4; ++i){
        double av = i < 2 ? a->x : a->y, bv = i < 2 ? b->x : b->y;
        bool off_a = (i & 1) ? av > edges[i] : av < edges[i];
        bool off_b = (i & 1) ? bv > edges[i] : bv < edges[i];

        if(off_a && off_b){
            return false;
        }

        if(off_a != off_b){
            s_w95_point hit = w95_edge_cut(*a, *b, i >= 2, edges[i]);

            if(off_a){
                *a = hit;
            }else{
                *b = hit;
            }
        }
    }

    return true;
}

/*========================================================================*/

static void w95_stroke_piece(s_w95 *ctx, s_w95_point a, s_w95_point b, double nx, double ny, double radius, s_w95_color color){
    double dx = nx * radius, dy = ny * radius;
    s_w95_point q[4] = {{a.x + dx, a.y + dy}, {b.x + dx, b.y + dy}, {b.x - dx, b.y - dy}, {a.x - dx, a.y - dy}};
    s_w95_color inks[4] = {color, color, color, color};
    w95_plot_face(ctx, q, inks, true);

    if(ctx->plot_style.antialias){
        s_w95_color fade[] = {color, color, color & 0xffffff00u, color & 0xffffff00u};

        for(int i = 0; i < 4; i += 2){
            double side = i ? -1 : 1;
            s_w95_point p = q[i], t = q[i + 1];
            s_w95_point fringe[] = {p, t, {t.x + side * nx, t.y + side * ny}, {p.x + side * nx, p.y + side * ny}};
            w95_plot_face(ctx, fringe, fade, true);
        }
    }
}

/*========================================================================*/

static void w95_screen_segment(s_w95 *ctx, s_w95_point a, s_w95_point b, s_w95_color color, float thickness, int pattern){
    double width = fmin(256, fmax(0.5, thickness));

    if(!(color & 255u) || !w95_plot_clip_segment(&a, &b, ctx->clip, width)){
        return;
    }

    double dx = b.x - a.x, dy = b.y - a.y;
    if(pattern != W95_PATTERN_DASH && pattern != W95_PATTERN_DOT){
        if(!dy){
            if(dx){
                w95_stroke_piece(ctx, a, b, 0, copysign(1, dx), width / 2, color);
            }

            return;
        }
        if(!dx){
            w95_stroke_piece(ctx, a, b, -copysign(1, dy), 0, width / 2, color);
            return;
        }
    }

    double length = hypot(dx, dy);

    if(!(length > 0) || !isfinite(length)){
        return;
    }

    dx /= length;
    dy /= length;

    if(pattern != W95_PATTERN_DASH && pattern != W95_PATTERN_DOT){
        w95_stroke_piece(ctx, a, b, -dy, dx, width / 2, color);
        return;
    }

    double dash = pattern == W95_PATTERN_DOT ? width : width * 4;

    for(double at = 0; at < length; at += dash + width * 2){
        double end = fmin(length, at + dash);
        w95_stroke_piece(ctx, (s_w95_point){a.x + at * dx, a.y + at * dy}, (s_w95_point){a.x + end * dx, a.y + end * dy}, -dy, dx, width / 2, color);
    }
}

/*========================================================================*/

void w95_plot_segment(s_w95 *ctx, s_w95_point a, s_w95_point b, s_w95_color color, float thickness, int pattern){
    if(w95_plot_pixels(ctx, a, &a.x, &a.y) && w95_plot_pixels(ctx, b, &b.x, &b.y)){
        w95_screen_segment(ctx, a, b, color, thickness, pattern);
    }
}

/*========================================================================*/

static void w95_screen_rectangle(s_w95 *ctx, s_w95_point a, s_w95_point b, s_w95_color color){
    s_w95_rect clip = ctx->clip;
    double l = fmax(clip.x, fmin(a.x, b.x)), t = fmax(clip.y, fmin(a.y, b.y));
    double r = fmin((double)clip.x + clip.w, fmax(a.x, b.x)), d = fmin((double)clip.y + clip.h, fmax(a.y, b.y));

    if(l < r && t < d){
        w95_fill(ctx, (s_w95_rect){(int)floor(l), (int)floor(t), (int)(ceil(r) - floor(l)), (int)(ceil(d) - floor(t))}, color);
    }
}

/*========================================================================*/

void w95_plot_rectangle(s_w95 *ctx, s_w95_point a, s_w95_point b, s_w95_color color){
    if(w95_plot_pixels(ctx, a, &a.x, &a.y) && w95_plot_pixels(ctx, b, &b.x, &b.y)){
        w95_screen_rectangle(ctx, a, b, color);
    }
}

/*========================================================================*/

void w95_plot_triangle(s_w95 *ctx, s_w95_point a, s_w95_point b, s_w95_point c, s_w95_color color){
    s_w95_point points[2][8] = {{a, b, c}};
    int n = 3;
    s_w95_color colors[] = {color, color, color};

    for(int i = 0; i < n; ++i){
        s_w95_point *p = &points[0][i];

        if(!w95_plot_pixels(ctx, *p, &p->x, &p->y)){
            return;
        }
    }

    double edges[] = {ctx->clip.x, (double)ctx->clip.x + ctx->clip.w, ctx->clip.y, (double)ctx->clip.y + ctx->clip.h};

    for(int side = 0; side < 4 && n; ++side){
        s_w95_point *src = points[side % 2], *dst = points[1 - side % 2];
        int count = 0;
        s_w95_point prev = src[n - 1];
        double pv = side < 2 ? prev.x : prev.y;
        bool inside = (side & 1) ? pv <= edges[side] : pv >= edges[side];

        for(int i = 0; i < n; ++i){
            double v = side < 2 ? src[i].x : src[i].y;
            bool next = (side & 1) ? v <= edges[side] : v >= edges[side];

            if(next != inside){
                dst[count++] = w95_edge_cut(prev, src[i], side >= 2, edges[side]);
            }

            if(next){
                dst[count++] = src[i];
            }

            prev = src[i];
            inside = next;
        }

        n = count;
    }

    for(int i = 1; i + 1 < n; ++i){
        s_w95_point tri[] = {points[0][0], points[0][i], points[0][i + 1]};
        w95_plot_face(ctx, tri, colors, false);
    }
}

/*========================================================================*/

void w95_plot_marker(s_w95 *ctx, s_w95_point p, s_w95_color color, float size, int marker){
    if(marker <= W95_MARKER_NONE || marker > W95_MARKER_ASTERISK || !w95_plot_pixels(ctx, p, &p.x, &p.y)){
        return;
    }

    double r = fmin(256, fmax(0.5, size));
    s_w95_rect clip = ctx->clip;

    if(p.x + r < clip.x || p.x - r > (double)clip.x + clip.w || p.y + r < clip.y || p.y - r > (double)clip.y + clip.h){
        return;
    }

    if(marker >= W95_MARKER_CROSS){
        if(marker != W95_MARKER_CROSS){
            w95_screen_segment(ctx, (s_w95_point){p.x - r, p.y}, (s_w95_point){p.x + r, p.y}, color, 1, 0);
            w95_screen_segment(ctx, (s_w95_point){p.x, p.y - r}, (s_w95_point){p.x, p.y + r}, color, 1, 0);
        }

        if(marker != W95_MARKER_PLUS){
            w95_screen_segment(ctx, (s_w95_point){p.x - r, p.y - r}, (s_w95_point){p.x + r, p.y + r}, color, 1, 0);
            w95_screen_segment(ctx, (s_w95_point){p.x - r, p.y + r}, (s_w95_point){p.x + r, p.y - r}, color, 1, 0);
        }

        return;
    }

    static const double shape[][8][2] = {
        {{1, 0}, {0.707, 0.707}, {0, 1}, {-0.707, 0.707}, {-1, 0}, {-0.707, -0.707}, {0, -1}, {0.707, -0.707}},
        {{-1, -1}, {1, -1}, {1, 1}, {-1, 1}}, {{0, -1}, {1, 0}, {0, 1}, {-1, 0}},
        {{0, -1}, {1, 1}, {-1, 1}}, {{0, 1}, {-1, -1}, {1, -1}}, {{-1, 0}, {1, -1}, {1, 1}}, {{1, 0}, {-1, 1}, {-1, -1}}
    };
    int count = marker == W95_MARKER_CIRCLE ? 8 : marker <= W95_MARKER_DIAMOND ? 4 : 3;
    s_w95_point hull[8];

    for(int i = 0; i < count; ++i){
        hull[i] = (s_w95_point){p.x + shape[marker - 1][i][0] * r, p.y + shape[marker - 1][i][1] * r};
    }

    s_w95_color colors[] = {color, color, color, color};

    if(count <= 4){
        w95_plot_face(ctx, hull, colors, count == 4);
    }else{
        for(int i = 1; i < count - 1; ++i){
            s_w95_point tri[] = {hull[0], hull[i], hull[i + 1]};
            w95_plot_face(ctx, tri, colors, false);
        }
    }
}

/*========================================================================*/

//<----- subplot proportions, shared ranges and shared legend
static double w95_grid_weight(float weight){
    return isfinite(weight) && weight > 0 ? weight : 1.0;
}

/*========================================================================*/

static int w95_grid_offset(const float *weights, int count, int index, int size){
    if(!weights){
        return (int)((int64_t)size * index / count);
    }

    double sum = 0, prefix = 0;

    for(int i = 0; i < count; ++i){
        sum += w95_grid_weight(weights[i]);

        if(i < index){
            prefix = sum;
        }
    }

    return (int)round(size * (prefix / sum));
}

/*========================================================================*/

static float *w95_grid_weights(s_w95 *ctx, s_w95_id id, int count){
    if((size_t)count > SIZE_MAX / sizeof(float)){
        return NULL;
    }

    return w95_state(ctx, w95_mix(id ^ (unsigned)count), (size_t)count * sizeof(float));
}

/*========================================================================*/

static void w95_grid_dividers(s_w95 *ctx, bool vertical, int count, float *weights, int gap){
    s_w95_grid *g = &ctx->grid;
    s_w95_rect r = g->area;
    int size = (vertical ? r.w : r.h) - gap * (count - 1);
    double total = 0, prefix = 0;

    for(int i = 0; i < count; ++i){
        total += w95_grid_weight(weights[i]);
    }

    for(int i = 0; i + 1 < count; ++i){
        double previous = prefix;
        double left = w95_grid_weight(weights[i]), right = w95_grid_weight(weights[i + 1]);
        prefix += left;
        int offset = (int)round(size * (prefix / total)) + i * gap;
        s_w95_rect grip = vertical ? (s_w95_rect){r.x + offset, r.y, gap, r.h} : (s_w95_rect){r.x, r.y + offset, r.w, gap};
        s_w95_action a = w95_interact(ctx, w95_id(ctx, vertical ? "##column divider" : "##row divider"), grip, false);

        if(a.hovered || a.held){
            w95_set_cursor(ctx, vertical ? W95_CURSOR_SIZE_X : W95_CURSOR_SIZE_Y);
        }

        if(a.held && size > 0){
            int pos = vertical ? ctx->input.mx - r.x : ctx->input.my - r.y;
            double proposed = total * (pos - i * gap - gap * 0.5) / size - previous;
            double pair = left + right;
            double minimum = fmin(pair * 0.33, 24 * total / size);
            double bounded = fmax(minimum, fmin(pair - minimum, proposed));
            weights[i] = (float)fmin(FLT_MAX, bounded);
            weights[i + 1] = (float)fmin(FLT_MAX, pair - bounded);
            prefix = previous + bounded;
        }
    }
}

/*========================================================================*/

bool w95_subplots_begin(s_w95 *ctx, const char *label, int rows, int cols, int height, int gap, float *row_weights, float *col_weights, unsigned flags){
    s_w95_grid *g = &ctx->grid;

    if(g->view || ctx->plot.active || !label || rows < 1 || cols < 1){
        return false;
    }

    s_w95_rect area = w95_place(ctx, 0, height);
    s_w95_id id = w95_id(ctx, label);

    if(!id || !w95_begin_container(ctx, label, area, 0)){
        return false;
    }

    g->view = w95_state(ctx, id, sizeof(*g->view));

    if(!g->view){
        w95_end_container(ctx);
        return false;
    }

    g->flags = flags;
    g->id = id;
    g->area = area;
    g->rows = rows;
    g->cols = cols;
    g->count = g->used = 0;
    g->view->display[0] = g->view->x;
    g->view->display[1] = g->view->y;
    g->view->union_fit[0] = g->view->union_fit[1] = (s_w95_range){INFINITY, -INFINITY};
    memcpy(g->view->margins, g->view->next_margins, sizeof(g->view->margins));
    memset(g->view->next_margins, 0, sizeof(g->view->next_margins));

    if(flags & W95_SUBPLOT_LEGEND){
        int reserve = w95_min(area.h, W95_FONT_LINE + 6);
        g->area.h -= reserve;
        g->legend = (s_w95_rect){area.x, area.y + g->area.h, area.w, reserve};
    }

    int desired = w95_max((flags & W95_SUBPLOT_RESIZE) ? 4 : 0, gap);
    g->gap_x = w95_min(desired, g->area.w / cols);
    g->gap_y = w95_min(desired, g->area.h / rows);
    g->rows_weight = row_weights;
    g->cols_weight = col_weights;

    if(flags & W95_SUBPLOT_RESIZE){
        if(rows > 1 && !row_weights){
            g->rows_weight = w95_grid_weights(ctx, w95_hash(id, "row sizes"), rows);
        }

        if(cols > 1 && !col_weights){
            g->cols_weight = w95_grid_weights(ctx, w95_hash(id, "column sizes"), cols);
        }

        if(g->rows_weight){
            w95_grid_dividers(ctx, false, rows, g->rows_weight, g->gap_y);
        }

        if(g->cols_weight){
            w95_grid_dividers(ctx, true, cols, g->cols_weight, g->gap_x);
        }
    }

    return true;
}

/*========================================================================*/

bool w95_subplot_cell(s_w95 *ctx, int row, int col){
    s_w95_grid *g = &ctx->grid;

    if(!g->view || ctx->plot.active || row < 0 || col < 0 || row >= g->rows || col >= g->cols){
        return false;
    }

    if(g->cell_scope){
        w95_pop_id(ctx);
        g->cell_scope = false;
    }

    int width = g->area.w - g->gap_x * (g->cols - 1);
    int height = g->area.h - g->gap_y * (g->rows - 1);
    int x = w95_grid_offset(g->cols_weight, g->cols, col, width);
    int y = w95_grid_offset(g->rows_weight, g->rows, row, height);
    int end_x = w95_grid_offset(g->cols_weight, g->cols, col + 1, width);
    int end_y = w95_grid_offset(g->rows_weight, g->rows, row + 1, height);
    char key[56];
    snprintf(key, sizeof(key), "cell %d %d", row, col);
    g->cell_scope = w95_push_id(ctx, key);

    if(g->cell_scope){
        w95_next_rect(ctx, (s_w95_rect){x + col * g->gap_x, y + row * g->gap_y, end_x - x, end_y - y});
    }

    return g->cell_scope;
}

/*========================================================================*/

static void w95_subplot_setup(s_w95 *ctx){
    s_w95_grid *g = &ctx->grid;

    if(!g->view){
        return;
    }

    if(g->flags & W95_SUBPLOT_CROSSHAIR){
        ctx->plot.flags |= W95_PLOT_CROSSHAIR;
    }

    if((g->flags & W95_SUBPLOT_LINK_X) && !ctx->plot.axes[0].spec.link){
        ctx->plot.axes[0].spec.link = &g->view->x;
    }

    if((g->flags & W95_SUBPLOT_LINK_Y) && !ctx->plot.axes[3].spec.link){
        ctx->plot.axes[3].spec.link = &g->view->y;
    }
}

static void w95_axis_assign(s_w95_plot_engine *p, int i, s_w95_range r);

/*========================================================================*/

static bool w95_grid_auto_axis(s_w95 *ctx, int d){
    s_w95_grid_view *v = ctx->grid.view;
    const s_w95_axis *axis = &ctx->plot.axes[d * 3].spec;

    return v && axis->link == (d ? &v->y : &v->x) && !(axis->flags & W95_AXIS_MANUAL);
}

/*========================================================================*/

static void w95_subplot_prepare_fit(s_w95 *ctx, bool force){
    for(int d = 0; d < 2; ++d){
        if(w95_grid_auto_axis(ctx, d)){
            s_w95_grid_view *v = ctx->grid.view;

            if(force){
                v->fixed[d] = false;
                v->display[d] = (s_w95_range){0};
            }

            ctx->plot.view->frozen[d * 3] = v->fixed[d];
            ctx->plot.axes[d * 3].fitting = !v->fixed[d];
        }
    }
}

/*========================================================================*/

static void w95_subplot_finish_fit(s_w95 *ctx){
    for(int d = 0; d < 2; ++d){
        if(w95_grid_auto_axis(ctx, d) && ctx->plot.axes[d * 3].fitting){
            s_w95_grid_view *v = ctx->grid.view;
            s_w95_range local = ctx->plot.view->range[d * 3];
            s_w95_range fit = ctx->plot.axes[d * 3].fit;

            if(fit.min <= fit.max){
                v->union_fit[d].min = fmin(v->union_fit[d].min, local.min);
                v->union_fit[d].max = fmax(v->union_fit[d].max, local.max);
            }

            if(v->display[d].min < v->display[d].max){
                w95_axis_assign(&ctx->plot, d * 3, v->display[d]);
            }
        }
    }
}

/*========================================================================*/

static void w95_subplot_after_plot(s_w95 *ctx){
    for(int d = 0; d < 2; ++d){
        if(w95_grid_auto_axis(ctx, d) && ctx->plot.view->frozen[d * 3]){
            ctx->grid.view->fixed[d] = true;
        }
    }
}

/*========================================================================*/

static s_w95_id w95_subplot_visibility(s_w95 *ctx, const char *label, s_w95_id fallback){
    s_w95_grid *g = &ctx->grid;
    return g->view && (g->flags & W95_SUBPLOT_LEGEND) ? w95_hash(g->id, label) : fallback;
}

/*========================================================================*/

static bool w95_subplot_crosshair(s_w95 *ctx, bool hovered, s_w95_point *data){
    s_w95_grid *g = &ctx->grid;

    if(!g->view || !(g->flags & W95_SUBPLOT_CROSSHAIR)){
        return hovered;
    }

    if(hovered){
        g->view->cross = *data;
        g->view->cross_frame = ctx->frame;
    }else if(g->view->cross_frame && ctx->frame - g->view->cross_frame <= 1 && w95_contains(g->area, ctx->input.mx, ctx->input.my) && w95_wm_hit(ctx)){
        *data = g->view->cross;
        return true;
    }

    return hovered;
}

/*========================================================================*/

static int w95_grid_legend_width(s_w95 *ctx, const s_w95_grid_entry *entry){
    return 19 + w95_text_width(ctx, ctx->grid.names + entry->name);
}

/*========================================================================*/

static bool w95_subplot_legend(s_w95 *ctx){
    s_w95_grid *g = &ctx->grid;

    if(!g->view || !(g->flags & W95_SUBPLOT_LEGEND)){
        return false;
    }

    for(size_t i = 0; i < ctx->plot.count; ++i){
        s_w95_plot_item *item = &ctx->plot.items[i];

        if(!item->view || (item->series.flags & W95_SERIES_NO_LEGEND)){
            continue;
        }

        size_t k = 0;

        while(k < g->count && g->entries[k].view != item->view){
            ++k;
        }

        bool interactive = !ctx->disabled && !(ctx->plot.flags & W95_PLOT_NO_INPUT);

        if(k < g->count){
            g->entries[k].interactive |= interactive;
            continue;
        }

        const char *label = item->series.label;
        size_t n = w95_visible(label);

        if(!n || n >= SIZE_MAX - g->used){
            continue;
        }

        g->entries = w95_grow(ctx, g->entries, g->count + 1, &g->entry_cap, sizeof(*g->entries));
        g->names = w95_grow(ctx, g->names, g->used + n + 1, &g->name_cap, 1);

        if(g->entry_cap <= g->count || g->name_cap < g->used + n + 1){
            break;
        }

        g->entries[g->count++] = (s_w95_grid_entry){g->used, item->view, item->series.color, item->id, interactive};
        memcpy(g->names + g->used, label, n);
        g->names[g->used + n] = 0;
        g->used += n + 1;
    }

    if(!ctx->disabled && !(ctx->plot.flags & W95_PLOT_NO_INPUT) && w95_contains(g->legend, ctx->input.mx, ctx->input.my) && w95_wm_hit(ctx)){
        int x = g->legend.x + 3;

        for(size_t i = (size_t)g->view->legend_first; i < g->count && x < g->legend.x + g->legend.w; ++i){
            const s_w95_grid_entry *entry = &g->entries[i];
            int w = w95_grid_legend_width(ctx, entry);

            if(ctx->input.mx >= x && ctx->input.mx < x + w){
                for(size_t k = 0; k < ctx->plot.count; ++k){
                    if(ctx->plot.items[k].view == entry->view){
                        ctx->plot.legend_hover = ctx->plot.items[k].id;
                        break;
                    }
                }

                break;
            }

            x += w + 4;
        }
    }

    return true;
}

/*========================================================================*/

void w95_subplots_end(s_w95 *ctx){
    s_w95_grid *g = &ctx->grid;

    if(!g->view){
        return;
    }

    if(g->cell_scope){
        w95_pop_id(ctx);
        g->cell_scope = false;
    }

    if((g->flags & W95_SUBPLOT_LEGEND) && w95_push_clip(ctx, g->legend)){
        s_w95_rect bar = g->legend;
        w95_fill(ctx, bar, ctx->style.face);
        int max_first = g->count > INT_MAX ? INT_MAX : w95_max(0, (int)g->count - 1);
        int first = w95_clamp(g->view->legend_first, 0, max_first);

        bool interactive = false;

        for(size_t i = 0; i < g->count; ++i){
            interactive |= g->entries[i].interactive;
        }

        if(interactive && !ctx->disabled && w95_contains(bar, ctx->input.mx, ctx->input.my) && w95_wm_hit(ctx) && ctx->input.wheel_y){
            first = w95_clamp(w95_coord((int64_t)first - ctx->input.wheel_y), 0, max_first);
            ctx->input.wheel_y = 0;
        }

        g->view->legend_first = first;
        int x = bar.x + 3;

        for(size_t i = (size_t)first; i < g->count && x < bar.x + bar.w; ++i){
            s_w95_grid_entry *entry = &g->entries[i];
            const char *label = g->names + entry->name;
            s_w95_rect button = {x, bar.y, w95_grid_legend_width(ctx, entry), bar.h};
            s_w95_action a = {0};

            if(entry->interactive){
                a = w95_interact(ctx, w95_mix(entry->id ^ g->id), button, true);
            }

            if(a.clicked){
                entry->view->hidden = !entry->view->hidden;
            }

            s_w95_color ink = entry->view->hidden ? ctx->style.disabled : entry->color;
            w95_fill(ctx, (s_w95_rect){x + 2, bar.y + (bar.h - 8) / 2, 8, 8}, ink);
            w95_text(ctx, x + 14, bar.y + (bar.h - W95_FONT_LINE) / 2, label, ctx->style.text);

            if(a.focused){
                w95_focus_ring(ctx, button);
            }

            x += button.w + 4;
        }

        w95_pop_clip(ctx);
    }

    for(int d = 0; d < 2; ++d){
        s_w95_range r = g->view->union_fit[d];

        if(!g->view->fixed[d] && r.min < r.max){
            s_w95_range *link = d ? &g->view->y : &g->view->x;
            *link = r;
        }
    }

    w95_end_container(ctx);
    g->view = NULL;
}

/*========================================================================*/

static void w95_subplot_align(s_w95 *ctx, int margins[4]){
    s_w95_grid_view *v = ctx->grid.view;

    if(v){
        for(int i = 0; i < 4; ++i){
            v->next_margins[i] = w95_max(v->next_margins[i], margins[i]);
            margins[i] = w95_max(margins[i], v->margins[i]);
        }
    }
}

/*========================================================================*/

//<----- plot submission and persistent axis state
static void w95_plot_note_item(s_w95 *ctx, const s_w95_series *s, const void *payload, bool fit);
static void w95_subplot_prepare_fit(s_w95 *ctx, bool force_fit);
static void w95_subplot_finish_fit(s_w95 *ctx);
static void w95_subplot_after_plot(s_w95 *ctx);
static void w95_subplot_align(s_w95 *ctx, int margins[4]);
static void w95_subplot_setup(s_w95 *ctx);
static s_w95_id w95_subplot_visibility(s_w95 *ctx, const char *label, s_w95_id fallback);
static bool w95_subplot_legend(s_w95 *ctx);
static bool w95_subplot_crosshair(s_w95 *ctx, bool hovered, s_w95_point *data);

/*========================================================================*/

static void w95_plot_cleanup(s_w95 *ctx){
    s_w95_plot_engine *p = &ctx->plot;
    w95_release(ctx, p->items, p->cap * sizeof(*p->items));
    w95_release(ctx, p->arena, p->arena_cap);
    w95_release(ctx, p->order, p->order_cap * sizeof(*p->order));
}

/*========================================================================*/

s_w95_plot_bindings *w95_plot_bindings(s_w95 *ctx){
    s_w95_plot_engine *p = &ctx->plot;

    if(!p->bindings_set){
        p->bindings = (s_w95_plot_bindings){W95_PLOT_SHIFT, W95_PLOT_CTRL, W95_PLOT_ALT, W95_KEY_F, W95_MOUSE_LEFT, W95_MOUSE_RIGHT, W95_KEY_ESCAPE};
        p->bindings_set = true;
    }

    return &p->bindings;
}

/*========================================================================*/

bool w95_plot_begin(s_w95 *ctx, const char *label, int width, int height, unsigned flags){
    if(!ctx || !ctx->in_frame || !label){
        return false;
    }
    if(ctx->plot.active){
        ctx->error = "nested plots require separate subplot cells";
        return false;
    }

    s_w95_plot_engine *p = &ctx->plot;
    p->outer = w95_place(ctx, width, height > 0 ? height : 200);
    s_w95_rect clip = w95_intersection(ctx->clip, p->outer);
    p->id = w95_id(ctx, label);

    if(clip.w <= 0 || clip.h <= 0 || p->outer.w < 4 || p->outer.h < 4 || !p->id){
        return false;
    }

    p->view = w95_state(ctx, p->id, sizeof(*p->view));

    if(!p->view || !w95_push_clip(ctx, p->outer)){
        return false;
    }

    if(!w95_push_id(ctx, label)){
        w95_pop_clip(ctx);
        return false;
    }

    ctx->path[ctx->id_depth - 1] = p->id;
    p->legend_hover = 0;
    p->active = true;
    p->count = p->used = 0;
    p->title = label;
    p->area = p->outer;
    p->legend = (s_w95_rect){0};
    p->hovered = false;
    p->nearest_name = NULL;
    p->nearest_d = 144.0;
    p->digital_top = 0;
    p->flags = flags;
    p->metrics = (s_w95_plot_metrics){0};
    memset(p->axes, 0, sizeof(p->axes));
    for(int i = 3; i < 6; ++i){
        p->axes[i].label_space = p->view->label_space[i];
    }

    p->x_axis = 0;
    p->y_axis = 3;
    p->axes[0].enabled = p->axes[3].enabled = true;

    return true;
}

/*========================================================================*/

void w95_plot_axis(s_w95 *ctx, bool vertical, int index, s_w95_axis axis){
    if(!ctx->plot.active || ctx->plot.replay || index < 0 || index >= 3){
        return;
    }

    s_w95_plot_axis *a = &ctx->plot.axes[index + (vertical ? 3 : 0)];
    a->spec = axis;
    a->enabled = true;
}

/*========================================================================*/

void w95_plot_axes(s_w95 *ctx, int x_axis, int y_axis){
    ctx->plot.x_axis = w95_clamp(x_axis, 0, 2);
    ctx->plot.y_axis = 3 + w95_clamp(y_axis, 0, 2);
}

/*========================================================================*/

bool w95_plot_register(s_w95 *ctx, s_w95_series series, w95_plot_item_fn callback, const void *payload, size_t bytes){
    s_w95_plot_engine *p = &ctx->plot;

    if(!p->active || p->replay || !callback || !series.label || (bytes && !payload)){
        return false;
    }

    const char *key = series.key ? series.key : series.label;
    size_t len = strlen(series.label) + 1;
    size_t key_bytes = key == series.label ? 0 : strlen(key) + 1;
    size_t align = sizeof(u_w95_plot_align);

    if(len > SIZE_MAX - p->used || key_bytes > SIZE_MAX - p->used - len || p->used + len + key_bytes > SIZE_MAX - align){
        ctx->error = "plot item capacity exceeded";
        return false;
    }

    size_t offset = ((p->used + len + key_bytes + align - 1) / align) * align;

    if(bytes > SIZE_MAX - offset){
        ctx->error = "plot payload capacity exceeded";
        return false;
    }

    p->items = w95_grow(ctx, p->items, p->count + 1, &p->cap, sizeof(*p->items));
    p->arena = w95_grow(ctx, p->arena, offset + bytes, &p->arena_cap, 1);

    if(p->count >= p->cap || offset + bytes > p->arena_cap){
        return false;
    }

    s_w95_id id = w95_mix(p->id ^ w95_id(ctx, key));
    s_w95_id vis = w95_subplot_visibility(ctx, key, id);
    s_w95_series_view *view = callback == w95_plot_note_item ? &p->unlisted[(series.flags & W95_SERIES_HIDDEN) != 0] : w95_state(ctx, vis, sizeof(*view));

    if(!view){
        return false;
    }
    if(!view->initialized){
        view->initialized = true;
        view->hidden = (series.flags & W95_SERIES_HIDDEN) != 0;
    }

    s_w95_plot_style *style = w95_plot_style(ctx);
    series.x_axis = w95_clamp(series.x_axis, 0, 2);
    series.y_axis = w95_clamp(series.y_axis, 0, 2);
    p->axes[series.x_axis].enabled = p->axes[series.y_axis + 3].enabled = true;
    series.color = series.color ? series.color : w95_plot_palette(ctx, ctx->grid.view && (ctx->grid.flags & W95_SUBPLOT_LEGEND) ? (size_t)vis : p->count);
    series.fill = series.fill ? series.fill : series.color;
    series.thickness = series.thickness > 0 ? series.thickness : style->thickness;
    series.marker_size = series.marker_size > 0 ? series.marker_size : style->marker_size;
    float opacity = series.opacity > 0.0f ? fminf(1.0f, series.opacity) : 1.0f;
    series.fill = (series.fill & ~255u) | (uint32_t)((series.fill & 255u) * opacity);
    memcpy(p->arena + p->used, series.label, len);
    size_t key_offset = p->used;

    if(key_bytes){
        key_offset += len;
        memcpy(p->arena + key_offset, key, key_bytes);
    }

    if(bytes){
        memcpy(p->arena + offset, payload, bytes);
    }

    p->items[p->count] = (s_w95_plot_item){series, callback, id, view, p->used, key_offset, offset};
    ++p->count;
    p->used = offset + bytes;

    return true;
}

/*========================================================================*/

static s_w95_series_view *w95_plot_find_series(const s_w95 *ctx, const char *label){
    const s_w95_plot_engine *p = &ctx->plot;

    if(!label){
        return NULL;
    }

    for(size_t n = 0; n < p->count; ++n){
        const s_w95_plot_item *item = &p->items[n];

        if(item->callback != w95_plot_note_item && !strcmp((const char *)p->arena + item->key, label)){
            return item->view;
        }
    }

    return NULL;
}

/*========================================================================*/

bool w95_plot_set_visible(s_w95 *ctx, const char *label, bool visible){
    s_w95_series_view *view = w95_plot_find_series(ctx, label);

    if(view){
        view->hidden = !visible;
    }

    return view != NULL;
}

/*========================================================================*/

bool w95_plot_is_visible(const s_w95 *ctx, const char *label){
    s_w95_series_view *view = w95_plot_find_series(ctx, label);

    return view && !view->hidden;
}

/*========================================================================*/

bool w95_plot_pick(const s_w95 *ctx, s_w95_point *point, const char **label){
    if(!ctx->plot.nearest_name){
        return false;
    }
    if(point){
        *point = ctx->plot.nearest;
    }
    if(label){
        *label = ctx->plot.nearest_name;
    }

    return true;
}

/*========================================================================*/

static double w95_axis_forward(const s_w95_axis *a, double value){
    if(!isfinite(value)){
        return NAN;
    }

    switch(a->scale){
        case W95_SCALE_LOG: return value > 0.0 ? log10(value) : NAN;
        case W95_SCALE_SYMLOG: return copysign(log1p(fabs(value)), value);
        case W95_SCALE_CUSTOM: return a->forward && a->inverse ? a->forward(value, a->user) : NAN;
        default: return value;
    }
}

/*========================================================================*/

static double w95_axis_inverse(const s_w95_axis *a, double value){
    switch(a->scale){
        case W95_SCALE_LOG: return pow(10.0, value);
        case W95_SCALE_SYMLOG: return copysign(expm1(fabs(value)), value);
        case W95_SCALE_CUSTOM: return a->inverse && a->forward ? a->inverse(value, a->user) : NAN;
        default: return value;
    }
}

/*========================================================================*/

static bool w95_plot_valid_point(const s_w95 *ctx, s_w95_point pt){
    const s_w95_plot_engine *p = &ctx->plot;

    return isfinite(w95_axis_forward(&p->axes[p->x_axis].spec, pt.x)) && isfinite(w95_axis_forward(&p->axes[p->y_axis].spec, pt.y));
}

/*========================================================================*/

static bool w95_range_valid(s_w95_range r){
    return isfinite(r.min) && isfinite(r.max) && r.min < r.max;
}

/*========================================================================*/

static s_w95_range w95_axis_scaled(const s_w95_axis *a, s_w95_range r){
    return (s_w95_range){w95_axis_forward(a, r.min), w95_axis_forward(a, r.max)};
}

/*========================================================================*/

static double w95_axis_fraction(s_w95_range r, double value){
    double span = r.max - r.min;

    if(!isfinite(span)){
        return (value * 0.5 - r.min * 0.5) / (r.max * 0.5 - r.min * 0.5);
    }

    return (value - r.min) / span;
}

/*========================================================================*/

static double w95_axis_lerp(s_w95_range r, double t){
    if(t == 0.0){
        return r.min;
    }
    if(t == 1.0){
        return r.max;
    }

    double span = r.max - r.min;

    return isfinite(span) ? r.min + t * span : (1.0 - t) * r.min + t * r.max;
}

/*========================================================================*/

static double w95_axis_pixel(const s_w95_plot_engine *p, int i, double value){
    const s_w95_plot_axis *a = &p->axes[i];
    double t = w95_axis_fraction(a->scaled, w95_axis_forward(&a->spec, value));

    if((i >= 3) != ((a->spec.flags & W95_AXIS_INVERT) != 0)){
        t = 1.0 - t;
    }

    return i >= 3 ? p->area.y + t * (p->area.h - 1) : p->area.x + t * (p->area.w - 1);
}

/*========================================================================*/

static double w95_axis_t(const s_w95_plot_engine *p, int i, double pixel){
    double t = i >= 3 ? (pixel - p->area.y) / w95_max(1, p->area.h - 1) : (pixel - p->area.x) / w95_max(1, p->area.w - 1);

    return (i >= 3) != ((p->axes[i].spec.flags & W95_AXIS_INVERT) != 0) ? 1.0 - t : t;
}

/*========================================================================*/

bool w95_plot_pixels(const s_w95 *ctx, s_w95_point pt, double *px, double *py){
    const s_w95_plot_engine *p = &ctx->plot;
    *px = w95_axis_pixel(p, p->x_axis, pt.x);
    *py = w95_axis_pixel(p, p->y_axis, pt.y);

    return isfinite(*px) && isfinite(*py);
}

/*========================================================================*/

bool w95_plot_coords(const s_w95 *ctx, double px, double py, s_w95_point *pt){
    const s_w95_plot_engine *p = &ctx->plot;
    const s_w95_plot_axis *x = &p->axes[p->x_axis], *y = &p->axes[p->y_axis];
    pt->x = w95_axis_inverse(&x->spec, w95_axis_lerp(x->scaled, w95_axis_t(p, p->x_axis, px)));
    pt->y = w95_axis_inverse(&y->spec, w95_axis_lerp(y->scaled, w95_axis_t(p, p->y_axis, py)));

    return isfinite(pt->x) && isfinite(pt->y);
}

/*========================================================================*/

bool w95_plot_mouse(const s_w95 *ctx, s_w95_point *p){
    return w95_plot_coords(ctx, ctx->input.mx, ctx->input.my, p);
}

/*========================================================================*/

bool w95_plot_selection(const s_w95 *ctx, s_w95_point *a, s_w95_point *b){
    const s_w95_plot_view *v = ctx->plot.view;

    if(!v || !v->selected){
        return false;
    }

    *a = v->select_a;
    *b = v->select_b;

    return true;
}

/*========================================================================*/

s_w95_rect w95_plot_area(const s_w95 *ctx){ return ctx->plot.area; }

/*========================================================================*/

s_w95_plot_metrics w95_plot_metrics(const s_w95 *ctx){ return ctx->plot.metrics; }

/*========================================================================*/

s_w95_range w95_plot_range(const s_w95 *ctx, bool vertical, int index){
    if(!ctx->plot.view || index < 0 || index > 2){
        return (s_w95_range){0, 1};
    }

    return ctx->plot.view->range[(vertical ? 3 : 0) + index];
}

/*========================================================================*/

static void w95_axis_include(s_w95_plot_axis *a, double value){
    a->fit.min = fmin(a->fit.min, value);
    a->fit.max = fmax(a->fit.max, value);
}

/*========================================================================*/

void w95_plot_fit_value(s_w95 *ctx, bool vertical, double value){
    s_w95_plot_engine *p = &ctx->plot;
    s_w95_plot_axis *a = &p->axes[vertical ? p->y_axis : p->x_axis];

    if(a->fitting && isfinite(w95_axis_forward(&a->spec, value))){
        w95_axis_include(a, value);
    }
}

/*========================================================================*/

void w95_plot_fit_point(s_w95 *ctx, s_w95_point pt){
    if(w95_plot_valid_point(ctx, pt)){
        s_w95_plot_engine *p = &ctx->plot;
        s_w95_plot_axis *x = &p->axes[p->x_axis], *y = &p->axes[p->y_axis];
        s_w95_range xr = p->view->range[p->x_axis], yr = p->view->range[p->y_axis];

        if(x->fitting && (!(x->spec.flags & W95_AXIS_RANGE_FIT) || y->fitting || (pt.y >= yr.min && pt.y <= yr.max))){
            w95_axis_include(x, pt.x);
        }

        if(y->fitting && (!(y->spec.flags & W95_AXIS_RANGE_FIT) || x->fitting || (pt.x >= xr.min && pt.x <= xr.max))){
            w95_axis_include(y, pt.y);
        }
    }
}

/*========================================================================*/

void w95_plot_nearest(s_w95 *ctx, s_w95_point pt){
    s_w95_plot_engine *p = &ctx->plot;

    if(!p->hovered || !(p->flags & (W95_PLOT_TOOLTIPS | W95_PLOT_NEAREST))){
        return;
    }

    double x, y;

    if(w95_plot_pixels(ctx, pt, &x, &y) && x >= p->area.x && y >= p->area.y && x < p->area.x + p->area.w && y < p->area.y + p->area.h){
        double dx = x - ctx->input.mx, dy = y - ctx->input.my;
        double distance = dx * dx + dy * dy;

        if(distance < p->nearest_d){
            p->nearest_d = distance;
            p->nearest = pt;
            p->nearest_name = p->item_name;
            p->nearest_x_axis = p->x_axis;
            p->nearest_y_axis = p->y_axis;
        }
    }
}

/*========================================================================*/

static s_w95_range w95_axis_expand(const s_w95_axis *a, s_w95_range raw, bool pad){
    s_w95_range scaled = w95_axis_scaled(a, raw);

    if(raw.min == raw.max && isfinite(scaled.min)){
        double spacing = fabs(scaled.min - nextafter(scaled.min, 0.0));
        double d = fmax(spacing, fabs(scaled.min) * 0.05);

        if(a->scale == W95_SCALE_TIME){
            d = 1.0;
        }else if(a->scale == W95_SCALE_LOG || !(d > 0.0)){
            d = 0.5;
        }
        scaled.min -= d;
        scaled.max += d;
    }else if(pad && w95_range_valid(scaled)){
        double d = scaled.max * 0.035 - scaled.min * 0.035;
        scaled.min -= d;
        scaled.max += d;
    }else{
        return raw;
    }

    double lo = w95_axis_inverse(a, scaled.min);
    double hi = w95_axis_inverse(a, scaled.max);

    return (s_w95_range){isfinite(lo) && isfinite(w95_axis_forward(a, lo)) ? lo : raw.min, isfinite(hi) && isfinite(w95_axis_forward(a, hi)) ? hi : raw.max};
}

/*========================================================================*/

static void w95_axis_assign(s_w95_plot_engine *p, int i, s_w95_range r){
    s_w95_plot_axis *a = &p->axes[i];
    const s_w95_axis *s = &a->spec;

    if(!w95_range_valid(r)){
        return;
    }

    double span = r.max - r.min;
    double limit = span;

    if(s->min_span > 0 && limit < s->min_span){
        limit = s->min_span;
    }

    if(s->max_span > 0 && limit > s->max_span){
        limit = s->max_span;
    }

    if(limit != span){
        double mid = r.min * 0.5 + r.max * 0.5;
        r = (s_w95_range){mid - 0.5 * limit, mid + 0.5 * limit};
    }

    if(w95_range_valid(s->limits)){
        double width = r.max - r.min;

        if(r.min < s->limits.min){
            r.min = s->limits.min;
            r.max = r.min + width;
        }

        if(r.max > s->limits.max){
            r.max = s->limits.max;
            r.min = fmax(s->limits.min, r.max - width);
        }
    }

    s_w95_range scaled = w95_axis_scaled(s, r);

    if(w95_range_valid(scaled)){
        p->view->range[i] = r;
        a->scaled = scaled;
    }
}

/*========================================================================*/

static void w95_axis_prepare(s_w95_plot_engine *p, int i, bool force){
    s_w95_plot_axis *a = &p->axes[i];
    s_w95_axis *s = &a->spec;
    s_w95_plot_view *v = p->view;
    bool manual = (s->flags & W95_AXIS_MANUAL) != 0;
    bool changed = manual != v->had_manual[i] || s->scale != v->scale[i];
    changed |= manual && (s->range.min != v->manual[i].min || s->range.max != v->manual[i].max);
    s_w95_range r = v->range[i];

    if(changed || !w95_range_valid(w95_axis_scaled(s, r))){
        r = manual ? w95_axis_expand(s, s->range, false) : (s_w95_range){0, 1};
        v->frozen[i] = manual;
    }

    bool linked = s->link && w95_range_valid(w95_axis_scaled(s, *s->link));

    if(linked){
        r = *s->link;
    }

    if(!w95_range_valid(w95_axis_scaled(s, r))){
        r = s->scale == W95_SCALE_LOG ? (s_w95_range){1, 10} : (s_w95_range){0, 1};
    }

    if(force && !(s->flags & W95_AXIS_LOCK)){
        v->frozen[i] = false;
    }

    v->had_manual[i] = manual;
    v->manual[i] = s->range;
    v->scale[i] = s->scale;
    a->fitting = a->enabled && !v->frozen[i] && (!linked || force);
    a->fit = (s_w95_range){INFINITY, -INFINITY};
    w95_axis_assign(p, i, r);
}

/*========================================================================*/

//<----- ticks use transformed coordinates while text always describes data coordinates.
size_t w95_plot_ticks(s_w95_axis axis, s_w95_range range, int target, double *values, size_t capacity){
    if(!values || !capacity || !w95_range_valid(range)){
        return 0;
    }

    size_t count = 0;

    if(axis.tick_count){
        for(size_t i = 0; i < axis.tick_count && count < capacity; ++i){
            double v = axis.ticks ? axis.ticks[i] : (double)i;

            if(v >= range.min && v <= range.max && isfinite(w95_axis_forward(&axis, v))){
                values[count++] = v;
            }
        }

        return count;
    }

    s_w95_range sr = w95_axis_scaled(&axis, range);
    long double step = ((long double)sr.max - sr.min) / w95_clamp(target, 2, 100);
    long double power = powl(10.0L, floorl(log10l(step)));

    if(!isfinite(step) || !(power > 0)){
        return 0;
    }

    long double fraction = step / power;
    step = power * (fraction <= 1 ? 1 : fraction <= 2 ? 2 : fraction <= 5 ? 5 : 10);

    if(axis.scale == W95_SCALE_CATEGORY || (axis.scale == W95_SCALE_LOG && sr.max - sr.min >= 1.0)){
        step = fmaxl(1, ceill(step));
    }

    if(axis.scale == W95_SCALE_TIME && step >= 1 && step < 31536000){
        static const int intervals[] = {1, 2, 5, 10, 15, 30, 60, 120, 300, 600, 900, 1800, 3600, 7200, 10800, 21600, 43200, 86400, 172800, 604800, 1209600, 2592000, 7776000, 15552000, 31536000};

        for(size_t i = 0; i < sizeof(intervals) / sizeof(intervals[0]); ++i){
            if(intervals[i] >= step){
                step = intervals[i];
                break;
            }
        }
    }

    long double first = ceill((long double)sr.min / step) * step;

    for(size_t i = 0; i < capacity && i <= 102; ++i){
        long double v = first + i * step;

        if(v > sr.max){
            break;
        }

        double value = w95_axis_inverse(&axis, (double)v);

        if(isfinite(value) && value >= range.min && value <= range.max && (!count || value > values[count - 1])){
            values[count++] = value;
        }
    }

    if(!count){
        values[count++] = range.min;
    }

    return count;
}

/*========================================================================*/

static void w95_time_label(double v, double span, char *out, size_t cap){
    if(v < -62135596800.0 || v > 253402300799.0){
        snprintf(out, cap, "%.6g", v);
        return;
    }

    int64_t day = (int64_t)floor(v / 86400.0);
    double seconds = v - (double)day * 86400.0;
    int t = (int)seconds;

    if(span < 86400.0){
        if(span < 2.0){
            int decimals = span > 0 ? (int)fmin(9.0, fmax(3.0, ceil(-log10(span)) + 2.0)) : 3;
            snprintf(out, cap, "%02d:%02d:%0*.*f", t / 3600, t / 60 % 60, decimals + 3, decimals, fmod(seconds, 60.0));
        }else{
            snprintf(out, cap, "%02d:%02d:%02d", t / 3600, t / 60 % 60, t % 60);
        }

        return;
    }

    //<----- split elapsed days since year one into gregorian 400-year cycles.
    int64_t days = day + 719162;
    int year = 1 + (int)(days / 146097) * 400;
    int rest = (int)(days % 146097);
    int centuries = w95_min(3, rest / 36524);
    rest -= centuries * 36524;
    year += centuries * 100 + (rest / 1461) * 4;
    rest %= 1461;
    int years = w95_min(3, rest / 365);
    year += years;
    rest -= years * 365;
    const int months[] = {31, 28 + (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0)), 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int month = 0;

    while(month < 11 && rest >= months[month]){
        rest -= months[month++];
    }

    snprintf(out, cap, "%04d-%02d-%02d", year, month + 1, rest + 1);
}

/*========================================================================*/

static void w95_axis_format(const s_w95_axis *s, s_w95_range range, double v, char *out, size_t cap){
    if(s->format){
        out[0] = 0;
        s->format(v, out, cap, s->user);
        out[cap - 1] = 0;
    }else if(s->scale == W95_SCALE_TIME){
        w95_time_label(v, range.max - range.min, out, cap);
    }else{
        int digits = s->precision > 0 ? w95_min(17, s->precision) : 6;
        if(!s->precision && v && w95_range_valid(range)){
            double extra = log10(fabs(v)) - log10(range.max - range.min) + 3.0;
            digits = (int)fmin(17.0, fmax(digits, ceil(extra)));
        }

        snprintf(out, cap, (s->flags & W95_AXIS_SCIENTIFIC) ? "%.*e" : "%.*g", digits, v);
    }
}

/*========================================================================*/

static void w95_plot_layout(s_w95 *ctx){
    s_w95_plot_engine *p = &ctx->plot;
    s_w95_plot_style *style = w95_plot_style(ctx);
    int pad = w95_clamp(style->padding, 2, 32);
    int edges[4] = {pad, pad, pad, pad};

    if(!(p->flags & W95_PLOT_NO_TITLE) && w95_visible(p->title)){
        edges[2] += W95_FONT_LINE + 2;
    }

    for(int i = 0; i < 6; ++i){
        s_w95_plot_axis *a = &p->axes[i];

        if(!a->enabled){
            continue;
        }

        bool vert = i >= 3, opp = (a->spec.flags & W95_AXIS_OPPOSITE) != 0;
        int side = vert ? (opp ? 1 : 0) : (opp ? 2 : 3);
        a->side_offset = edges[side];
        int labels = a->spec.flags & W95_AXIS_NO_LABELS ? 0 : vert ? w95_max(22, a->label_space) : W95_FONT_LINE;
        int title = a->spec.label && *a->spec.label ? W95_FONT_LINE : 0;
        edges[side] += labels + title + w95_clamp(style->tick_length, 0, 16) + 2;
    }

    w95_subplot_align(ctx, edges);

    //<----- keep the data viewport usable when a child window is resized to a tiny rectangle.
    for(int d = 0; d < 2; ++d){
        int size = d ? p->outer.h : p->outer.w;
        int left = d * 2, sum = edges[left] + edges[left + 1];
        int budget = w95_max(0, size - w95_min(24, size / 2));

        if(sum > budget){
            edges[left] = (int)((int64_t)edges[left] * budget / sum);
            edges[left + 1] = budget - edges[left];
        }
    }

    p->area = (s_w95_rect){p->outer.x + edges[0], p->outer.y + edges[2], w95_max(2, p->outer.w - edges[0] - edges[1]), w95_max(2, p->outer.h - edges[2] - edges[3])};

    for(int i = 0; i < 6; ++i){
        s_w95_plot_axis *a = &p->axes[i];
        bool opp = (a->spec.flags & W95_AXIS_OPPOSITE) != 0;
        int margin = i >= 3 ? edges[opp ? 1 : 0] : edges[opp ? 2 : 3];
        int inner = (a->spec.flags & W95_AXIS_NO_LABELS ? 0 : i >= 3 ? w95_max(22, a->label_space) : W95_FONT_LINE) + (a->spec.label && *a->spec.label ? W95_FONT_LINE : 0) + w95_clamp(style->tick_length, 0, 16) + 2;
        a->side_offset = w95_max(0, margin - a->side_offset - inner);
    }
}

/*========================================================================*/

static bool w95_axis_measure_labels(s_w95 *ctx){
    s_w95_plot_engine *p = &ctx->plot;
    bool resize = false;

    for(int i = 3; i < 6; ++i){
        s_w95_plot_axis *a = &p->axes[i];
        const s_w95_axis *s = &a->spec;

        if(!a->enabled || (s->flags & W95_AXIS_NO_LABELS)){
            continue;
        }

        double generated[32];
        s_w95_range range = p->view->range[i];
        size_t count = s->tick_count ? s->tick_count : w95_plot_ticks(*s, range, p->area.h / 30, generated, 32);
        int width = 22;

        for(size_t n = 0; n < count; ++n){
            double v = s->tick_count ? (s->ticks ? s->ticks[n] : (double)n) : generated[n];

            if(v < range.min || v > range.max){
                continue;
            }

            char buffer[64];
            const char *label = s->tick_count && s->tick_labels ? s->tick_labels[n] : NULL;

            if(!label){
                w95_axis_format(s, range, v, buffer, sizeof(buffer));
                label = buffer;
            }

            width = w95_max(width, w95_text_width(ctx, label) + 4);
        }

        int previous = a->label_space;
        a->label_space = w95_min(width, p->outer.w / 3);
        p->view->label_space[i] = a->label_space;
        resize |= a->label_space != previous;
    }

    return resize;
}

/*========================================================================*/

static void w95_axis_draw(s_w95 *ctx, int i){
    s_w95_plot_engine *p = &ctx->plot;
    s_w95_plot_axis *a = &p->axes[i];
    const s_w95_axis *s = &a->spec;
    s_w95_plot_style *style = w95_plot_style(ctx);
    s_w95_rect r = p->area;
    bool vert = i >= 3, opp = (s->flags & W95_AXIS_OPPOSITE) != 0;
    int dir = vert ? (opp ? 1 : -1) : (opp ? -1 : 1);
    int edge = vert ? (opp ? r.x + r.w - 1 : r.x) : (opp ? r.y : r.y + r.h - 1);
    edge += dir * a->side_offset;
    int tick = w95_clamp(style->tick_length, 0, 16);
    int title_pos = edge + dir * (tick + (s->flags & W95_AXIS_NO_LABELS ? 0 : vert ? w95_max(22, a->label_space) - 1 : W95_FONT_LINE) + 1);

    if(s->label && *s->label){
        if(vert){
            //<----- rotate the existing font quads around the axis title's center.
            size_t first = ctx->vertex_count;
            int width = w95_text_width(ctx, s->label);
            int cx = r.x + r.w / 2, cy = r.y + r.h / 2;
            w95_text(ctx, cx - width / 2, cy - W95_FONT_LINE / 2, s->label, style->axis);

            for(size_t n = first; n < ctx->vertex_count; ++n){
                s_w95_vertex *v = &ctx->vertices[n];
                float x = v->x - cx;
                v->x = title_pos + dir * W95_FONT_LINE / 2 + v->y - cy;
                v->y = cy - x;
            }
        }else{
            w95_text(ctx, r.x + (r.w - w95_text_width(ctx, s->label)) / 2, title_pos - (opp ? W95_FONT_LINE : 0), s->label, style->axis);
        }
    }

    w95_fill(ctx, vert ? (s_w95_rect){edge, r.y, 1, r.h} : (s_w95_rect){r.x, edge, r.w, 1}, style->axis);
    double generated[32];
    size_t count = s->tick_count ? s->tick_count : w95_plot_ticks(*s, p->view->range[i], (vert ? r.h / 30 : r.w / 70), generated, 32);
    int last = INT_MIN;
    int previous_pixel = INT_MIN;

    for(size_t n = 0; n < count; ++n){
        double v = s->tick_count ? (s->ticks ? s->ticks[n] : (double)n) : generated[n];
        double pos = w95_axis_pixel(p, i, v);
        int low = vert ? r.y : r.x, high = low + (vert ? r.h : r.w);

        if(!isfinite(pos) || pos < low - 0.5 || pos >= high - 0.5){
            continue;
        }

        int pixel = (int)lround(pos);

        if(!(s->flags & W95_AXIS_NO_GRID)){
            w95_fill(ctx, vert ? (s_w95_rect){r.x, pixel, r.w, 1} : (s_w95_rect){pixel, r.y, 1, r.h}, style->grid);
        }

        if(!(s->flags & W95_AXIS_NO_TICKS)){
            int start = edge + (dir < 0 ? -tick : 0);
            w95_fill(ctx, vert ? (s_w95_rect){start, pixel, tick + 1, 1} : (s_w95_rect){pixel, start, 1, tick + 1}, style->axis);
        }

        if(!(s->flags & W95_AXIS_NO_LABELS)){
            char formatted[64];
            const char *label = s->tick_count && s->tick_labels ? s->tick_labels[n] : NULL;

            if(!label){
                w95_axis_format(s, p->view->range[i], v, formatted, sizeof(formatted));
                label = formatted;
            }

            int width = w95_text_width(ctx, label);
            int radius = vert ? W95_FONT_LINE / 2 : width / 2;

            if(previous_pixel != INT_MIN && fabs((double)pixel - previous_pixel) < last + radius + 2){
                continue;
            }

            int x = vert ? edge + (opp ? tick + 2 : -tick - width - 2) : pixel - width / 2;
            int y = vert ? pixel - W95_FONT_LINE / 2 : edge + (opp ? -tick - W95_FONT_LINE : tick + 1);

            if(!vert){
                x = w95_clamp(x, p->outer.x + 2, p->outer.x + p->outer.w - width - 2);
            }

            w95_text(ctx, x, y, label, style->axis);
            last = radius;
            previous_pixel = pixel;
        }
    }
}

/*========================================================================*/

static size_t *w95_plot_order(s_w95 *ctx){
    s_w95_plot_engine *p = &ctx->plot;
    bool sorted = true;

    for(size_t i = 1; i < p->count; ++i){
        sorted &= p->items[i - 1].series.order <= p->items[i].series.order;
    }

    if(sorted){
        return NULL;
    }

    size_t count = p->count;
    p->order = w95_grow(ctx, p->order, 2 * count, &p->order_cap, sizeof(*p->order));

    if(p->order_cap < 2 * count){
        return NULL;
    }

    size_t *src = p->order, *dst = p->order + count;

    for(size_t i = 0; i < count; ++i){
        src[i] = i;
    }

    for(size_t step = 1; step < count; step *= 2){
        for(size_t start = 0; start < count; start += 2 * step){
            size_t mid = start + step < count ? start + step : count;
            size_t end = mid + step < count ? mid + step : count;
            size_t left = start, right = mid;

            for(size_t i = start; i < end; ++i){
                if(right >= end || (left < mid && p->items[src[left]].series.order <= p->items[src[right]].series.order)){
                    dst[i] = src[left++];
                }else{
                    dst[i] = src[right++];
                }
            }
        }

        size_t *swap = src;
        src = dst;
        dst = swap;
    }

    return src;
}

/*========================================================================*/

static void w95_plot_visit(s_w95 *ctx, s_w95_plot_item *item, bool fit){
    s_w95_plot_engine *p = &ctx->plot;
    w95_plot_axes(ctx, item->series.x_axis, item->series.y_axis);
    p->item_name = item->series.label;
    item->callback(ctx, &item->series, p->arena + item->payload, fit);
}

/*========================================================================*/

//<----- legend and plot navigation
static bool w95_plot_over(s_w95 *ctx, s_w95_rect r){
    return !ctx->disabled && !(ctx->plot.flags & W95_PLOT_NO_INPUT) && w95_contains(ctx->clip, ctx->input.mx, ctx->input.my) && w95_contains(r, ctx->input.mx, ctx->input.my) && w95_wm_hit(ctx);
}

/*========================================================================*/

static void w95_plot_legend(s_w95 *ctx, bool paint){
    s_w95_plot_engine *p = &ctx->plot;
    s_w95_plot_style *style = w95_plot_style(ctx);
    int entries = 0, width = 0;
    int row = W95_FONT_LINE + 1;

    for(size_t n = 0; n < p->count; ++n){
        const s_w95_series *s = &p->items[n].series;

        if(!(s->flags & W95_SERIES_NO_LEGEND)){
            ++entries;
            width = w95_max(width, w95_text_width_n(ctx, s->label, w95_visible(s->label)));
        }
    }

    int rows = w95_min(entries, (p->area.h - 8) / row);

    if(rows <= 0){
        return;
    }

    int w = w95_min(width + 22, p->area.w - 6), h = row * rows + 4;
    int position = style->legend_position;
    int x = (position == W95_LEGEND_TOP_LEFT || position == W95_LEGEND_BOTTOM_LEFT) ? p->area.x + 3 : p->area.x + p->area.w - w - 3;
    int y = position >= W95_LEGEND_BOTTOM_RIGHT ? p->area.y + p->area.h - h - 3 : p->area.y + 3;
    p->legend = (s_w95_rect){x, y, w, h};
    int *first = &p->view->legend_scroll;
    *first = w95_clamp(*first, 0, entries - rows);

    if(!paint && rows < entries && w95_plot_over(ctx, p->legend)){
        *first = w95_clamp(w95_coord((int64_t)*first - ctx->input.wheel_y), 0, entries - rows);
        ctx->input.wheel_y = 0;
    }

    if(paint){
        w95_fill(ctx, p->legend, ctx->style.face);
        w95_outline(ctx, p->legend, ctx->style.shadow);
    }

    if(!w95_push_clip(ctx, p->legend)){
        return;
    }

    int index = 0;

    for(size_t n = 0; n < p->count && index < *first + rows; ++n){
        s_w95_plot_item *item = &p->items[n];

        if(item->series.flags & W95_SERIES_NO_LEGEND){
            continue;
        }

        int r = index++ - *first;

        if(r < 0){
            continue;
        }

        s_w95_rect hit = {x + 2, y + 2 + r * row, w - 4, row};

        if(paint){
            s_w95_color ink = item->view->hidden ? ctx->style.disabled : item->series.color;
            w95_fill(ctx, (s_w95_rect){hit.x + 2, hit.y + row / 2 - 2, 10, 4}, ink);
            w95_text_n(ctx, hit.x + 15, hit.y, item->series.label, w95_visible(item->series.label), item->view->hidden ? ctx->style.disabled : ctx->style.text);
        }else if(!(p->flags & W95_PLOT_NO_INPUT)){
            s_w95_action action = w95_interact(ctx, w95_mix(item->id ^ 719u), hit, true);

            if(action.hovered){
                p->legend_hover = item->id;
            }

            if(action.clicked){
                item->view->hidden = !item->view->hidden;
            }
        }
    }

    w95_pop_clip(ctx);
}

/*========================================================================*/

static unsigned w95_axis_hit(const s_w95_plot_engine *p, int x, int y){
    s_w95_rect r = p->area;

    if(w95_contains(r, x, y)){
        return 63u;
    }

    int chosen = -1, best = INT_MAX;

    for(int i = 0; i < 6; ++i){
        const s_w95_plot_axis *a = &p->axes[i];
        bool v = i >= 3, opp = (a->spec.flags & W95_AXIS_OPPOSITE) != 0;

        if(!a->enabled || (v && (y < r.y || y >= r.y + r.h)) || (!v && (x < r.x || x >= r.x + r.w))){
            continue;
        }

        int distance = v ? (opp ? x - r.x - r.w : r.x - x) : (opp ? r.y - y : y - r.y - r.h);
        distance -= a->side_offset;

        if(distance >= 0 && distance < best){
            chosen = i;
            best = distance;
        }
    }

    return chosen < 0 ? 0 : 1u << chosen;
}

/*========================================================================*/

static void w95_axis_adjust(s_w95_plot_engine *p, int i, s_w95_range r){
    s_w95_axis *s = &p->axes[i].spec;
    s_w95_range before = p->view->range[i];

    if(p->view->ever_fit[i] || (s->flags & W95_AXIS_MANUAL)){
        if(s->flags & W95_AXIS_LOCK_MIN){
            r.min = before.min;

            if(s->min_span > 0){
                r.max = fmax(r.max, r.min + s->min_span);
            }

            if(s->max_span > 0){
                r.max = fmin(r.max, r.min + s->max_span);
            }
        }

        if(s->flags & W95_AXIS_LOCK_MAX){
            r.max = before.max;

            if(s->min_span > 0){
                r.min = fmin(r.min, r.max - s->min_span);
            }

            if(s->max_span > 0){
                r.min = fmax(r.min, r.max - s->max_span);
            }
        }
    }

    w95_axis_assign(p, i, r);
}

/*========================================================================*/

static void w95_plot_zoom_axis(s_w95_plot_engine *p, int i, s_w95_range src, double t0, double t1){
    s_w95_plot_axis *a = &p->axes[i];

    if(!a->enabled || (a->spec.flags & W95_AXIS_LOCK)){
        return;
    }

    double lo = w95_axis_inverse(&a->spec, w95_axis_lerp(src, fmin(t0, t1)));
    double hi = w95_axis_inverse(&a->spec, w95_axis_lerp(src, fmax(t0, t1)));
    w95_axis_adjust(p, i, (s_w95_range){lo, hi});
    p->view->frozen[i] = true;
}

/*========================================================================*/

static bool w95_plot_menu(s_w95 *ctx){
    s_w95_plot_engine *p = &ctx->plot;
    s_w95_plot_view *v = p->view;
    s_w95_id id = w95_mix(p->id ^ UINT64_C(0x1c82f));
    e_w95_mouse button = p->bindings.menu_button;

    if((p->flags & W95_PLOT_NO_INPUT) || ctx->disabled){
        if(w95_popup_is_open(ctx, id)){
            w95_popup_close(ctx);
        }

        return false;
    }

    if((unsigned)button < W95_MOUSE_COUNT && ctx->input.pressed[button] && !ctx->active && w95_plot_over(ctx, p->area)){
        v->menu_x = ctx->input.mx;
        v->menu_y = ctx->input.my;
        w95_popup_open(ctx, id);
    }

    s_w95_rect popup;
    bool fit = false;

    if(w95_popup_begin(ctx, id, (s_w95_rect){v->menu_x, v->menu_y, 1, 1}, 150, 3 * ctx->style.control_h + 12, &popup)){
        w95_fill(ctx, popup, ctx->style.face);
        w95_bevel(ctx, popup, false);

        if(w95_begin_container(ctx, "plot menu", popup, 3)){
            bool cross = ((p->flags ^ v->toggles) & W95_PLOT_CROSSHAIR) != 0;
            bool tips = ((p->flags ^ v->toggles) & W95_PLOT_TOOLTIPS) != 0;
            fit = w95_button_ex(ctx, "Fit axes", W95_BUTTON_TEXT);

            if(w95_checkbox(ctx, "Crosshair", &cross)){
                v->toggles ^= W95_PLOT_CROSSHAIR;
            }

            if(w95_checkbox(ctx, "Point tooltips", &tips)){
                v->toggles ^= W95_PLOT_TOOLTIPS;
            }

            w95_end_container(ctx);
        }

        w95_popup_end(ctx);

        if(fit){
            w95_popup_close(ctx);
        }
    }

    return fit;
}

/*========================================================================*/

static void w95_plot_navigate(s_w95 *ctx){
    s_w95_plot_engine *p = &ctx->plot;
    s_w95_plot_view *v = p->view;
    s_w95_input *in = &ctx->input;
    const s_w95_plot_bindings *bind = &p->bindings;
    int mx = in->mx, my = in->my;
    unsigned mask = w95_axis_hit(p, mx, my);
    unsigned mod = (in->shift ? W95_PLOT_SHIFT : 0u) | (in->ctrl ? W95_PLOT_CTRL : 0u) | (in->alt ? W95_PLOT_ALT : 0u);
    bool over = w95_plot_over(ctx, p->outer) && !w95_contains(p->legend, mx, my);
    bool available = over && mask;
    s_w95_id id = w95_mix(p->id ^ UINT64_C(0x4180b3));

    if(bind->x_only_mod && (mod & bind->x_only_mod) == bind->x_only_mod){
        mask &= 7u;
    }

    if(bind->y_only_mod && (mod & bind->y_only_mod) == bind->y_only_mod){
        mask &= 56u;
    }

    e_w95_mouse button = (unsigned)bind->pan_button < W95_MOUSE_COUNT ? bind->pan_button : W95_MOUSE_LEFT;
    s_w95_rect hit = !available && w95_contains(p->outer, mx, my) ? (s_w95_rect){0} : p->outer;
    s_w95_action a = w95_interact_button(ctx, id, hit, true, button);

    if(a.pressed){
        v->drag_x = mx;
        v->drag_y = my;
        v->axes_mask = mask;
        v->selecting = bind->select_mod && (mod & bind->select_mod) == bind->select_mod && w95_contains(p->area, mx, my);

        for(int i = 0; i < 6; ++i){
            v->drag_range[i] = p->axes[i].scaled;
        }
    }

    if(v->selecting && a.focused && (unsigned)bind->cancel_key < W95_KEY_COUNT && in->key[bind->cancel_key]){
        v->selecting = false;
        v->axes_mask = 0;
        in->key[bind->cancel_key] = false;
    }

    if(a.held || a.released){
        for(int i = 0; i < 6; ++i){
            if(!(v->axes_mask & (1u << i))){
                continue;
            }

            int start = i >= 3 ? v->drag_y : v->drag_x;
            int current = i >= 3 ? my : mx;
            double t = w95_axis_t(p, i, current);
            double initial = w95_axis_t(p, i, start);

            if(v->selecting){
                if(a.released && fabs((double)current - start) >= 4){
                    w95_plot_zoom_axis(p, i, v->drag_range[i], initial, t);
                }
            }else if(current != start){
                w95_plot_zoom_axis(p, i, v->drag_range[i], initial - t, 1.0 + initial - t);
            }
        }

        if(v->selecting && a.released){
            v->selected = fabs((double)mx - v->drag_x) >= 4 || fabs((double)my - v->drag_y) >= 4;
            v->select_a = (s_w95_point){v->range[0].min, v->range[3].min};
            v->select_b = (s_w95_point){v->range[0].max, v->range[3].max};
            v->selecting = false;
        }
    }else if(ctx->active != id){
        v->selecting = false;
    }

    if(available && (!ctx->active || ctx->active == id) && in->wheel_y){
        double factor = pow(0.8, w95_clamp(in->wheel_y, -40, 40));

        for(int i = 0; i < 6; ++i){
            if(mask & (1u << i)){
                double t = w95_axis_t(p, i, i >= 3 ? my : mx);
                w95_plot_zoom_axis(p, i, p->axes[i].scaled, t * (1.0 - factor), t + (1.0 - t) * factor);
            }
        }

        in->wheel_y = 0;
    }
}

/*========================================================================*/

static void w95_plot_equal(s_w95_plot_engine *p){
    s_w95_plot_axis *x = &p->axes[0], *y = &p->axes[3];
    long double dx = ((long double)x->scaled.max - x->scaled.min) / (p->area.w - 1);
    long double dy = ((long double)y->scaled.max - y->scaled.min) / (p->area.h - 1);
    int i = dx < dy ? 0 : 3;

    if(p->axes[i].spec.flags & W95_AXIS_LOCK){
        i = 3 - i;
    }

    if(dx > 0 && dy > 0 && !(p->axes[i].spec.flags & W95_AXIS_LOCK)){
        s_w95_plot_axis *a = &p->axes[i];
        double factor = (double)(i ? dx / dy : dy / dx);
        double lo = w95_axis_inverse(&a->spec, w95_axis_lerp(a->scaled, 0.5 - factor * 0.5));
        double hi = w95_axis_inverse(&a->spec, w95_axis_lerp(a->scaled, 0.5 + factor * 0.5));
        w95_axis_adjust(p, i, (s_w95_range){lo, hi});
    }
}

/*========================================================================*/

//<----- annotations and drag handles share the same item queue as geometry.
typedef struct{
    s_w95_point *a;
    s_w95_point *b;
    int kind;
    s_w95_id id;

    struct{
        s_w95_point a;
        s_w95_point b;
        double px;
        double py;
        int corner;
        uint64_t changed;
    } *drag;
} s_w95_handle;

/*========================================================================*/

static s_w95_rect w95_handle_rect(double x, double y, int size){
    if(!isfinite(x) || !isfinite(y) || fabs(x) > INT_MAX / 3 || fabs(y) > INT_MAX / 3){
        return (s_w95_rect){0};
    }

    return (s_w95_rect){(int)lround(x) - size / 2, (int)lround(y) - size / 2, size, size};
}

/*========================================================================*/

static void w95_plot_handle_item(s_w95 *ctx, const s_w95_series *s, const void *payload, bool fit){
    const s_w95_handle *h = payload;
    s_w95_plot_engine *p = &ctx->plot;
    s_w95_point a = *h->a, b = h->b ? *h->b : a;
    s_w95_rect r = p->area;

    if(fit){
        return;
    }
    if(h->kind == W95_DRAG_X){
        a.y = p->view->range[p->y_axis].min;
        b = (s_w95_point){a.x, p->view->range[p->y_axis].max};
    }else if(h->kind == W95_DRAG_Y){
        a.x = p->view->range[p->x_axis].min;
        b = (s_w95_point){p->view->range[p->x_axis].max, a.y};
    }

    double x, y, u, v;

    if(!w95_plot_pixels(ctx, a, &x, &y) || !w95_plot_pixels(ctx, b, &u, &v)){
        return;
    }

    if(!p->picking){
        if(h->kind == W95_DRAG_RECT){
            w95_plot_segment(ctx, a, (s_w95_point){a.x, b.y}, s->color, 1, W95_PATTERN_DASH);
            w95_plot_segment(ctx, (s_w95_point){a.x, b.y}, b, s->color, 1, W95_PATTERN_DASH);
            w95_plot_segment(ctx, b, (s_w95_point){b.x, a.y}, s->color, 1, W95_PATTERN_DASH);
            w95_plot_segment(ctx, (s_w95_point){b.x, a.y}, a, s->color, 1, W95_PATTERN_DASH);
            w95_plot_marker(ctx, a, s->color, 5, W95_MARKER_SQUARE);
            w95_plot_marker(ctx, b, s->color, 5, W95_MARKER_SQUARE);
        }else if(h->kind == W95_DRAG_POINT){
            w95_plot_marker(ctx, a, s->color, 8, W95_MARKER_DIAMOND);
        }else{
            w95_plot_segment(ctx, a, b, s->color, 1, W95_PATTERN_DASH);
        }

        return;
    }

    s_w95_rect hit = w95_handle_rect(x, y, 13);
    int corner = 1;

    if(h->kind == W95_DRAG_RECT){
        s_w95_rect other = w95_handle_rect(u, v, 13);
        int mx = ctx->input.mx, my = ctx->input.my;

        if(w95_contains(other, mx, my)){
            hit = other;
            corner = 2;
        }else if(!w95_contains(hit, mx, my) && mx >= fmin(x, u) && mx <= fmax(x, u) && my >= fmin(y, v) && my <= fmax(y, v)){
            hit = r;
            corner = 0;
        }
    }else if(h->kind == W95_DRAG_X){
        hit.y = r.y;
        hit.h = r.h;
    }else if(h->kind == W95_DRAG_Y){
        hit.x = r.x;
        hit.w = r.w;
    }

    s_w95_action action = w95_interact(ctx, h->id, w95_intersection(hit, r), false);

    if(action.pressed){
        h->drag->corner = corner;
        h->drag->a = *h->a;
        h->drag->b = h->b ? *h->b : *h->a;
        h->drag->px = ctx->input.mx;
        h->drag->py = ctx->input.my;
    }

    if(action.held || action.released){
        double dx = ctx->input.mx - h->drag->px, dy = ctx->input.my - h->drag->py;
        s_w95_point moved;

        if(h->drag->corner != 2){
            s_w95_point anchor = h->drag->a;

            if(h->kind == W95_DRAG_X){
                anchor.y = a.y;
            }else if(h->kind == W95_DRAG_Y){
                anchor.x = a.x;
            }

            if(w95_plot_pixels(ctx, anchor, &x, &y) && w95_plot_coords(ctx, x + dx, y + dy, &moved)){
                if(h->kind != W95_DRAG_Y){
                    h->a->x = moved.x;
                }

                if(h->kind != W95_DRAG_X){
                    h->a->y = moved.y;
                }
            }
        }

        if(h->kind == W95_DRAG_RECT && h->drag->corner != 1 && w95_plot_pixels(ctx, h->drag->b, &u, &v) && w95_plot_coords(ctx, u + dx, v + dy, &moved)){
            *h->b = moved;
        }

        if(dx || dy){
            h->drag->changed = ctx->frame;
        }
    }
}

/*========================================================================*/

bool w95_plot_drag(s_w95 *ctx, const char *label, int kind, s_w95_point *a, s_w95_point *b, s_w95_color color){
    s_w95_plot_engine *p = &ctx->plot;

    if(!p->active || !label || !a || (kind == W95_DRAG_RECT && !b) || kind < 0 || kind > W95_DRAG_RECT){
        return false;
    }

    s_w95_handle h = {.a = a, .b = b, .kind = kind, .id = w95_mix(p->id ^ w95_id(ctx, label) ^ UINT64_C(0xfe65))};
    h.drag = w95_state(ctx, h.id, sizeof(*h.drag));

    if(!h.drag){
        return false;
    }

    s_w95_series s = {.label = label, .color = color, .flags = W95_SERIES_NO_LEGEND | W95_SERIES_NO_FIT, .order = INT_MAX, .x_axis = p->x_axis, .y_axis = p->y_axis - 3};
    w95_plot_register(ctx, s, w95_plot_handle_item, &h, sizeof(h));

    return h.drag->changed && h.drag->changed == ctx->frame - 1;
}

typedef struct{
    s_w95_point pt;
    int axis;
} s_w95_note;

/*========================================================================*/

static void w95_plot_note_item(s_w95 *ctx, const s_w95_series *s, const void *payload, bool fit){
    const s_w95_note *note = payload;

    if(fit){
        return;
    }

    s_w95_plot_engine *p = &ctx->plot;
    s_w95_rect r = p->area;
    s_w95_point pt = note->pt;

    if(note->axis == 1){
        pt.x = p->view->range[p->x_axis].min;
    }else if(note->axis == 0){
        pt.y = p->view->range[p->y_axis].min;
    }

    double x, y;

    if(!w95_plot_pixels(ctx, pt, &x, &y) || x < r.x || y < r.y || x >= r.x + r.w || y >= r.y + r.h){
        return;
    }

    int w = w95_min(r.w, w95_text_width(ctx, s->label) + 6);
    int xx = w95_clamp((int)x + 4, r.x, r.x + r.w - w);
    int yy = w95_clamp((int)y - W95_FONT_LINE, r.y, r.y + r.h - W95_FONT_LINE - 2);
    w95_fill(ctx, (s_w95_rect){xx, yy, w, W95_FONT_LINE + 2}, ctx->style.tip);
    w95_outline(ctx, (s_w95_rect){xx, yy, w, W95_FONT_LINE + 2}, s->color);
    w95_text(ctx, xx + 3, yy + 1, s->label, ctx->style.text);
}

/*========================================================================*/

static void w95_plot_note(s_w95 *ctx, const char *text, s_w95_point pt, int axis, s_w95_color color){
    s_w95_plot_engine *p = &ctx->plot;
    s_w95_note n = {pt, axis};
    s_w95_series s = {.label = text, .color = color, .flags = W95_SERIES_NO_LEGEND | W95_SERIES_NO_FIT, .order = INT_MAX, .x_axis = p->x_axis, .y_axis = p->y_axis - 3};
    w95_plot_register(ctx, s, w95_plot_note_item, &n, sizeof(n));
}

/*========================================================================*/

void w95_plot_annotation(s_w95 *ctx, const char *text, s_w95_point pt, s_w95_color color){
    w95_plot_note(ctx, text, pt, -1, color);
}

/*========================================================================*/

void w95_plot_tag(s_w95 *ctx, bool vertical, double value, const char *text, s_w95_color color){
    w95_plot_note(ctx, text, (s_w95_point){value, value}, vertical ? 1 : 0, color);
}

/*========================================================================*/

static void w95_plot_overlay(s_w95 *ctx){
    s_w95_plot_engine *p = &ctx->plot;
    s_w95_plot_view *v = p->view;
    s_w95_rect r = p->area;
    s_w95_point mouse = {0, 0};
    bool coords = w95_plot_mouse(ctx, &mouse);
    bool linked = w95_subplot_crosshair(ctx, p->hovered && coords, &mouse);
    s_w95_plot_style *style = w95_plot_style(ctx);

    if((p->flags & W95_PLOT_CROSSHAIR) && (p->hovered || linked)){
        double x, y;

        if(w95_plot_pixels(ctx, mouse, &x, &y)){
            if(x >= r.x && x < r.x + r.w){
                w95_fill(ctx, (s_w95_rect){(int)x, r.y, 1, r.h}, style->axis);
            }

            if(y >= r.y && y < r.y + r.h){
                w95_fill(ctx, (s_w95_rect){r.x, (int)y, r.w, 1}, style->axis);
            }
        }
    }

    if(v->selecting){
        int x = w95_clamp(ctx->input.mx, r.x, r.x + r.w);
        int y = w95_clamp(ctx->input.my, r.y, r.y + r.h);
        s_w95_rect box = {w95_min(x, v->drag_x), w95_min(y, v->drag_y), abs(x - v->drag_x) + 1, abs(y - v->drag_y) + 1};
        w95_fill(ctx, box, (style->selection & ~255u) | 48u);
        w95_outline(ctx, box, style->selection);
    }

    if(p->hovered && !v->selecting && coords){
        char x[64], y[64], text[256];

        if((p->flags & W95_PLOT_TOOLTIPS) && p->nearest_name){
            w95_axis_format(&p->axes[p->nearest_x_axis].spec, p->view->range[p->nearest_x_axis], p->nearest.x, x, sizeof(x));
            w95_axis_format(&p->axes[p->nearest_y_axis].spec, p->view->range[p->nearest_y_axis], p->nearest.y, y, sizeof(y));
            int len = (int)w95_min((int)w95_visible(p->nearest_name), 64);
            snprintf(text, sizeof(text), "%.*s  (%s, %s)", len, p->nearest_name, x, y);
            int width = w95_text_width(ctx, text) + 8;
            s_w95_rect tip = {w95_clamp(ctx->input.mx + 12, 0, ctx->width - width), w95_clamp(ctx->input.my + 16, 0, ctx->height - W95_FONT_LINE - 5), width, W95_FONT_LINE + 5};
            w95_overlay_begin(ctx, tip);
            w95_fill(ctx, tip, ctx->style.tip);
            w95_outline(ctx, tip, ctx->style.dark);
            w95_text(ctx, tip.x + 4, tip.y + 2, text, ctx->style.text);
            w95_overlay_end(ctx);
        }else if(p->flags & W95_PLOT_COORDS){
            w95_axis_format(&p->axes[0].spec, p->view->range[0], mouse.x, x, sizeof(x));
            w95_axis_format(&p->axes[3].spec, p->view->range[3], mouse.y, y, sizeof(y));
            snprintf(text, sizeof(text), "%s, %s", x, y);
            int width = w95_text_width(ctx, text) + 4;
            w95_fill(ctx, (s_w95_rect){r.x + 1, r.y + r.h - W95_FONT_LINE - 1, width, W95_FONT_LINE}, ctx->style.face);
            w95_text(ctx, r.x + 3, r.y + r.h - W95_FONT_LINE - 1, text, ctx->style.text);
        }
    }
}

/*========================================================================*/

void w95_plot_end(s_w95 *ctx){
    s_w95_plot_engine *p = &ctx->plot;

    if(!p->active || p->replay){
        ctx->error = "unbalanced plot scope";
        return;
    }

    size_t nv = ctx->vertex_count, ni = ctx->index_count, nc = ctx->command_count;
    p->replay = true;
    w95_subplot_setup(ctx);
    w95_plot_layout(ctx);
    s_w95_plot_bindings *bindings = w95_plot_bindings(ctx);
    bool force = w95_plot_menu(ctx);
    p->flags ^= p->view->toggles;
    s_w95_id nav = w95_mix(p->id ^ UINT64_C(0x4180b3));

    if(!(p->flags & W95_PLOT_NO_INPUT) && !ctx->disabled && (unsigned)bindings->fit_key < W95_KEY_COUNT && ctx->focus == nav && w95_wm_keys(ctx) && ctx->input.key[bindings->fit_key]){
        force = true;
    }

    for(size_t n = 0; n < p->count; ++n){
        p->items[n].series.label = (const char *)p->arena + p->items[n].name;
        p->items[n].series.key = (const char *)p->arena + p->items[n].key;
    }

    bool local_legend = !w95_subplot_legend(ctx) && !(p->flags & W95_PLOT_NO_LEGEND);

    if(local_legend){
        w95_plot_legend(ctx, false);
    }

    p->hovered = w95_plot_over(ctx, p->area) && !w95_contains(p->legend, ctx->input.mx, ctx->input.my);
    force |= p->hovered && ctx->double_click && ctx->input.pressed[W95_MOUSE_LEFT];

    for(int i = 0; i < 6; ++i){
        w95_axis_prepare(p, i, force);
    }

    w95_subplot_prepare_fit(ctx, force);

    for(size_t n = 0; n < p->count; ++n){
        s_w95_plot_item *item = &p->items[n];
        bool fit = p->axes[item->series.x_axis].fitting || p->axes[3 + item->series.y_axis].fitting;

        if(fit && !item->view->hidden && !(item->series.flags & W95_SERIES_NO_FIT)){
            w95_plot_visit(ctx, item, true);
        }
    }

    for(int i = 0; i < 6; ++i){
        s_w95_plot_axis *a = &p->axes[i];

        if(a->fitting && a->fit.max >= a->fit.min){
            w95_axis_adjust(p, i, w95_axis_expand(&a->spec, a->fit, true));
            p->view->ever_fit[i] = true;
        }
    }

    w95_subplot_finish_fit(ctx);

    if(w95_axis_measure_labels(ctx)){
        w95_plot_layout(ctx);
    }

    if(!(p->flags & W95_PLOT_NO_INPUT)){
        p->picking = true;

        for(size_t n = p->count; n; --n){
            s_w95_plot_item *item = &p->items[n - 1];

            if(item->callback == w95_plot_handle_item && !item->view->hidden && (!w95_contains(p->legend, ctx->input.mx, ctx->input.my) || ctx->active)){
                w95_plot_visit(ctx, item, false);
            }
        }

        p->picking = false;
        w95_plot_navigate(ctx);
    }

    if(p->flags & W95_PLOT_EQUAL){
        w95_plot_equal(p);
    }

    for(int i = 0; i < 6; ++i){
        if(p->axes[i].enabled && p->axes[i].spec.link){
            *p->axes[i].spec.link = p->view->range[i];
        }
    }

    s_w95_plot_style *style = w95_plot_style(ctx);
    w95_fill(ctx, p->outer, ctx->style.face);
    w95_bevel(ctx, p->outer, true);
    w95_fill(ctx, p->area, style->background);

    if(!(p->flags & W95_PLOT_NO_TITLE)){
        size_t len = w95_visible(p->title);
        int x = p->outer.x + (p->outer.w - w95_text_width_n(ctx, p->title, len)) / 2;
        w95_text_n(ctx, x, p->outer.y + 3, p->title, len, style->axis);
    }

    for(int i = 0; i < 6; ++i){
        if(p->axes[i].enabled){
            w95_axis_draw(ctx, i);
        }
    }

    const size_t *order = w95_plot_order(ctx);

    if(w95_push_clip(ctx, p->area)){
        for(size_t n = 0; n < p->count; ++n){
            s_w95_plot_item *item = &p->items[order ? order[n] : n];

            if(!item->view->hidden){
                w95_plot_visit(ctx, item, false);
            }
        }

        w95_plot_axes(ctx, 0, 0);
        w95_plot_overlay(ctx);
        w95_pop_clip(ctx);
    }

    if(local_legend){
        w95_plot_legend(ctx, true);
    }

    w95_subplot_after_plot(ctx);
    w95_pop_id(ctx);
    w95_pop_clip(ctx);
    p->metrics.vertices = ctx->vertex_count - nv;
    p->metrics.indices = ctx->index_count - ni;
    p->metrics.commands = ctx->command_count - nc;
    p->replay = p->active = false;
}

/*========================================================================*/

//<----- typed, strided views load through memcpy so packed application records can be used.
s_w95_values w95_values(const double *data, size_t count){
    return (s_w95_values){.data = data, .count = count};
}

/*========================================================================*/

double w95_value_at(s_w95_values v, size_t i){
    if(i >= v.count || (!v.data && !v.get)){
        return NAN;
    }

    size_t capacity = v.capacity ? v.capacity : v.count;

    if(v.count > capacity){
        return NAN;
    }

    size_t start = v.offset % capacity;
    size_t physical = i < capacity - start ? i + start : i - (capacity - start);

    if(v.get){
        return v.get(v.data, physical);
    }

    static const size_t sizes[] = {sizeof(double), sizeof(float), 1, 1, 2, 2, 4, 4, 8, 8};

    if((unsigned)v.type >= sizeof(sizes) / sizeof(sizes[0])){
        return NAN;
    }

    size_t stride = v.stride ? v.stride : sizes[v.type];

    if(physical > (SIZE_MAX - sizes[v.type]) / stride){
        return NAN;
    }

    const unsigned char *p = (const unsigned char *)v.data + physical * stride;

#define W95_LOAD_VALUE(tag, type) case tag: { type value; memcpy(&value, p, sizeof(value)); return (double)value; }
    switch(v.type){
        W95_LOAD_VALUE(W95_F64, double)
        W95_LOAD_VALUE(W95_F32, float)
        W95_LOAD_VALUE(W95_I8, int8_t)
        W95_LOAD_VALUE(W95_U8, uint8_t)
        W95_LOAD_VALUE(W95_I16, int16_t)
        W95_LOAD_VALUE(W95_U16, uint16_t)
        W95_LOAD_VALUE(W95_I32, int32_t)
        W95_LOAD_VALUE(W95_U32, uint32_t)
        W95_LOAD_VALUE(W95_I64, int64_t)
        W95_LOAD_VALUE(W95_U64, uint64_t)
    }
#undef W95_LOAD_VALUE

    return NAN;
}

/*========================================================================*/

s_w95_xy w95_xy(const double *x, const double *y, size_t count){
    return (s_w95_xy){.x = w95_values(x, x ? count : 0), .y = w95_values(y, count), .x_step = 1};
}

/*========================================================================*/

static double w95_data_x(s_w95_xy data, size_t i){
    if(data.x.data || data.x.get){
        return w95_value_at(data.x, i);
    }

    return data.x_start + (data.x_step ? data.x_step : 1.0) * (double)i;
}

/*========================================================================*/

s_w95_point w95_xy_at(s_w95_xy data, size_t i){
    return (s_w95_point){w95_data_x(data, i), w95_value_at(data.y, i)};
}

/*========================================================================*/

s_w95_summary w95_summarize(s_w95_values values){
    s_w95_summary s = {.min = NAN, .max = NAN, .mean = NAN, .deviation = NAN};
    long double mean = 0, sum = 0;

    for(size_t i = 0; i < values.count; ++i){
        double x = w95_value_at(values, i);

        if(!isfinite(x)){
            continue;
        }

        ++s.count;
        s.min = fmin(s.min, x);
        s.max = fmax(s.max, x);
        long double delta = (long double)x - mean;
        mean += delta / (long double)s.count;
        sum += delta * ((long double)x - mean);
    }

    if(s.count){
        s.mean = (double)mean;
        s.deviation = s.count > 1 ? (double)sqrtl(fmaxl(0, sum) / (long double)(s.count - 1)) : 0;
    }

    return s;
}

/*========================================================================*/

static double w95_data_lerp(double a, double b, double t){
    return (double)((1.0L - t) * (long double)a + (long double)t * b);
}

/*========================================================================*/

int w95_hist_bin(double value, s_w95_range r, int bins){
    if(bins <= 0 || !isfinite(value) || !isfinite(r.min) || !isfinite(r.max) || r.max <= r.min || value < r.min || value > r.max){
        return -1;
    }
    if(value == r.max){
        return bins - 1;
    }

    double fraction = w95_axis_fraction(r, value);

    return w95_min(bins - 1, (int)(fraction * bins));
}

typedef struct{
    e_w95_plot_kind kind;
    s_w95_xy data;
    s_w95_plot_options opt;
} s_w95_xy_item;

/*========================================================================*/

static s_w95_point w95_data_point(double x, double y){
    return (s_w95_point){x, y};
}

/*========================================================================*/

static s_w95_point w95_data_orient(double x, double y, bool horizontal){
    return horizontal ? w95_data_point(y, x) : w95_data_point(x, y);
}

/*========================================================================*/

static void w95_data_stroke(s_w95 *ctx, const s_w95_series *s, s_w95_point a, s_w95_point b){
    w95_plot_segment(ctx, a, b, s->color, s->thickness, s->pattern);
}

/*========================================================================*/

static bool w95_data_visible(s_w95 *ctx, s_w95_point a, s_w95_point b){
    s_w95_plot_engine *p = &ctx->plot;
    s_w95_range x = p->view->range[p->x_axis], y = p->view->range[p->y_axis];

    return fmax(a.x, b.x) >= x.min && fmin(a.x, b.x) <= x.max && fmax(a.y, b.y) >= y.min && fmin(a.y, b.y) <= y.max;
}

/*========================================================================*/

//<----- rectangles and whiskers can meet a logarithmic viewport at its lower edge.
static void w95_data_limit_log(const s_w95 *ctx, s_w95_point *a, s_w95_point *b){
    const s_w95_plot_engine *p = &ctx->plot;

    if(p->axes[p->x_axis].spec.scale == W95_SCALE_LOG && fmax(a->x, b->x) > 0){
        double min = p->view->range[p->x_axis].min;
        a->x = a->x <= 0 ? min : a->x;
        b->x = b->x <= 0 ? min : b->x;
    }

    if(p->axes[p->y_axis].spec.scale == W95_SCALE_LOG && fmax(a->y, b->y) > 0){
        double min = p->view->range[p->y_axis].min;
        a->y = a->y <= 0 ? min : a->y;
        b->y = b->y <= 0 ? min : b->y;
    }
}

/*========================================================================*/

static void w95_data_box(s_w95 *ctx, const s_w95_series *s, s_w95_point a, s_w95_point b, bool fit, s_w95_color fill){
    if(fit){
        w95_plot_fit_point(ctx, a);
        w95_plot_fit_point(ctx, b);
    }else{
        w95_data_limit_log(ctx, &a, &b);
        bool valid_a = w95_plot_pixels(ctx, a, &a.x, &a.y);
        bool valid_b = w95_plot_pixels(ctx, b, &b.x, &b.y);
        s_w95_point c = {b.x, a.y}, d = {a.x, b.y};

        if(valid_a && valid_b){
            w95_screen_rectangle(ctx, a, b, fill);
        }

        //<----- each finite edge can still be drawn when the opposite corner is outside the axis domain.
        if(valid_a && isfinite(c.x)){
            w95_screen_segment(ctx, a, c, s->color, s->thickness, s->pattern);
        }
        if(valid_b && isfinite(c.y)){
            w95_screen_segment(ctx, c, b, s->color, s->thickness, s->pattern);
        }
        if(valid_b && isfinite(d.x)){
            w95_screen_segment(ctx, b, d, s->color, s->thickness, s->pattern);
        }
        if(valid_a && isfinite(d.y)){
            w95_screen_segment(ctx, d, a, s->color, s->thickness, s->pattern);
        }
    }
}

/*========================================================================*/

//<----- render annular sectors with the same triangulation as disks and bubbles.
static void w95_data_sector(s_w95 *ctx, s_w95_point center, double inner, double outer, double from, double to, s_w95_color color){
    double cx, cy, rx, ry;
    int count = 48;

    if(w95_plot_pixels(ctx, center, &cx, &cy) && w95_plot_pixels(ctx, w95_data_point(center.x + outer, center.y + outer), &rx, &ry)){
        double radius = fmax(fabs(rx - cx), fabs(ry - cy));
        count = (int)fmin(192, fmax(2, ceil(fabs(to - from) * sqrt(fmax(1, radius)))));
    }

    s_w95_point a = {center.x + outer * cos(from), center.y + outer * sin(from)};
    s_w95_point b = {center.x + inner * cos(from), center.y + inner * sin(from)};

    for(int i = 1; i <= count; ++i){
        double t = from + (to - from) * i / count;
        double x = cos(t), y = sin(t);
        s_w95_point c = {center.x + outer * x, center.y + outer * y};
        s_w95_point d = {center.x + inner * x, center.y + inner * y};
        w95_plot_triangle(ctx, a, c, b, color);

        if(inner > 0){
            w95_plot_triangle(ctx, b, c, d, color);
        }

        a = c;
        b = d;
    }
}

/*========================================================================*/

static size_t w95_data_bound(s_w95_xy data, double x, bool upper){
    size_t lo = 0, hi = data.y.count;

    while(lo < hi){
        size_t mid = lo + (hi - lo) / 2;
        double q = w95_data_x(data, mid);

        if(q < x || (upper && q == x)){
            lo = mid + 1;
        }else{
            hi = mid;
        }
    }

    return lo;
}

/*========================================================================*/

static void w95_data_band(s_w95 *ctx, s_w95_point a, s_w95_point b, double a0, double b0, s_w95_color color){
    s_w95_point c = {a.x, a0}, d = {b.x, b0};

    if(!w95_plot_valid_point(ctx, c) || !w95_plot_valid_point(ctx, d)){
        return;
    }

    //<----- split intersecting curves at their crossing to avoid painting overlapping triangles.
    if((a.y < a0 && b.y > b0) || (a.y > a0 && b.y < b0)){
        long double left = fabsl((long double)a.y - a0), right = fabsl((long double)b.y - b0);
        double t = (double)(left / (left + right));
        s_w95_point cross = {w95_data_lerp(a.x, b.x, t), w95_data_lerp(a.y, b.y, t)};
        w95_plot_triangle(ctx, a, c, cross, color);
        w95_plot_triangle(ctx, b, d, cross, color);
    }else{
        w95_plot_triangle(ctx, a, b, c, color);
        w95_plot_triangle(ctx, c, b, d, color);
    }
}

/*========================================================================*/

static void w95_data_connect(s_w95 *ctx, const s_w95_xy_item *item, const s_w95_series *s, s_w95_point a, s_w95_point b, double a0, double b0){
    if(item->kind == W95_RADAR && (item->opt.flags & W95_DATA_FILL)){
        w95_plot_triangle(ctx, w95_data_point(0, 0), a, b, s->fill);
        w95_data_stroke(ctx, s, a, b);
        return;
    }

    bool shaded = item->kind == W95_SHADED || (item->opt.flags & W95_DATA_FILL);

    if(item->kind == W95_STAIRS){
        s_w95_point corner = item->opt.flags & W95_DATA_PRE_STEP ? w95_data_point(a.x, b.y) : w95_data_point(b.x, a.y);
        w95_data_stroke(ctx, s, a, corner);
        w95_data_stroke(ctx, s, corner, b);

        if(shaded){
            w95_data_band(ctx, a, corner, a0, b0, s->fill);
            w95_data_band(ctx, corner, b, a0, b0, s->fill);
        }
    }else{
        if(shaded){
            w95_data_band(ctx, a, b, a0, b0, s->fill);
        }

        if(item->kind != W95_SHADED){
            w95_data_stroke(ctx, s, a, b);
        }
    }
}

typedef struct{
    s_w95_point points[4];
    size_t indices[4];
    double column;
    bool used;
} s_w95_envelope;

/*========================================================================*/

static void w95_data_flush(s_w95 *ctx, const s_w95_series *s, s_w95_envelope *bin, s_w95_point *previous, bool *connected){
    if(!bin->used){
        return;
    }

    if(bin->indices[1] > bin->indices[2]){
        s_w95_point temp = bin->points[1];
        bin->points[1] = bin->points[2];
        bin->points[2] = temp;
        size_t index = bin->indices[1];
        bin->indices[1] = bin->indices[2];
        bin->indices[2] = index;
    }

    for(int i = 0; i < 4; ++i){
        if(i && bin->indices[i] == bin->indices[i - 1]){
            continue;
        }

        if(*connected){
            w95_data_stroke(ctx, s, *previous, bin->points[i]);
        }

        if(s->marker){
            w95_plot_marker(ctx, bin->points[i], s->color, s->marker_size, s->marker);
        }

        *previous = bin->points[i];
        *connected = true;
    }

    bin->used = false;
}

/*========================================================================*/

static void w95_data_collect(s_w95_envelope *bin, size_t i, s_w95_point p, double column){
    if(!bin->used){
        bin->points[0] = bin->points[1] = bin->points[2] = p;
        bin->indices[0] = bin->indices[1] = bin->indices[2] = i;
        bin->column = column;
        bin->used = true;
    }

    if(p.y < bin->points[1].y){
        bin->points[1] = p;
        bin->indices[1] = i;
    }

    if(p.y > bin->points[2].y){
        bin->points[2] = p;
        bin->indices[2] = i;
    }

    bin->points[3] = p;
    bin->indices[3] = i;
}

//<----- resolve the common numeric representations once before scanning a dense window.
//<----- byte loads retain support for unaligned doubles and floats in application records.
typedef struct{
    const uint8_t *base;
    size_t step;
    bool single;
} s_w95_fast_view;

/*========================================================================*/

static s_w95_fast_view w95_data_fast_view(s_w95_values v){
    size_t size = v.type == W95_F64 ? sizeof(double) : sizeof(float);
    size_t step = v.stride ? v.stride : size;

    if(!v.data || v.get || v.offset || (v.capacity && v.capacity < v.count) || (v.type != W95_F64 && v.type != W95_F32) || v.count > SIZE_MAX / step){
        return (s_w95_fast_view){0};
    }

    return (s_w95_fast_view){v.data, step, v.type == W95_F32};
}

/*========================================================================*/

static inline double w95_data_fast_at(s_w95_fast_view v, size_t i){
    if(v.single){
        float x;
        memcpy(&x, v.base + i * v.step, sizeof(x));
        return x;
    }

    double x;
    memcpy(&x, v.base + i * v.step, sizeof(x));

    return x;
}

/*========================================================================*/

//<----- auto-fit can reduce native linear/logarithmic channels to extrema before axis updates.
static bool w95_data_dense_fit(s_w95 *ctx, const s_w95_xy_item *item, bool sorted, s_w95_range xr, s_w95_range yr){
    const s_w95_plot_engine *plot = &ctx->plot;
    const s_w95_plot_axis *ax = &plot->axes[plot->x_axis], *ay = &plot->axes[plot->y_axis];
    const s_w95_xy d = item->data;
    size_t start = 0, end = d.y.count;
    bool implicit = !d.x.data && !d.x.get;

    if(end < 1024 || (item->kind != W95_LINE && item->kind != W95_SCATTER && item->kind != W95_STAIRS) || (item->opt.flags & W95_DATA_FILL) || ax->spec.scale == W95_SCALE_CUSTOM || ay->spec.scale == W95_SCALE_CUSTOM){
        return false;
    }

    s_w95_fast_view y = w95_data_fast_view(d.y), x = w95_data_fast_view(d.x);

    if(!y.base || (!implicit && (!x.base || d.x.count < end))){
        return false;
    }

    bool limit_x = (ay->spec.flags & W95_AXIS_RANGE_FIT) && !ax->fitting;
    bool limit_y = (ax->spec.flags & W95_AXIS_RANGE_FIT) && !ay->fitting;
    bool log_x = ax->spec.scale == W95_SCALE_LOG, log_y = ay->spec.scale == W95_SCALE_LOG;

    if(limit_x && sorted){
        start = w95_data_bound(d, xr.min, false);
        end = w95_data_bound(d, xr.max, true);
    }

    s_w95_range xfit = {DBL_MAX, -DBL_MAX}, yfit = {DBL_MAX, -DBL_MAX};
    double step = d.x_step ? d.x_step : 1;

    for(size_t i = start; i < end; ++i){
        double px = implicit ? d.x_start + step * (double)i : w95_data_fast_at(x, i);
        double py = w95_data_fast_at(y, i);

        if(!isfinite(px) || !isfinite(py) || (log_x && px <= 0) || (log_y && py <= 0) || (limit_x && (px < xr.min || px > xr.max)) || (limit_y && (py < yr.min || py > yr.max))){
            continue;
        }

        xfit.min = px < xfit.min ? px : xfit.min;
        xfit.max = px > xfit.max ? px : xfit.max;
        yfit.min = py < yfit.min ? py : yfit.min;
        yfit.max = py > yfit.max ? py : yfit.max;
    }

    if(xfit.min <= xfit.max){
        w95_plot_fit_value(ctx, false, xfit.min);
        w95_plot_fit_value(ctx, false, xfit.max);
        w95_plot_fit_value(ctx, true, yfit.min);
        w95_plot_fit_value(ctx, true, yfit.max);
    }

    ctx->plot.metrics.processed += end - start;
    return true;
}

/*========================================================================*/

static bool w95_data_linear_lod(s_w95 *ctx, const s_w95_xy_item *item, const s_w95_series *s, size_t start, size_t end, s_w95_range xr, s_w95_range yr){
    s_w95_plot_engine *plot = &ctx->plot;
    const s_w95_axis *ax = &plot->axes[plot->x_axis].spec, *ay = &plot->axes[plot->y_axis].spec;
    double span = xr.max - xr.min;

    if(ax->scale == W95_SCALE_LOG || ax->scale == W95_SCALE_SYMLOG || ax->scale == W95_SCALE_CUSTOM || ay->scale == W95_SCALE_CUSTOM || !(span > 0) || !isfinite(span)){
        return false;
    }

    s_w95_xy d = item->data;
    s_w95_fast_view xview = w95_data_fast_view(d.x), yview = w95_data_fast_view(d.y);
    bool implicit = !d.x.data && !d.x.get;
    double step = d.x_step ? d.x_step : 1.0;
    double pixel_span = plot->area.w - 1.0, scale = pixel_span / span;

    if(!yview.base || (!implicit && (!xview.base || d.x.count < end)) || !isfinite(scale)){
        return false;
    }

    bool inverse = (ax->flags & W95_AXIS_INVERT) != 0, log_y = ay->scale == W95_SCALE_LOG;
    bool picking = plot->hovered && (plot->flags & (W95_PLOT_TOOLTIPS | W95_PLOT_NEAREST));
    double mx = ctx->input.mx - (double)plot->area.x;
    s_w95_envelope bin = {0};
    s_w95_point previous = {0};
    bool connected = false;
    size_t visible = 0;

    for(size_t i = start; i < end; ++i){
        s_w95_point p = {implicit ? d.x_start + step * (double)i : w95_data_fast_at(xview, i), w95_data_fast_at(yview, i)};

        if(!isfinite(p.x) || !isfinite(p.y) || (log_y && p.y <= 0)){
            if(!(item->opt.flags & W95_DATA_SKIP_NAN) || (!isnan(p.x) && !isnan(p.y))){
                w95_data_flush(ctx, s, &bin, &previous, &connected);
                connected = false;
            }

            continue;
        }

        double px = (p.x - xr.min) * scale;
        px = inverse ? pixel_span - px : px;

        if(p.x >= xr.min && p.x <= xr.max && p.y >= yr.min && p.y <= yr.max){
            ++visible;

            if(picking && fabs(px - mx) <= 12){
                w95_plot_nearest(ctx, p);
            }
        }

        double column = floor(px);

        if(bin.used && bin.column != column){
            w95_data_flush(ctx, s, &bin, &previous, &connected);
        }

        w95_data_collect(&bin, i, p, column);
    }

    w95_data_flush(ctx, s, &bin, &previous, &connected);
    ctx->plot.metrics.processed += end - start;
    ctx->plot.metrics.visible += visible;

    return true;
}

/*========================================================================*/

static void w95_data_path(s_w95 *ctx, const s_w95_series *base, const s_w95_xy_item *item, bool fit){
    const s_w95_series *s = base;
    s_w95_series sample;
    s_w95_xy data = item->data;
    unsigned flags = item->opt.flags;
    size_t start = 0, end = data.y.count;
    bool scatter = item->kind == W95_SCATTER;
    bool polar = item->kind == W95_POLAR || item->kind == W95_RADAR;
    bool loop = (flags & W95_DATA_LOOP) || item->kind == W95_RADAR;
    bool sorted = !polar && !loop && ((flags & W95_DATA_SORTED) || ((!data.x.data && !data.x.get) && data.x_step >= 0));
    s_w95_range xrange = w95_plot_range(ctx, false, s->x_axis);
    s_w95_range yrange = w95_plot_range(ctx, true, s->y_axis);
    s_w95_rect area = w95_plot_area(ctx);

    if(fit && w95_data_dense_fit(ctx, item, sorted, xrange, yrange)){
        return;
    }

    if(!fit && sorted && end){
        start = w95_data_bound(data, xrange.min, false);
        end = w95_data_bound(data, xrange.max, true);
        start -= start > 0;
        end += end < data.y.count;

        if(flags & W95_DATA_SEGMENTS){
            start -= start % 2;
        }
    }

    bool lod = !fit && sorted && !item->opt.style_at && item->kind == W95_LINE && (flags & W95_DATA_LOD) && !(flags & (W95_DATA_SEGMENTS | W95_DATA_FILL)) && end - start > (size_t)w95_max(1, area.w) * 2;
    if(lod && w95_data_linear_lod(ctx, item, s, start, end, xrange, yrange)){
        return;
    }

    s_w95_envelope bin = {0};
    s_w95_point previous = {0}, first = {0};
    double previous_lower = 0, first_lower = 0;
    bool connected = false, unbroken = true, have_first = false;

    for(size_t i = start; i < end; ++i){
        s_w95_point p = w95_xy_at(data, i);

        if(!fit && item->opt.style_at){
            sample = *base;
            item->opt.style_at(item->opt.user, i, &sample);
            s = &sample;
        }

        if(polar){
            double angle = item->kind == W95_RADAR ? (double)i / (double)data.y.count * 6.283185307179586 : p.x;
            p = w95_data_point(p.y * cos(angle), p.y * sin(angle));
        }

        double lower = item->opt.a.count ? w95_value_at(item->opt.a, i) : item->opt.baseline;
        bool shaded = item->kind == W95_SHADED || (flags & W95_DATA_FILL);
        ++ctx->plot.metrics.processed;

        if((flags & W95_DATA_SKIP_NAN) && (isnan(p.x) || isnan(p.y))){
            continue;
        }

        if(!w95_plot_valid_point(ctx, p) || (shaded && isnan(lower))){
            w95_data_flush(ctx, s, &bin, &previous, &connected);
            connected = false;
            unbroken = false;
            continue;
        }

        if(fit){
            w95_plot_fit_point(ctx, p);

            if(shaded && isfinite(lower)){
                w95_plot_fit_point(ctx, w95_data_point(p.x, lower));
            }

            continue;
        }

        if(isinf(lower)){
            lower = lower < 0 ? yrange.min : yrange.max;
        }else if(!item->opt.a.count && lower <= 0 && ctx->plot.axes[ctx->plot.y_axis].spec.scale == W95_SCALE_LOG){
            lower = yrange.min;
        }

        if(p.x >= xrange.min && p.x <= xrange.max && p.y >= yrange.min && p.y <= yrange.max){
            ++ctx->plot.metrics.visible;
            w95_plot_nearest(ctx, p);
        }

        if(lod){
            double px, py;

            if(w95_plot_pixels(ctx, p, &px, &py)){
                double column = floor(px);

                if(bin.used && bin.column != column){
                    w95_data_flush(ctx, s, &bin, &previous, &connected);
                }

                w95_data_collect(&bin, i, p, column);
            }

            continue;
        }

        if(connected && !scatter && (!(flags & W95_DATA_SEGMENTS) || (i & 1u))){
            w95_data_connect(ctx, item, s, previous, p, previous_lower, lower);
        }

        if(scatter || s->marker || data.y.count == 1){
            s_w95_rect saved = ctx->clip;

            if((flags & W95_DATA_MARKER_OVERHANG) && ctx->clip_depth > 0 && p.x >= xrange.min && p.x <= xrange.max && p.y >= yrange.min && p.y <= yrange.max){
                ctx->clip = ctx->clips[ctx->clip_depth - 1];
            }

            w95_plot_marker(ctx, p, s->color, s->marker_size, s->marker ? s->marker : W95_MARKER_CIRCLE);
            ctx->clip = saved;
        }

        if(!have_first){
            have_first = true;
            first = p;
            first_lower = lower;
        }

        previous = p;
        previous_lower = lower;
        connected = true;
    }

    w95_data_flush(ctx, s, &bin, &previous, &connected);

    if(!fit && loop && unbroken && connected && end > start + 1){
        w95_data_connect(ctx, item, s, previous, first, previous_lower, first_lower);
    }
}

/*========================================================================*/

static void w95_data_cap(s_w95 *ctx, const s_w95_series *s, s_w95_point q, bool horizontal){
    double x, y;
    s_w95_point a, b;

    if(w95_plot_pixels(ctx, q, &x, &y) && w95_plot_coords(ctx, x - (horizontal ? 0 : 3), y - (horizontal ? 3 : 0), &a) && w95_plot_coords(ctx, x + (horizontal ? 0 : 3), y + (horizontal ? 3 : 0), &b)){
        w95_data_stroke(ctx, s, a, b);
    }
}

/*========================================================================*/

static void w95_data_whisker(s_w95 *ctx, const s_w95_series *s, double x, double low, double high, bool horizontal, bool fit, bool caps){
    s_w95_point a = w95_data_orient(x, low, horizontal), b = w95_data_orient(x, high, horizontal);

    if(fit){
        w95_plot_fit_point(ctx, a);
        w95_plot_fit_point(ctx, b);
    }else{
        w95_data_limit_log(ctx, &a, &b);
        w95_data_stroke(ctx, s, a, b);

        if(caps){
            w95_data_cap(ctx, s, a, horizontal);
            w95_data_cap(ctx, s, b, horizontal);
        }
    }
}

/*========================================================================*/

static void w95_data_glyphs(s_w95 *ctx, const s_w95_series *base, const s_w95_xy_item *item, bool fit){
    const s_w95_series *s = base;
    s_w95_series sample;
    s_w95_xy data = item->data;
    const s_w95_plot_options *o = &item->opt;
    bool horizontal = (o->flags & W95_DATA_HORIZONTAL) != 0;
    double half = o->width > 0 ? o->width * 0.5 : 0.33;
    s_w95_range xr = w95_plot_range(ctx, false, s->x_axis), yr = w95_plot_range(ctx, true, s->y_axis);
    s_w95_rect area = w95_plot_area(ctx);

    double lane = o->baseline > 0 ? o->baseline : ctx->plot.digital_top;
    double bit_height = o->width > 0 ? o->width : 10;
    double lane_height = bit_height;
    size_t start = 0, end = data.y.count;
    bool sorted = (o->flags & W95_DATA_SORTED) || ((!data.x.data && !data.x.get) && data.x_step >= 0);

    if(!fit && sorted && item->kind != W95_REFERENCE && item->kind != W95_BUBBLES){
        s_w95_range visible = horizontal && item->kind != W95_DIGITAL && item->kind != W95_CANDLES ? yr : xr;
        start = w95_data_bound(data, visible.min - half, false);
        end = w95_data_bound(data, visible.max + half, true);
        start -= item->kind == W95_DIGITAL && start > 0;
    }

    for(size_t i = start; i < end; ++i){
        if(!fit && o->style_at){
            sample = *base;
            o->style_at(o->user, i, &sample);
            s = &sample;
        }

        s_w95_point p = w95_xy_at(data, i);
        s_w95_point oriented = w95_data_orient(p.x, p.y, horizontal);
        ++ctx->plot.metrics.processed;

        if(!isfinite(p.x) || !isfinite(p.y)){
            continue;
        }

        if(item->kind == W95_REFERENCE){
            if(fit){
                w95_plot_fit_value(ctx, horizontal, p.y);
            }else{
                s_w95_range along = horizontal ? xr : yr;
                s_w95_range across = horizontal ? yr : xr;

                if(p.y >= across.min && p.y <= across.max){
                    s_w95_point mouse;
                    ++ctx->plot.metrics.visible;
                    w95_data_stroke(ctx, s, w95_data_orient(p.y, along.min, horizontal), w95_data_orient(p.y, along.max, horizontal));

                    if(w95_plot_mouse(ctx, &mouse)){
                        w95_plot_nearest(ctx, w95_data_orient(p.y, horizontal ? mouse.x : mouse.y, horizontal));
                    }
                }
            }

            continue;
        }

        if(item->kind == W95_DIGITAL){
            if(fit){
                w95_plot_fit_value(ctx, false, p.x);
            }else if(i + 1 < data.y.count){
                size_t next = i + 1;

                if(sorted && !o->style_at){
                    while(next + 1 < end && w95_value_at(data.y, next) == p.y && isfinite(w95_value_at(data.y, next + 1)) && isfinite(w95_data_x(data, next))){
                        ++next;
                    }
                }

                double x1 = w95_data_x(data, next);
                double px, py;
                s_w95_point a, b;
                double bottom = area.y + area.h - 1.0 - lane;
                double h = fmin(area.h, fmax(1, p.y * bit_height));
                ctx->plot.metrics.processed += next - i - 1;

                if(bottom >= area.y && fmin(x1, p.x) <= xr.max && fmax(x1, p.x) >= xr.min && isfinite(w95_value_at(data.y, next)) && w95_plot_pixels(ctx, w95_data_point(p.x, yr.min), &px, &py) && w95_plot_coords(ctx, px, bottom, &a) && w95_plot_coords(ctx, px, bottom - h, &b)){
                    ctx->plot.metrics.visible += next - i;
                    lane_height = fmax(lane_height, h);
                    w95_plot_rectangle(ctx, w95_data_point(p.x, a.y), w95_data_point(x1, b.y), s->color);
                    w95_plot_nearest(ctx, w95_data_point(p.x, b.y));
                }

                i = next - 1;
            }

            continue;
        }

        if(!fit && oriented.x >= xr.min && oriented.x <= xr.max && oriented.y >= yr.min && oriented.y <= yr.max){
            ++ctx->plot.metrics.visible;
            w95_plot_nearest(ctx, oriented);
        }

        switch(item->kind){
            case W95_BARS:
            case W95_VOLUME:
                w95_data_box(ctx, s, w95_data_orient(p.x - half, o->baseline, horizontal), w95_data_orient(p.x + half, p.y, horizontal), fit, s->fill);
                break;
            case W95_STEMS:
                w95_data_whisker(ctx, s, p.x, o->baseline, p.y, horizontal, fit, false);

                if(!fit){
                    w95_plot_marker(ctx, oriented, s->color, s->marker_size, s->marker ? s->marker : W95_MARKER_CIRCLE);
                }
                break;
            case W95_ERRORS: {
                double neg = w95_value_at(o->a, i);
                double pos = o->b.count ? w95_value_at(o->b, i) : neg;

                if(neg >= 0 && pos >= 0 && isfinite(neg) && isfinite(pos)){
                    w95_data_whisker(ctx, s, p.x, p.y - neg, p.y + pos, horizontal, fit, true);
                }
                break;
            }
            case W95_BUBBLES: {
                double radius = w95_value_at(o->a, i);

                if(isfinite(radius) && radius > 0){
                    if(fit){
                        w95_plot_fit_point(ctx, w95_data_point(p.x - radius, p.y - radius));
                        w95_plot_fit_point(ctx, w95_data_point(p.x + radius, p.y + radius));
                    }else{
                        w95_data_sector(ctx, p, 0, radius, 0, 6.283185307179586, s->fill);
                    }
                }
                break;
            }
            case W95_CANDLES:
            case W95_BOXES: {
                double a = w95_value_at(o->a, i), b = w95_value_at(o->b, i), c = w95_value_at(o->c, i);
                double d = item->kind == W95_BOXES ? w95_value_at(o->d, i) : 0;

                if(!isfinite(a) || !isfinite(b) || !isfinite(c) || !isfinite(d)){
                    break;
                }

                if(item->kind == W95_CANDLES){
                    w95_data_whisker(ctx, s, p.x, b, a, false, fit, false);
                    s_w95_color fill = c < p.y ? (o->down_color ? o->down_color : W95_RGBA(160, 40, 40, 255)) : s->fill;
                    w95_data_box(ctx, s, w95_data_point(p.x - half, p.y), w95_data_point(p.x + half, c), fit, fill);
                }else{
                    w95_data_whisker(ctx, s, p.x, c, d, horizontal, fit, true);
                    w95_data_box(ctx, s, w95_data_orient(p.x - half, a, horizontal), w95_data_orient(p.x + half, b, horizontal), fit, s->fill);

                    if(!fit){
                        s_w95_color ink = s->color;

                        if((ink >> 8) == (s->fill >> 8)){
                            unsigned luminance = 299 * (ink >> 24) + 587 * ((ink >> 16) & 255) + 114 * ((ink >> 8) & 255);
                            ink = (luminance > 128000 ? 0u : 0xffffff00u) | (ink & 255u);
                        }

                        w95_plot_segment(ctx, w95_data_orient(p.x - half, p.y, horizontal), w95_data_orient(p.x + half, p.y, horizontal), ink, s->thickness, s->pattern);
                    }
                }
                break;
            }
            default:
                break;
        }
    }

    if(!fit && item->kind == W95_DIGITAL){
        ctx->plot.digital_top = fmax(ctx->plot.digital_top, lane + lane_height + 4);
    }
}

/*========================================================================*/

static long double w95_data_cross(s_w95_point a, s_w95_point b, s_w95_point c){
    return ((long double)b.x - a.x) * ((long double)c.y - a.y) - ((long double)b.y - a.y) * ((long double)c.x - a.x);
}

/*========================================================================*/

static void w95_data_polygon(s_w95 *ctx, const s_w95_series *s, const s_w95_xy_item *item, bool fit){
    size_t n = item->data.y.count;

    if(n < 3 || n > SIZE_MAX / sizeof(s_w95_point)){
        return;
    }

    s_w95_point *points = fit ? NULL : w95_plot_scratch(ctx, n * sizeof(*points));

    if(!fit && !points){
        return;
    }

    size_t count = 0;
    long double orientation = 0;

    for(size_t i = 0; i < n; ++i){
        s_w95_point p = w95_xy_at(item->data, i);
        ++ctx->plot.metrics.processed;

        if(!w95_plot_valid_point(ctx, p)){
            return;
        }

        if(fit){
            w95_plot_fit_point(ctx, p);
        }else if(!count || p.x != points[count - 1].x || p.y != points[count - 1].y){
            points[count++] = p;

            if(w95_data_visible(ctx, p, p)){
                ++ctx->plot.metrics.visible;
                w95_plot_nearest(ctx, p);
            }
        }
    }

    if(count > 1 && points[count - 1].x == points[0].x && points[count - 1].y == points[0].y){
        --count;
    }

    if(count < 3){
        return;
    }

    for(size_t i = 0; i < count; ++i){
        w95_data_stroke(ctx, s, points[i], points[(i + 1) % count]);
        orientation += w95_data_cross(points[0], points[i], points[(i + 1) % count]);
    }

    if(!(item->opt.flags & W95_DATA_CONCAVE)){
        for(size_t i = 2; i < count; ++i){
            w95_plot_triangle(ctx, points[0], points[i - 1], points[i], s->fill);
        }

        return;
    }

    int direction = orientation >= 0 ? 1 : -1;

    while(count > 2){
        size_t i = 0;

        for(; i < count; ++i){
            size_t before = (i + count - 1) % count, after = (i + 1) % count;
            s_w95_point a = points[before], b = points[i], c = points[after];
            long double cross = direction * w95_data_cross(a, b, c);

            if(cross < 0){
                continue;
            }

            bool ear = true;

            for(size_t j = 0; cross > 0 && j < count; ++j){
                if(j != before && j != i && j != after && direction * w95_data_cross(a, b, points[j]) >= 0 && direction * w95_data_cross(b, c, points[j]) >= 0 && direction * w95_data_cross(c, a, points[j]) >= 0){
                    ear = false;
                    break;
                }
            }

            if(ear){
                if(cross > 0){
                    w95_plot_triangle(ctx, a, b, c, s->fill);
                }

                memmove(points + i, points + i + 1, (count - i - 1) * sizeof(*points));
                break;
            }
        }

        if(i == count){
            return;
        }

        --count;
    }
}

/*========================================================================*/

static void w95_data_xy_item(s_w95 *ctx, const s_w95_series *s, const void *payload, bool fit){
    const s_w95_xy_item *item = payload;

    switch(item->kind){
        case W95_LINE:
        case W95_STAIRS:
        case W95_SCATTER:
        case W95_SHADED:
        case W95_POLAR:
        case W95_RADAR:
            w95_data_path(ctx, s, item, fit);
            break;
        case W95_POLYGON:
            w95_data_polygon(ctx, s, item, fit);
            break;
        default:
            w95_data_glyphs(ctx, s, item, fit);
            break;
    }
}

/*========================================================================*/

bool w95_plot_series(s_w95 *ctx, e_w95_plot_kind kind, s_w95_series series, s_w95_xy data, s_w95_plot_options options){
    if((unsigned)kind > W95_RADAR){
        return false;
    }

    s_w95_xy_item item = {kind, data, options};

    return w95_plot_register(ctx, series, w95_data_xy_item, &item, sizeof(item));
}

typedef struct{
    const s_w95_xy *groups;
    size_t group;
    size_t count;
    size_t stack;
    double width;
    bool stacked;
    bool horizontal;
} s_w95_group_item;

typedef struct{
    double positive;
    double negative;
} s_w95_stack_row;

typedef struct{
    size_t next;
    size_t rows;
    size_t view_offset;
    size_t row_offset;
    bool fit;
} s_w95_stack;

/*========================================================================*/

static size_t w95_data_slots(s_w95 *ctx, size_t count, size_t size){
    s_w95_plot_engine *p = &ctx->plot;
    size_t align = sizeof(u_w95_plot_align);

    if(p->used > SIZE_MAX - align || count > SIZE_MAX / size){
        ctx->error = "plot item workspace exceeds addressable memory";
        return SIZE_MAX;
    }

    size_t start = ((p->used + align - 1) / align) * align;

    if(size * count > SIZE_MAX - start){
        ctx->error = "plot item workspace exceeds addressable memory";
        return SIZE_MAX;
    }

    size_t end = start + size * count;
    p->arena = w95_grow(ctx, p->arena, end, &p->arena_cap, 1);

    if(end > p->arena_cap){
        return SIZE_MAX;
    }

    p->used = end;
    return start;
}

/*========================================================================*/

//<----- retain separate positive and negative sums across adjacent series in stack order.
//<----- an explicit draw-order reversal rebuilds the prefix from the first group.
static s_w95_stack_row *w95_data_stack(s_w95 *ctx, const s_w95_group_item *g, bool fit){
    uint8_t *arena = ctx->plot.arena;
    s_w95_stack *stack = (void *)(arena + g->stack);
    s_w95_stack_row *rows = (void *)(arena + stack->row_offset);
    s_w95_series_view **views = (void *)(arena + stack->view_offset);

    if(stack->next > g->group || stack->fit != fit){
        memset(rows, 0, stack->rows * sizeof(*rows));
        stack->next = 0;
        stack->fit = fit;
    }

    for(; stack->next < g->group; ++stack->next){
        if(views[stack->next]->hidden){
            continue;
        }

        s_w95_values values = g->groups[stack->next].y;

        for(size_t i = 0; i < values.count; ++i){
            double value = w95_value_at(values, i);

            if(isfinite(value)){
                if(value < 0){
                    rows[i].negative += value;
                }else{
                    rows[i].positive += value;
                }
            }
        }
    }

    return rows;
}

/*========================================================================*/

static void w95_data_group(s_w95 *ctx, const s_w95_series *s, const void *payload, bool fit){
    const s_w95_group_item *g = payload;
    s_w95_stack_row *stack = g->stacked ? w95_data_stack(ctx, g, fit) : NULL;
    s_w95_xy d = g->groups[g->group];
    double width = g->stacked ? g->width : g->width / (double)g->count;

    for(size_t i = 0; i < d.y.count; ++i){
        s_w95_point p = w95_xy_at(d, i);
        double base = 0;
        ++ctx->plot.metrics.processed;

        if(!isfinite(p.x) || !isfinite(p.y)){
            continue;
        }

        if(stack){
            base = p.y < 0 ? stack[i].negative : stack[i].positive;
        }else{
            p.x += width * ((double)g->group + 0.5) - g->width / 2;
        }

        s_w95_point a = w95_data_orient(p.x - width / 2, base, g->horizontal);
        s_w95_point b = w95_data_orient(p.x + width / 2, base + p.y, g->horizontal);
        w95_data_box(ctx, s, a, b, fit, s->fill);

        if(!fit && w95_data_visible(ctx, a, b)){
            ++ctx->plot.metrics.visible;
            w95_plot_nearest(ctx, w95_data_orient(p.x, base + p.y, g->horizontal));
        }
    }
}

/*========================================================================*/

bool w95_plot_bar_groups(s_w95 *ctx, const s_w95_series *series, const s_w95_xy *groups, size_t count, double width, bool stacked, bool horizontal){
    if(!ctx || !ctx->plot.active || ctx->plot.replay || !series || !groups || !isfinite(width) || width <= 0){
        return false;
    }

    size_t used = ctx->plot.used, first = ctx->plot.count;
    size_t work = 0, views = 0;

    if(stacked){
        size_t rows = 0;

        for(size_t i = 0; i < count; ++i){
            if(groups[i].y.count > rows){
                rows = groups[i].y.count;
            }
        }

        work = w95_data_slots(ctx, 1, sizeof(s_w95_stack));
        views = w95_data_slots(ctx, count, sizeof(s_w95_series_view *));
        size_t values = w95_data_slots(ctx, rows, sizeof(s_w95_stack_row));

        if(work == SIZE_MAX || views == SIZE_MAX || values == SIZE_MAX){
            ctx->plot.used = used;
            return false;
        }

        s_w95_stack *stack = (void *)(ctx->plot.arena + work);
        *stack = (s_w95_stack){SIZE_MAX, rows, views, values, false};
    }

    for(size_t i = 0; i < count; ++i){
        s_w95_group_item item = {groups, i, count, work, width, stacked, horizontal};

        if(!w95_plot_register(ctx, series[i], w95_data_group, &item, sizeof(item))){
            ctx->plot.used = used;
            ctx->plot.count = first;
            return false;
        }

        if(stacked){
            s_w95_series_view **states = (void *)(ctx->plot.arena + views);
            states[i] = ctx->plot.items[first + i].view;
        }
    }

    return true;
}

/*========================================================================*/

static void w95_data_label(s_w95 *ctx, double x, double y, double width, double height, double value, s_w95_value_labels labels){
    s_w95_rect area = w95_plot_area(ctx);

    if(!labels.format || height < W95_FONT_LINE || x < area.x || x >= area.x + area.w || y < area.y || y >= area.y + area.h){
        return;
    }

    char buf[80] = {0};
    labels.format(value, buf, sizeof(buf), labels.user);
    buf[sizeof(buf) - 1] = 0;
    int text_width = w95_text_width(ctx, buf);

    if(text_width + 2 <= width){
        w95_text(ctx, (int)x - text_width / 2, (int)y - W95_FONT_LINE / 2, buf, labels.color ? labels.color : ctx->style.text);
    }
}

typedef struct{
    s_w95_point center;
    double inner;
    double outer;
    double from;
    double to;
    double value;
    unsigned flags;
    s_w95_id id;
    size_t group;
    s_w95_value_labels labels;
} s_w95_pie_item;

typedef struct{
    size_t start;
    size_t end;
    double angle;
    bool ready;
} s_w95_pie_group;

/*========================================================================*/

static void w95_data_pie_angles(s_w95 *ctx, const s_w95_pie_item *slice){
    s_w95_plot_engine *p = &ctx->plot;
    s_w95_pie_group *group = (void *)(p->arena + slice->group);

    if(group->ready){
        return;
    }

    long double sum = 0, consumed = 0;

    for(size_t i = group->start; i < group->end; ++i){
        const s_w95_plot_item *entry = &p->items[i];
        const s_w95_pie_item *item = (const void *)(p->arena + entry->payload);

        if(!(slice->flags & W95_PIE_IGNORE_HIDDEN) || !entry->view->hidden){
            sum += item->value;
        }
    }

    long double total = slice->flags & W95_PIE_FRACTIONS ? fmaxl(1, sum) : sum;

    for(size_t i = group->start; total > 0 && i < group->end; ++i){
        const s_w95_plot_item *entry = &p->items[i];
        s_w95_pie_item *item = (void *)(p->arena + entry->payload);
        item->from = group->angle + (double)(consumed / total) * 6.283185307179586;

        if(!(slice->flags & W95_PIE_IGNORE_HIDDEN) || !entry->view->hidden){
            consumed += item->value;
        }

        item->to = group->angle + (double)(consumed / total) * 6.283185307179586;
        item->id = entry->id;
    }

    group->ready = true;
}

/*========================================================================*/

static void w95_data_slice(s_w95 *ctx, const s_w95_series *s, const void *payload, bool fit){
    const s_w95_pie_item *item = payload;
    s_w95_point p = item->center;
    double r = item->outer;
    ++ctx->plot.metrics.processed;

    if(fit){
        double extent = (item->flags & W95_PIE_EXPLODE) ? r * 1.1 : r;
        w95_plot_fit_point(ctx, w95_data_point(p.x - extent, p.y - extent));
        w95_plot_fit_point(ctx, w95_data_point(p.x + extent, p.y + extent));
        return;
    }

    w95_data_pie_angles(ctx, item);

    if(item->to <= item->from){
        return;
    }

    double angle = (item->from + item->to) * 0.5;

    if((item->flags & W95_PIE_EXPLODE) && ctx->plot.legend_hover == item->id){
        p.x += r * 0.1 * cos(angle);
        p.y += r * 0.1 * sin(angle);
    }

    if(!w95_data_visible(ctx, w95_data_point(p.x - r, p.y - r), w95_data_point(p.x + r, p.y + r))){
        return;
    }

    ++ctx->plot.metrics.visible;
    w95_data_sector(ctx, p, item->inner, r, item->from, item->to, s->fill);

    if(item->flags & W95_PIE_BORDER){
        for(int edge = 0; edge < 2; ++edge){
            double t = edge ? item->from : item->to;
            s_w95_point a = {p.x + item->inner * cos(t), p.y + item->inner * sin(t)};
            s_w95_point b = {p.x + r * cos(t), p.y + r * sin(t)};
            w95_plot_segment(ctx, a, b, ctx->style.field, 1, W95_PATTERN_SOLID);
        }
    }

    double middle = (item->inner + r) * 0.5;
    double x, y;

    if(item->labels.format && w95_plot_pixels(ctx, w95_data_point(p.x + middle * cos(angle), p.y + middle * sin(angle)), &x, &y)){
        w95_data_label(ctx, x, y, DBL_MAX, DBL_MAX, item->value, item->labels);
    }
}

/*========================================================================*/

bool w95_plot_pie_ex(s_w95 *ctx, const s_w95_series *slices, s_w95_values values, s_w95_point center, double outer_radius, double inner_radius, double start_radians, unsigned flags, s_w95_value_labels labels){
    if(!ctx || !ctx->plot.active || ctx->plot.replay || !slices || !(outer_radius > inner_radius && inner_radius >= 0) || !isfinite(outer_radius) || !isfinite(start_radians)){
        return false;
    }

    size_t first = ctx->plot.count, used = ctx->plot.used;
    size_t group = w95_data_slots(ctx, 1, sizeof(s_w95_pie_group));

    if(group == SIZE_MAX){
        return false;
    }

    for(size_t i = 0; i < values.count; ++i){
        double v = w95_value_at(values, i);

        if(isfinite(v) && v >= 0){
            s_w95_pie_item item = {.center = center, .inner = inner_radius, .outer = outer_radius, .value = v, .flags = flags, .group = group, .labels = labels};

            if(!w95_plot_register(ctx, slices[i], w95_data_slice, &item, sizeof(item))){
                ctx->plot.used = used;
                ctx->plot.count = first;
                return false;
            }

        }
    }

    s_w95_pie_group *pie = (void *)(ctx->plot.arena + group);
    *pie = (s_w95_pie_group){first, ctx->plot.count, fmod(start_radians, 6.283185307179586), false};
    return true;
}

/*========================================================================*/

bool w95_plot_pie(s_w95 *ctx, const s_w95_series *slices, s_w95_values values, s_w95_point center, double outer_radius, double inner_radius, double start_radians){
    return w95_plot_pie_ex(ctx, slices, values, center, outer_radius, inner_radius, start_radians, 0, (s_w95_value_labels){0});
}

typedef struct{
    s_w95_point low;
    s_w95_point high;
    s_w95_image image;
    const char *text;
    int dx;
    int dy;
    bool vertical;
} s_w95_decoration;

/*========================================================================*/

static void w95_data_vertical_text(s_w95 *ctx, int x, int y, const char *text, s_w95_color color){
    size_t n = strlen(text);
    int start_y = y;

    for(size_t i = 0; i < n; ){
        uint32_t cp;
        i += w95_decode(text + i, n - i, &cp);

        if(cp == '\n'){
            x += W95_FONT_LINE;
            y = start_y;
            continue;
        }
        if(cp == '\r'){
            continue;
        }
        if(cp == '\t'){
            int tab = 4 * w95_font_advance(' ');
            y -= tab - (start_y - y) % tab;
            continue;
        }

        int sx, sy, w, h;
        w95_font_glyph(cp, &sx, &sy, &w, &h);
        size_t before = ctx->vertex_count;
        float u0 = (float)sx / W95_FONT_WIDTH, u1 = (float)(sx + w) / W95_FONT_WIDTH;
        float v0 = (float)sy / W95_FONT_HEIGHT, v1 = (float)(sy + h) / W95_FONT_HEIGHT;
        w95_picture(ctx, (s_w95_rect){x, y - w, h, w}, W95_FONT_TEXTURE, u0, v0, u1, v1, color);

        if(ctx->vertex_count > before){
            s_w95_vertex *v = ctx->vertices + before;
            v[0].u = u1;
            v[1].v = v1;
            v[2].u = u0;
            v[3].v = v0;
        }

        y -= w;
    }
}

/*========================================================================*/

static void w95_data_decoration(s_w95 *ctx, const s_w95_series *s, const void *payload, bool fit){
    const s_w95_decoration *item = payload;

    if(!item){
        return;
    }

    if(fit){
        w95_plot_fit_point(ctx, item->low);
        w95_plot_fit_point(ctx, item->high);
        return;
    }

    double x0, y0, x1, y1;
    s_w95_rect area = w95_plot_area(ctx);

    if(!w95_plot_pixels(ctx, item->low, &x0, &y0) || !w95_plot_pixels(ctx, item->high, &x1, &y1)){
        return;
    }

    if(item->text){
        x0 += item->dx;
        y0 += item->dy;

        if(x0 >= area.x && x0 < area.x + area.w && y0 >= area.y && y0 < area.y + area.h){
            if(item->vertical){
                w95_data_vertical_text(ctx, (int)x0, (int)y0, item->text, s->color);
            }else{
                w95_text(ctx, (int)x0, (int)y0, item->text, s->color);
            }
        }

        return;
    }

    int left = (int)fmin(area.x + area.w, fmax(area.x, round(fmin(x0, x1))));
    int top = (int)fmin(area.y + area.h, fmax(area.y, round(fmin(y0, y1))));
    int right = (int)fmax(area.x, fmin(area.x + area.w, round(fmax(x0, x1))));
    int bottom = (int)fmax(area.y, fmin(area.y + area.h, round(fmax(y0, y1))));

    if(left < right && top < bottom && x0 != x1 && y0 != y1){
        s_w95_image img = item->image;
        float u0 = (float)w95_data_lerp(img.u0, img.u1, (left - x0) / (x1 - x0));
        float u1 = (float)w95_data_lerp(img.u0, img.u1, (right - x0) / (x1 - x0));
        float v0 = (float)w95_data_lerp(img.v1, img.v0, (top - y0) / (y1 - y0));
        float v1 = (float)w95_data_lerp(img.v1, img.v0, (bottom - y0) / (y1 - y0));
        w95_picture(ctx, (s_w95_rect){left, top, right - left, bottom - top}, img.texture, u0, v0, u1, v1, s->color);
    }
}

/*========================================================================*/

bool w95_plot_image(s_w95 *ctx, s_w95_series series, s_w95_point low, s_w95_point high, s_w95_image image){
    s_w95_decoration d = {.low = low, .high = high, .image = image};

    if(!series.color){
        series.color = 0xffffffffu;
    }

    return w95_plot_register(ctx, series, w95_data_decoration, &d, sizeof(d));
}

/*========================================================================*/

bool w95_plot_text_ex(s_w95 *ctx, s_w95_series series, s_w95_point anchor, const char *text, int dx, int dy, bool vertical){
    s_w95_decoration d = {.low = anchor, .high = anchor, .text = text, .dx = dx, .dy = dy, .vertical = vertical};

    return text && w95_plot_register(ctx, series, w95_data_decoration, &d, sizeof(d));
}

/*========================================================================*/

bool w95_plot_text(s_w95 *ctx, s_w95_series series, s_w95_point anchor, const char *text){
    return w95_plot_text_ex(ctx, series, anchor, text, 0, 0, false);
}

/*========================================================================*/

static void w95_data_empty(s_w95 *ctx, const s_w95_series *series, const void *payload, bool fit){
    (void)ctx;
    (void)series;
    (void)payload;
    (void)fit;
}

/*========================================================================*/

bool w95_plot_dummy(s_w95 *ctx, s_w95_series series){
    return w95_plot_register(ctx, series, w95_data_empty, NULL, 0);
}

/*========================================================================*/

//<----- distribution calculations always use the original observations, independent of line lod.
typedef struct{
    s_w95_values cells;
    size_t rows;
    size_t cols;
    s_w95_point low;
    s_w95_point high;
    s_w95_range colors;
    bool column_major;
    s_w95_value_labels labels;
} s_w95_grid_item;

/*========================================================================*/

static void w95_data_grid(s_w95 *ctx, const s_w95_series *s, const void *payload, bool fit){
    const s_w95_grid_item *g = payload;
    s_w95_point a = g->low, b = g->high;

    if(fit){
        w95_plot_fit_point(ctx, a);
        w95_plot_fit_point(ctx, b);
        return;
    }

    s_w95_range scale = g->colors;

    if(!(scale.max > scale.min)){
        s_w95_summary summary = w95_summarize(g->cells);
        scale = (s_w95_range){summary.min, summary.max};
        ctx->plot.metrics.processed += g->cells.count;
    }

    s_w95_range xr = w95_plot_range(ctx, false, s->x_axis), yr = w95_plot_range(ctx, true, s->y_axis);

    for(size_t row = 0; row < g->rows; ++row){
        double top = w95_data_lerp(b.y, a.y, (double)row / (double)g->rows);
        double bottom = w95_data_lerp(b.y, a.y, (double)(row + 1) / (double)g->rows);

        if(top < yr.min || bottom > yr.max){
            continue;
        }

        for(size_t col = 0; col < g->cols; ++col){
            double left = w95_data_lerp(a.x, b.x, (double)col / (double)g->cols);
            double right = w95_data_lerp(a.x, b.x, (double)(col + 1) / (double)g->cols);

            if(right < xr.min || left > xr.max){
                continue;
            }

            size_t index = g->column_major ? col * g->rows + row : row * g->cols + col;
            double value = w95_value_at(g->cells, index);
            ++ctx->plot.metrics.processed;

            if(isfinite(value)){
                double fraction = scale.max > scale.min ? (double)(((long double)value - scale.min) / ((long double)scale.max - scale.min)) : 0.5;
                w95_plot_rectangle(ctx, w95_data_point(left, bottom), w95_data_point(right, top), w95_plot_color(ctx, fraction));
                if(g->labels.format){
                    double x0, y0, x1, y1;

                    if(w95_plot_pixels(ctx, w95_data_point(left, bottom), &x0, &y0) && w95_plot_pixels(ctx, w95_data_point(right, top), &x1, &y1)){
                        w95_data_label(ctx, (x0 + x1) * .5, (y0 + y1) * .5, fabs(x1 - x0), fabs(y1 - y0), value, g->labels);
                    }
                }

                ++ctx->plot.metrics.visible;
            }
        }
    }
}

/*========================================================================*/

bool w95_plot_heatmap_ex(s_w95 *ctx, s_w95_series series, s_w95_values cells, size_t rows, size_t cols, s_w95_point low, s_w95_point high, s_w95_range colors, bool column_major, s_w95_value_labels labels){
    if(!rows || !cols || rows > cells.count / cols || !(low.x < high.x && low.y < high.y)){
        return false;
    }

    s_w95_grid_item item = {cells, rows, cols, low, high, colors, column_major, labels};

    return w95_plot_register(ctx, series, w95_data_grid, &item, sizeof(item));
}

/*========================================================================*/

bool w95_plot_heatmap(s_w95 *ctx, s_w95_series series, s_w95_values cells, size_t rows, size_t cols, s_w95_point low, s_w95_point high, s_w95_range colors, bool column_major){
    return w95_plot_heatmap_ex(ctx, series, cells, rows, cols, low, high, colors, column_major, (s_w95_value_labels){0});
}

typedef struct{
    s_w95_xy data;
    int xbins;
    int ybins;
    s_w95_range x;
    s_w95_range y;
    unsigned flags;
    bool two;
} s_w95_hist_item;

/*========================================================================*/

static double w95_hist_x(const void *ptr, size_t i){
    return w95_data_x(*(const s_w95_xy *)ptr, i);
}

/*========================================================================*/

static bool w95_hist_setup(s_w95_values v, s_w95_range *range, int *bins){
    bool automatic = !(range->min < range->max && isfinite(range->min) && isfinite(range->max));

    if(automatic || *bins <= 0){
        s_w95_summary summary = w95_summarize(v);

        if(!summary.count){
            return false;
        }

        if(automatic){
            *range = (s_w95_range){summary.min, summary.max};

            if(summary.min == summary.max){
                double pad = fmax(0.5, fabs(summary.min) * 0.01);
                range->min = fmax(-DBL_MAX, summary.min - pad);
                range->max = fmin(DBL_MAX, summary.max + pad);
            }
        }

        if(*bins <= 0){
            double n = (double)summary.count;
            double number = ceil(log2(n)) + 1;

            if(*bins == W95_BINS_SQRT){
                number = ceil(sqrt(n));
            }else if(*bins == W95_BINS_RICE){
                number = ceil(2 * cbrt(n));
            }else if(*bins == W95_BINS_SCOTT && summary.deviation > 0){
                long double width = 3.5L * summary.deviation / cbrt(n);
                number = (double)ceill(((long double)range->max - range->min) / width);
            }

            *bins = (int)fmax(1, fmin(INT_MAX, number));
        }
    }

    return *bins > 0;
}

/*========================================================================*/

static void w95_data_histogram(s_w95 *ctx, const s_w95_series *s, const void *payload, bool fit){
    s_w95_hist_item h = *(const s_w95_hist_item *)payload;
    s_w95_values xs = h.two ? (s_w95_values){.data = &h.data, .count = h.data.y.count, .get = w95_hist_x} : h.data.y;

    if(!w95_hist_setup(xs, &h.x, &h.xbins) || (h.two && !w95_hist_setup(h.data.y, &h.y, &h.ybins))){
        return;
    }

    if(!h.two){
        h.ybins = 1;
    }

    if((size_t)h.xbins > SIZE_MAX / sizeof(double) / (size_t)h.ybins){
        return;
    }

    if(h.two && fit){
        w95_plot_fit_point(ctx, w95_data_point(h.x.min, h.y.min));
        w95_plot_fit_point(ctx, w95_data_point(h.x.max, h.y.max));
        return;
    }

    size_t count = (size_t)h.xbins * (size_t)h.ybins;
    double *bins = w95_plot_scratch(ctx, count * sizeof(*bins));

    if(!bins){
        return;
    }

    memset(bins, 0, count * sizeof(*bins));
    size_t included = 0, below = 0;
    bool use_outliers = (h.flags & W95_HIST_INCLUDE_OUTLIERS) != 0;

    for(size_t i = 0; i < xs.count; ++i){
        double x = w95_value_at(xs, i);
        double y = h.two ? w95_value_at(h.data.y, i) : 0;
        ++ctx->plot.metrics.processed;

        if(!isfinite(x) || !isfinite(y)){
            continue;
        }

        int ix = w95_hist_bin(x, h.x, h.xbins);
        int iy = h.two ? w95_hist_bin(y, h.y, h.ybins) : 0;

        if(ix >= 0 && iy >= 0){
            size_t row = (size_t)(h.ybins - 1 - iy);
            ++bins[row * (size_t)h.xbins + (size_t)ix];
            ++included;
        }else if(use_outliers){
            ++included;
            below += x < h.x.min;
        }
    }

    long double size = ((long double)h.x.max - h.x.min) / h.xbins;

    if(h.two){
        size *= ((long double)h.y.max - h.y.min) / h.ybins;
    }

    bool cumulative = !h.two && (h.flags & W95_HIST_CUMULATIVE);
    double running = (double)below;
    double peak = 0;

    for(size_t i = 0; i < count; ++i){
        if(cumulative){
            running += bins[i];
            bins[i] = running;
        }

        if((h.flags & W95_HIST_DENSITY) && included){
            bins[i] = (double)((long double)bins[i] / (long double)included / (cumulative ? 1.0L : size));
        }

        peak = fmax(peak, bins[i]);
    }

    if(h.two){
        s_w95_grid_item grid = {w95_values(bins, count), (size_t)h.ybins, (size_t)h.xbins, {h.x.min, h.y.min}, {h.x.max, h.y.max}, {0, peak > 0 ? peak : 1}, false, {0}};
        w95_data_grid(ctx, s, &grid, false);
        return;
    }

    bool horizontal = (h.flags & W95_HIST_HORIZONTAL) != 0;

    if(fit){
        w95_plot_fit_point(ctx, w95_data_orient(h.x.min, 0, horizontal));
        w95_plot_fit_point(ctx, w95_data_orient(h.x.max, peak, horizontal));
        return;
    }

    for(int i = 0; i < h.xbins; ++i){
        double left = w95_data_lerp(h.x.min, h.x.max, (double)i / h.xbins);
        double right = w95_data_lerp(h.x.min, h.x.max, (double)(i + 1) / h.xbins);
        s_w95_point a = w95_data_orient(left, 0, horizontal), b = w95_data_orient(right, bins[i], horizontal);

        if(!w95_data_visible(ctx, a, b)){
            continue;
        }

        ++ctx->plot.metrics.visible;
        w95_data_box(ctx, s, a, b, false, s->fill);
        w95_plot_nearest(ctx, w95_data_orient(w95_data_lerp(left, right, 0.5), bins[i], horizontal));
    }
}

/*========================================================================*/

bool w95_plot_histogram(s_w95 *ctx, s_w95_series series, s_w95_values values, int bins, s_w95_range domain, unsigned flags){
    s_w95_hist_item h = {.data.y = values, .xbins = bins, .x = domain, .flags = flags};

    return w95_plot_register(ctx, series, w95_data_histogram, &h, sizeof(h));
}

/*========================================================================*/

bool w95_plot_histogram2d(s_w95 *ctx, s_w95_series series, s_w95_xy data, int xbins, int ybins, s_w95_range x, s_w95_range y, unsigned flags){
    s_w95_hist_item h = {data, xbins, ybins, x, y, flags, true};

    return w95_plot_register(ctx, series, w95_data_histogram, &h, sizeof(h));
}

typedef struct{
    s_w95_xy data;
    double limits[5];
} s_w95_control_item;

/*========================================================================*/

static void w95_data_control(s_w95 *ctx, const s_w95_series *s, const void *payload, bool fit){
    const s_w95_control_item *c = payload;
    s_w95_xy_item line = {.kind = W95_LINE, .data = c->data};
    w95_data_path(ctx, s, &line, fit);
    s_w95_range xr = w95_plot_range(ctx, false, s->x_axis);

    for(int i = 0; i < 5; ++i){
        if(isfinite(c->limits[i])){
            if(fit){
                w95_plot_fit_value(ctx, true, c->limits[i]);
            }else{
                s_w95_color color = i >= 3 ? W95_RGBA(160, 32, 32, 255) : s->color;
                int pattern = i == 0 ? W95_PATTERN_SOLID : i <= 2 ? W95_PATTERN_DASH : W95_PATTERN_DOT;
                w95_plot_segment(ctx, w95_data_point(xr.min, c->limits[i]), w95_data_point(xr.max, c->limits[i]), color, 1, pattern);
            }
        }
    }
}

/*========================================================================*/

bool w95_plot_control(s_w95 *ctx, s_w95_series series, s_w95_xy data, double center, s_w95_range control, s_w95_range specification){
    s_w95_control_item c = {data, {center, control.min, control.max, specification.min, specification.max}};

    if(control.min > control.max){
        c.limits[1] = c.limits[2] = NAN;
    }

    if(specification.min > specification.max){
        c.limits[3] = c.limits[4] = NAN;
    }

    return w95_plot_register(ctx, series, w95_data_control, &c, sizeof(c));
}

typedef struct{
    s_w95_values source;
    size_t values;
    size_t count;
    double max;
    long double sum;
    bool loaded;
    bool sorted;
} s_w95_pareto_data;

typedef struct{
    size_t shared;
    bool cumulative;
} s_w95_pareto_item;

/*========================================================================*/

//<----- the smallest item moves to the tail on each extraction, producing descending ranks.
static void w95_data_sift(double *values, size_t root, size_t end){
    double value = values[root];

    while(root < end / 2){
        size_t child = 2 * root + 1;

        if(child + 1 < end && values[child + 1] < values[child]){
            ++child;
        }

        if(value <= values[child]){
            break;
        }

        values[root] = values[child];
        root = child;
    }

    values[root] = value;
}

/*========================================================================*/

static void w95_data_pareto(s_w95 *ctx, const s_w95_series *s, const void *payload, bool fit){
    const s_w95_pareto_item *p = payload;
    s_w95_pareto_data *data = (void *)(ctx->plot.arena + p->shared);
    double *values = (void *)(ctx->plot.arena + data->values);

    if(!data->loaded){
        for(size_t i = 0; i < data->source.count; ++i){
            double v = w95_value_at(data->source, i);

            if(isfinite(v) && v >= 0){
                values[data->count++] = v;
                data->max = fmax(data->max, v);
                data->sum += v;
            }
        }

        ctx->plot.metrics.processed += data->source.count;
        data->loaded = true;
    }

    size_t count = data->count;
    long double sum = data->sum;

    if(fit){
        if(count){
            w95_plot_fit_point(ctx, w95_data_point(-0.5, 0));
            w95_plot_fit_point(ctx, w95_data_point((double)count - 0.5, p->cumulative && sum > 0 ? 1 : data->max));
        }

        return;
    }

    if(!data->sorted){
        for(size_t i = count / 2; i > 0; --i){
            w95_data_sift(values, i - 1, count);
        }

        for(size_t end = count; end > 1; --end){
            double temp = values[0];
            values[0] = values[end - 1];
            values[end - 1] = temp;
            w95_data_sift(values, 0, end - 1);
        }

        data->sorted = true;
    }

    long double prefix = 0;
    s_w95_point previous = {0};

    for(size_t i = 0; i < count; ++i){
        double x = (double)i;
        prefix += values[i];
        s_w95_point q = {x, p->cumulative && sum > 0 ? (double)(prefix / sum) : values[i]};

        if(p->cumulative){
            if(i){
                w95_data_stroke(ctx, s, previous, q);
            }

            w95_plot_marker(ctx, q, s->color, s->marker_size, s->marker ? s->marker : W95_MARKER_CIRCLE);
            previous = q;
        }else{
            w95_data_box(ctx, s, w95_data_point(x - 0.4, 0), w95_data_point(x + 0.4, q.y), false, s->fill);
        }

        if(w95_data_visible(ctx, q, p->cumulative ? q : w95_data_point(x, 0))){
            ++ctx->plot.metrics.visible;
            w95_plot_nearest(ctx, q);
        }
    }
}

/*========================================================================*/

bool w95_plot_pareto(s_w95 *ctx, s_w95_series bars, s_w95_series cumulative, s_w95_values values){
    if(!ctx || !ctx->plot.active || ctx->plot.replay){
        return false;
    }

    size_t used = ctx->plot.used;
    size_t shared = w95_data_slots(ctx, 1, sizeof(s_w95_pareto_data));
    size_t sorted = w95_data_slots(ctx, values.count, sizeof(double));

    if(shared == SIZE_MAX || sorted == SIZE_MAX){
        ctx->plot.used = used;
        return false;
    }

    s_w95_pareto_data *data = (void *)(ctx->plot.arena + shared);
    *data = (s_w95_pareto_data){.source = values, .values = sorted};
    s_w95_pareto_item p = {shared, false};

    if(!w95_plot_register(ctx, bars, w95_data_pareto, &p, sizeof(p))){
        ctx->plot.used = used;
        return false;
    }

    p.cumulative = true;

    if(!w95_plot_register(ctx, cumulative, w95_data_pareto, &p, sizeof(p))){
        --ctx->plot.count;
        ctx->plot.used = used;
        return false;
    }

    return true;
}

/*========================================================================*/

bool w95_sparkline(s_w95 *ctx, const char *label, s_w95_xy data, int width, int height, s_w95_color color){
    if(!w95_plot_begin(ctx, label, width, height, W95_PLOT_NO_INPUT | W95_PLOT_NO_LEGEND | W95_PLOT_NO_TITLE)){
        return false;
    }

    s_w95_axis axis = {.flags = W95_AXIS_NO_LABELS | W95_AXIS_NO_GRID | W95_AXIS_NO_TICKS};
    w95_plot_axis(ctx, false, 0, axis);
    w95_plot_axis(ctx, true, 0, axis);
    s_w95_series s = {.label = label, .color = color};
    bool ok = w95_plot_series(ctx, W95_LINE, s, data, (s_w95_plot_options){.flags = W95_DATA_LOD});
    w95_plot_end(ctx);

    return ok;
}

/*========================================================================*/

//<----- desktop opengl renderer; load the small subset of the api used by the backend.
#if defined(W95_OPENGL) || defined(W95_GLFW_OPENGL)
#include <limits.h>
#include <string.h>

#if defined(_WIN32)
#define W95_GL_CALL __stdcall
#else
#define W95_GL_CALL
#endif

enum{
    W95_GL_CLIP_ORIGIN = 0x935c,
    W95_GL_CLIP_DEPTH_MODE = 0x935d,
    W95_GL_LOWER_LEFT = 0x8ca1,
    W95_GL_TEXTURE0 = 0x84C0,
    W95_GL_TEXTURE_2D = 0x0DE1,
    W95_GL_ACTIVE_TEXTURE = 0x84E0,
    W95_GL_TEXTURE_BINDING_2D = 0x8069,
    W95_GL_TEXTURE_MIN_FILTER = 0x2801,
    W95_GL_TEXTURE_MAG_FILTER = 0x2800,
    W95_GL_TEXTURE_WRAP_S = 0x2802,
    W95_GL_TEXTURE_WRAP_T = 0x2803,
    W95_GL_TEXTURE_SWIZZLE_RGBA = 0x8E46,
    W95_GL_CLAMP_TO_EDGE = 0x812F,
    W95_GL_NEAREST = 0x2600,
    W95_GL_RGBA8 = 0x8058,
    W95_GL_RGBA = 0x1908,
    W95_GL_RED = 0x1903,
    W95_GL_R8 = 0x8229,
    W95_GL_ONE = 1,
    W95_GL_ZERO = 0,
    W95_GL_UNSIGNED_BYTE = 0x1401,
    W95_GL_UNSIGNED_INT = 0x1405,
    W95_GL_FLOAT = 0x1406,
    W95_GL_VERTEX_SHADER = 0x8B31,
    W95_GL_FRAGMENT_SHADER = 0x8B30,
    W95_GL_COMPILE_STATUS = 0x8B81,
    W95_GL_LINK_STATUS = 0x8B82,
    W95_GL_ARRAY_BUFFER = 0x8892,
    W95_GL_ELEMENT_ARRAY_BUFFER = 0x8893,
    W95_GL_ARRAY_BUFFER_BINDING = 0x8894,
    W95_GL_STREAM_DRAW = 0x88E0,
    W95_GL_PIXEL_UNPACK_BUFFER = 0x88EC,
    W95_GL_PIXEL_UNPACK_BUFFER_BINDING = 0x88EF,
    W95_GL_UNPACK_ALIGNMENT = 0x0CF5,
    W95_GL_UNPACK_ROW_LENGTH = 0x0CF2,
    W95_GL_UNPACK_SKIP_PIXELS = 0x0CF4,
    W95_GL_UNPACK_SKIP_ROWS = 0x0CF3,
    W95_GL_TEXTURE_WIDTH = 0x1000,
    W95_GL_MAX_TEXTURE_SIZE = 0x0D33,
    W95_GL_CURRENT_PROGRAM = 0x8B8D,
    W95_GL_VERTEX_ARRAY_BINDING = 0x85B5,
    W95_GL_SAMPLER_BINDING = 0x8919,
    W95_GL_VIEWPORT = 0x0BA2,
    W95_GL_SCISSOR_BOX = 0x0C10,
    W95_GL_BLEND_SRC_RGB = 0x80C9,
    W95_GL_BLEND_DST_RGB = 0x80C8,
    W95_GL_BLEND_SRC_ALPHA = 0x80CB,
    W95_GL_BLEND_DST_ALPHA = 0x80CA,
    W95_GL_BLEND_EQUATION_RGB = 0x8009,
    W95_GL_BLEND_EQUATION_ALPHA = 0x883D,
    W95_GL_FUNC_ADD = 0x8006,
    W95_GL_SRC_ALPHA = 0x0302,
    W95_GL_ONE_MINUS_SRC_ALPHA = 0x0303,
    W95_GL_POLYGON_MODE = 0x0B40,
    W95_GL_FRONT_AND_BACK = 0x0408,
    W95_GL_FRONT = 0x0404,
    W95_GL_BACK = 0x0405,
    W95_GL_FILL = 0x1B02,
    W95_GL_TRIANGLES = 0x0004,
    W95_GL_BLEND = 0x0BE2,
    W95_GL_DEPTH_TEST = 0x0B71,
    W95_GL_CULL_FACE = 0x0B44,
    W95_GL_STENCIL_TEST = 0x0B90,
    W95_GL_SCISSOR_TEST = 0x0C11,
    W95_GL_PRIMITIVE_RESTART = 0x8F9D,
    W95_GL_RASTERIZER_DISCARD = 0x8C89,
    W95_GL_FRAMEBUFFER_SRGB = 0x8DB9,
    W95_GL_COLOR_LOGIC_OP = 0x0BF2,
    W95_GL_SAMPLE_ALPHA_TO_COVERAGE = 0x809E,
    W95_GL_SAMPLE_COVERAGE = 0x80A0,
    W95_GL_SAMPLE_MASK = 0x8E51,
    W95_GL_COLOR_WRITEMASK = 0x0C23,
    W95_GL_CLIP_DISTANCE0 = 0x3000,
    W95_GL_MAX_CLIP_DISTANCES = 0x0D32,
    W95_GL_MAJOR_VERSION = 0x821B,
    W95_GL_MINOR_VERSION = 0x821C,
    W95_GL_NUM_EXTENSIONS = 0x821D,
    W95_GL_EXTENSIONS = 0x1F03,
};

#define W95_GL_FUNCTIONS(X) \
    X(void, GetIntegerv, (unsigned name, int *value)) \
    X(void, GetIntegeri_v, (unsigned name, unsigned index, int *value)) \
    X(void, GetBooleani_v, (unsigned name, unsigned index, unsigned char *value)) \
    X(const unsigned char *, GetStringi, (unsigned name, unsigned index)) \
    X(unsigned char, IsEnabled, (unsigned cap)) \
    X(unsigned char, IsEnabledi, (unsigned cap, unsigned index)) \
    X(void, Enable, (unsigned cap)) \
    X(void, Disable, (unsigned cap)) \
    X(void, Enablei, (unsigned cap, unsigned index)) \
    X(void, Disablei, (unsigned cap, unsigned index)) \
    X(void, ColorMaski, (unsigned index, unsigned char r, unsigned char g, unsigned char b, unsigned char a)) \
    X(void, ActiveTexture, (unsigned unit)) \
    X(void, BindSampler, (unsigned unit, unsigned sampler)) \
    X(void, GenTextures, (int count, unsigned *textures)) \
    X(void, DeleteTextures, (int count, const unsigned *textures)) \
    X(void, BindTexture, (unsigned target, unsigned texture)) \
    X(void, TexParameteri, (unsigned target, unsigned name, int value)) \
    X(void, TexParameteriv, (unsigned target, unsigned name, const int *values)) \
    X(void, TexImage2D, (unsigned target, int level, int internal, int width, int height, int border, unsigned format, unsigned type, const void *data)) \
    X(void, GetTexLevelParameteriv, (unsigned target, int level, unsigned name, int *value)) \
    X(void, PixelStorei, (unsigned name, int value)) \
    X(unsigned, CreateShader, (unsigned type)) \
    X(void, ShaderSource, (unsigned shader, int count, const char *const *source, const int *length)) \
    X(void, CompileShader, (unsigned shader)) \
    X(void, GetShaderiv, (unsigned shader, unsigned name, int *value)) \
    X(void, DeleteShader, (unsigned shader)) \
    X(unsigned, CreateProgram, (void)) \
    X(void, AttachShader, (unsigned program, unsigned shader)) \
    X(void, LinkProgram, (unsigned program)) \
    X(void, GetProgramiv, (unsigned program, unsigned name, int *value)) \
    X(void, DeleteProgram, (unsigned program)) \
    X(void, UseProgram, (unsigned program)) \
    X(int, GetUniformLocation, (unsigned program, const char *name)) \
    X(void, Uniform2f, (int location, float x, float y)) \
    X(void, GenVertexArrays, (int count, unsigned *ids)) \
    X(void, BindVertexArray, (unsigned id)) \
    X(void, DeleteVertexArrays, (int count, const unsigned *ids)) \
    X(void, GenBuffers, (int count, unsigned *ids)) \
    X(void, BindBuffer, (unsigned target, unsigned buffer)) \
    X(void, DeleteBuffers, (int count, const unsigned *buffers)) \
    X(void, BufferData, (unsigned target, ptrdiff_t size, const void *data, unsigned usage)) \
    X(void, EnableVertexAttribArray, (unsigned index)) \
    X(void, VertexAttribPointer, (unsigned index, int size, unsigned type, unsigned char normalized, int stride, const void *offset)) \
    X(void, Viewport, (int x, int y, int width, int height)) \
    X(void, Scissor, (int x, int y, int width, int height)) \
    X(void, BlendEquationSeparate, (unsigned rgb, unsigned alpha)) \
    X(void, BlendFuncSeparate, (unsigned src_rgb, unsigned dst_rgb, unsigned src_a, unsigned dst_a)) \
    X(void, PolygonMode, (unsigned face, unsigned mode)) \
    X(void, DrawElements, (unsigned mode, int count, unsigned type, const void *indices))

#define W95_GL_TYPE(result, name, args) typedef result (W95_GL_CALL *w95_gl_fn_##name) args;
W95_GL_FUNCTIONS(W95_GL_TYPE)
#undef W95_GL_TYPE

typedef void (W95_GL_CALL *w95_gl_blend_eq_i)(unsigned, unsigned, unsigned);

typedef void (W95_GL_CALL *w95_gl_blend_fn_i)(unsigned, unsigned, unsigned, unsigned, unsigned);

struct s_w95_gl{
#define W95_GL_FIELD(result, name, args) w95_gl_fn_##name name;
    W95_GL_FUNCTIONS(W95_GL_FIELD)
#undef W95_GL_FIELD
    w95_gl_blend_eq_i blend_eq_i;
    w95_gl_blend_fn_i blend_fn_i;
    void (W95_GL_CALL *viewport_i)(unsigned, float, float, float, float);
    void (W95_GL_CALL *scissor_i)(unsigned, int, int, int, int);
    void (W95_GL_CALL *get_float_i)(unsigned, unsigned, float *);
    void (W95_GL_CALL *clip_control)(unsigned, unsigned);
    s_w95 *ctx;
    unsigned program;
    unsigned vao;
    unsigned vertex_buffer;
    unsigned index_buffer;
    unsigned white;
    unsigned font;
    int projection;
    int clips;
};

/*========================================================================*/

static bool w95_gl_load_functions(s_w95_gl *gl, w95_gl_loader load){
#define W95_GL_LOAD(result, name, args) gl->name = (w95_gl_fn_##name)load("gl" #name); if(!gl->name){ return false; }
    W95_GL_FUNCTIONS(W95_GL_LOAD)
#undef W95_GL_LOAD
#undef W95_GL_FUNCTIONS

    int major = 0, minor = 0;
    gl->GetIntegerv(W95_GL_MAJOR_VERSION, &major);
    gl->GetIntegerv(W95_GL_MINOR_VERSION, &minor);

    if(major < 3 || (major == 3 && minor < 3)){
        return false;
    }

    bool indexed_blend = major >= 4;
    bool indexed_view = major > 4 || (major == 4 && minor >= 1);
    bool clip_origin = major > 4 || (major == 4 && minor >= 5);
    int count = 0;
    gl->GetIntegerv(W95_GL_NUM_EXTENSIONS, &count);

    for(int i = 0; i < count; ++i){
        const char *ext = (const char *)gl->GetStringi(W95_GL_EXTENSIONS, (unsigned)i);

        if(ext){
            indexed_blend |= strcmp(ext, "GL_ARB_draw_buffers_blend") == 0;
            indexed_view |= strcmp(ext, "GL_ARB_viewport_array") == 0;
            clip_origin |= strcmp(ext, "GL_ARB_clip_control") == 0;
        }
    }

    if(indexed_blend){
        gl->blend_eq_i = (w95_gl_blend_eq_i)load(major >= 4 ? "glBlendEquationSeparatei" : "glBlendEquationSeparateiARB");
        gl->blend_fn_i = (w95_gl_blend_fn_i)load(major >= 4 ? "glBlendFuncSeparatei" : "glBlendFuncSeparateiARB");

        if(!gl->blend_eq_i || !gl->blend_fn_i){
            return false;
        }
    }

    if(indexed_view){
        gl->viewport_i = (void (W95_GL_CALL *)(unsigned, float, float, float, float))load("glViewportIndexedf");
        gl->scissor_i = (void (W95_GL_CALL *)(unsigned, int, int, int, int))load("glScissorIndexed");
        gl->get_float_i = (void (W95_GL_CALL *)(unsigned, unsigned, float *))load("glGetFloati_v");

        if(!gl->viewport_i || !gl->scissor_i || !gl->get_float_i){
            return false;
        }
    }

    if(clip_origin){
        gl->clip_control = (void (W95_GL_CALL *)(unsigned, unsigned))load("glClipControl");

        if(!gl->clip_control){
            return false;
        }
    }

    gl->GetIntegerv(W95_GL_MAX_CLIP_DISTANCES, &gl->clips);

    return true;
}

/*========================================================================*/

static unsigned w95_gl_shader(s_w95_gl *gl, unsigned type, const char *source){
    int success = 0;
    unsigned id = gl->CreateShader(type);

    if(!id){
        return 0;
    }

    gl->ShaderSource(id, 1, &source, NULL);
    gl->CompileShader(id);
    gl->GetShaderiv(id, W95_GL_COMPILE_STATUS, &success);

    if(!success){
        gl->DeleteShader(id);
        return 0;
    }

    return id;
}

/*========================================================================*/

static unsigned w95_gl_program(s_w95_gl *gl){
    static const char vertex[] =
        "#version 330 core\n"
        "layout(location=0) in vec2 pos; layout(location=1) in vec2 uv; layout(location=2) in vec4 color;\n"
        "uniform vec2 scale; out vec2 texcoord; out vec4 ink;\n"
        "void main(){ gl_Position=vec4(pos*scale+vec2(-1,1),0,1); texcoord=uv; ink=color; }";
    static const char fragment[] =
        "#version 330 core\n"
        "in vec2 texcoord; in vec4 ink; uniform sampler2D img; layout(location=0) out vec4 pixel;\n"
        "void main(){ pixel=texture(img,texcoord)*ink; }";
    unsigned vs = w95_gl_shader(gl, W95_GL_VERTEX_SHADER, vertex);
    unsigned fs = w95_gl_shader(gl, W95_GL_FRAGMENT_SHADER, fragment);
    unsigned program = 0;

    if(vs && fs){
        program = gl->CreateProgram();

        if(program){
            int linked = 0;
            gl->AttachShader(program, vs);
            gl->AttachShader(program, fs);
            gl->LinkProgram(program);
            gl->GetProgramiv(program, W95_GL_LINK_STATUS, &linked);

            if(!linked){
                gl->DeleteProgram(program);
                program = 0;
            }
        }
    }

    if(vs){
        gl->DeleteShader(vs);
    }

    if(fs){
        gl->DeleteShader(fs);
    }

    return program;
}

/*========================================================================*/

static unsigned w95_gl_upload(s_w95_gl *gl, int width, int height, const uint8_t *pixels, bool alpha){
    static const unsigned unpack[] = {W95_GL_UNPACK_ALIGNMENT, W95_GL_UNPACK_ROW_LENGTH, W95_GL_UNPACK_SKIP_PIXELS, W95_GL_UNPACK_SKIP_ROWS};
    const int swizzle[] = {W95_GL_ONE, W95_GL_ONE, W95_GL_ONE, W95_GL_RED};
    int saved[4], binding, unpack_buffer, max_size, actual_width = 0;
    unsigned name = 0;

    if(!gl || !pixels || width <= 0 || height <= 0){
        return 0;
    }

    gl->GetIntegerv(W95_GL_MAX_TEXTURE_SIZE, &max_size);

    if(width > max_size || height > max_size){
        gl->ctx->error = "texture exceeds device limit";
        return 0;
    }

    gl->GenTextures(1, &name);

    if(!name){
        gl->ctx->error = "texture allocation failed";
        return 0;
    }

    gl->GetIntegerv(W95_GL_TEXTURE_BINDING_2D, &binding);
    gl->GetIntegerv(W95_GL_PIXEL_UNPACK_BUFFER_BINDING, &unpack_buffer);
    gl->BindBuffer(W95_GL_PIXEL_UNPACK_BUFFER, 0);

    for(size_t i = 0; i < sizeof(unpack) / sizeof(unpack[0]); ++i){
        gl->GetIntegerv(unpack[i], &saved[i]);
        gl->PixelStorei(unpack[i], i == 0 ? 1 : 0);
    }

    gl->BindTexture(W95_GL_TEXTURE_2D, name);
    gl->TexParameteri(W95_GL_TEXTURE_2D, W95_GL_TEXTURE_MIN_FILTER, W95_GL_NEAREST);
    gl->TexParameteri(W95_GL_TEXTURE_2D, W95_GL_TEXTURE_MAG_FILTER, W95_GL_NEAREST);
    gl->TexParameteri(W95_GL_TEXTURE_2D, W95_GL_TEXTURE_WRAP_S, W95_GL_CLAMP_TO_EDGE);
    gl->TexParameteri(W95_GL_TEXTURE_2D, W95_GL_TEXTURE_WRAP_T, W95_GL_CLAMP_TO_EDGE);

    if(alpha){
        gl->TexParameteriv(W95_GL_TEXTURE_2D, W95_GL_TEXTURE_SWIZZLE_RGBA, swizzle);
    }

    gl->TexImage2D(W95_GL_TEXTURE_2D, 0, alpha ? W95_GL_R8 : W95_GL_RGBA8, width, height, 0, alpha ? W95_GL_RED : W95_GL_RGBA, W95_GL_UNSIGNED_BYTE, pixels);
    gl->GetTexLevelParameteriv(W95_GL_TEXTURE_2D, 0, W95_GL_TEXTURE_WIDTH, &actual_width);
    gl->BindTexture(W95_GL_TEXTURE_2D, (unsigned)binding);
    gl->BindBuffer(W95_GL_PIXEL_UNPACK_BUFFER, (unsigned)unpack_buffer);

    for(size_t i = 0; i < sizeof(unpack) / sizeof(unpack[0]); ++i){
        gl->PixelStorei(unpack[i], saved[i]);
    }

    if(actual_width != width){
        gl->ctx->error = "texture upload failed";
        gl->DeleteTextures(1, &name);
        return 0;
    }

    return name;
}

/*========================================================================*/

s_w95_gl *w95_gl_create(s_w95 *ctx, w95_gl_loader load){
    if(!ctx || !load){
        return NULL;
    }

    s_w95_gl *gl = w95_allocate(ctx, sizeof(*gl));

    if(!gl){
        return NULL;
    }

    memset(gl, 0, sizeof(*gl));
    gl->ctx = ctx;

    if(!w95_gl_load_functions(gl, load)){
        ctx->error = "desktop OpenGL 3.3 is required";
        w95_release(ctx, gl, sizeof(*gl));
        return NULL;
    }

    gl->program = w95_gl_program(gl);
    gl->GenVertexArrays(1, &gl->vao);
    gl->GenBuffers(1, &gl->vertex_buffer);
    gl->GenBuffers(1, &gl->index_buffer);

    if(!gl->program || !gl->vao || !gl->vertex_buffer || !gl->index_buffer){
        ctx->error = "OpenGL program or buffer creation failed";
        w95_gl_destroy(gl);
        return NULL;
    }

    uint8_t *atlas = w95_allocate(ctx, W95_FONT_WIDTH * W95_FONT_HEIGHT);

    if(atlas){
        static const uint8_t white[] = {255, 255, 255, 255};
        w95_font_atlas(atlas);
        gl->font = w95_gl_upload(gl, W95_FONT_WIDTH, W95_FONT_HEIGHT, atlas, true);
        gl->white = w95_gl_upload(gl, 1, 1, white, false);
        w95_release(ctx, atlas, W95_FONT_WIDTH * W95_FONT_HEIGHT);
    }

    if(!gl->font || !gl->white){
        w95_gl_destroy(gl);
        return NULL;
    }

    int old_vao, old_buffer;
    gl->GetIntegerv(W95_GL_VERTEX_ARRAY_BINDING, &old_vao);
    gl->GetIntegerv(W95_GL_ARRAY_BUFFER_BINDING, &old_buffer);
    gl->BindVertexArray(gl->vao);
    gl->BindBuffer(W95_GL_ARRAY_BUFFER, gl->vertex_buffer);
    gl->BindBuffer(W95_GL_ELEMENT_ARRAY_BUFFER, gl->index_buffer);
    gl->VertexAttribPointer(0, 2, W95_GL_FLOAT, 0, sizeof(s_w95_vertex), (const void *)offsetof(s_w95_vertex, x));
    gl->VertexAttribPointer(1, 2, W95_GL_FLOAT, 0, sizeof(s_w95_vertex), (const void *)offsetof(s_w95_vertex, u));
    gl->VertexAttribPointer(2, 4, W95_GL_UNSIGNED_BYTE, 1, sizeof(s_w95_vertex), (const void *)offsetof(s_w95_vertex, r));
    gl->EnableVertexAttribArray(0);
    gl->EnableVertexAttribArray(1);
    gl->EnableVertexAttribArray(2);
    gl->BindVertexArray((unsigned)old_vao);
    gl->BindBuffer(W95_GL_ARRAY_BUFFER, (unsigned)old_buffer);
    gl->projection = gl->GetUniformLocation(gl->program, "scale");

    return gl;
}

/*========================================================================*/

void w95_gl_destroy(s_w95_gl *gl){
    if(!gl){
        return;
    }

    gl->DeleteTextures(1, &gl->font);
    gl->DeleteTextures(1, &gl->white);
    gl->DeleteVertexArrays(1, &gl->vao);
    gl->DeleteBuffers(1, &gl->vertex_buffer);
    gl->DeleteBuffers(1, &gl->index_buffer);
    gl->DeleteProgram(gl->program);
    w95_release(gl->ctx, gl, sizeof(*gl));
}

/*========================================================================*/

s_w95_texture w95_gl_texture(s_w95_gl *gl, int width, int height, const uint8_t *rgba){
    unsigned name = w95_gl_upload(gl, width, height, rgba, false);

#if UINTPTR_MAX <= UINT_MAX
    if(name > UINTPTR_MAX - 2u){
        gl->DeleteTextures(1, &name);
        return 0;
    }
#endif

    return name ? (s_w95_texture)name + 2u : 0;
}

/*========================================================================*/

void w95_gl_delete_texture(s_w95_gl *gl, s_w95_texture texture){
    if(!gl || texture < 2u || texture - 2u > UINT_MAX){
        return;
    }

    unsigned name = (unsigned)(texture - 2u);
    gl->DeleteTextures(1, &name);
}

static const unsigned w95_gl_caps[] = {
    W95_GL_DEPTH_TEST, W95_GL_CULL_FACE, W95_GL_STENCIL_TEST, W95_GL_PRIMITIVE_RESTART,
    W95_GL_RASTERIZER_DISCARD, W95_GL_FRAMEBUFFER_SRGB, W95_GL_COLOR_LOGIC_OP,
    W95_GL_SAMPLE_ALPHA_TO_COVERAGE, W95_GL_SAMPLE_COVERAGE, W95_GL_SAMPLE_MASK
};

typedef struct{
    int program;
    int vao;
    int buffer;
    int texture_unit;
    int texture;
    int sampler;
    int scissor[4];
    int polygon[2];
    int blend[6];
    int clip_origin;
    int depth_mode;
    float viewport[4];
    unsigned char colors[4];
    bool cap[sizeof(w95_gl_caps) / sizeof(w95_gl_caps[0])];
    bool blend_enabled;
    bool scissor_enabled;
    uint32_t clip_bits;
} s_w95_gl_state;

/*========================================================================*/

static void w95_gl_blend(s_w95_gl *gl, int eq_rgb, int eq_a, int src_rgb, int dst_rgb, int src_a, int dst_a){
    if(gl->blend_eq_i){
        gl->blend_eq_i(0, (unsigned)eq_rgb, (unsigned)eq_a);
        gl->blend_fn_i(0, (unsigned)src_rgb, (unsigned)dst_rgb, (unsigned)src_a, (unsigned)dst_a);
    }else{
        gl->BlendEquationSeparate((unsigned)eq_rgb, (unsigned)eq_a);
        gl->BlendFuncSeparate((unsigned)src_rgb, (unsigned)dst_rgb, (unsigned)src_a, (unsigned)dst_a);
    }
}

/*========================================================================*/

static void w95_gl_scissor(s_w95_gl *gl, int x, int y, int w, int h){
    if(gl->scissor_i){
        gl->scissor_i(0, x, y, w, h);
    }else{
        gl->Scissor(x, y, w, h);
    }
}

/*========================================================================*/

static void w95_gl_prepare(s_w95_gl *gl, s_w95_gl_state *saved, int viewport_y, int width, int height){
    static const unsigned blend_queries[] = {W95_GL_BLEND_EQUATION_RGB, W95_GL_BLEND_EQUATION_ALPHA, W95_GL_BLEND_SRC_RGB, W95_GL_BLEND_DST_RGB, W95_GL_BLEND_SRC_ALPHA, W95_GL_BLEND_DST_ALPHA};
    gl->GetIntegerv(W95_GL_CURRENT_PROGRAM, &saved->program);
    gl->GetIntegerv(W95_GL_VERTEX_ARRAY_BINDING, &saved->vao);
    gl->GetIntegerv(W95_GL_ARRAY_BUFFER_BINDING, &saved->buffer);
    gl->GetIntegerv(W95_GL_ACTIVE_TEXTURE, &saved->texture_unit);
    gl->ActiveTexture(W95_GL_TEXTURE0);
    gl->GetIntegerv(W95_GL_TEXTURE_BINDING_2D, &saved->texture);
    gl->GetIntegeri_v(W95_GL_SAMPLER_BINDING, 0, &saved->sampler);
    gl->BindSampler(0, 0);
    gl->GetIntegerv(W95_GL_POLYGON_MODE, saved->polygon);
    gl->PolygonMode(W95_GL_FRONT_AND_BACK, W95_GL_FILL);
    gl->GetIntegerv(W95_GL_SCISSOR_BOX, saved->scissor);
    saved->scissor_enabled = gl->IsEnabled(W95_GL_SCISSOR_TEST) != 0;

    if(gl->viewport_i){
        gl->get_float_i(W95_GL_VIEWPORT, 0, saved->viewport);
        gl->viewport_i(0, 0.0f, (float)viewport_y, (float)width, (float)height);
        gl->Enablei(W95_GL_SCISSOR_TEST, 0);
    }else{
        int viewport[4];
        gl->GetIntegerv(W95_GL_VIEWPORT, viewport);

        for(int i = 0; i < 4; ++i){
            saved->viewport[i] = (float)viewport[i];
        }

        gl->Viewport(0, viewport_y, width, height);
        gl->Enable(W95_GL_SCISSOR_TEST);
    }

    if(gl->clip_control){
        gl->GetIntegerv(W95_GL_CLIP_ORIGIN, &saved->clip_origin);
        gl->GetIntegerv(W95_GL_CLIP_DEPTH_MODE, &saved->depth_mode);

        if(saved->clip_origin != W95_GL_LOWER_LEFT){
            gl->clip_control(W95_GL_LOWER_LEFT, (unsigned)saved->depth_mode);
        }
    }

    for(size_t i = 0; i < sizeof(blend_queries) / sizeof(blend_queries[0]); ++i){
        gl->GetIntegerv(blend_queries[i], &saved->blend[i]);
    }

    saved->blend_enabled = gl->IsEnabledi(W95_GL_BLEND, 0) != 0;
    gl->Enablei(W95_GL_BLEND, 0);
    w95_gl_blend(gl, W95_GL_FUNC_ADD, W95_GL_FUNC_ADD, W95_GL_SRC_ALPHA, W95_GL_ONE_MINUS_SRC_ALPHA, W95_GL_ONE, W95_GL_ONE_MINUS_SRC_ALPHA);
    gl->GetBooleani_v(W95_GL_COLOR_WRITEMASK, 0, saved->colors);
    gl->ColorMaski(0, 1, 1, 1, 1);

    for(size_t i = 0; i < sizeof(w95_gl_caps) / sizeof(w95_gl_caps[0]); ++i){
        saved->cap[i] = gl->IsEnabled(w95_gl_caps[i]) != 0;

        if(saved->cap[i]){
            gl->Disable(w95_gl_caps[i]);
        }
    }

    for(int i = 0; i < gl->clips && i < 32; ++i){
        unsigned cap = W95_GL_CLIP_DISTANCE0 + (unsigned)i;

        if(gl->IsEnabled(cap)){
            saved->clip_bits |= (uint32_t)1u << i;
            gl->Disable(cap);
        }
    }
}

/*========================================================================*/

static void w95_gl_restore(s_w95_gl *gl, const s_w95_gl_state *saved){
    gl->UseProgram((unsigned)saved->program);
    gl->BindVertexArray((unsigned)saved->vao);
    gl->BindBuffer(W95_GL_ARRAY_BUFFER, (unsigned)saved->buffer);
    gl->BindTexture(W95_GL_TEXTURE_2D, (unsigned)saved->texture);
    gl->BindSampler(0, (unsigned)saved->sampler);
    gl->ActiveTexture((unsigned)saved->texture_unit);
    w95_gl_scissor(gl, saved->scissor[0], saved->scissor[1], saved->scissor[2], saved->scissor[3]);

    if(gl->viewport_i){
        gl->viewport_i(0, saved->viewport[0], saved->viewport[1], saved->viewport[2], saved->viewport[3]);

        if(!saved->scissor_enabled){
            gl->Disablei(W95_GL_SCISSOR_TEST, 0);
        }
    }else{
        gl->Viewport((int)saved->viewport[0], (int)saved->viewport[1], (int)saved->viewport[2], (int)saved->viewport[3]);

        if(!saved->scissor_enabled){
            gl->Disable(W95_GL_SCISSOR_TEST);
        }
    }

    if(gl->clip_control && saved->clip_origin != W95_GL_LOWER_LEFT){
        gl->clip_control((unsigned)saved->clip_origin, (unsigned)saved->depth_mode);
    }

    w95_gl_blend(gl, saved->blend[0], saved->blend[1], saved->blend[2], saved->blend[3], saved->blend[4], saved->blend[5]);

    if(!saved->blend_enabled){
        gl->Disablei(W95_GL_BLEND, 0);
    }

    gl->ColorMaski(0, saved->colors[0], saved->colors[1], saved->colors[2], saved->colors[3]);

    if(saved->polygon[0] == saved->polygon[1]){
        gl->PolygonMode(W95_GL_FRONT_AND_BACK, (unsigned)saved->polygon[0]);
    }else{
        gl->PolygonMode(W95_GL_FRONT, (unsigned)saved->polygon[0]);
        gl->PolygonMode(W95_GL_BACK, (unsigned)saved->polygon[1]);
    }

    for(size_t i = 0; i < sizeof(w95_gl_caps) / sizeof(w95_gl_caps[0]); ++i){
        if(saved->cap[i]){
            gl->Enable(w95_gl_caps[i]);
        }
    }

    for(int i = 0; i < gl->clips && i < 32; ++i){
        if(saved->clip_bits & ((uint32_t)1u << i)){
            gl->Enable(W95_GL_CLIP_DISTANCE0 + (unsigned)i);
        }
    }
}

/*========================================================================*/

static void w95_gl_render_view(s_w95_gl *gl, s_w95_draw_data draw, int width, int height, int framebuffer_height){
    if(!gl || draw.width <= 0 || draw.height <= 0 || width <= 0 || height <= 0 || !draw.command_count){
        return;
    }
    if(draw.vertex_count > PTRDIFF_MAX / sizeof(s_w95_vertex) || draw.index_count > PTRDIFF_MAX / sizeof(uint32_t)){
        gl->ctx->error = "draw data exceeds OpenGL buffer size";
        return;
    }

    s_w95_gl_state saved = {0};
    s_w95_rect last_clip = {0, 0, -1, -1};
    unsigned last_texture = 0;
    w95_gl_prepare(gl, &saved, framebuffer_height - height, width, height);
    gl->UseProgram(gl->program);
    gl->Uniform2f(gl->projection, 2.0f / (float)draw.width, -2.0f / (float)draw.height);
    gl->BindVertexArray(gl->vao);
    gl->BindBuffer(W95_GL_ARRAY_BUFFER, gl->vertex_buffer);
    gl->BufferData(W95_GL_ARRAY_BUFFER, (ptrdiff_t)(draw.vertex_count * sizeof(s_w95_vertex)), draw.vertices, W95_GL_STREAM_DRAW);
    gl->BufferData(W95_GL_ELEMENT_ARRAY_BUFFER, (ptrdiff_t)(draw.index_count * sizeof(uint32_t)), draw.indices, W95_GL_STREAM_DRAW);

    for(size_t i = 0; i < draw.command_count; ++i){
        const s_w95_command *cmd = &draw.commands[i];
        s_w95_rect clip = w95_intersection(cmd->clip, (s_w95_rect){0, 0, draw.width, draw.height});

        if(clip.w <= 0 || clip.h <= 0 || !cmd->count || cmd->count > INT_MAX || cmd->first > draw.index_count || cmd->count > draw.index_count - cmd->first){
            continue;
        }

        if(clip.x != last_clip.x || clip.y != last_clip.y || clip.w != last_clip.w || clip.h != last_clip.h){
            int left = (int)((int64_t)clip.x * width / draw.width);
            int right = (int)(((int64_t)clip.x + clip.w) * width / draw.width);
            int top = (int)((int64_t)clip.y * height / draw.height);
            int bottom = (int)(((int64_t)clip.y + clip.h) * height / draw.height);
            w95_gl_scissor(gl, left, framebuffer_height - bottom, right - left, bottom - top);
            last_clip = clip;
        }

        unsigned texture = cmd->texture == W95_WHITE_TEXTURE ? gl->white : gl->font;

        if(cmd->texture > W95_FONT_TEXTURE){
            texture = (unsigned)(cmd->texture - 2u);
        }

        if(texture != last_texture){
            gl->BindTexture(W95_GL_TEXTURE_2D, texture);
            last_texture = texture;
        }

        gl->DrawElements(W95_GL_TRIANGLES, (int)cmd->count, W95_GL_UNSIGNED_INT, (const void *)(uintptr_t)(cmd->first * sizeof(uint32_t)));
    }

    w95_gl_restore(gl, &saved);
}

/*========================================================================*/

void w95_gl_render(s_w95_gl *gl, s_w95_draw_data draw, int framebuffer_width, int framebuffer_height){
    w95_gl_render_view(gl, draw, framebuffer_width, framebuffer_height, framebuffer_height);
}
#undef W95_GL_CALL
#endif

/*========================================================================*/

//<----- glfw event adapter

#if defined(W95_GLFW) || defined(W95_GLFW_OPENGL)
struct s_w95_glfw{
    s_w95_glfw *next;
    GLFWwindow *window;
    s_w95 *ctx;
    s_w95_platform previous_platform;
    s_w95_input pending;
    GLFWkeyfun old_key;
    GLFWcharfun old_char;
    GLFWmousebuttonfun old_button;
    GLFWscrollfun old_scroll;
    GLFWcursor *cursors[W95_CURSOR_COUNT];
    double wheel_x;
    double wheel_y;
    int cursor;
    int mods;
    int scale;
    size_t text_size;
#ifdef W95_GLFW_OPENGL
    s_w95_gl *renderer;
#endif
};

//<----- glfw callbacks provide only a window. the main-thread registry preserves the application's window user pointer.
static s_w95_glfw *GLOB_W95_GLFW_WINDOWS;

/*========================================================================*/

static s_w95_glfw *w95_glfw_find(GLFWwindow *window){
    for(s_w95_glfw *b = GLOB_W95_GLFW_WINDOWS; b; b = b->next){
        if(b->window == window){
            return b;
        }
    }

    return NULL;
}

/*========================================================================*/

static int w95_glfw_key_code(int key){
    if(key >= GLFW_KEY_A && key <= GLFW_KEY_Z){
        return W95_KEY_A + key - GLFW_KEY_A;
    }

    switch(key){
        case GLFW_KEY_TAB: return W95_KEY_TAB;
        case GLFW_KEY_ENTER:
        case GLFW_KEY_KP_ENTER: return W95_KEY_ENTER;
        case GLFW_KEY_SPACE: return W95_KEY_SPACE;
        case GLFW_KEY_ESCAPE: return W95_KEY_ESCAPE;
        case GLFW_KEY_LEFT: return W95_KEY_LEFT;
        case GLFW_KEY_RIGHT: return W95_KEY_RIGHT;
        case GLFW_KEY_UP: return W95_KEY_UP;
        case GLFW_KEY_DOWN: return W95_KEY_DOWN;
        case GLFW_KEY_HOME: return W95_KEY_HOME;
        case GLFW_KEY_END: return W95_KEY_END;
        case GLFW_KEY_PAGE_UP: return W95_KEY_PAGE_UP;
        case GLFW_KEY_PAGE_DOWN: return W95_KEY_PAGE_DOWN;
        case GLFW_KEY_BACKSPACE: return W95_KEY_BACKSPACE;
        case GLFW_KEY_DELETE: return W95_KEY_DELETE;
        case GLFW_KEY_LEFT_ALT:
        case GLFW_KEY_RIGHT_ALT: return W95_KEY_ALT;
        default: return -1;
    }
}

/*========================================================================*/

static void w95_glfw_key_event(GLFWwindow *window, int key, int scancode, int action, int mods){
    s_w95_glfw *b = w95_glfw_find(window);

    if(!b){
        return;
    }

    int code = w95_glfw_key_code(key);

    if(code >= 0){
        b->pending.key_down[code] = action != GLFW_RELEASE;

        if(action != GLFW_RELEASE){
            b->pending.key[code] = true;
            b->mods |= mods;
        }
    }

    if(b->old_key){
        b->old_key(window, key, scancode, action, mods);
    }
}

/*========================================================================*/

static void w95_glfw_char_event(GLFWwindow *window, unsigned cp){
    s_w95_glfw *b = w95_glfw_find(window);

    if(!b){
        return;
    }

    if(cp >= 32u && cp <= 0x10ffffu && !(cp >= 0xd800u && cp <= 0xdfffu)){
        int n = cp < 0x80u ? 1 : cp < 0x800u ? 2 : cp < 0x10000u ? 3 : 4;

        if(b->text_size + (size_t)n < sizeof(b->pending.text)){
            static const unsigned prefix[] = {0, 0, 0xc0u, 0xe0u, 0xf0u};
            char *dest = b->pending.text + b->text_size;
            unsigned value = cp;

            for(int i = n - 1; i > 0; --i){
                dest[i] = (char)(0x80u | (value & 0x3fu));
                value >>= 6;
            }

            dest[0] = (char)(prefix[n] | value);
            b->text_size += (size_t)n;
            b->pending.text[b->text_size] = '\0';
        }
    }

    if(b->old_char){
        b->old_char(window, cp);
    }
}

/*========================================================================*/

static void w95_glfw_button_event(GLFWwindow *window, int button, int action, int mods){
    s_w95_glfw *b = w95_glfw_find(window);

    if(!b){
        return;
    }

    int code = button == GLFW_MOUSE_BUTTON_LEFT ? W95_MOUSE_LEFT : button == GLFW_MOUSE_BUTTON_RIGHT ? W95_MOUSE_RIGHT : button == GLFW_MOUSE_BUTTON_MIDDLE ? W95_MOUSE_MIDDLE : -1;

    if(code >= 0){
        b->pending.down[code] = action != GLFW_RELEASE;

        if(action == GLFW_PRESS){
            b->pending.pressed[code] = true;
            b->mods |= mods;
        }else if(action == GLFW_RELEASE){
            b->pending.released[code] = true;
        }
    }

    if(b->old_button){
        b->old_button(window, button, action, mods);
    }
}

/*========================================================================*/

static void w95_glfw_scroll_event(GLFWwindow *window, double dx, double dy){
    s_w95_glfw *b = w95_glfw_find(window);

    if(!b){
        return;
    }

    b->wheel_x += dx;
    b->wheel_y += dy;

    if(b->old_scroll){
        b->old_scroll(window, dx, dy);
    }
}

/*========================================================================*/

static const char *w95_glfw_clipboard_get(void *user){
    return glfwGetClipboardString((GLFWwindow *)user);
}

/*========================================================================*/

static void w95_glfw_clipboard_set(void *user, const char *text){
    glfwSetClipboardString((GLFWwindow *)user, text);
}

/*========================================================================*/

static GLFWcursor *w95_glfw_diagonal(bool mirror){
    static const char *const pattern[] = {
        "######       ", "#....#       ", "#...#        ", "#...#        ", "#.##.#       ",
        "##  #.#      ", "     #.#     ", "      #.#  ##", "       #.##.#", "        #...#",
        "        #...#", "       #....#", "       ######"
    };
    uint8_t rgba[13 * 13 * 4] = {0};
    GLFWimage image = {13, 13, rgba};

    for(int y = 0; y < 13; ++y){
        for(int x = 0; x < 13; ++x){
            char pixel = pattern[y][mirror ? 12 - x : x];
            uint8_t *p = rgba + (y * 13 + x) * 4;

            if(pixel != ' '){
                p[0] = p[1] = p[2] = pixel == '.' ? 255u : 0u;
                p[3] = 255u;
            }
        }
    }

    return glfwCreateCursor(&image, 6, 6);
}

/*========================================================================*/

s_w95_glfw *w95_glfw_attach(GLFWwindow *window, s_w95 *ctx){
    if(!window || !ctx){
        return NULL;
    }

    for(s_w95_glfw *other = GLOB_W95_GLFW_WINDOWS; other; other = other->next){
        if(other->window == window || other->ctx == ctx){
            ctx->error = "GLFW window or GUI context is already attached";
            return NULL;
        }
    }

    s_w95_glfw *b = w95_allocate(ctx, sizeof(*b));

    if(!b){
        return NULL;
    }

    memset(b, 0, sizeof(*b));
    b->window = window;
    b->ctx = ctx;
    b->previous_platform = ctx->platform;
    b->cursor = -1;
    b->scale = 1;
    b->cursors[W95_CURSOR_ARROW] = glfwCreateStandardCursor(GLFW_ARROW_CURSOR);
    b->cursors[W95_CURSOR_TEXT] = glfwCreateStandardCursor(GLFW_IBEAM_CURSOR);
    b->cursors[W95_CURSOR_HAND] = glfwCreateStandardCursor(GLFW_HAND_CURSOR);
    b->cursors[W95_CURSOR_SIZE_X] = glfwCreateStandardCursor(GLFW_HRESIZE_CURSOR);
    b->cursors[W95_CURSOR_SIZE_Y] = glfwCreateStandardCursor(GLFW_VRESIZE_CURSOR);
    b->cursors[W95_CURSOR_SIZE_NWSE] = w95_glfw_diagonal(false);
    b->cursors[W95_CURSOR_SIZE_NESW] = w95_glfw_diagonal(true);
    b->next = GLOB_W95_GLFW_WINDOWS;
    GLOB_W95_GLFW_WINDOWS = b;
    b->old_key = glfwSetKeyCallback(window, w95_glfw_key_event);
    b->old_char = glfwSetCharCallback(window, w95_glfw_char_event);
    b->old_button = glfwSetMouseButtonCallback(window, w95_glfw_button_event);
    b->old_scroll = glfwSetScrollCallback(window, w95_glfw_scroll_event);
    w95_set_platform(ctx, (s_w95_platform){window, w95_glfw_clipboard_get, w95_glfw_clipboard_set});

    return b;
}

/*========================================================================*/

void w95_glfw_detach(s_w95_glfw *b){
    if(!b){
        return;
    }

    s_w95_glfw **link = &GLOB_W95_GLFW_WINDOWS;

    while(*link && *link != b){
        link = &(*link)->next;
    }

    if(*link){
        *link = b->next;
    }

    GLFWkeyfun key = glfwSetKeyCallback(b->window, b->old_key);
    GLFWcharfun chr = glfwSetCharCallback(b->window, b->old_char);
    GLFWmousebuttonfun btn = glfwSetMouseButtonCallback(b->window, b->old_button);
    GLFWscrollfun scroll = glfwSetScrollCallback(b->window, b->old_scroll);

    if(key != w95_glfw_key_event){
        glfwSetKeyCallback(b->window, key);
    }

    if(chr != w95_glfw_char_event){
        glfwSetCharCallback(b->window, chr);
    }

    if(btn != w95_glfw_button_event){
        glfwSetMouseButtonCallback(b->window, btn);
    }

    if(scroll != w95_glfw_scroll_event){
        glfwSetScrollCallback(b->window, scroll);
    }

    if(b->ctx->platform.user == b->window && b->ctx->platform.get_clipboard == w95_glfw_clipboard_get){
        w95_set_platform(b->ctx, b->previous_platform);
    }

    for(int i = 0; i < W95_CURSOR_COUNT; ++i){
        glfwDestroyCursor(b->cursors[i]);
    }

#ifdef W95_GLFW_OPENGL
    w95_gl_destroy(b->renderer);
#endif
    w95_release(b->ctx, b, sizeof(*b));
}

/*========================================================================*/

void w95_glfw_cursor(s_w95_glfw *b){
    if(!b){
        return;
    }

    int cursor = (int)w95_cursor(b->ctx);

    if(cursor >= 0 && cursor < W95_CURSOR_COUNT && cursor != b->cursor){
        glfwSetCursor(b->window, b->cursors[cursor]);
        b->cursor = cursor;
    }
}

/*========================================================================*/

void w95_glfw_begin(s_w95_glfw *b, int scale){
    if(!b){
        return;
    }

    int ww, wh, fw, fh;
    double mx, my;
    glfwGetWindowSize(b->window, &ww, &wh);
    glfwGetFramebufferSize(b->window, &fw, &fh);
    glfwGetCursorPos(b->window, &mx, &my);
    b->scale = scale > 0 ? scale : 1;
    s_w95_input *in = &b->pending;
    int width = fw / b->scale + (fw % b->scale != 0);
    int height = fh / b->scale + (fh % b->scale != 0);
    in->mx = ww > 0 ? (int)floor(mx * ((double)fw / ww) / b->scale) : -1;
    in->my = wh > 0 ? (int)floor(my * ((double)fh / wh) / b->scale) : -1;
    in->time = glfwGetTime();
    in->wheel_x = (int)b->wheel_x;
    in->wheel_y = (int)b->wheel_y;
    b->wheel_x -= in->wheel_x;
    b->wheel_y -= in->wheel_y;
    in->shift = (b->mods & GLFW_MOD_SHIFT) || glfwGetKey(b->window, GLFW_KEY_LEFT_SHIFT) || glfwGetKey(b->window, GLFW_KEY_RIGHT_SHIFT);
    in->ctrl = (b->mods & GLFW_MOD_CONTROL) || glfwGetKey(b->window, GLFW_KEY_LEFT_CONTROL) || glfwGetKey(b->window, GLFW_KEY_RIGHT_CONTROL);
    in->alt = (b->mods & GLFW_MOD_ALT) || glfwGetKey(b->window, GLFW_KEY_LEFT_ALT) || glfwGetKey(b->window, GLFW_KEY_RIGHT_ALT);

    if(!glfwGetWindowAttrib(b->window, GLFW_FOCUSED)){
        for(int i = 0; i < W95_MOUSE_COUNT; ++i){
            in->released[i] |= in->down[i];
            in->down[i] = false;
            in->pressed[i] = false;
        }

        memset(in->key, 0, sizeof(in->key));
        memset(in->key_down, 0, sizeof(in->key_down));
        in->alt = in->ctrl = in->shift = false;
        in->mx = in->my = -1;
        in->wheel_x = in->wheel_y = 0;
        in->text[0] = '\0';
    }

    w95_glfw_cursor(b);
    w95_begin_frame(b->ctx, width, height, in);
    b->mods = 0;
    b->text_size = 0;
    in->text[0] = '\0';
    memset(in->key, 0, sizeof(in->key));
    memset(in->pressed, 0, sizeof(in->pressed));
    memset(in->released, 0, sizeof(in->released));
}
#endif

#ifdef W95_GLFW_OPENGL

/*========================================================================*/

s_w95_glfw *w95_glfw_create(GLFWwindow *window, s_w95 *ctx){
    if(!ctx || !window){
        return NULL;
    }
    if(glfwGetCurrentContext() != window){
        ctx->error = "make the window's OpenGL context current before attaching";
        return NULL;
    }

    s_w95_glfw *b = w95_glfw_attach(window, ctx);

    if(b){
        b->renderer = w95_gl_create(ctx, glfwGetProcAddress);

        if(!b->renderer){
            w95_glfw_detach(b);
            return NULL;
        }
    }

    return b;
}

/*========================================================================*/

void w95_glfw_destroy(s_w95_glfw *b){
    w95_glfw_detach(b);
}

/*========================================================================*/

void w95_glfw_render(s_w95_glfw *b){
    if(!b || !b->renderer){
        return;
    }

    int fw, fh;
    glfwGetFramebufferSize(b->window, &fw, &fh);

    if(fw > 0 && fh > 0){
        s_w95_draw_data draw = w95_draw_data(b->ctx);
        int width = w95_coord((int64_t)draw.width * b->scale);
        int height = w95_coord((int64_t)draw.height * b->scale);
        w95_gl_render_view(b->renderer, draw, width, height, fh);
    }

    w95_glfw_cursor(b);
}

/*========================================================================*/

s_w95_texture w95_glfw_texture(s_w95_glfw *b, int width, int height, const uint8_t *rgba){
    return b ? w95_gl_texture(b->renderer, width, height, rgba) : 0;
}

/*========================================================================*/

void w95_glfw_delete_texture(s_w95_glfw *b, s_w95_texture texture){
    if(b){
        w95_gl_delete_texture(b->renderer, texture);
    }
}
#endif

#endif
