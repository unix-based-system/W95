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

#define W95_COLOR_GREEN 0x21ce48ffu
#define W95_COLOR_BLUE 0x307bffffu
#define W95_COLOR_RED 0xe43935ffu
#define W95_COLOR_ORANGE 0xff8c20ffu
#define W95_COLOR_YELLOW 0xffda28ffu
#define W95_COLOR_INDIGO 0x5538b5ffu
#define W95_COLOR_VIOLET 0xb852ebffu

#define W95_WHITE_TEXTURE ((s_w95_texture)0)
#define W95_FONT_TEXTURE ((s_w95_texture)1)
#define W95_FONT_WIDTH 256
#define W95_FONT_HEIGHT 512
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
    W95_KEY_F2,
    W95_KEY_0,
    W95_KEY_1,
    W95_KEY_2,
    W95_KEY_3,
    W95_KEY_4,
    W95_KEY_5,
    W95_KEY_6,
    W95_KEY_7,
    W95_KEY_8,
    W95_KEY_9,
    W95_KEY_F1,
    W95_KEY_F3,
    W95_KEY_F4,
    W95_KEY_F5,
    W95_KEY_F6,
    W95_KEY_F7,
    W95_KEY_F8,
    W95_KEY_F9,
    W95_KEY_F10,
    W95_KEY_F11,
    W95_KEY_F12,
    W95_KEY_INSERT,
    W95_KEY_MINUS,
    W95_KEY_EQUAL,
    W95_KEY_LEFT_BRACKET,
    W95_KEY_RIGHT_BRACKET,
    W95_KEY_SEMICOLON,
    W95_KEY_APOSTROPHE,
    W95_KEY_COMMA,
    W95_KEY_PERIOD,
    W95_KEY_SLASH,
    W95_KEY_BACKSLASH,
    W95_KEY_GRAVE_ACCENT,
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
    s_w95_color title_end;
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

typedef enum{
    W95_PROMPT_TEXT,
    W95_PROMPT_INTEGER,
    W95_PROMPT_FLOAT,
    W95_PROMPT_ITEM
} e_w95_prompt;

typedef struct{
    e_w95_prompt kind;
    const char *message;
    char *text;
    size_t capacity;
    int integer;
    float real;
    const char *const *items;
    int count;
    int selected;
} s_w95_prompt;

typedef struct{
    char *query;
    size_t query_capacity;
    char *replacement;
    size_t replacement_capacity;
    bool case_sensitive;
    bool whole_word;
} s_w95_find;

typedef enum{
    W95_FIND_NONE,
    W95_FIND_NEXT,
    W95_FIND_REPLACE,
    W95_FIND_ALL,
    W95_FIND_CLOSED
} e_w95_find_action;

e_w95_dialog_result w95_input_dialog(s_w95 *ctx, const char *title, bool *open, bool modal, s_w95_prompt *draft);
e_w95_dialog_result w95_progress_dialog(s_w95 *ctx, const char *title, bool *open, bool modal, const char *message, float fraction, bool cancellable);
e_w95_find_action w95_find_dialog(s_w95 *ctx, const char *title, bool *open, bool modal, s_w95_find *draft);
e_w95_dialog_result w95_directory_dialog(s_w95 *ctx, const char *title, bool *open, bool modal, int *directory, w95_files_fn files, void *user);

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
typedef struct{
    int ticks;
    bool show_value;
} s_w95_dial_options;

bool w95_dial_int(s_w95 *ctx, const char *label, int *value, int minimum, int maximum, int step, s_w95_dial_options options);
bool w95_dial_float(s_w95 *ctx, const char *label, float *value, float minimum, float maximum, float step, s_w95_dial_options options);

typedef struct{
    e_w95_key key;
    bool assigned;
    bool ctrl;
    bool alt;
    bool shift;
} s_w95_shortcut;

typedef bool (*w95_shortcut_conflict_fn)(s_w95_shortcut proposed, void *user);

bool w95_shortcut_editor(s_w95 *ctx, const char *label, s_w95_shortcut *shortcut, w95_shortcut_conflict_fn conflict, void *user);
size_t w95_shortcut_format(s_w95_shortcut shortcut, char *buffer, size_t capacity);

typedef struct{
    const char *label;
    s_w95_image image;
    int height;
    bool expanded;
} s_w95_section;

typedef void (*w95_section_fn)(s_w95 *ctx, int section, void *user);

bool w95_toolbox(s_w95 *ctx, const char *label, s_w95_section *sections, int count, bool accordion, w95_section_fn content, void *user);

typedef void (*w95_link_fn)(void *user);

bool w95_hyperlink(s_w95 *ctx, const char *label, bool *visited, w95_link_fn activate, void *user);
void w95_activity(s_w95 *ctx, int width, int height, double steps_per_second);

bool w95_slider(s_w95 *ctx, const char *label, float *value, float minimum, float maximum);
//<----- tab between the lower and upper thumbs. each stops at the other thumb or the range limit.
bool w95_range_slider(s_w95 *ctx, const char *label, float *low, float *high, float minimum, float maximum);
//<----- level, thresholds and optional peak are fractions. vertical meters fill from the bottom.
void w95_level_meter(s_w95 *ctx, float level, float warning, float critical, const float *peak, bool vertical);
typedef struct s_w95_code s_w95_code;

typedef enum{
    W95_CODE_PLAIN,
    W95_CODE_KEYWORD,
    W95_CODE_NUMBER,
    W95_CODE_STRING,
    W95_CODE_COMMENT,
    W95_CODE_DIRECTIVE
} e_w95_code_token;

//<----- return the byte length of the next token. state crosses physical line boundaries.
typedef size_t (*w95_code_lexer_fn)(const char *text, size_t bytes, unsigned *state, e_w95_code_token *token, void *user);

enum{
    W95_CODE_LINES = 1u << 0,
    W95_CODE_FOLDING = 1u << 1,
    W95_CODE_INDENT = 1u << 2,
    W95_CODE_SPACES = 1u << 3,
    W95_CODE_BRACKETS = 1u << 4,
    W95_CODE_CURRENT_LINE = 1u << 5,
    W95_CODE_POSITION = 1u << 6,
    W95_CODE_WRAP = 1u << 7,
    W95_CODE_WHITESPACE = 1u << 8,
    W95_CODE_READ_ONLY = 1u << 9,
    W95_CODE_DEFAULT = (1u << 7) - 1u
};

enum{
    W95_CODE_BOOKMARK = 1u,
    W95_CODE_ERROR = 2u
};

typedef struct{
    unsigned flags;
    int tab_width;
    w95_code_lexer_fn lexer;
    void *user;
} s_w95_code_options;

//<----- documents own their text, line index, selection and undo history. offsets are UTF-8 bytes.
s_w95_code *w95_code_create(const char *text, const s_w95_allocator *allocator);
void w95_code_destroy(s_w95_code *code);
const char *w95_code_text(const s_w95_code *code);
int w95_code_lines(const s_w95_code *code);
bool w95_code_select(s_w95_code *code, size_t anchor, size_t caret);
void w95_code_selection(const s_w95_code *code, size_t *anchor, size_t *caret);
bool w95_code_replace(s_w95_code *code, const char *text);
bool w95_code_undo(s_w95_code *code);
bool w95_code_redo(s_w95_code *code);
bool w95_code_find(s_w95_code *code, const char *needle, bool case_sensitive, bool whole_word);
int w95_code_replace_all(s_w95_code *code, const char *needle, const char *replacement, bool case_sensitive, bool whole_word);
void w95_code_open_find(s_w95_code *code, bool replace);
bool w95_code_find_dialog(s_w95 *ctx, const char *title, s_w95_code *code, bool read_only);
bool w95_code_mark(s_w95_code *code, int line, unsigned markers, s_w95_color color);
unsigned w95_code_markers(const s_w95_code *code, int line, s_w95_color *color);
bool w95_code_fold(s_w95_code *code, int first_line, int last_line, bool collapsed);
size_t w95_code_c_token(const char *text, size_t bytes, unsigned *state, e_w95_code_token *token, void *user);
bool w95_code_editor(s_w95 *ctx, const char *label, s_w95_code *code, const s_w95_code_options *options, int height);

bool w95_edit(s_w95 *ctx, const char *label, char *buffer, size_t capacity, bool multiline);
bool w95_password(s_w95 *ctx, const char *label, char *buffer, size_t capacity);
bool w95_input_int(s_w95 *ctx, const char *label, int *value);
bool w95_input_float(s_w95 *ctx, const char *label, float *value);
//<----- editable numbers with inclusive bounds, a positive step and up/down arrows.
bool w95_stepper_int(s_w95 *ctx, const char *label, int *value, int minimum, int maximum, int step);
bool w95_stepper_float(s_w95 *ctx, const char *label, float *value, float minimum, float maximum, float step);
//<----- edit packed RGBA through a popup. rgb-only edits preserve the alpha byte.
bool w95_color_picker(s_w95 *ctx, const char *label, s_w95_color *color, bool edit_alpha);
typedef enum{
    W95_MATCH_SUBSTRING,
    W95_MATCH_PREFIX,
    W95_MATCH_EXACT
} e_w95_match;

typedef bool (*w95_match_fn)(const char *item, const char *query, size_t *offset, size_t *length, void *user);

typedef struct{
    e_w95_match mode;
    bool case_sensitive;
    bool highlight;
    bool complete;
    bool clear_button;
    uint64_t revision;
    int visible;
    const char *placeholder;
    const char *no_results;
    const int *order;
    const s_w95_image *images;
    w95_match_fn match;
    void *user;
} s_w95_completion;

bool w95_match_text(const char *item, const char *query, const s_w95_completion *options, size_t *offset, size_t *length);
bool w95_autocomplete(s_w95 *ctx, const char *label, char *buffer, size_t capacity, const char *const *items, int count, int *selected, const s_w95_completion *options);
bool w95_search_field(s_w95 *ctx, const char *label, char *buffer, size_t capacity, const char *const *items, int count, int *selected, const s_w95_completion *options);
bool w95_edit_combo_ex(s_w95 *ctx, const char *label, char *buffer, size_t capacity, const char *const *items, int count, int *selected, bool allow_custom, const s_w95_completion *options);
bool w95_bitmap_combo(s_w95 *ctx, const char *label, const char *const *items, const s_w95_image *images, int count, int *selected);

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

typedef struct{
    s_w95_date date;
    s_w95_color color;
    bool disabled;
} s_w95_calendar_mark;

typedef struct{
    s_w95_date minimum;
    s_w95_date maximum;
    s_w95_date today;
    const s_w95_calendar_mark *marks;
    int mark_count;
    int first_weekday;
    bool week_numbers;
    bool range;
} s_w95_calendar_options;

typedef struct{
    s_w95_date cursor;
    s_w95_date first;
    s_w95_date last;
    bool extending;
} s_w95_calendar;

enum{
    W95_CALENDAR_NAVIGATED = 1u,
    W95_CALENDAR_SELECTED = 2u
};

unsigned w95_calendar(s_w95 *ctx, const char *label, s_w95_calendar *calendar, const s_w95_calendar_options *options);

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

typedef struct{
    int pixels;
    unsigned weight;
    int minimum;
    int maximum;
    bool collapsible;
    bool locked;
} s_w95_split_pane;

typedef struct{
    int pixels;
    bool set;
    bool collapsed;
} s_w95_split_position;

//<----- sizes and positions are caller-owned. bounds receives count desktop rectangles.
bool w95_split_measure(s_w95_rect rect, bool vertical, int thickness, const s_w95_split_pane *panes, const s_w95_split_position *positions, int count, s_w95_rect *bounds);
bool w95_splitter_regions(s_w95 *ctx, const char *label, s_w95_rect rect, bool vertical, int thickness, bool deferred, const s_w95_split_pane *panes, s_w95_split_position *positions, int count, s_w95_rect *bounds);

typedef enum{
    W95_DOCK_CENTER,
    W95_DOCK_TOP,
    W95_DOCK_BOTTOM,
    W95_DOCK_LEFT,
    W95_DOCK_RIGHT,
    W95_DOCK_FLOAT
} e_w95_dock_region;

enum{
    W95_DOCK_NO_MOVE = 1u,
    W95_DOCK_NO_RESIZE = 2u,
    W95_DOCK_NO_CLOSE = 4u,
    W95_DOCK_NO_FLOAT = 8u,
    W95_DOCK_NO_DOCK = 16u,
    W95_DOCK_CAPACITY = 32
};

typedef struct{
    const char *title;
    e_w95_dock_region initial;
    unsigned flags;
    unsigned allowed_regions;
    int min_w;
    int min_h;
    int max_w;
    int max_h;
} s_w95_dock_panel;

typedef struct{
    int count;
    int order[W95_DOCK_CAPACITY];
    e_w95_dock_region region[W95_DOCK_CAPACITY];
    bool hidden[W95_DOCK_CAPACITY];
    s_w95_window_placement floating[W95_DOCK_CAPACITY];
    int selected[W95_DOCK_FLOAT];
    s_w95_split_position edge[W95_DOCK_FLOAT];
} s_w95_dock_layout;

typedef void (*w95_dock_draw_fn)(s_w95 *ctx, int panel, void *user);

bool w95_dock_init(s_w95_dock_layout *layout, const s_w95_dock_panel *panels, int count);
bool w95_dock_restore(s_w95_dock_layout *layout, const s_w95_dock_layout *saved, int count);
bool w95_dock_move(s_w95_dock_layout *layout, int panel, e_w95_dock_region region, int before);
//<----- submit the host inside its parent and the matching floating pass at desktop scope each frame.
void w95_dockspace(s_w95 *ctx, const char *label, s_w95_rect rect, const s_w95_dock_panel *panels, int count, s_w95_dock_layout *layout, w95_dock_draw_fn draw, void *user);
void w95_dock_floats(s_w95 *ctx, const char *label, const s_w95_dock_panel *panels, int count, s_w95_dock_layout *layout, w95_dock_draw_fn draw, void *user);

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

typedef struct s_w95_hierarchy s_w95_hierarchy;

typedef enum{
    W95_ITEM_DISABLED = 1u,
    W95_ITEM_READ_ONLY = 2u,
    W95_ITEM_THREE_STATE = 4u
} e_w95_item_flag;

typedef struct{
    const char *text;
    s_w95_image image;
    int *check;
    char *edit;
    size_t capacity;
    unsigned flags;
    s_w95_color foreground;
    s_w95_color background;
} s_w95_item_cell;

typedef s_w95_item_cell (*w95_tree_cell_fn)(int node, int column, void *user);

typedef int (*w95_tree_compare_fn)(int left, int right, int column, void *user);

typedef struct{
    int node;
    int column;
    uint8_t *selection;
    const unsigned *row_flags;
    const unsigned *column_flags;
    w95_tree_cell_fn cell;
    w95_tree_compare_fn compare;
    void *user;
} s_w95_tree_view;

//<----- copies preorder records and borrows their labels. stable node ids are source indices.
s_w95_hierarchy *w95_hierarchy_create(const s_w95_tree_node *nodes, int count, const s_w95_allocator *allocator);
void w95_hierarchy_destroy(s_w95_hierarchy *tree);
int w95_hierarchy_parent(const s_w95_hierarchy *tree, int node);
int w95_hierarchy_children(const s_w95_hierarchy *tree, int parent);
int w95_hierarchy_child(const s_w95_hierarchy *tree, int parent, int ordinal);
const char *w95_hierarchy_label(const s_w95_hierarchy *tree, int node);
bool w95_hierarchy_set_label(s_w95_hierarchy *tree, int node, const char *label);
bool w95_hierarchy_expanded(const s_w95_hierarchy *tree, int node);
bool w95_hierarchy_expand(s_w95_hierarchy *tree, int node, bool expanded);
bool w95_hierarchy_sort(s_w95_hierarchy *tree, int column, bool descending, w95_tree_compare_fn compare, void *user);
bool w95_tree_table(s_w95 *ctx, const char *label, s_w95_hierarchy *tree, s_w95_column *columns, int column_count, int row_height, int height, s_w95_tree_view *view);
bool w95_column_view(s_w95 *ctx, const char *label, const s_w95_hierarchy *tree, int column_width, int height, int *selected);

typedef int64_t (*w95_row_offset_fn)(int boundary, void *user);

typedef struct{
    const char *label;
    int check;
    unsigned flags;
} s_w95_check_item;

//<----- an optional boundary callback supplies cumulative pixel offsets for variable heights.
bool w95_virtual_list(s_w95 *ctx, const char *label, int count, int row_height, int height, int *selected, uint8_t *selection, w95_icon_fn item, w95_row_offset_fn offset, void *user);
bool w95_checklist(s_w95 *ctx, const char *label, s_w95_check_item *items, int count, int height, int *selected, uint8_t *selection);

typedef struct s_w95_sheet s_w95_sheet;

typedef enum{
    W95_SHEET_EMPTY,
    W95_SHEET_TEXT,
    W95_SHEET_INTEGER,
    W95_SHEET_NUMBER,
    W95_SHEET_BOOLEAN
} e_w95_sheet_type;

typedef struct{
    e_w95_sheet_type type;
    const char *text;
    int64_t integer;
    double number;
    bool boolean;
} s_w95_sheet_value;

typedef struct{
    int row0;
    int col0;
    int row1;
    int col1;
} s_w95_sheet_range;

typedef enum{
    W95_SHEET_EDITABLE,
    W95_SHEET_READ_ONLY,
    W95_SHEET_DISABLED,
    W95_SHEET_HIDDEN
} e_w95_sheet_access;

typedef enum{
    W95_SHEET_GENERAL,
    W95_SHEET_DECIMAL,
    W95_SHEET_PERCENT,
    W95_SHEET_CURRENCY
} e_w95_sheet_format;

typedef enum{
    W95_SHEET_MIDDLE,
    W95_SHEET_TOP,
    W95_SHEET_BOTTOM
} e_w95_sheet_valign;

typedef struct{
    s_w95_color foreground;
    s_w95_color background;
    s_w95_color border;
    e_w95_align align;
    e_w95_sheet_valign valign;
    int padding;
    e_w95_sheet_format format;
    int precision;
    s_w95_image image;
    e_w95_align image_align;
    const char *tooltip;
    void *metadata;
} s_w95_sheet_style;

s_w95_sheet *w95_sheet_create(int rows, int columns);
s_w95_sheet *w95_sheet_create_ex(int rows, int columns, const s_w95_allocator *allocator);
void w95_sheet_destroy(s_w95_sheet *sheet);
int w95_sheet_rows(const s_w95_sheet *sheet);
int w95_sheet_columns(const s_w95_sheet *sheet);
bool w95_sheet_resize(s_w95_sheet *sheet, int rows, int columns);
bool w95_sheet_insert(s_w95_sheet *sheet, bool rows, int first, int count);
bool w95_sheet_remove(s_w95_sheet *sheet, bool rows, int first, int count);
s_w95_sheet_value w95_sheet_get(const s_w95_sheet *sheet, int row, int column);
bool w95_sheet_set(s_w95_sheet *sheet, int row, int column, s_w95_sheet_value value);
bool w95_sheet_get_range(const s_w95_sheet *sheet, s_w95_sheet_range range, s_w95_sheet_value *values, size_t count);
bool w95_sheet_set_range(s_w95_sheet *sheet, s_w95_sheet_range range, const s_w95_sheet_value *values, size_t count);
bool w95_sheet_clear(s_w95_sheet *sheet, s_w95_sheet_range range);
bool w95_sheet_set_style(s_w95_sheet *sheet, s_w95_sheet_range range, const s_w95_sheet_style *style);
s_w95_sheet_style w95_sheet_style(const s_w95_sheet *sheet, int row, int column);
bool w95_sheet_set_access(s_w95_sheet *sheet, s_w95_sheet_range range, e_w95_sheet_access access);
e_w95_sheet_access w95_sheet_access(const s_w95_sheet *sheet, int row, int column);
bool w95_sheet_last(const s_w95_sheet *sheet, int *row, int *column);
const char *w95_sheet_format(s_w95_sheet_value value, s_w95_sheet_style style, char *buffer, size_t capacity);
bool w95_sheet_parse(const char *text, e_w95_sheet_type type, s_w95_sheet_value *value);
bool w95_sheet_parse_cell(const char *text, e_w95_sheet_type type, s_w95_sheet_style style, s_w95_sheet_value *value);

typedef struct{
    int size;
    const char *label;
} s_w95_sheet_axis;

s_w95_sheet_axis w95_sheet_axis(const s_w95_sheet *sheet, bool rows, int index);
bool w95_sheet_set_axis(s_w95_sheet *sheet, bool rows, int index, s_w95_sheet_axis axis);
int w95_sheet_next_axis(const s_w95_sheet *sheet, bool rows, int index, int direction);

bool w95_sheet_sort(s_w95_sheet *sheet, int column, int first_row, int row_count, bool descending);

typedef enum{
    W95_SHEET_EDIT_STARTED,
    W95_SHEET_EDIT_COMMITTED,
    W95_SHEET_EDIT_CANCELLED,
    W95_SHEET_VALUE_CHANGED,
    W95_SHEET_SELECTION_CHANGED,
    W95_SHEET_VALIDATION_FAILED
} e_w95_sheet_event;

typedef bool (*w95_sheet_validate_fn)(s_w95_sheet *sheet, int row, int column, s_w95_sheet_value proposed, void *user);

typedef void (*w95_sheet_event_fn)(s_w95_sheet *sheet, e_w95_sheet_event event, int row, int column, void *user);

typedef enum{
    W95_SHEET_COPY,
    W95_SHEET_CUT,
    W95_SHEET_PASTE,
    W95_SHEET_ERASE,
    W95_SHEET_UNDO,
    W95_SHEET_REDO
} e_w95_sheet_command;

#define W95_SHEET_MAX_RANGES 64

typedef enum{
    W95_SHEET_NO_ROW_HEADER = 1u << 0,
    W95_SHEET_NO_COLUMN_HEADER = 1u << 1,
    W95_SHEET_NO_GRID = 1u << 2,
    W95_SHEET_STRIPED = 1u << 3,
    W95_SHEET_FIXED_SIZES = 1u << 4,
    W95_SHEET_CONTEXT_MENU = 1u << 5
} e_w95_sheet_flags;

typedef struct{
    int row;
    int column;
    int anchor_row;
    int anchor_column;
    int range_count;
    s_w95_sheet_range ranges[W95_SHEET_MAX_RANGES];
    int first_row;
    int first_column;
    bool editing;
    bool edit_requested;
    int drag_mode;
    int drag_index;
    int drag_origin;
    int drag_size;
    int hover_row;
    int hover_column;
    double hover_since;
} s_w95_sheet_view;

typedef void (*w95_sheet_style_fn)(const s_w95_sheet *sheet, int row, int column, s_w95_sheet_style *style, void *user);

typedef bool (*w95_sheet_draw_fn)(s_w95 *ctx, s_w95_sheet *sheet, int row, int column, bool selected, void *user);

typedef struct{
    unsigned flags;
    int row_height;
    int column_width;
    int min_row_height;
    int max_row_height;
    int min_column_width;
    int max_column_width;
    int frozen_rows;
    int frozen_columns;
    bool type_to_edit;
    w95_sheet_style_fn style;
    w95_sheet_draw_fn draw;
    w95_sheet_validate_fn validate;
    w95_sheet_event_fn event;
    void *user;
} s_w95_sheet_config;

bool w95_sheet_select(s_w95_sheet_view *view, int row, int column, bool extend, bool append);
bool w95_sheet_active(const s_w95_sheet_view *view, int *row, int *column);
const s_w95_sheet_range *w95_sheet_selection(const s_w95_sheet_view *view, int *count);
bool w95_sheet_selected(const s_w95_sheet_view *view, int row, int column);
void w95_sheet_view(s_w95 *ctx, const char *label, s_w95_sheet *sheet, int height, s_w95_sheet_view *view, const s_w95_sheet_config *config);
bool w95_sheet_command(s_w95 *ctx, s_w95_sheet *sheet, s_w95_sheet_view *view, const s_w95_sheet_config *config, e_w95_sheet_command command);
bool w95_sheet_change(s_w95_sheet *sheet, int row, int column, s_w95_sheet_value value, const s_w95_sheet_config *config);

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

typedef struct{
    size_t rows;
    size_t cols;
    s_w95_values x;
    s_w95_values y;
    bool curvilinear;
} s_w95_field_grid;

typedef struct{
    s_w95_xy vertices;
    const uint32_t *indices;
    size_t triangles;
} s_w95_tri_mesh;

bool w95_plot_contour(s_w95 *ctx, s_w95_series series, s_w95_field_grid grid, s_w95_values nodes, s_w95_values levels, bool filled);
bool w95_plot_tricontour(s_w95 *ctx, s_w95_series series, s_w95_tri_mesh mesh, s_w95_values nodes, s_w95_values levels, bool filled);
bool w95_plot_quadmesh(s_w95 *ctx, s_w95_series series, s_w95_field_grid grid, s_w95_values cells, s_w95_range colors, bool outlines);
bool w95_plot_triplot(s_w95 *ctx, s_w95_series series, s_w95_tri_mesh mesh);
bool w95_plot_tripcolor(s_w95 *ctx, s_w95_series series, s_w95_tri_mesh mesh, s_w95_values values, bool per_vertex, s_w95_range colors, bool outlines);
bool w95_plot_quiver(s_w95 *ctx, s_w95_series series, s_w95_xy origins, s_w95_values u, s_w95_values v, double scale);
bool w95_plot_barbs(s_w95 *ctx, s_w95_series series, s_w95_xy origins, s_w95_values u, s_w95_values v, double staff_pixels);
bool w95_plot_streamlines(s_w95 *ctx, s_w95_series series, s_w95_field_grid grid, s_w95_values u, s_w95_values v, s_w95_xy seeds, double step, size_t max_steps, bool bidirectional);

typedef struct{
    double x;
    double y;
    double z;
} s_w95_point3;

typedef struct{
    s_w95_point3 target;
    double azimuth;
    double elevation;
} s_w95_camera3;

typedef enum{
    W95_3D_LINE,
    W95_3D_SCATTER,
    W95_3D_BARS,
    W95_3D_STEMS,
    W95_3D_ARROWS,
    W95_3D_WIREFRAME,
    W95_3D_SURFACE,
    W95_3D_CONTOUR,
    W95_3D_BANDS,
    W95_3D_VOXELS
} e_w95_spatial_kind;

typedef struct{
    e_w95_spatial_kind kind;
    const s_w95_point3 *points;
    const s_w95_point3 *vectors;
    size_t count;
    size_t rows;
    size_t cols;
    const uint32_t *indices;
    size_t triangles;
    s_w95_point3 size;
    double baseline;
    const double *levels;
    size_t level_count;
    s_w95_color color;
    const s_w95_color *colors;
    s_w95_range color_range;
} s_w95_spatial_layer;

//<----- orthographic z-up projection. angles are radians. larger depth is closer to the camera.
bool w95_project3(s_w95_camera3 camera, s_w95_point3 point, s_w95_point *projected, double *depth);
//<----- layers in one scene share a legend entry and a depth sort. descriptors are copied. keep referenced arrays through plot end.
bool w95_plot_spatial(s_w95 *ctx, s_w95_series series, s_w95_camera3 camera, const s_w95_spatial_layer *layers, size_t count);

bool w95_plot_violin(s_w95 *ctx, s_w95_series series, s_w95_values samples, double position, double half_width, double bandwidth, size_t points, bool horizontal);
bool w95_plot_hexbin(s_w95 *ctx, s_w95_series series, s_w95_xy data, int columns, int rows, s_w95_range x, s_w95_range y);
bool w95_plot_ecdf(s_w95 *ctx, s_w95_series series, s_w95_values samples, bool complementary);
bool w95_plot_histogram_edges(s_w95 *ctx, s_w95_series series, s_w95_values values, s_w95_values weights, const double *edges, size_t edge_count, unsigned flags);

typedef enum{
    W95_SPECTRUM_MAGNITUDE,
    W95_SPECTRUM_ANGLE,
    W95_SPECTRUM_PHASE,
    W95_SPECTRUM_PSD,
    W95_SPECTRUM_CSD,
    W95_SPECTRUM_COHERENCE,
    W95_SPECTROGRAM
} e_w95_spectrum;

typedef enum{
    W95_CSD_MAGNITUDE,
    W95_CSD_REAL,
    W95_CSD_IMAGINARY
} e_w95_csd_component;

typedef struct{
    double sample_rate;
    size_t length;
    size_t hop;
    bool rectangular;
    bool remove_mean;
    e_w95_csd_component component;
} s_w95_spectrum_options;

bool w95_plot_spectrum(s_w95 *ctx, s_w95_series series, e_w95_spectrum kind, s_w95_values signal, s_w95_values reference, s_w95_spectrum_options options);
bool w95_plot_correlation(s_w95 *ctx, s_w95_series series, s_w95_values signal, s_w95_values reference, size_t max_lag, bool normalized);

typedef enum{
    W95_STACK_ZERO,
    W95_STACK_CENTER,
    W95_STACK_WIGGLE
} e_w95_stack_base;

//<----- layers have matching x coordinates. hidden layers are removed from the stack.
bool w95_plot_stackplot(s_w95 *ctx, const s_w95_series *series, const s_w95_xy *layers, size_t count, e_w95_stack_base baseline);
bool w95_plot_events(s_w95 *ctx, s_w95_series series, s_w95_values positions, double lane, double height, bool vertical_lane);
bool w95_plot_broken_bars(s_w95 *ctx, s_w95_series series, s_w95_xy intervals, double lane, double height, bool vertical_lane);
bool w95_plot_confidence_ellipse(s_w95 *ctx, s_w95_series series, s_w95_xy samples, double probability, bool filled);
bool w95_plot_polar_bars(s_w95 *ctx, s_w95_series series, s_w95_xy data, double angular_width, double inner_radius);
bool w95_plot_packed_bubbles(s_w95 *ctx, const s_w95_series *series, s_w95_values areas, double gap);

typedef struct{
    const s_w95_series *slices;
    s_w95_values values;
} s_w95_ring;

//<----- rings run from the hole outward and share the same center, thickness and starting angle.
bool w95_plot_nested_donut(s_w95 *ctx, const s_w95_ring *rings, size_t count, s_w95_point center, double inner_radius, double outer_radius, double start_radians);

typedef struct{
    const char *label;
    s_w95_color color;
} s_w95_sankey_node;

typedef struct{
    size_t source;
    size_t target;
    double value;
} s_w95_sankey_link;

//<----- positive flows form a directed acyclic graph. node labels are optional.
bool w95_plot_sankey(s_w95 *ctx, s_w95_series series, const s_w95_sankey_node *nodes, size_t node_count, const s_w95_sankey_link *links, size_t link_count);

typedef enum{
    W95_PROJ_EQUIRECTANGULAR,
    W95_PROJ_AITOFF,
    W95_PROJ_HAMMER,
    W95_PROJ_MOLLWEIDE,
    W95_PROJ_LAMBERT_AZIMUTHAL,
    W95_PROJ_MERCATOR,
    W95_PROJ_SKEW_LOG_P,
    W95_PROJ_CUSTOM
} e_w95_projection;

typedef bool (*w95_project_fn)(s_w95_point source, s_w95_point *projected, void *user);

typedef struct{
    e_w95_projection kind;
    double central_longitude;
    double central_latitude;
    double skew;
    double reference_pressure;
    w95_project_fn forward;
    void *user;
} s_w95_projection;

typedef struct{
    s_w95_range x;
    s_w95_range y;
    double x_step;
    double y_step;
    bool labels;
} s_w95_graticule;

//<----- geographic coordinates are longitude and latitude in degrees on a unit sphere.
bool w95_project_point(s_w95_projection projection, s_w95_point source, s_w95_point *projected);
bool w95_plot_projected(s_w95 *ctx, s_w95_series series, s_w95_projection projection, s_w95_xy data, bool scatter);
bool w95_plot_graticule(s_w95 *ctx, s_w95_series series, s_w95_projection projection, s_w95_graticule grid);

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
#if !defined(GLFW_INCLUDE_NONE) && (!defined(W95_GLFW_OPENGL) || defined(__EMSCRIPTEN__))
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

//<----- requires current desktop opengl 3.3 or, on emscripten, webgl 2 with a null loader.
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
    s_w95_id layout_capture;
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
    s_w95_rect completion_anchor;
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

//<----- embedded gui and code glyphs derived from Liberation Sans and Liberation Mono Regular.
//<----- the following copyright notice and license cover both embedded font derivatives.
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

//<----- ink bounds are relative to the pen and the line top; the baseline is at row 12.
typedef struct{
    uint16_t offset;
    uint8_t advance;
    int8_t left;
    uint8_t top;
    uint8_t width;
    uint8_t height;
} s_w95_glyph;

//<----- U+00AD shares the visible hyphen's coverage.
static const s_w95_glyph w95_glyphs[] = {
    {   0,  3,  0,  0,  0,  0}, {   0,  3,  1,  3,  2,  9}, {   9,  4,  0,  3,  4,  3},
    {  15,  7,  0,  3,  7,  9}, {  47,  7,  0,  2,  7, 11}, {  86, 11,  0,  3, 11,  9},
    { 136,  8,  0,  3,  8,  9}, { 172,  2,  0,  3,  2,  3}, { 175,  4,  0,  3,  4, 11},
    { 197,  4,  0,  3,  4, 11}, { 219,  5,  0,  3,  5,  4}, { 229,  7,  0,  4,  7,  7},
    { 254,  3,  1, 11,  2,  3}, { 257,  4,  0,  8,  4,  1}, { 259,  3,  1, 11,  2,  1},
    { 260,  3,  0,  3,  4,  9}, { 278,  7,  0,  3,  7,  9}, { 310,  7,  0,  3,  7,  9},
    { 342,  7,  0,  3,  7,  9}, { 374,  7,  0,  3,  7,  9}, { 406,  7,  0,  3,  7,  9},
    { 438,  7,  0,  3,  7,  9}, { 470,  7,  0,  3,  7,  9}, { 502,  7,  0,  3,  7,  9},
    { 534,  7,  0,  3,  7,  9}, { 566,  7,  0,  3,  7,  9}, { 598,  3,  1,  5,  2,  7},
    { 605,  3,  1,  5,  2,  9}, { 614,  7,  0,  5,  7,  5}, { 632,  7,  0,  6,  7,  4},
    { 646,  7,  0,  5,  7,  5}, { 664,  7,  0,  3,  7,  9}, { 696, 12,  1,  3, 11, 11},
    { 757,  7,  0,  3,  8,  9}, { 793,  8,  1,  3,  7,  9}, { 825,  9,  0,  3,  8,  9},
    { 861,  9,  1,  3,  8,  9}, { 897,  8,  1,  3,  7,  9}, { 929,  7,  1,  3,  6,  9},
    { 956,  9,  0,  3,  9,  9}, { 997,  9,  1,  3,  7,  9}, {1029,  3,  1,  3,  2,  9},
    {1038,  6,  0,  3,  6,  9}, {1065,  8,  1,  3,  7,  9}, {1097,  7,  1,  3,  6,  9},
    {1124,  9,  1,  3,  8,  9}, {1160,  9,  1,  3,  7,  9}, {1192,  9,  0,  3,  9,  9},
    {1233,  8,  1,  3,  7,  9}, {1265,  9,  0,  3,  9, 11}, {1315,  9,  1,  3,  7,  9},
    {1347,  8,  0,  3,  8,  9}, {1383,  7,  0,  3,  8,  9}, {1419,  9,  0,  3,  8,  9},
    {1455,  7,  0,  3,  8,  9}, {1491, 11,  0,  3, 12,  9}, {1545,  7,  0,  3,  8,  9},
    {1581,  7,  0,  3,  8,  9}, {1617,  7,  0,  3,  7,  9}, {1649,  3,  0,  3,  4, 11},
    {1671,  3,  0,  3,  4,  9}, {1689,  3,  0,  3,  3, 11}, {1706,  5,  0,  3,  6,  4},
    {1718,  7, -1, 14,  8,  1}, {1722,  4,  0,  2,  3,  2}, {1725,  7,  0,  5,  7,  7},
    {1750,  7,  0,  3,  7,  9}, {1782,  6,  0,  5,  6,  7}, {1803,  7,  0,  3,  6,  9},
    {1830,  7,  0,  5,  7,  7}, {1855,  3,  0,  3,  4,  9}, {1873,  7,  0,  5,  6,  9},
    {1900,  7,  0,  3,  6,  9}, {1927,  3,  0,  3,  2,  9}, {1936,  3, -1,  3,  3, 11},
    {1953,  6,  0,  3,  6,  9}, {1980,  3,  0,  3,  2,  9}, {1989, 11,  0,  5, 10,  7},
    {2024,  7,  0,  5,  6,  7}, {2045,  7,  0,  5,  7,  7}, {2070,  7,  0,  5,  7,  9},
    {2102,  7,  0,  5,  6,  9}, {2129,  4,  0,  5,  4,  7}, {2143,  7,  0,  5,  6,  7},
    {2164,  3,  0,  3,  4,  9}, {2182,  7,  0,  5,  6,  7}, {2203,  5,  0,  5,  6,  7},
    {2224,  9,  0,  5,  9,  7}, {2256,  5,  0,  5,  6,  7}, {2277,  5,  0,  5,  6,  9},
    {2304,  5,  0,  5,  6,  7}, {2325,  4,  0,  3,  4, 11}, {2347,  3,  1,  3,  2, 12},
    {2359,  4,  0,  3,  4, 11}, {2381,  7,  0,  6,  7,  2}, {2388,  3,  0,  0,  0,  0},
    {2388,  3,  1,  5,  2,  9}, {2397,  7,  0,  3,  6, 10}, {2427,  7,  0,  3,  7,  9},
    {2459,  7,  0,  5,  6,  5}, {2474,  7,  0,  3,  7,  9}, {2506,  3,  1,  3,  2, 12},
    {2518,  7,  0,  3,  6, 10}, {2548,  4,  0,  3,  4,  2}, {2552,  9,  0,  3,  9,  9},
    {2593,  4,  0,  3,  5,  5}, {2606,  7,  0,  6,  7,  5}, {2624,  7,  0,  7,  7,  3},
    { 257,  4,  0,  8,  4,  1}, {2635,  9,  0,  3,  9,  9}, {2676,  7, -1,  2,  8,  1},
    {2680,  5,  0,  3,  4,  3}, {2686,  7,  0,  4,  7,  8}, {2714,  4,  0,  3,  4,  5},
    {2724,  4,  0,  3,  4,  5}, {2734,  4,  0,  2,  3,  2}, {2737,  7,  0,  5,  7,  9},
    {2769,  6,  0,  3,  6, 11}, {2802,  4,  1,  8,  2,  2}, {2804,  4,  0, 12,  3,  3},
    {2809,  4,  0,  3,  4,  5}, {2819,  4,  0,  3,  5,  5}, {2832,  7,  0,  6,  7,  5},
    {2850, 10,  0,  3, 11,  9}, {2900, 10,  0,  3, 10,  9}, {2945, 10,  0,  3, 11,  9},
    {2995,  7,  0,  5,  7,  9}, {3027,  7,  0,  0,  8, 12}, {3075,  7,  0,  0,  8, 12},
    {3123,  7,  0,  0,  8, 12}, {3171,  7,  0,  0,  8, 12}, {3219,  7,  0,  0,  8, 12},
    {3267,  7,  0,  0,  8, 12}, {3315, 12,  0,  3, 12,  9}, {3369,  9,  0,  3,  8, 12},
    {3417,  8,  1,  0,  7, 12}, {3459,  8,  1,  0,  7, 12}, {3501,  8,  1,  0,  7, 12},
    {3543,  8,  1,  0,  7, 12}, {3585,  3,  0,  0,  3, 12}, {3603,  4,  0,  0,  4, 12},
    {3627,  4, -1,  0,  5, 12}, {3657,  4,  0,  0,  4, 12}, {3681,  9,  0,  3,  9,  9},
    {3722,  9,  1,  0,  7, 12}, {3764,  9,  0,  0,  9, 12}, {3818,  9,  0,  0,  9, 12},
    {3872,  9,  0,  0,  9, 12}, {3926,  9,  0,  0,  9, 12}, {3980,  9,  0,  0,  9, 12},
    {4034,  7,  1,  5,  6,  6}, {4052,  9,  0,  2,  9, 11}, {4102,  9,  0,  0,  8, 12},
    {4150,  9,  0,  0,  8, 12}, {4198,  9,  0,  0,  8, 12}, {4246,  9,  0,  0,  8, 12},
    {4294,  7,  0,  0,  8, 12}, {4342,  8,  1,  3,  7,  9}, {4374,  8,  0,  3,  7,  9},
    {4406,  7,  0,  2,  7, 10}, {4441,  7,  0,  2,  7, 10}, {4476,  7,  0,  2,  7, 10},
    {4511,  7,  0,  2,  7, 10}, {4546,  7,  0,  2,  7, 10}, {4581,  7,  0,  1,  7, 11},
    {4620, 11,  0,  5, 11,  7}, {4659,  6,  0,  5,  6, 10}, {4689,  7,  0,  2,  7, 10},
    {4724,  7,  0,  2,  7, 10}, {4759,  7,  0,  2,  7, 10}, {4794,  7,  0,  2,  7, 10},
    {4829,  3,  0,  2,  3, 10}, {4844,  3,  0,  2,  4, 10}, {4864,  4, -1,  2,  5, 10},
    {4889,  3,  0,  2,  4, 10}, {4909,  7,  0,  3,  7,  9}, {4941,  7,  0,  2,  6, 10},
    {4971,  7,  0,  2,  7, 10}, {5006,  7,  0,  2,  7, 10}, {5041,  7,  0,  2,  7, 10},
    {5076,  7,  0,  2,  7, 10}, {5111,  7,  0,  2,  7, 10}, {5146,  7,  0,  5,  7,  5},
    {5164,  7,  0,  4,  7,  9}, {5196,  7,  0,  2,  6, 10}, {5226,  7,  0,  2,  6, 10},
    {5256,  7,  0,  2,  6, 10}, {5286,  7,  0,  2,  6, 10}, {5316,  5,  0,  2,  6, 12},
    {5352,  7,  0,  3,  7, 11}, {5391,  5,  0,  2,  6, 12}, {5427, 12,  0,  3, 12,  9},
    {5481, 11,  0,  5, 11,  7}, {5520,  8,  0,  0,  8, 12}, {5568,  7,  0,  2,  6, 10},
    {5598,  7,  0,  0,  8, 12}, {5646,  7,  0,  0,  7, 12}, {5688,  5,  0,  2,  6, 10},
    {5718,  7,  1,  3,  5, 12}, {5748,  4,  0,  3,  4,  2}, {5752,  4, -1,  3,  5,  2},
    {5757,  7,  0,  8,  7,  1}, {5761, 12,  0,  8, 12,  1}, {5767,  3,  0,  3,  2,  3},
    {5770,  3,  0,  3,  2,  3}, {5773,  3,  0, 11,  2,  3}, {5776,  4,  0,  3,  4,  3},
    {5782,  4,  0,  3,  4,  3}, {5788,  4,  0, 11,  4,  3}, {5794,  7,  0,  3,  6, 10},
    {5824,  7,  0,  3,  6, 10}, {5854,  4,  0,  6,  4,  4}, {5862, 12,  1, 11, 10,  1},
    {5867, 11,  0,  3, 12,  9}, {5921,  4,  0,  6,  4,  5}, {5931,  4,  0,  6,  4,  5},
    {5941,  7,  0,  3,  7,  9}, {5973, 12,  1,  3, 10,  5}, {5998,  9,  1,  3,  7,  9},
};

//<----- FreeType coverage rounded to 16 levels; each glyph starts on a new byte.
//<----- pixels are stored in row order, high nibble first.
static const uint8_t w95_glyph_coverage[] = {
    0xe4, 0xd3, 0xd3, 0xd3, 0xc2, 0xc2, 0xc2, 0x00, 0xe3, 0x79, 0x5b, 0x68, 0x4a, 0x67, 0x3a, 0x00,
    0x90, 0x0a, 0x00, 0x0a, 0x02, 0x80, 0xaf, 0xff, 0xff, 0x90, 0x46, 0x07, 0x30, 0x06, 0x40, 0x90,
    0x00, 0x81, 0x0a, 0x00, 0xef, 0xff, 0xff, 0x50, 0xa0, 0x28, 0x00, 0x28, 0x06, 0x40, 0x00, 0x00,
    0x0b, 0x00, 0x00, 0x8d, 0xed, 0x60, 0x5b, 0x0b, 0x2e, 0x27, 0x90, 0xb0, 0x00, 0x2e, 0x7b, 0x00,
    0x00, 0x29, 0xfd, 0x60, 0x00, 0x0b, 0x3d, 0x42, 0x10, 0xb0, 0x97, 0xa9, 0x0b, 0x1d, 0x41, 0x9d,
    0xfd, 0x60, 0x00, 0x0b, 0x00, 0x00, 0x1b, 0xa7, 0x00, 0x0b, 0x30, 0x07, 0x60, 0xc1, 0x05, 0x90,
    0x00, 0x85, 0x0b, 0x21, 0xc1, 0x00, 0x07, 0x60, 0xc0, 0x86, 0x00, 0x00, 0x1b, 0xa7, 0x2b, 0x1a,
    0xa8, 0x00, 0x00, 0x0b, 0x35, 0x80, 0xb2, 0x00, 0x05, 0x90, 0x76, 0x0a, 0x30, 0x01, 0xc1, 0x05,
    0x80, 0xb2, 0x00, 0x86, 0x00, 0x1a, 0xa8, 0x00, 0x00, 0x6b, 0xb6, 0x00, 0x00, 0xd0, 0x0d, 0x00,
    0x00, 0xd0, 0x4c, 0x00, 0x00, 0xba, 0xb2, 0x00, 0x07, 0xcc, 0x00, 0xb1, 0x5b, 0x0a, 0x62, 0xc0,
    0x87, 0x02, 0xdb, 0x50, 0x6b, 0x00, 0x9f, 0x20, 0x09, 0xcc, 0x96, 0xda, 0x6a, 0x59, 0x49, 0x00,
    0x78, 0x03, 0xc0, 0x0a, 0x50, 0x0e, 0x10, 0x3d, 0x00, 0x3d, 0x00, 0x3d, 0x00, 0x1e, 0x10, 0x0b,
    0x50, 0x03, 0xc0, 0x00, 0x78, 0x87, 0x00, 0x0c, 0x30, 0x06, 0xa0, 0x01, 0xe0, 0x00, 0xe2, 0x00,
    0xd3, 0x00, 0xe2, 0x01, 0xe1, 0x06, 0xa0, 0x0c, 0x30, 0x87, 0x00, 0x00, 0xb0, 0x08, 0x8c, 0xa4,
    0x08, 0xd3, 0x01, 0xa2, 0x90, 0x00, 0x05, 0x00, 0x00, 0x00, 0xd0, 0x00, 0x00, 0x0d, 0x00, 0x05,
    0xdd, 0xfd, 0xd5, 0x00, 0x0d, 0x00, 0x00, 0x00, 0xd0, 0x00, 0x00, 0x03, 0x00, 0x00, 0xd4, 0x73,
    0xa1, 0x7e, 0xe7, 0xe4, 0x00, 0xb3, 0x00, 0xd0, 0x04, 0xa0, 0x08, 0x60, 0x0c, 0x20, 0x1d, 0x00,
    0x59, 0x00, 0x95, 0x00, 0xd1, 0x00, 0x04, 0xdd, 0xb1, 0x01, 0xe3, 0x07, 0xa0, 0x5b, 0x00, 0x1e,
    0x07, 0x90, 0x00, 0xe2, 0x88, 0x00, 0x0d, 0x37, 0x90, 0x00, 0xe2, 0x5b, 0x00, 0x1e, 0x01, 0xe3,
    0x08, 0x90, 0x04, 0xde, 0xb1, 0x00, 0x03, 0xaf, 0x10, 0x00, 0xa4, 0xf1, 0x00, 0x00, 0x0f, 0x10,
    0x00, 0x00, 0xf1, 0x00, 0x00, 0x0f, 0x10, 0x00, 0x00, 0xf1, 0x00, 0x00, 0x0f, 0x10, 0x00, 0x00,
    0xf1, 0x00, 0x1d, 0xdf, 0xed, 0x10, 0x05, 0xdd, 0xb2, 0x02, 0xe2, 0x07, 0xb0, 0x13, 0x00, 0x3d,
    0x00, 0x00, 0x07, 0xa0, 0x00, 0x04, 0xd2, 0x00, 0x05, 0xd3, 0x00, 0x04, 0xd2, 0x00, 0x01, 0xd2,
    0x00, 0x00, 0x6f, 0xdd, 0xdd, 0x10, 0x06, 0xdd, 0xb2, 0x03, 0xd2, 0x07, 0xb0, 0x12, 0x00, 0x3d,
    0x00, 0x00, 0x1a, 0x80, 0x00, 0x8f, 0xc1, 0x00, 0x00, 0x06, 0xd0, 0x23, 0x00, 0x0f, 0x15, 0xd1,
    0x05, 0xe0, 0x07, 0xdd, 0xc3, 0x00, 0x00, 0x04, 0xf2, 0x00, 0x01, 0xcd, 0x20, 0x00, 0x87, 0xc2,
    0x00, 0x3c, 0x0c, 0x20, 0x0c, 0x30, 0xc2, 0x06, 0x90, 0x0c, 0x20, 0x9c, 0xcc, 0xfd, 0x40, 0x00,
    0x0c, 0x20, 0x00, 0x00, 0xc2, 0x00, 0x0f, 0xdd, 0xd9, 0x01, 0xe0, 0x00, 0x00, 0x2d, 0x00, 0x00,
    0x03, 0xec, 0xdc, 0x30, 0x27, 0x10, 0x7d, 0x00, 0x00, 0x00, 0xf2, 0x00, 0x00, 0x0f, 0x15, 0xc1,
    0x07, 0xc0, 0x08, 0xdd, 0xb2, 0x00, 0x02, 0xbd, 0xc3, 0x00, 0xb5, 0x05, 0x90, 0x2d, 0x00, 0x00,
    0x05, 0xba, 0xcc, 0x30, 0x6f, 0x30, 0x5d, 0x05, 0xc0, 0x00, 0xf1, 0x3d, 0x00, 0x0f, 0x10, 0xc5,
    0x06, 0xc0, 0x03, 0xcd, 0xb2, 0x00, 0x5d, 0xdd, 0xdf, 0x10, 0x00, 0x04, 0xb0, 0x00, 0x00, 0xc2,
    0x00, 0x00, 0x69, 0x00, 0x00, 0x0c, 0x30, 0x00, 0x03, 0xd0, 0x00, 0x00, 0x88, 0x00, 0x00, 0x0b,
    0x50, 0x00, 0x00, 0xc4, 0x00, 0x00, 0x05, 0xcc, 0xb2, 0x02, 0xe1, 0x06, 0xc0, 0x4d, 0x00, 0x3e,
    0x01, 0xd4, 0x18, 0x90, 0x06, 0xed, 0xd2, 0x03, 0xd1, 0x04, 0xd0, 0x7a, 0x00, 0x0f, 0x24, 0xd1,
    0x04, 0xe0, 0x07, 0xcc, 0xc4, 0x00, 0x05, 0xdd, 0xa1, 0x02, 0xe2, 0x09, 0x90, 0x6b, 0x00, 0x2e,
    0x06, 0xb0, 0x02, 0xf1, 0x2e, 0x20, 0x8f, 0x10, 0x6d, 0xd7, 0xf1, 0x00, 0x00, 0x3d, 0x01, 0xc1,
    0x0a, 0x70, 0x07, 0xdd, 0x90, 0x00, 0xe4, 0x00, 0x00, 0x00, 0x00, 0x00, 0xe4, 0xd4, 0x00, 0x00,
    0x00, 0x00, 0x00, 0xd4, 0x73, 0xa1, 0x00, 0x01, 0x6a, 0x61, 0x6b, 0xc8, 0x30, 0x6d, 0x40, 0x00,
    0x01, 0x6b, 0xc8, 0x30, 0x00, 0x01, 0x6b, 0x60, 0x5d, 0xdd, 0xdd, 0x60, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x05, 0xdd, 0xdd, 0xd6, 0x5b, 0x61, 0x00, 0x00, 0x38, 0xcb, 0x61, 0x00, 0x00, 0x4d,
    0x60, 0x38, 0xcb, 0x61, 0x5b, 0x61, 0x00, 0x00, 0x06, 0xde, 0xc4, 0x03, 0xe2, 0x05, 0xe1, 0x34,
    0x00, 0x0d, 0x30, 0x00, 0x01, 0xe1, 0x00, 0x01, 0xc7, 0x00, 0x00, 0xd7, 0x00, 0x00, 0x5c, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x7b, 0x00, 0x00, 0x00, 0x28, 0xbb, 0xba, 0x30, 0x00, 0x3b, 0x40,
    0x00, 0x3c, 0x30, 0x1c, 0x16, 0xcb, 0x6c, 0x2c, 0x08, 0x54, 0xc1, 0x09, 0xb0, 0xb1, 0xc1, 0xa5,
    0x00, 0x78, 0x0b, 0x2c, 0x0c, 0x20, 0x0b, 0x50, 0xc0, 0xc0, 0xb5, 0x06, 0xe3, 0x49, 0x0c, 0x03,
    0xcb, 0x77, 0xca, 0x10, 0x85, 0x00, 0x00, 0x00, 0x00, 0x01, 0xc5, 0x00, 0x01, 0x63, 0x00, 0x01,
    0x8c, 0xbc, 0xb5, 0x00, 0x00, 0x00, 0x0c, 0xd0, 0x00, 0x00, 0x3c, 0xc3, 0x00, 0x00, 0x87, 0x69,
    0x00, 0x00, 0xd1, 0x1d, 0x00, 0x04, 0xa0, 0x09, 0x50, 0x0a, 0xdd, 0xdd, 0xa0, 0x1e, 0x00, 0x00,
    0xd1, 0x6a, 0x00, 0x00, 0x96, 0xc5, 0x00, 0x00, 0x5c, 0xfe, 0xdd, 0xb2, 0x0f, 0x20, 0x08, 0xb0,
    0xf2, 0x00, 0x4d, 0x0f, 0x20, 0x1a, 0x80, 0xfd, 0xde, 0xd3, 0x0f, 0x20, 0x03, 0xe2, 0xf2, 0x00,
    0x0c, 0x5f, 0x20, 0x03, 0xe2, 0xfe, 0xdd, 0xc5, 0x00, 0x00, 0x7d, 0xee, 0xa2, 0x08, 0xd3, 0x01,
    0x7c, 0x1f, 0x30, 0x00, 0x00, 0x5d, 0x00, 0x00, 0x00, 0x6c, 0x00, 0x00, 0x00, 0x4d, 0x00, 0x00,
    0x00, 0x1f, 0x40, 0x00, 0x00, 0x08, 0xd3, 0x00, 0x6c, 0x00, 0x6d, 0xed, 0xa2, 0xfe, 0xde, 0xb3,
    0x00, 0xf2, 0x00, 0x6e, 0x30, 0xf2, 0x00, 0x07, 0xb0, 0xf2, 0x00, 0x02, 0xf0, 0xf2, 0x00, 0x01,
    0xf1, 0xf2, 0x00, 0x02, 0xf0, 0xf2, 0x00, 0x07, 0xb0, 0xf2, 0x00, 0x5e, 0x30, 0xfe, 0xde, 0xb3,
    0x00, 0xfe, 0xee, 0xee, 0x3f, 0x20, 0x00, 0x00, 0xf2, 0x00, 0x00, 0x0f, 0x20, 0x00, 0x00, 0xfe,
    0xee, 0xec, 0x0f, 0x20, 0x00, 0x00, 0xf2, 0x00, 0x00, 0x0f, 0x20, 0x00, 0x00, 0xfe, 0xee, 0xee,
    0x70, 0xfe, 0xee, 0xec, 0xf2, 0x00, 0x00, 0xf2, 0x00, 0x00, 0xf2, 0x00, 0x00, 0xfe, 0xee, 0xea,
    0xf2, 0x00, 0x00, 0xf2, 0x00, 0x00, 0xf2, 0x00, 0x00, 0xf2, 0x00, 0x00, 0x00, 0x7d, 0xee, 0xb3,
    0x00, 0x8c, 0x30, 0x06, 0xd1, 0x1f, 0x30, 0x00, 0x00, 0x05, 0xd0, 0x00, 0x00, 0x00, 0x6c, 0x00,
    0x1e, 0xef, 0x74, 0xd0, 0x00, 0x00, 0x97, 0x1f, 0x30, 0x00, 0x09, 0x70, 0x7d, 0x30, 0x06, 0xe4,
    0x00, 0x6c, 0xee, 0xa3, 0x00, 0xf2, 0x00, 0x07, 0xaf, 0x20, 0x00, 0x7a, 0xf2, 0x00, 0x07, 0xaf,
    0x20, 0x00, 0x7a, 0xfe, 0xee, 0xef, 0xaf, 0x20, 0x00, 0x7a, 0xf2, 0x00, 0x07, 0xaf, 0x20, 0x00,
    0x7a, 0xf2, 0x00, 0x07, 0xa0, 0xd4, 0xd4, 0xd4, 0xd4, 0xd4, 0xd4, 0xd4, 0xd4, 0xd4, 0x00, 0x8e,
    0xf2, 0x00, 0x00, 0xf2, 0x00, 0x00, 0xf2, 0x00, 0x00, 0xf2, 0x00, 0x00, 0xf2, 0x00, 0x00, 0xf2,
    0x00, 0x00, 0xf1, 0x99, 0x05, 0xd0, 0x2b, 0xec, 0x30, 0xf2, 0x00, 0x5d, 0x1f, 0x20, 0x4d, 0x20,
    0xf2, 0x3d, 0x30, 0x0f, 0x3d, 0x40, 0x00, 0xfd, 0xe5, 0x00, 0x0f, 0x43, 0xe3, 0x00, 0xf2, 0x06,
    0xd1, 0x0f, 0x20, 0x0a, 0xa0, 0xf2, 0x00, 0x1d, 0x70, 0xf2, 0x00, 0x00, 0xf2, 0x00, 0x00, 0xf2,
    0x00, 0x00, 0xf2, 0x00, 0x00, 0xf2, 0x00, 0x00, 0xf2, 0x00, 0x00, 0xf2, 0x00, 0x00, 0xf2, 0x00,
    0x00, 0xfe, 0xee, 0xe4, 0xf9, 0x00, 0x00, 0x9f, 0xed, 0x00, 0x00, 0xde, 0xf9, 0x50, 0x04, 0x9f,
    0xf4, 0xa0, 0x09, 0x4f, 0xf0, 0xd1, 0x0d, 0x0f, 0xf0, 0x95, 0x49, 0x0f, 0xf0, 0x4a, 0x94, 0x0f,
    0xf0, 0x0c, 0xc0, 0x0f, 0xf0, 0x08, 0x90, 0x0f, 0xf8, 0x00, 0x05, 0xae, 0xd2, 0x00, 0x5a, 0xf5,
    0xb0, 0x05, 0xaf, 0x0c, 0x40, 0x5a, 0xf0, 0x3c, 0x05, 0xaf, 0x00, 0xa6, 0x5a, 0xf0, 0x02, 0xd6,
    0xaf, 0x00, 0x08, 0xca, 0xf0, 0x00, 0x1d, 0xa0, 0x00, 0x7d, 0xee, 0x91, 0x00, 0x9c, 0x30, 0x19,
    0xd0, 0x2f, 0x20, 0x00, 0x0c, 0x65, 0xc0, 0x00, 0x00, 0x8a, 0x6b, 0x00, 0x00, 0x06, 0xb5, 0xd0,
    0x00, 0x00, 0x8a, 0x1f, 0x30, 0x00, 0x0c, 0x60, 0x8c, 0x30, 0x19, 0xc0, 0x00, 0x6d, 0xed, 0x91,
    0x00, 0xfe, 0xde, 0xc4, 0x0f, 0x20, 0x04, 0xe1, 0xf2, 0x00, 0x0c, 0x5f, 0x20, 0x00, 0xd4, 0xf2,
    0x00, 0x6e, 0x1f, 0xed, 0xdb, 0x30, 0xf2, 0x00, 0x00, 0x0f, 0x20, 0x00, 0x00, 0xf2, 0x00, 0x00,
    0x00, 0x00, 0x7d, 0xee, 0x91, 0x00, 0x9c, 0x30, 0x19, 0xd0, 0x2f, 0x20, 0x00, 0x0c, 0x65, 0xc0,
    0x00, 0x00, 0x8a, 0x6b, 0x00, 0x00, 0x06, 0xb5, 0xd0, 0x00, 0x00, 0x89, 0x1f, 0x30, 0x00, 0x0c,
    0x60, 0x8c, 0x30, 0x19, 0xc0, 0x00, 0x7d, 0xee, 0x91, 0x00, 0x00, 0x07, 0xb0, 0x00, 0x00, 0x00,
    0x0a, 0xd9, 0x00, 0xfe, 0xdd, 0xd9, 0x1f, 0x20, 0x01, 0xa8, 0xf2, 0x00, 0x06, 0xbf, 0x20, 0x02,
    0xc7, 0xfe, 0xde, 0xe7, 0x0f, 0x20, 0x1e, 0x30, 0xf2, 0x00, 0x7b, 0x0f, 0x20, 0x01, 0xe4, 0xf2,
    0x00, 0x07, 0xc0, 0x03, 0xbc, 0xdc, 0x50, 0x0d, 0x30, 0x04, 0xe1, 0x0f, 0x40, 0x00, 0x00, 0x07,
    0xea, 0x62, 0x00, 0x00, 0x26, 0xae, 0x90, 0x00, 0x00, 0x01, 0xd4, 0x13, 0x00, 0x00, 0xb6, 0x3e,
    0x40, 0x04, 0xe2, 0x05, 0xcd, 0xdc, 0x40, 0xae, 0xef, 0xee, 0xe1, 0x00, 0x0d, 0x30, 0x00, 0x00,
    0x0d, 0x30, 0x00, 0x00, 0x0d, 0x30, 0x00, 0x00, 0x0d, 0x30, 0x00, 0x00, 0x0d, 0x30, 0x00, 0x00,
    0x0d, 0x30, 0x00, 0x00, 0x0d, 0x30, 0x00, 0x00, 0x0d, 0x30, 0x00, 0x1f, 0x10, 0x00, 0x6b, 0x1f,
    0x10, 0x00, 0x6b, 0x1f, 0x10, 0x00, 0x6b, 0x1f, 0x10, 0x00, 0x6b, 0x1f, 0x10, 0x00, 0x6b, 0x1f,
    0x10, 0x00, 0x6b, 0x0e, 0x30, 0x00, 0x89, 0x09, 0xb1, 0x04, 0xe3, 0x01, 0x8e, 0xec, 0x50, 0xc6,
    0x00, 0x00, 0x6b, 0x6c, 0x00, 0x00, 0xb6, 0x1e, 0x20, 0x02, 0xe1, 0x0a, 0x70, 0x07, 0xa0, 0x04,
    0xd0, 0x0c, 0x40, 0x00, 0xd3, 0x2d, 0x00, 0x00, 0x88, 0x88, 0x00, 0x00, 0x2d, 0xc2, 0x00, 0x00,
    0x0c, 0xb0, 0x00, 0xc5, 0x00, 0x0e, 0x50, 0x00, 0xf2, 0x89, 0x00, 0x4d, 0x90, 0x04, 0xd0, 0x4d,
    0x00, 0x77, 0xd0, 0x08, 0x90, 0x1f, 0x20, 0xb3, 0xd1, 0x0c, 0x50, 0x0b, 0x60, 0xd0, 0x95, 0x1f,
    0x10, 0x07, 0x94, 0xa0, 0x59, 0x4c, 0x00, 0x03, 0xd7, 0x70, 0x2c, 0x88, 0x00, 0x00, 0xec, 0x30,
    0x0d, 0xc4, 0x00, 0x00, 0xae, 0x00, 0x09, 0xe0, 0x00, 0x3e, 0x20, 0x01, 0xe3, 0x07, 0xb0, 0x0a,
    0x80, 0x00, 0xc6, 0x4d, 0x00, 0x00, 0x3e, 0xd3, 0x00, 0x00, 0x0c, 0xd0, 0x00, 0x00, 0x6b, 0xa7,
    0x00, 0x02, 0xe2, 0x2e, 0x20, 0x0b, 0x70, 0x07, 0xc0, 0x6c, 0x00, 0x00, 0xc6, 0x6c, 0x00, 0x00,
    0xc6, 0x0b, 0x70, 0x07, 0xb0, 0x02, 0xe2, 0x2e, 0x20, 0x00, 0x6c, 0xb6, 0x00, 0x00, 0x0b, 0xb0,
    0x00, 0x00, 0x08, 0x80, 0x00, 0x00, 0x08, 0x80, 0x00, 0x00, 0x08, 0x80, 0x00, 0x00, 0x08, 0x80,
    0x00, 0x3e, 0xee, 0xef, 0xa0, 0x00, 0x01, 0xe3, 0x00, 0x00, 0xa8, 0x00, 0x00, 0x6c, 0x00, 0x00,
    0x2e, 0x30, 0x00, 0x0c, 0x70, 0x00, 0x07, 0xb0, 0x00, 0x03, 0xe2, 0x00, 0x00, 0x9f, 0xee, 0xee,
    0xd0, 0x2f, 0xb3, 0x2d, 0x00, 0x2d, 0x00, 0x2d, 0x00, 0x2d, 0x00, 0x2d, 0x00, 0x2d, 0x00, 0x2d,
    0x00, 0x2d, 0x00, 0x2d, 0x00, 0x2f, 0xb3, 0xd1, 0x00, 0x95, 0x00, 0x59, 0x00, 0x1d, 0x00, 0x0c,
    0x20, 0x08, 0x60, 0x04, 0xa0, 0x01, 0xd0, 0x00, 0xb3, 0xad, 0x70, 0x87, 0x08, 0x70, 0x87, 0x08,
    0x70, 0x87, 0x08, 0x70, 0x87, 0x08, 0x70, 0x87, 0xad, 0x70, 0x01, 0xda, 0x00, 0x09, 0x5b, 0x30,
    0x2c, 0x03, 0xb0, 0xa4, 0x00, 0xa5, 0x2c, 0xcc, 0xcc, 0xc9, 0x2d, 0x30, 0x2a, 0x06, 0xcc, 0xb2,
    0x01, 0xe1, 0x08, 0x90, 0x00, 0x00, 0x5b, 0x00, 0x8c, 0xbc, 0xb0, 0x5c, 0x00, 0x6b, 0x06, 0xa0,
    0x1b, 0xc0, 0x1c, 0xca, 0x3d, 0x70, 0x3d, 0x00, 0x00, 0x03, 0xd0, 0x00, 0x00, 0x3d, 0x8c, 0xd4,
    0x03, 0xf5, 0x05, 0xd0, 0x3e, 0x00, 0x0f, 0x13, 0xd0, 0x00, 0xe2, 0x3e, 0x00, 0x0f, 0x13, 0xf4,
    0x05, 0xc0, 0x3c, 0x8c, 0xc3, 0x00, 0x05, 0xcd, 0xa1, 0x1e, 0x10, 0xa7, 0x6a, 0x00, 0x00, 0x79,
    0x00, 0x00, 0x6b, 0x00, 0x00, 0x1e, 0x20, 0x98, 0x05, 0xcd, 0xa1, 0x00, 0x00, 0x3d, 0x00, 0x00,
    0x3d, 0x07, 0xdb, 0x7d, 0x2e, 0x10, 0x9d, 0x6a, 0x00, 0x4d, 0x79, 0x00, 0x3d, 0x6a, 0x00, 0x4d,
    0x3e, 0x10, 0xad, 0x08, 0xdc, 0x7d, 0x04, 0xcc, 0xb2, 0x01, 0xe2, 0x06, 0xb0, 0x6b, 0x00, 0x1f,
    0x07, 0xec, 0xcc, 0xc1, 0x5b, 0x00, 0x00, 0x01, 0xe2, 0x04, 0xb0, 0x04, 0xcc, 0xc3, 0x00, 0x09,
    0xd4, 0x0e, 0x20, 0xaf, 0xc4, 0x0e, 0x20, 0x0e, 0x20, 0x0e, 0x20, 0x0e, 0x20, 0x0e, 0x20, 0x0e,
    0x20, 0x07, 0xdb, 0x6d, 0x3e, 0x10, 0xad, 0x6a, 0x00, 0x5d, 0x79, 0x00, 0x3d, 0x6a, 0x00, 0x5d,
    0x3e, 0x10, 0xad, 0x08, 0xdb, 0x6c, 0x14, 0x00, 0x79, 0x09, 0xdc, 0xb2, 0x3d, 0x00, 0x00, 0x3d,
    0x00, 0x00, 0x3d, 0x7c, 0xd4, 0x3f, 0x50, 0x6c, 0x3e, 0x00, 0x3d, 0x3d, 0x00, 0x3d, 0x3d, 0x00,
    0x3d, 0x3d, 0x00, 0x3d, 0x3d, 0x00, 0x3d, 0x3d, 0x00, 0x3d, 0x3d, 0x3d, 0x3d, 0x3d, 0x3d, 0x3d,
    0x03, 0xd0, 0x00, 0x03, 0xd0, 0x3d, 0x03, 0xd0, 0x3d, 0x03, 0xd0, 0x3d, 0x03, 0xd0, 0x4c, 0x4e,
    0x70, 0x3d, 0x00, 0x00, 0x3d, 0x00, 0x00, 0x3d, 0x00, 0xb7, 0x3d, 0x09, 0x90, 0x3d, 0x6b, 0x00,
    0x3e, 0xea, 0x00, 0x3e, 0x2d, 0x50, 0x3d, 0x03, 0xe1, 0x3d, 0x00, 0x8a, 0x3d, 0x3d, 0x3d, 0x3d,
    0x3d, 0x3d, 0x3d, 0x3d, 0x3d, 0x3c, 0x8c, 0xc3, 0xbd, 0x90, 0x3f, 0x40, 0xac, 0x11, 0xe1, 0x3e,
    0x00, 0x89, 0x00, 0xd3, 0x3d, 0x00, 0x88, 0x00, 0xd3, 0x3d, 0x00, 0x88, 0x00, 0xd3, 0x3d, 0x00,
    0x88, 0x00, 0xd3, 0x3d, 0x00, 0x88, 0x00, 0xd3, 0x3c, 0x7c, 0xd4, 0x3f, 0x50, 0x6c, 0x3e, 0x00,
    0x3d, 0x3d, 0x00, 0x3d, 0x3d, 0x00, 0x3d, 0x3d, 0x00, 0x3d, 0x3d, 0x00, 0x3d, 0x05, 0xcc, 0xb2,
    0x02, 0xe2, 0x06, 0xc0, 0x6b, 0x00, 0x0f, 0x17, 0x90, 0x00, 0xe2, 0x6b, 0x00, 0x1f, 0x12, 0xe2,
    0x06, 0xb0, 0x05, 0xcc, 0xb2, 0x00, 0x3c, 0x8c, 0xd4, 0x03, 0xf5, 0x05, 0xd0, 0x3e, 0x00, 0x0f,
    0x13, 0xd0, 0x00, 0xe2, 0x3e, 0x00, 0x0f, 0x13, 0xf4, 0x05, 0xc0, 0x3d, 0x8c, 0xc3, 0x03, 0xd0,
    0x00, 0x00, 0x3d, 0x00, 0x00, 0x00, 0x07, 0xdb, 0x7d, 0x2e, 0x10, 0x9d, 0x6a, 0x00, 0x4d, 0x79,
    0x00, 0x3d, 0x6a, 0x00, 0x4d, 0x3e, 0x10, 0xad, 0x08, 0xdc, 0x7d, 0x00, 0x00, 0x3d, 0x00, 0x00,
    0x3d, 0x3c, 0xac, 0x3e, 0x60, 0x3f, 0x00, 0x3d, 0x00, 0x3d, 0x00, 0x3d, 0x00, 0x3d, 0x00, 0x0a,
    0xcc, 0xa1, 0x5b, 0x00, 0x73, 0x3e, 0x51, 0x00, 0x05, 0xbe, 0x91, 0x00, 0x01, 0xb7, 0x66, 0x00,
    0x97, 0x2b, 0xcc, 0xa1, 0x0c, 0x00, 0x0e, 0x00, 0xaf, 0xc2, 0x1f, 0x00, 0x1f, 0x00, 0x1f, 0x00,
    0x1f, 0x00, 0x1f, 0x00, 0x0b, 0xd3, 0x3d, 0x00, 0x3d, 0x3d, 0x00, 0x3d, 0x3d, 0x00, 0x3d, 0x3d,
    0x00, 0x3d, 0x3d, 0x00, 0x4d, 0x2e, 0x10, 0x9d, 0x08, 0xdc, 0x6d, 0xc5, 0x00, 0x5c, 0x79, 0x00,
    0x97, 0x2e, 0x00, 0xe2, 0x0c, 0x34, 0xc0, 0x07, 0x88, 0x70, 0x02, 0xcd, 0x20, 0x00, 0xcb, 0x00,
    0xd2, 0x05, 0xf1, 0x07, 0x9a, 0x50, 0x9b, 0x40, 0xa5, 0x69, 0x0c, 0x67, 0x0d, 0x12, 0xc1, 0xc2,
    0xb2, 0xc0, 0x0d, 0x58, 0x0c, 0x68, 0x00, 0x9b, 0x50, 0xab, 0x40, 0x05, 0xf1, 0x07, 0xf0, 0x00,
    0x7a, 0x00, 0xb6, 0x0c, 0x45, 0xc0, 0x03, 0xcd, 0x30, 0x00, 0xcb, 0x00, 0x04, 0xbc, 0x40, 0x1d,
    0x33, 0xd1, 0x88, 0x00, 0x98, 0xc5, 0x00, 0x4c, 0x6a, 0x00, 0x97, 0x1e, 0x10, 0xd2, 0x0b, 0x53,
    0xb0, 0x05, 0xa8, 0x60, 0x01, 0xdc, 0x10, 0x00, 0x9b, 0x00, 0x01, 0xc4, 0x00, 0x7d, 0x70, 0x00,
    0x4c, 0xcc, 0xf4, 0x00, 0x06, 0xc0, 0x00, 0x2e, 0x30, 0x00, 0xb8, 0x00, 0x06, 0xc0, 0x00, 0x2e,
    0x30, 0x00, 0x8e, 0xcc, 0xc5, 0x03, 0xd9, 0x08, 0x80, 0x08, 0x70, 0x08, 0x70, 0x1c, 0x40, 0xab,
    0x00, 0x0b, 0x50, 0x08, 0x70, 0x08, 0x70, 0x08, 0x80, 0x02, 0xd9, 0xe1, 0xe1, 0xe1, 0xe1, 0xe1,
    0xe1, 0xe1, 0xe1, 0xe1, 0xe1, 0xe1, 0xe1, 0x9d, 0x20, 0x08, 0x70, 0x07, 0x80, 0x07, 0x80, 0x05,
    0xc1, 0x00, 0xca, 0x06, 0xa0, 0x07, 0x80, 0x07, 0x80, 0x08, 0x70, 0x9d, 0x20, 0x3c, 0xc7, 0x11,
    0x55, 0x10, 0x6c, 0xc3, 0x89, 0x00, 0x76, 0x77, 0x77, 0x87, 0x88, 0x88, 0x98, 0x00, 0x03, 0x00,
    0x00, 0x2c, 0x30, 0x07, 0xcd, 0xd6, 0x0e, 0x1b, 0x37, 0x2e, 0x0b, 0x00, 0x2e, 0x0b, 0x00, 0x0e,
    0x3b, 0x3b, 0x05, 0xde, 0xd5, 0x00, 0x1c, 0x10, 0x00, 0x02, 0x00, 0x01, 0xad, 0xd6, 0x00, 0x6a,
    0x03, 0x70, 0x08, 0x70, 0x00, 0x00, 0x87, 0x00, 0x00, 0x7d, 0xdb, 0xa0, 0x00, 0x87, 0x00, 0x00,
    0x0a, 0x60, 0x00, 0x02, 0xd1, 0x00, 0x95, 0x9e, 0xdd, 0xeb, 0x10, 0x2c, 0xce, 0xbb, 0x0d, 0x30,
    0x7a, 0x2b, 0x00, 0x1d, 0x1d, 0x30, 0x7a, 0x2c, 0xce, 0xbb, 0xb7, 0x00, 0x0b, 0x62, 0xe1, 0x05,
    0xb0, 0x07, 0x91, 0xd2, 0x00, 0x0c, 0xb8, 0x00, 0x5b, 0xce, 0xbb, 0x10, 0x03, 0xd0, 0x00, 0x5b,
    0xcf, 0xbb, 0x10, 0x03, 0xd0, 0x00, 0x00, 0x3d, 0x00, 0x00, 0xe1, 0xe1, 0xe1, 0xe1, 0xe1, 0x00,
    0x00, 0xe1, 0xe1, 0xe1, 0xe1, 0xe1, 0x05, 0xcb, 0xc4, 0x0e, 0x10, 0x27, 0x0b, 0x82, 0x00, 0x04,
    0xcb, 0xc4, 0x1d, 0x00, 0x2d, 0x0d, 0x50, 0x3c, 0x02, 0x9d, 0xe3, 0x00, 0x00, 0x6c, 0x29, 0x00,
    0x2d, 0x08, 0xcb, 0xc4, 0x10, 0x01, 0xb4, 0x68, 0x00, 0x79, 0x89, 0x60, 0x00, 0x93, 0x00, 0x04,
    0x70, 0x54, 0x2a, 0x9a, 0x17, 0x38, 0x0a, 0x20, 0x32, 0x18, 0x80, 0xb0, 0x00, 0x00, 0x88, 0x0a,
    0x20, 0x33, 0x18, 0x54, 0x2a, 0xaa, 0x17, 0x30, 0x93, 0x00, 0x04, 0x70, 0x00, 0x78, 0x89, 0x60,
    0x00, 0x5a, 0xa6, 0x00, 0x00, 0xc0, 0x6a, 0x8d, 0x0c, 0x22, 0xd0, 0x7b, 0x8b, 0x50, 0x01, 0xd3,
    0x4c, 0x10, 0xc5, 0x2d, 0x20, 0x7a, 0x0b, 0x60, 0x01, 0xc5, 0x3d, 0x20, 0x01, 0xd3, 0x4c, 0x10,
    0x5d, 0xdd, 0xde, 0x60, 0x00, 0x00, 0x76, 0x00, 0x00, 0x07, 0x60, 0x00, 0x79, 0x89, 0x60, 0x00,
    0x93, 0x00, 0x04, 0x70, 0x54, 0x4c, 0x9a, 0x17, 0x38, 0x04, 0x70, 0xa3, 0x18, 0x80, 0x4c, 0xb7,
    0x00, 0x88, 0x04, 0x72, 0xa0, 0x18, 0x54, 0x47, 0x0a, 0x37, 0x30, 0x93, 0x00, 0x04, 0x70, 0x00,
    0x78, 0x89, 0x60, 0x00, 0x18, 0x88, 0x88, 0x86, 0x09, 0x98, 0x36, 0x09, 0x09, 0xa8, 0x00, 0x13,
    0x00, 0x00, 0x02, 0xb0, 0x00, 0x00, 0x2b, 0x00, 0x08, 0xdd, 0xed, 0xd3, 0x00, 0x2b, 0x00, 0x00,
    0x02, 0xb0, 0x00, 0x00, 0x02, 0x00, 0x08, 0xdd, 0xdd, 0xd3, 0x4b, 0xb5, 0x41, 0x3a, 0x01, 0xa3,
    0x2b, 0x20, 0xbb, 0xa8, 0x6a, 0xb5, 0x00, 0x58, 0x05, 0xb4, 0x00, 0x2b, 0x7a, 0xb5, 0x0a, 0x85,
    0x80, 0x3d, 0x00, 0x3d, 0x03, 0xd0, 0x03, 0xd0, 0x3d, 0x00, 0x3d, 0x03, 0xd0, 0x03, 0xd0, 0x3d,
    0x00, 0x4d, 0x03, 0xf2, 0x09, 0xd0, 0x3e, 0xcc, 0x6d, 0x83, 0xd0, 0x00, 0x00, 0x3d, 0x00, 0x00,
    0x00, 0x0a, 0xef, 0xfe, 0x5f, 0xf4, 0x73, 0x7f, 0xf4, 0x73, 0x5f, 0xf4, 0x73, 0x0a, 0xf4, 0x73,
    0x00, 0x64, 0x73, 0x00, 0x64, 0x73, 0x00, 0x64, 0x73, 0x00, 0x64, 0x73, 0x00, 0x64, 0x73, 0x00,
    0x64, 0x73, 0x98, 0x32, 0x0d, 0x80, 0x2c, 0x29, 0x60, 0x08, 0x70, 0x14, 0x70, 0x04, 0x70, 0x04,
    0x70, 0x5b, 0xc7, 0x3b, 0xa7, 0x0a, 0x30, 0xb1, 0xc1, 0x0a, 0x3a, 0x30, 0xb1, 0x3b, 0xa7, 0x00,
    0x4c, 0x17, 0x90, 0x00, 0x6b, 0x0a, 0x70, 0x00, 0xb6, 0x1e, 0x20, 0x6b, 0x0a, 0x80, 0x4c, 0x17,
    0xa0, 0x00, 0x0a, 0x50, 0x00, 0x2b, 0x00, 0x01, 0x75, 0x00, 0x0a, 0x30, 0x00, 0x07, 0x50, 0x04,
    0x90, 0x00, 0x00, 0x75, 0x00, 0xb1, 0x00, 0x00, 0x6c, 0xb6, 0x67, 0x00, 0x75, 0x00, 0x00, 0x1c,
    0x00, 0x48, 0x60, 0x00, 0x08, 0x50, 0x28, 0x46, 0x00, 0x02, 0xb0, 0x08, 0x89, 0xa1, 0x00, 0xa3,
    0x00, 0x00, 0x36, 0x00, 0x0a, 0x50, 0x00, 0x2b, 0x00, 0x17, 0x50, 0x00, 0xa3, 0x00, 0x07, 0x50,
    0x04, 0x90, 0x00, 0x07, 0x50, 0x0b, 0x10, 0x00, 0x6c, 0xb6, 0x67, 0x5b, 0xb4, 0x00, 0x01, 0xc0,
    0x51, 0x48, 0x00, 0x08, 0x50, 0x02, 0xb2, 0x00, 0x2b, 0x00, 0x3b, 0x20, 0x00, 0xa3, 0x00, 0xcb,
    0xa7, 0x3b, 0xa8, 0x00, 0x1b, 0x00, 0x00, 0x02, 0xb0, 0x08, 0x40, 0x00, 0x02, 0xb7, 0x02, 0xb0,
    0x00, 0x00, 0x00, 0xd0, 0xa3, 0x00, 0x00, 0x4b, 0xa9, 0x49, 0x00, 0x75, 0x00, 0x00, 0x0c, 0x10,
    0x48, 0x60, 0x00, 0x06, 0x70, 0x28, 0x46, 0x00, 0x01, 0xc0, 0x08, 0x89, 0xa1, 0x00, 0x95, 0x00,
    0x00, 0x36, 0x00, 0x00, 0x0b, 0x70, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0c, 0x50, 0x00, 0x07, 0xc0,
    0x00, 0x07, 0xc1, 0x00, 0x01, 0xe1, 0x00, 0x00, 0x3d, 0x00, 0x04, 0x31, 0xe5, 0x03, 0xe3, 0x04,
    0xce, 0xd5, 0x00, 0x00, 0x3e, 0x30, 0x00, 0x00, 0x03, 0xb0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x0c, 0xd0, 0x00, 0x00, 0x3c, 0xc3, 0x00, 0x00, 0x87, 0x69, 0x00, 0x00, 0xd1, 0x1d, 0x00, 0x04,
    0xa0, 0x09, 0x50, 0x0a, 0xdd, 0xdd, 0xa0, 0x1e, 0x00, 0x00, 0xd1, 0x6a, 0x00, 0x00, 0x96, 0xc5,
    0x00, 0x00, 0x5c, 0x00, 0x00, 0xd6, 0x00, 0x00, 0x08, 0x60, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x0c, 0xd0, 0x00, 0x00, 0x3c, 0xc3, 0x00, 0x00, 0x87, 0x69, 0x00, 0x00, 0xd1, 0x1d, 0x00, 0x04,
    0xa0, 0x09, 0x50, 0x0a, 0xdd, 0xdd, 0xa0, 0x1e, 0x00, 0x00, 0xd1, 0x6a, 0x00, 0x00, 0x96, 0xc5,
    0x00, 0x00, 0x5c, 0x00, 0x1d, 0xd1, 0x00, 0x00, 0x95, 0x5a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x0c, 0xd0, 0x00, 0x00, 0x3c, 0xc3, 0x00, 0x00, 0x87, 0x69, 0x00, 0x00, 0xd1, 0x1d, 0x00, 0x04,
    0xa0, 0x09, 0x50, 0x0a, 0xdd, 0xdd, 0xa0, 0x1e, 0x00, 0x00, 0xd1, 0x6a, 0x00, 0x00, 0x96, 0xc5,
    0x00, 0x00, 0x5c, 0x00, 0x9c, 0x28, 0x10, 0x01, 0x92, 0xca, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x0c, 0xd0, 0x00, 0x00, 0x3c, 0xc3, 0x00, 0x00, 0x87, 0x69, 0x00, 0x00, 0xd1, 0x1d, 0x00, 0x04,
    0xa0, 0x09, 0x50, 0x0a, 0xdd, 0xdd, 0xa0, 0x1e, 0x00, 0x00, 0xd1, 0x6a, 0x00, 0x00, 0x96, 0xc5,
    0x00, 0x00, 0x5c, 0x00, 0x10, 0x01, 0x00, 0x00, 0x96, 0x4a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x0c, 0xd0, 0x00, 0x00, 0x3c, 0xc3, 0x00, 0x00, 0x87, 0x69, 0x00, 0x00, 0xd1, 0x1d, 0x00, 0x04,
    0xa0, 0x09, 0x50, 0x0a, 0xdd, 0xdd, 0xa0, 0x1e, 0x00, 0x00, 0xd1, 0x6a, 0x00, 0x00, 0x96, 0xc5,
    0x00, 0x00, 0x5c, 0x00, 0x04, 0x40, 0x00, 0x00, 0x49, 0x94, 0x00, 0x00, 0x56, 0x65, 0x00, 0x00,
    0x0f, 0xf0, 0x00, 0x00, 0x3c, 0xc3, 0x00, 0x00, 0x87, 0x69, 0x00, 0x00, 0xd1, 0x1d, 0x00, 0x04,
    0xa0, 0x09, 0x50, 0x0a, 0xdd, 0xdd, 0xa0, 0x1e, 0x00, 0x00, 0xd1, 0x6a, 0x00, 0x00, 0x96, 0xc5,
    0x00, 0x00, 0x5c, 0x00, 0x01, 0xee, 0xfe, 0xee, 0xe3, 0x00, 0x08, 0x85, 0xc0, 0x00, 0x00, 0x00,
    0x1d, 0x15, 0xc0, 0x00, 0x00, 0x00, 0x69, 0x05, 0xc0, 0x00, 0x00, 0x00, 0xc2, 0x05, 0xfe, 0xee,
    0xc0, 0x05, 0xed, 0xde, 0xc0, 0x00, 0x00, 0x0b, 0x40, 0x05, 0xc0, 0x00, 0x00, 0x3d, 0x00, 0x05,
    0xc0, 0x00, 0x00, 0xa7, 0x00, 0x05, 0xfe, 0xee, 0xe7, 0x00, 0x7d, 0xee, 0xa2, 0x08, 0xd3, 0x01,
    0x7c, 0x1f, 0x30, 0x00, 0x00, 0x5d, 0x00, 0x00, 0x00, 0x6c, 0x00, 0x00, 0x00, 0x4d, 0x00, 0x00,
    0x00, 0x1f, 0x40, 0x00, 0x00, 0x08, 0xd3, 0x00, 0x6c, 0x00, 0x6d, 0xed, 0xa2, 0x00, 0x00, 0xd8,
    0x00, 0x00, 0x00, 0x2c, 0x00, 0x00, 0x03, 0xa6, 0x00, 0x04, 0xe2, 0x00, 0x00, 0x04, 0xa0, 0x00,
    0x00, 0x00, 0x00, 0x0f, 0xee, 0xee, 0xe3, 0xf2, 0x00, 0x00, 0x0f, 0x20, 0x00, 0x00, 0xf2, 0x00,
    0x00, 0x0f, 0xee, 0xee, 0xc0, 0xf2, 0x00, 0x00, 0x0f, 0x20, 0x00, 0x00, 0xf2, 0x00, 0x00, 0x0f,
    0xee, 0xee, 0xe7, 0x00, 0x0c, 0x60, 0x00, 0x08, 0x60, 0x00, 0x00, 0x00, 0x00, 0x0f, 0xee, 0xee,
    0xe3, 0xf2, 0x00, 0x00, 0x0f, 0x20, 0x00, 0x00, 0xf2, 0x00, 0x00, 0x0f, 0xee, 0xee, 0xc0, 0xf2,
    0x00, 0x00, 0x0f, 0x20, 0x00, 0x00, 0xf2, 0x00, 0x00, 0x0f, 0xee, 0xee, 0xe7, 0x00, 0xce, 0x20,
    0x00, 0x87, 0x3b, 0x00, 0x00, 0x00, 0x00, 0x0f, 0xee, 0xee, 0xe3, 0xf2, 0x00, 0x00, 0x0f, 0x20,
    0x00, 0x00, 0xf2, 0x00, 0x00, 0x0f, 0xee, 0xee, 0xc0, 0xf2, 0x00, 0x00, 0x0f, 0x20, 0x00, 0x00,
    0xf2, 0x00, 0x00, 0x0f, 0xee, 0xee, 0xe7, 0x01, 0x00, 0x10, 0x00, 0x87, 0x3b, 0x00, 0x00, 0x00,
    0x00, 0x0f, 0xee, 0xee, 0xe3, 0xf2, 0x00, 0x00, 0x0f, 0x20, 0x00, 0x00, 0xf2, 0x00, 0x00, 0x0f,
    0xee, 0xee, 0xc0, 0xf2, 0x00, 0x00, 0x0f, 0x20, 0x00, 0x00, 0xf2, 0x00, 0x00, 0x0f, 0xee, 0xee,
    0xe7, 0xa9, 0x00, 0x95, 0x00, 0x00, 0xd4, 0x0d, 0x40, 0xd4, 0x0d, 0x40, 0xd4, 0x0d, 0x40, 0xd4,
    0x0d, 0x40, 0xd4, 0x04, 0xd2, 0x1b, 0x20, 0x00, 0x00, 0x0d, 0x40, 0x0d, 0x40, 0x0d, 0x40, 0x0d,
    0x40, 0x0d, 0x40, 0x0d, 0x40, 0x0d, 0x40, 0x0d, 0x40, 0x0d, 0x40, 0x04, 0xfa, 0x01, 0xb3, 0x95,
    0x00, 0x00, 0x00, 0x0d, 0x40, 0x00, 0xd4, 0x00, 0x0d, 0x40, 0x00, 0xd4, 0x00, 0x0d, 0x40, 0x00,
    0xd4, 0x00, 0x0d, 0x40, 0x00, 0xd4, 0x00, 0x0d, 0x40, 0x10, 0x10, 0xe0, 0xa5, 0x00, 0x00, 0x0d,
    0x40, 0x0d, 0x40, 0x0d, 0x40, 0x0d, 0x40, 0x0d, 0x40, 0x0d, 0x40, 0x0d, 0x40, 0x0d, 0x40, 0x0d,
    0x40, 0x0f, 0xed, 0xeb, 0x30, 0x00, 0xf2, 0x00, 0x6e, 0x30, 0x0f, 0x20, 0x00, 0x7b, 0x00, 0xf2,
    0x00, 0x02, 0xf0, 0xdf, 0xee, 0x70, 0x1f, 0x10, 0xf2, 0x00, 0x02, 0xf0, 0x0f, 0x20, 0x00, 0x7b,
    0x00, 0xf2, 0x00, 0x5e, 0x30, 0x0f, 0xed, 0xeb, 0x30, 0x00, 0x04, 0xd6, 0x26, 0x00, 0x90, 0x8d,
    0x20, 0x00, 0x00, 0x00, 0x0f, 0x80, 0x00, 0x5a, 0xed, 0x20, 0x05, 0xaf, 0x5b, 0x00, 0x5a, 0xf0,
    0xc4, 0x05, 0xaf, 0x03, 0xc0, 0x5a, 0xf0, 0x0a, 0x65, 0xaf, 0x00, 0x2d, 0x6a, 0xf0, 0x00, 0x8c,
    0xaf, 0x00, 0x01, 0xda, 0x00, 0x08, 0xb0, 0x00, 0x00, 0x00, 0x08, 0x60, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x07, 0xde, 0xe9, 0x10, 0x09, 0xc3, 0x01, 0x9d, 0x02, 0xf2, 0x00, 0x00, 0xc6, 0x5c,
    0x00, 0x00, 0x08, 0xa6, 0xb0, 0x00, 0x00, 0x6b, 0x5d, 0x00, 0x00, 0x08, 0xa1, 0xf3, 0x00, 0x00,
    0xc6, 0x08, 0xc3, 0x01, 0x9c, 0x00, 0x06, 0xde, 0xd9, 0x10, 0x00, 0x00, 0x7c, 0x10, 0x00, 0x00,
    0x2b, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0xde, 0xe9, 0x10, 0x09, 0xc3, 0x01, 0x9d,
    0x02, 0xf2, 0x00, 0x00, 0xc6, 0x5c, 0x00, 0x00, 0x08, 0xa6, 0xb0, 0x00, 0x00, 0x6b, 0x5d, 0x00,
    0x00, 0x08, 0xa1, 0xf3, 0x00, 0x00, 0xc6, 0x08, 0xc3, 0x01, 0x9c, 0x00, 0x06, 0xde, 0xd9, 0x10,
    0x00, 0x04, 0xfa, 0x00, 0x00, 0x01, 0xb3, 0x96, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0xde,
    0xe9, 0x10, 0x09, 0xc3, 0x01, 0x9d, 0x02, 0xf2, 0x00, 0x00, 0xc6, 0x5c, 0x00, 0x00, 0x08, 0xa6,
    0xb0, 0x00, 0x00, 0x6b, 0x5d, 0x00, 0x00, 0x08, 0xa1, 0xf3, 0x00, 0x00, 0xc6, 0x08, 0xc3, 0x01,
    0x9c, 0x00, 0x06, 0xde, 0xd9, 0x10, 0x00, 0x2d, 0x81, 0x80, 0x00, 0x07, 0x26, 0xd4, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x07, 0xde, 0xe9, 0x10, 0x09, 0xc3, 0x01, 0x9d, 0x02, 0xf2, 0x00, 0x00,
    0xc6, 0x5c, 0x00, 0x00, 0x08, 0xa6, 0xb0, 0x00, 0x00, 0x6b, 0x5d, 0x00, 0x00, 0x08, 0xa1, 0xf3,
    0x00, 0x00, 0xc6, 0x08, 0xc3, 0x01, 0x9c, 0x00, 0x06, 0xde, 0xd9, 0x10, 0x00, 0x01, 0x01, 0x00,
    0x00, 0x00, 0xf0, 0xa4, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0xde, 0xe9, 0x10, 0x09, 0xc3,
    0x01, 0x9d, 0x02, 0xf2, 0x00, 0x00, 0xc6, 0x5c, 0x00, 0x00, 0x08, 0xa6, 0xb0, 0x00, 0x00, 0x6b,
    0x5d, 0x00, 0x00, 0x08, 0xa1, 0xf3, 0x00, 0x00, 0xc6, 0x08, 0xc3, 0x01, 0x9c, 0x00, 0x06, 0xde,
    0xd9, 0x10, 0xc3, 0x03, 0xc0, 0x3d, 0x5d, 0x30, 0x05, 0xf6, 0x00, 0x3d, 0x5d, 0x30, 0xc3, 0x03,
    0xc1, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x30, 0x07, 0xde, 0xd9, 0xc6, 0x09, 0xc3, 0x01,
    0xce, 0x12, 0xf2, 0x00, 0x5b, 0xc6, 0x5c, 0x00, 0x3d, 0x17, 0xa6, 0xb0, 0x1c, 0x40, 0x6b, 0x5c,
    0x0a, 0x70, 0x08, 0xa1, 0xf9, 0xa0, 0x00, 0xc6, 0x09, 0xf3, 0x01, 0x9c, 0x02, 0xd7, 0xde, 0xd9,
    0x10, 0x12, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0b, 0x80, 0x00, 0x00, 0x00, 0xb3, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x1f, 0x10, 0x00, 0x6b, 0x1f, 0x10, 0x00, 0x6b, 0x1f, 0x10, 0x00, 0x6b, 0x1f, 0x10,
    0x00, 0x6b, 0x1f, 0x10, 0x00, 0x6b, 0x1f, 0x10, 0x00, 0x6b, 0x0e, 0x30, 0x00, 0x89, 0x09, 0xb1,
    0x04, 0xe3, 0x01, 0x8e, 0xec, 0x50, 0x00, 0x00, 0xb7, 0x00, 0x00, 0x07, 0x80, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x1f, 0x10, 0x00, 0x6b, 0x1f, 0x10, 0x00, 0x6b, 0x1f, 0x10, 0x00, 0x6b, 0x1f, 0x10,
    0x00, 0x6b, 0x1f, 0x10, 0x00, 0x6b, 0x1f, 0x10, 0x00, 0x6b, 0x0e, 0x30, 0x00, 0x89, 0x09, 0xb1,
    0x04, 0xe3, 0x01, 0x8e, 0xec, 0x50, 0x00, 0x09, 0xf5, 0x00, 0x00, 0x59, 0x2b, 0x10, 0x00, 0x00,
    0x00, 0x00, 0x1f, 0x10, 0x00, 0x6b, 0x1f, 0x10, 0x00, 0x6b, 0x1f, 0x10, 0x00, 0x6b, 0x1f, 0x10,
    0x00, 0x6b, 0x1f, 0x10, 0x00, 0x6b, 0x1f, 0x10, 0x00, 0x6b, 0x0e, 0x30, 0x00, 0x89, 0x09, 0xb1,
    0x04, 0xe3, 0x01, 0x8e, 0xec, 0x50, 0x00, 0x01, 0x01, 0x00, 0x00, 0x5a, 0x0e, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x1f, 0x10, 0x00, 0x6b, 0x1f, 0x10, 0x00, 0x6b, 0x1f, 0x10, 0x00, 0x6b, 0x1f, 0x10,
    0x00, 0x6b, 0x1f, 0x10, 0x00, 0x6b, 0x1f, 0x10, 0x00, 0x6b, 0x0e, 0x30, 0x00, 0x89, 0x09, 0xb1,
    0x04, 0xe3, 0x01, 0x8e, 0xec, 0x50, 0x00, 0x01, 0xd5, 0x00, 0x00, 0x09, 0x50, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x6c, 0x00, 0x00, 0xc6, 0x0b, 0x70, 0x07, 0xb0, 0x02, 0xe2, 0x2e, 0x20, 0x00, 0x6c,
    0xb6, 0x00, 0x00, 0x0b, 0xb0, 0x00, 0x00, 0x08, 0x80, 0x00, 0x00, 0x08, 0x80, 0x00, 0x00, 0x08,
    0x80, 0x00, 0x00, 0x08, 0x80, 0x00, 0xf2, 0x00, 0x00, 0x0f, 0x20, 0x00, 0x00, 0xfd, 0xdd, 0xc5,
    0x0f, 0x20, 0x03, 0xe2, 0xf2, 0x00, 0x0c, 0x5f, 0x20, 0x03, 0xe2, 0xfd, 0xcd, 0xd5, 0x0f, 0x20,
    0x00, 0x00, 0xf2, 0x00, 0x00, 0x00, 0x04, 0xcc, 0xc5, 0x00, 0xe4, 0x02, 0xe0, 0x2e, 0x00, 0x4c,
    0x03, 0xd0, 0x2d, 0x20, 0x3d, 0x04, 0xd1, 0x03, 0xd0, 0x09, 0xd2, 0x3d, 0x00, 0x07, 0xb3, 0xd0,
    0x10, 0x4c, 0x3d, 0x0c, 0xdd, 0x40, 0x01, 0xc4, 0x00, 0x00, 0x01, 0xa1, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x6c, 0xcb, 0x20, 0x1e, 0x10, 0x89, 0x00, 0x00, 0x05, 0xb0, 0x08, 0xcb, 0xcb, 0x05, 0xc0,
    0x06, 0xb0, 0x6a, 0x01, 0xbc, 0x01, 0xcc, 0xa3, 0xd7, 0x00, 0x0a, 0x80, 0x00, 0x05, 0x80, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x6c, 0xcb, 0x20, 0x1e, 0x10, 0x89, 0x00, 0x00, 0x05, 0xb0, 0x08, 0xcb,
    0xcb, 0x05, 0xc0, 0x06, 0xb0, 0x6a, 0x01, 0xbc, 0x01, 0xcc, 0xa3, 0xd7, 0x00, 0xbe, 0x30, 0x00,
    0x77, 0x2b, 0x10, 0x00, 0x00, 0x00, 0x00, 0x6c, 0xcb, 0x20, 0x1e, 0x10, 0x89, 0x00, 0x00, 0x05,
    0xb0, 0x08, 0xcb, 0xcb, 0x05, 0xc0, 0x06, 0xb0, 0x6a, 0x01, 0xbc, 0x01, 0xcc, 0xa3, 0xd7, 0x04,
    0xd6, 0x26, 0x00, 0x91, 0x8d, 0x20, 0x00, 0x00, 0x00, 0x00, 0x6c, 0xcb, 0x20, 0x1e, 0x10, 0x89,
    0x00, 0x00, 0x05, 0xb0, 0x08, 0xcb, 0xcb, 0x05, 0xc0, 0x06, 0xb0, 0x6a, 0x01, 0xbc, 0x01, 0xcc,
    0xa3, 0xd7, 0x00, 0x10, 0x10, 0x00, 0x59, 0x1e, 0x00, 0x00, 0x00, 0x00, 0x00, 0x6c, 0xcb, 0x20,
    0x1e, 0x10, 0x89, 0x00, 0x00, 0x05, 0xb0, 0x08, 0xcb, 0xcb, 0x05, 0xc0, 0x06, 0xb0, 0x6a, 0x01,
    0xbc, 0x01, 0xcc, 0xa3, 0xd7, 0x00, 0x9a, 0x40, 0x00, 0x28, 0x1a, 0x00, 0x00, 0x9a, 0x40, 0x00,
    0x00, 0x00, 0x00, 0x06, 0xcc, 0xb2, 0x01, 0xe1, 0x08, 0x90, 0x00, 0x00, 0x5b, 0x00, 0x8c, 0xbc,
    0xb0, 0x5c, 0x00, 0x6b, 0x06, 0xa0, 0x1b, 0xc0, 0x1c, 0xca, 0x3d, 0x70, 0x07, 0xcc, 0xb5, 0xcc,
    0xb2, 0x03, 0xd1, 0x09, 0xf2, 0x06, 0xb0, 0x00, 0x00, 0x6b, 0x00, 0x1f, 0x01, 0x9c, 0xbd, 0xec,
    0xcc, 0xc1, 0x7b, 0x00, 0x7b, 0x00, 0x00, 0x08, 0x90, 0x1a, 0xe2, 0x04, 0xb0, 0x2c, 0xcb, 0x25,
    0xcc, 0xc3, 0x00, 0x05, 0xcd, 0xa1, 0x1e, 0x10, 0xa7, 0x6a, 0x00, 0x00, 0x79, 0x00, 0x00, 0x6b,
    0x00, 0x00, 0x1e, 0x20, 0x98, 0x05, 0xcd, 0xa1, 0x00, 0x4e, 0x20, 0x00, 0x08, 0x60, 0x00, 0x6a,
    0x20, 0x00, 0xb7, 0x00, 0x00, 0x00, 0x93, 0x00, 0x00, 0x00, 0x00, 0x00, 0x4c, 0xcb, 0x20, 0x1e,
    0x20, 0x6b, 0x06, 0xb0, 0x01, 0xf0, 0x7e, 0xcc, 0xcc, 0x15, 0xb0, 0x00, 0x00, 0x1e, 0x20, 0x4b,
    0x00, 0x4c, 0xcc, 0x30, 0x00, 0x07, 0xa0, 0x00, 0x03, 0x90, 0x00, 0x00, 0x00, 0x00, 0x00, 0x4c,
    0xcb, 0x20, 0x1e, 0x20, 0x6b, 0x06, 0xb0, 0x01, 0xf0, 0x7e, 0xcc, 0xcc, 0x15, 0xb0, 0x00, 0x00,
    0x1e, 0x20, 0x4b, 0x00, 0x4c, 0xcc, 0x30, 0x00, 0x8e, 0x50, 0x00, 0x49, 0x1b, 0x20, 0x00, 0x00,
    0x00, 0x00, 0x4c, 0xcb, 0x20, 0x1e, 0x20, 0x6b, 0x06, 0xb0, 0x01, 0xf0, 0x7e, 0xcc, 0xcc, 0x15,
    0xb0, 0x00, 0x00, 0x1e, 0x20, 0x4b, 0x00, 0x4c, 0xcc, 0x30, 0x00, 0x10, 0x10, 0x00, 0x4a, 0x0e,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x4c, 0xcb, 0x20, 0x1e, 0x20, 0x6b, 0x06, 0xb0, 0x01, 0xf0, 0x7e,
    0xcc, 0xcc, 0x15, 0xb0, 0x00, 0x00, 0x1e, 0x20, 0x4b, 0x00, 0x4c, 0xcc, 0x30, 0x99, 0x00, 0x84,
    0x00, 0x00, 0xd3, 0x0d, 0x30, 0xd3, 0x0d, 0x30, 0xd3, 0x0d, 0x30, 0xd3, 0x04, 0xd1, 0x1a, 0x10,
    0x00, 0x00, 0x0d, 0x30, 0x0d, 0x30, 0x0d, 0x30, 0x0d, 0x30, 0x0d, 0x30, 0x0d, 0x30, 0x0d, 0x30,
    0x04, 0xea, 0x01, 0xb2, 0x85, 0x00, 0x00, 0x00, 0x0d, 0x30, 0x00, 0xd3, 0x00, 0x0d, 0x30, 0x00,
    0xd3, 0x00, 0x0d, 0x30, 0x00, 0xd3, 0x00, 0x0d, 0x30, 0x10, 0x10, 0xe0, 0xa5, 0x00, 0x00, 0x0d,
    0x30, 0x0d, 0x30, 0x0d, 0x30, 0x0d, 0x30, 0x0d, 0x30, 0x0d, 0x30, 0x0d, 0x30, 0x02, 0xc6, 0x85,
    0x00, 0x2a, 0xd8, 0x00, 0x03, 0x11, 0xc3, 0x00, 0x6c, 0xcd, 0xb0, 0x3e, 0x10, 0x4f, 0x16, 0xa0,
    0x00, 0xe3, 0x6a, 0x00, 0x0e, 0x23, 0xe1, 0x04, 0xd0, 0x06, 0xcc, 0xb3, 0x00, 0x04, 0xd6, 0x26,
    0x09, 0x18, 0xd2, 0x00, 0x00, 0x00, 0x2d, 0x7c, 0xd5, 0x2f, 0x50, 0x5c, 0x2f, 0x00, 0x2e, 0x2e,
    0x00, 0x2e, 0x2e, 0x00, 0x2e, 0x2e, 0x00, 0x2e, 0x2e, 0x00, 0x2e, 0x00, 0xa7, 0x00, 0x00, 0x00,
    0x93, 0x00, 0x00, 0x00, 0x00, 0x00, 0x5c, 0xcb, 0x20, 0x2e, 0x20, 0x6c, 0x06, 0xb0, 0x00, 0xf1,
    0x79, 0x00, 0x0e, 0x26, 0xb0, 0x01, 0xf1, 0x2e, 0x20, 0x6b, 0x00, 0x5c, 0xcb, 0x20, 0x00, 0x08,
    0xa0, 0x00, 0x03, 0x90, 0x00, 0x00, 0x00, 0x00, 0x00, 0x5c, 0xcb, 0x20, 0x2e, 0x20, 0x6c, 0x06,
    0xb0, 0x00, 0xf1, 0x79, 0x00, 0x0e, 0x26, 0xb0, 0x01, 0xf1, 0x2e, 0x20, 0x6b, 0x00, 0x5c, 0xcb,
    0x20, 0x00, 0x9e, 0x50, 0x00, 0x59, 0x1b, 0x10, 0x00, 0x00, 0x00, 0x00, 0x5c, 0xcb, 0x20, 0x2e,
    0x20, 0x6c, 0x06, 0xb0, 0x00, 0xf1, 0x79, 0x00, 0x0e, 0x26, 0xb0, 0x01, 0xf1, 0x2e, 0x20, 0x6b,
    0x00, 0x5c, 0xcb, 0x20, 0x04, 0xd6, 0x27, 0x00, 0x91, 0x8d, 0x20, 0x00, 0x00, 0x00, 0x00, 0x5c,
    0xcb, 0x20, 0x2e, 0x20, 0x6c, 0x06, 0xb0, 0x00, 0xf1, 0x79, 0x00, 0x0e, 0x26, 0xb0, 0x01, 0xf1,
    0x2e, 0x20, 0x6b, 0x00, 0x5c, 0xcb, 0x20, 0x00, 0x10, 0x10, 0x00, 0x4b, 0x0e, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x5c, 0xcb, 0x20, 0x2e, 0x20, 0x6c, 0x06, 0xb0, 0x00, 0xf1, 0x79, 0x00, 0x0e, 0x26,
    0xb0, 0x01, 0xf1, 0x2e, 0x20, 0x6b, 0x00, 0x5c, 0xcb, 0x20, 0x00, 0x3c, 0x00, 0x00, 0x00, 0x10,
    0x00, 0x8d, 0xdd, 0xdd, 0x30, 0x01, 0x30, 0x00, 0x00, 0x3a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10,
    0x2b, 0xcc, 0xa9, 0x0b, 0x60, 0x5f, 0x31, 0xf1, 0x2c, 0xb6, 0x2f, 0x0b, 0x39, 0x71, 0xfa, 0x50,
    0xa6, 0x0c, 0xa0, 0x2e, 0x24, 0xbb, 0xcc, 0x50, 0x10, 0x00, 0x00, 0x00, 0x00, 0x98, 0x00, 0x00,
    0x09, 0x40, 0x00, 0x00, 0x00, 0x3d, 0x00, 0x3d, 0x3d, 0x00, 0x3d, 0x3d, 0x00, 0x3d, 0x3d, 0x00,
    0x3d, 0x3d, 0x00, 0x4d, 0x1f, 0x10, 0x9d, 0x08, 0xdc, 0x6d, 0x00, 0x0a, 0x90, 0x00, 0x58, 0x00,
    0x00, 0x00, 0x00, 0x3d, 0x00, 0x3d, 0x3d, 0x00, 0x3d, 0x3d, 0x00, 0x3d, 0x3d, 0x00, 0x3d, 0x3d,
    0x00, 0x4d, 0x1f, 0x10, 0x9d, 0x08, 0xdc, 0x6d, 0x00, 0x9e, 0x50, 0x05, 0x91, 0xb1, 0x00, 0x00,
    0x00, 0x3d, 0x00, 0x3d, 0x3d, 0x00, 0x3d, 0x3d, 0x00, 0x3d, 0x3d, 0x00, 0x3d, 0x3d, 0x00, 0x4d,
    0x1f, 0x10, 0x9d, 0x08, 0xdc, 0x6d, 0x00, 0x10, 0x10, 0x05, 0x90, 0xe0, 0x00, 0x00, 0x00, 0x3d,
    0x00, 0x3d, 0x3d, 0x00, 0x3d, 0x3d, 0x00, 0x3d, 0x3d, 0x00, 0x3d, 0x3d, 0x00, 0x4d, 0x1f, 0x10,
    0x9d, 0x08, 0xdc, 0x6d, 0x00, 0x1d, 0x40, 0x00, 0x93, 0x00, 0x00, 0x00, 0x00, 0xc5, 0x00, 0x4c,
    0x6a, 0x00, 0x97, 0x1e, 0x10, 0xd2, 0x0b, 0x53, 0xb0, 0x05, 0xa8, 0x60, 0x01, 0xdc, 0x10, 0x00,
    0x9b, 0x00, 0x01, 0xc4, 0x00, 0x7d, 0x70, 0x00, 0x3d, 0x00, 0x00, 0x03, 0xd0, 0x00, 0x00, 0x3d,
    0x8c, 0xd4, 0x03, 0xf5, 0x05, 0xd0, 0x3e, 0x00, 0x0f, 0x13, 0xd0, 0x00, 0xe2, 0x3e, 0x00, 0x0f,
    0x13, 0xf4, 0x05, 0xc0, 0x3d, 0x8c, 0xc3, 0x03, 0xd0, 0x00, 0x00, 0x3d, 0x00, 0x00, 0x00, 0x01,
    0x00, 0x10, 0x0a, 0x55, 0x90, 0x00, 0x00, 0x00, 0xc5, 0x00, 0x4c, 0x6a, 0x00, 0x97, 0x1e, 0x10,
    0xd2, 0x0b, 0x53, 0xb0, 0x05, 0xa8, 0x60, 0x01, 0xdc, 0x10, 0x00, 0x9b, 0x00, 0x01, 0xc4, 0x00,
    0x7d, 0x70, 0x00, 0x00, 0x7d, 0xef, 0xee, 0xee, 0xe3, 0x09, 0xc3, 0x09, 0x80, 0x00, 0x00, 0x2f,
    0x20, 0x09, 0x80, 0x00, 0x00, 0x5c, 0x00, 0x09, 0x80, 0x00, 0x00, 0x6b, 0x00, 0x09, 0xee, 0xee,
    0xc0, 0x5d, 0x00, 0x09, 0x80, 0x00, 0x00, 0x2f, 0x20, 0x09, 0x80, 0x00, 0x00, 0x08, 0xc3, 0x09,
    0x80, 0x00, 0x00, 0x00, 0x7d, 0xef, 0xee, 0xee, 0xe6, 0x05, 0xcc, 0xc4, 0x9d, 0xc8, 0x02, 0xe2,
    0x05, 0xfb, 0x00, 0xb5, 0x6b, 0x00, 0x0e, 0x50, 0x06, 0xa7, 0x90, 0x00, 0xdd, 0xcc, 0xc9, 0x6b,
    0x00, 0x0e, 0x50, 0x00, 0x02, 0xe2, 0x05, 0xfb, 0x00, 0x96, 0x05, 0xcc, 0xc3, 0x9d, 0xca, 0x10,
    0x00, 0x87, 0x4b, 0x00, 0x00, 0x0c, 0xe2, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0xbc, 0xdc, 0x50,
    0x0d, 0x30, 0x04, 0xe1, 0x0f, 0x40, 0x00, 0x00, 0x07, 0xea, 0x62, 0x00, 0x00, 0x26, 0xae, 0x90,
    0x00, 0x00, 0x01, 0xd4, 0x13, 0x00, 0x00, 0xb6, 0x3e, 0x40, 0x04, 0xe2, 0x05, 0xcd, 0xdc, 0x40,
    0x0a, 0x45, 0x90, 0x01, 0xdd, 0x10, 0x00, 0x00, 0x00, 0x0a, 0xcc, 0xa1, 0x5b, 0x00, 0x73, 0x3e,
    0x51, 0x00, 0x05, 0xbe, 0x91, 0x00, 0x01, 0xb7, 0x66, 0x00, 0x97, 0x2b, 0xcc, 0xa1, 0x00, 0x10,
    0x01, 0x00, 0x00, 0x95, 0x5a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x6c, 0x00, 0x00, 0xc6, 0x0b, 0x70,
    0x07, 0xb0, 0x02, 0xe2, 0x2e, 0x20, 0x00, 0x6c, 0xb6, 0x00, 0x00, 0x0b, 0xb0, 0x00, 0x00, 0x08,
    0x80, 0x00, 0x00, 0x08, 0x80, 0x00, 0x00, 0x08, 0x80, 0x00, 0x00, 0x08, 0x80, 0x00, 0x01, 0xb3,
    0x87, 0x00, 0x03, 0xfb, 0x00, 0x00, 0x00, 0x00, 0x03, 0xee, 0xee, 0xfa, 0x00, 0x00, 0x1e, 0x30,
    0x00, 0x0a, 0x80, 0x00, 0x06, 0xc0, 0x00, 0x02, 0xe3, 0x00, 0x00, 0xc7, 0x00, 0x00, 0x7b, 0x00,
    0x00, 0x3e, 0x20, 0x00, 0x09, 0xfe, 0xee, 0xed, 0x0a, 0x36, 0x80, 0x02, 0xec, 0x00, 0x00, 0x00,
    0x00, 0x4c, 0xcc, 0xf4, 0x00, 0x06, 0xc0, 0x00, 0x2e, 0x30, 0x00, 0xb8, 0x00, 0x06, 0xc0, 0x00,
    0x2e, 0x30, 0x00, 0x8e, 0xcc, 0xc5, 0x00, 0x6c, 0x60, 0x0e, 0x20, 0x02, 0xe0, 0x02, 0xde, 0xb0,
    0x08, 0x80, 0x00, 0xb5, 0x00, 0x0d, 0x30, 0x01, 0xf0, 0x00, 0x4c, 0x00, 0x06, 0xa0, 0x00, 0x97,
    0x00, 0x0c, 0x40, 0x00, 0x1d, 0xd1, 0xa4, 0x59, 0x0a, 0xc2, 0x91, 0x82, 0xc9, 0xcc, 0xcc, 0xcc,
    0x80, 0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 0x1a, 0x36, 0x4d, 0x3e, 0x0a, 0x19, 0x3e, 0x0a, 0x19,
    0x46, 0x55, 0x82, 0x81, 0x89, 0x98, 0x89, 0x98, 0x19, 0x28, 0x55, 0x64, 0x89, 0x98, 0x19, 0x28,
    0x55, 0x64, 0x00, 0x4e, 0x00, 0x00, 0x3d, 0x00, 0x3d, 0xbe, 0xbc, 0x00, 0x2c, 0x00, 0x00, 0x1c,
    0x00, 0x00, 0x1b, 0x00, 0x00, 0x1b, 0x00, 0x00, 0x1b, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x0a, 0x00,
    0x00, 0x3c, 0x00, 0x00, 0x2c, 0x00, 0x3d, 0xbe, 0xcc, 0x00, 0x1b, 0x00, 0x00, 0x09, 0x00, 0x00,
    0x09, 0x00, 0x00, 0x1b, 0x00, 0x3d, 0xbe, 0xbc, 0x00, 0x2c, 0x00, 0x00, 0x2c, 0x00, 0x1c, 0xd3,
    0x7f, 0xfa, 0x7f, 0xfa, 0x1c, 0xd3, 0x6c, 0x00, 0x88, 0x00, 0xc6, 0x2b, 0xb3, 0x01, 0xc0, 0x00,
    0x00, 0x84, 0x2a, 0x09, 0x40, 0x00, 0x00, 0xa3, 0x1c, 0x3a, 0x00, 0x00, 0x00, 0x84, 0x3a, 0xc2,
    0x00, 0x00, 0x00, 0x2b, 0xb9, 0x9b, 0xb4, 0x4b, 0xb2, 0x00, 0x1c, 0x85, 0x2b, 0xa2, 0x48, 0x00,
    0x94, 0x93, 0x1c, 0xc1, 0x3a, 0x03, 0xa0, 0x85, 0x2a, 0xa2, 0x58, 0x0c, 0x20, 0x2b, 0xb3, 0x3b,
    0xb2, 0x01, 0xd3, 0x0b, 0x50, 0x6b, 0x00, 0x0c, 0x50, 0x01, 0xd3, 0x3c, 0x10, 0x05, 0xb0, 0x00,
    0xb6, 0x05, 0xc0, 0x3c, 0x10, 0x00, 0x9d, 0xd8, 0x00, 0x7a, 0x00, 0xb4, 0x0c, 0x40, 0x00, 0x09,
    0xfc, 0xb7, 0x00, 0x0f, 0x20, 0x00, 0x09, 0xfc, 0xb7, 0x00, 0x0b, 0x50, 0x00, 0x00, 0x6b, 0x10,
    0xb5, 0x00, 0x8d, 0xd9, 0x00, 0x9c, 0xc9, 0x5e, 0x00, 0x9a, 0x06, 0x60, 0x5c, 0x40, 0xba, 0x06,
    0x60, 0x57, 0x95, 0x7a, 0x06, 0x60, 0x56, 0xaa, 0x2a, 0x06, 0x60, 0x56, 0x59, 0x1a, 0xcf, 0xff,
    0xff, 0xc7, 0x00, 0x00, 0x07, 0x70, 0x00, 0x00, 0x77, 0x00, 0x00, 0x07, 0x70, 0x00, 0x00, 0x77,
    0x00, 0x00, 0x07, 0x70, 0x00, 0x00, 0x77, 0x00, 0x00, 0x07, 0xcf, 0xff, 0xff, 0xc0,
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

    return (int)(sizeof(w95_glyphs) / sizeof(w95_glyphs[0])) - 1;
}

/*========================================================================*/

static int w95_font_advance(uint32_t cp){
    return w95_glyphs[w95_font_index(cp)].advance;
}

/*========================================================================*/

static s_w95_rect w95_font_cell(int index){
    const s_w95_glyph *glyph = &w95_glyphs[index];

    return (s_w95_rect){(index % 16) * 16, (index / 16) * 16, glyph->width, glyph->height};
}

//<----- fixed 8 by 15 cells store four two-bit coverage values per byte.
static const uint8_t w95_mono_coverage[][30] = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 3, 0, 3, 0, 3, 0, 3, 0, 3, 0, 3, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 28, 160, 28, 144, 24, 144, 24, 144, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 5, 32, 8, 32, 110, 168, 8, 80, 20, 128, 122, 228, 32, 128, 32, 128, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 2, 0, 27, 160, 50, 36, 54, 0, 27, 144, 2, 100, 2, 24, 98, 40, 47, 224, 2, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 104, 20, 201, 32, 201, 128, 106, 64, 6, 168, 9, 136, 36, 136, 96, 168, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 10, 128, 20, 80, 25, 128, 30, 16, 102, 32, 146, 96, 144, 224, 42, 104, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 3, 64, 3, 0, 3, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 1, 128, 3, 64, 6, 0, 9, 0, 13, 0, 12, 0, 13, 0, 9, 0, 6, 0, 3, 64, 1, 128, 0, 0, 0, 0},
    {0, 0, 0, 0, 9, 0, 3, 0, 1, 128, 0, 192, 0, 192, 0, 192, 0, 192, 0, 192, 1, 128, 3, 0, 9, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 2, 0, 26, 96, 7, 64, 6, 128, 8, 128, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 1, 0, 2, 0, 2, 0, 127, 244, 2, 0, 2, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 10, 0, 13, 0, 12, 0, 20, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 15, 208, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 64, 3, 64, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 36, 0, 96, 0, 208, 1, 128, 3, 0, 6, 0, 12, 0, 40, 0, 48, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 11, 208, 36, 112, 48, 36, 115, 100, 112, 36, 48, 36, 36, 112, 11, 208, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 7, 128, 42, 128, 2, 128, 2, 128, 2, 128, 2, 128, 2, 128, 63, 248, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 27, 208, 52, 48, 0, 48, 0, 96, 2, 128, 10, 0, 40, 0, 63, 244, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 27, 208, 52, 48, 0, 112, 7, 208, 0, 112, 0, 36, 52, 52, 27, 208, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 208, 2, 144, 9, 144, 24, 144, 32, 144, 106, 244, 0, 144, 0, 144, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 47, 224, 52, 0, 48, 0, 63, 208, 0, 52, 0, 36, 48, 52, 31, 208, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 11, 208, 40, 48, 48, 0, 58, 208, 52, 52, 48, 36, 40, 52, 11, 208, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 63, 244, 0, 96, 0, 144, 1, 128, 2, 64, 3, 0, 6, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 26, 144, 52, 48, 36, 112, 31, 208, 52, 48, 112, 36, 52, 52, 26, 144, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 27, 144, 52, 112, 48, 52, 52, 116, 31, 164, 0, 48, 36, 96, 31, 128, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 3, 64, 3, 64, 0, 0, 0, 0, 0, 0, 3, 64, 3, 64, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 3, 64, 3, 64, 0, 0, 0, 0, 0, 0, 3, 64, 7, 0, 9, 0, 8, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 100, 26, 144, 116, 0, 26, 144, 0, 100, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 127, 244, 0, 0, 0, 0, 127, 244, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 100, 0, 6, 144, 0, 120, 6, 144, 100, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 31, 208, 112, 48, 0, 52, 0, 96, 2, 128, 7, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 10, 144, 36, 36, 32, 8, 86, 104, 152, 88, 152, 152, 148, 200, 154, 164, 80, 0, 32, 32, 26, 144, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 7, 64, 10, 128, 12, 208, 24, 160, 36, 112, 63, 244, 96, 40, 144, 12, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 63, 224, 48, 52, 48, 112, 63, 208, 48, 36, 48, 24, 48, 40, 63, 224, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 11, 224, 40, 36, 112, 0, 112, 0, 112, 0, 48, 0, 40, 36, 11, 224, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 63, 128, 48, 112, 48, 36, 48, 40, 48, 40, 48, 36, 48, 112, 63, 144, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 63, 244, 48, 0, 48, 0, 63, 240, 48, 0, 48, 0, 48, 0, 63, 248, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 63, 244, 52, 0, 52, 0, 63, 244, 52, 0, 52, 0, 52, 0, 52, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 11, 208, 56, 36, 112, 0, 112, 0, 113, 244, 48, 36, 40, 36, 11, 224, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 48, 52, 48, 52, 48, 52, 63, 244, 48, 52, 48, 52, 48, 52, 48, 52, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 47, 240, 3, 0, 3, 0, 3, 0, 3, 0, 3, 0, 3, 0, 47, 240, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 3, 224, 0, 96, 0, 96, 0, 96, 0, 96, 0, 96, 36, 160, 31, 128, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 48, 52, 48, 144, 50, 128, 59, 0, 57, 128, 48, 144, 48, 48, 48, 24, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 40, 0, 40, 0, 40, 0, 40, 0, 40, 0, 40, 0, 40, 0, 47, 244, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 116, 52, 120, 180, 105, 228, 102, 164, 99, 100, 96, 36, 96, 36, 96, 36, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 52, 36, 60, 36, 57, 36, 51, 36, 50, 100, 49, 164, 48, 180, 48, 116, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 27, 144, 52, 112, 112, 36, 96, 40, 96, 40, 112, 36, 52, 112, 27, 208, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 63, 208, 48, 52, 48, 40, 48, 52, 63, 208, 48, 0, 48, 0, 48, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 27, 144, 52, 112, 112, 36, 96, 40, 96, 40, 112, 36, 52, 112, 11, 208, 2, 128, 0, 184, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 63, 224, 48, 36, 48, 36, 63, 208, 49, 192, 48, 160, 48, 112, 48, 40, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 27, 224, 48, 52, 48, 0, 30, 64, 1, 180, 0, 40, 96, 36, 47, 224, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 191, 248, 3, 0, 3, 0, 3, 0, 3, 0, 3, 0, 3, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 112, 36, 112, 36, 112, 36, 112, 36, 112, 36, 48, 36, 52, 112, 31, 208, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 144, 28, 96, 40, 48, 52, 36, 112, 24, 144, 13, 192, 10, 128, 7, 64, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 208, 12, 144, 12, 147, 88, 102, 88, 105, 152, 40, 164, 56, 180, 56, 112, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 112, 36, 40, 96, 13, 192, 7, 64, 7, 128, 12, 144, 36, 112, 96, 40, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 96, 40, 36, 112, 13, 208, 7, 128, 3, 0, 3, 0, 3, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 63, 244, 0, 112, 0, 208, 2, 64, 10, 0, 28, 0, 52, 0, 191, 248, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 11, 144, 9, 0, 9, 0, 9, 0, 9, 0, 9, 0, 9, 0, 9, 0, 9, 0, 9, 0, 11, 144, 0, 0, 0, 0},
    {0, 0, 0, 0, 48, 0, 40, 0, 12, 0, 6, 0, 3, 0, 1, 128, 0, 208, 0, 96, 0, 36, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 27, 128, 1, 128, 1, 128, 1, 128, 1, 128, 1, 128, 1, 128, 1, 128, 1, 128, 1, 128, 27, 128, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 7, 64, 9, 128, 8, 144, 36, 32, 32, 36, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 170, 168, 0, 0, 0, 0},
    {0, 0, 6, 0, 1, 128, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 26, 144, 36, 96, 0, 112, 26, 176, 48, 112, 112, 176, 46, 120, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 48, 0, 48, 0, 54, 208, 56, 48, 52, 36, 48, 36, 52, 36, 56, 48, 54, 208, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 10, 208, 36, 48, 48, 0, 112, 0, 48, 0, 36, 48, 10, 144, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 48, 0, 48, 30, 176, 52, 112, 48, 48, 48, 48, 48, 48, 52, 112, 30, 112, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 10, 144, 36, 48, 48, 36, 122, 164, 48, 0, 36, 32, 10, 144, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 6, 244, 10, 0, 47, 164, 9, 0, 9, 0, 9, 0, 9, 0, 9, 0, 9, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 26, 112, 36, 112, 48, 48, 48, 48, 48, 48, 52, 112, 30, 112, 0, 48, 26, 144, 0, 0, 0, 0},
    {0, 0, 0, 0, 48, 0, 48, 0, 54, 208, 56, 48, 52, 48, 48, 48, 48, 48, 48, 48, 48, 48, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 2, 64, 0, 0, 27, 64, 2, 64, 2, 64, 2, 64, 2, 64, 2, 64, 43, 228, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 1, 192, 0, 0, 27, 192, 0, 192, 0, 192, 0, 192, 0, 192, 0, 192, 1, 192, 1, 128, 126, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 36, 0, 36, 0, 36, 112, 36, 208, 38, 64, 47, 64, 41, 192, 36, 160, 36, 52, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 26, 64, 2, 64, 2, 64, 2, 64, 2, 64, 2, 64, 2, 64, 2, 64, 1, 244, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 110, 180, 115, 88, 99, 24, 99, 24, 99, 24, 99, 24, 99, 24, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 54, 208, 56, 48, 52, 48, 48, 48, 48, 48, 48, 48, 48, 48, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 10, 144, 36, 48, 48, 36, 112, 36, 48, 36, 36, 48, 10, 144, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 54, 208, 56, 48, 52, 36, 48, 36, 52, 36, 56, 48, 58, 208, 48, 0, 48, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 30, 160, 52, 112, 48, 48, 48, 48, 48, 48, 52, 112, 30, 112, 0, 48, 0, 48, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 25, 240, 30, 0, 28, 0, 24, 0, 24, 0, 24, 0, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 26, 144, 36, 48, 41, 0, 11, 208, 0, 112, 32, 48, 26, 144, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 8, 0, 8, 0, 47, 160, 12, 0, 12, 0, 12, 0, 12, 0, 13, 0, 7, 224, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 36, 112, 30, 176, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 96, 40, 48, 52, 36, 112, 24, 144, 12, 192, 10, 128, 7, 64, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 144, 12, 144, 28, 99, 88, 102, 152, 104, 164, 56, 164, 56, 112, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 52, 52, 24, 144, 10, 128, 7, 64, 10, 192, 24, 160, 48, 36, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 96, 40, 52, 52, 24, 96, 12, 144, 10, 192, 3, 128, 3, 0, 10, 0, 56, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 42, 240, 0, 160, 1, 128, 7, 0, 13, 0, 40, 0, 62, 164, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 2, 228, 3, 0, 3, 0, 3, 0, 6, 0, 45, 0, 7, 0, 3, 0, 3, 0, 3, 0, 1, 228, 0, 0, 0, 0},
    {0, 0, 0, 0, 3, 0, 3, 0, 3, 0, 3, 0, 3, 0, 3, 0, 3, 0, 3, 0, 3, 0, 3, 0, 3, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 46, 0, 3, 64, 2, 64, 2, 64, 2, 128, 0, 224, 2, 64, 2, 64, 2, 64, 3, 64, 46, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 46, 4, 65, 164, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 3, 64, 0, 0, 0, 0, 3, 0, 3, 0, 3, 0, 3, 0, 3, 0, 3, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 2, 0, 11, 208, 38, 52, 50, 0, 114, 0, 54, 36, 31, 160, 2, 64, 1, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 11, 208, 24, 32, 40, 0, 190, 128, 40, 0, 36, 0, 52, 24, 191, 244, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 43, 160, 36, 112, 48, 32, 36, 112, 43, 160, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 96, 40, 36, 48, 28, 144, 10, 128, 43, 228, 3, 0, 63, 244, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 3, 0, 3, 0, 3, 0, 3, 0, 0, 0, 0, 0, 0, 0, 3, 0, 3, 0, 3, 0, 3, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 26, 144, 36, 48, 25, 0, 10, 208, 36, 48, 40, 32, 10, 208, 0, 112, 32, 32, 26, 144, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 12, 144, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 26, 144, 32, 20, 138, 136, 148, 8, 148, 8, 152, 8, 74, 136, 32, 20, 26, 144, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 26, 128, 0, 144, 26, 144, 32, 144, 26, 96, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 9, 52, 40, 144, 49, 128, 40, 144, 9, 52, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 127, 248, 0, 24, 0, 20, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 15, 208, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 26, 144, 32, 20, 142, 152, 136, 152, 142, 136, 136, 136, 88, 88, 32, 20, 26, 144, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 170, 168, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 10, 128, 8, 80, 10, 128, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 2, 0, 127, 244, 2, 0, 2, 0, 0, 0, 127, 244, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 10, 128, 0, 144, 1, 128, 5, 0, 14, 144, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 10, 128, 0, 128, 2, 128, 0, 80, 10, 128, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 2, 128, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 48, 36, 48, 36, 48, 36, 48, 36, 48, 52, 52, 116, 59, 164, 48, 0, 48, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 47, 180, 62, 96, 62, 96, 46, 96, 2, 96, 2, 96, 2, 96, 2, 96, 2, 96, 2, 96, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 64, 3, 64, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 24, 0, 104, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 7, 0, 22, 0, 2, 0, 2, 0, 27, 144, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 10, 144, 20, 96, 36, 48, 20, 96, 10, 128, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 49, 128, 28, 96, 10, 36, 28, 96, 49, 128, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 112, 32, 96, 80, 32, 128, 33, 100, 118, 100, 9, 84, 9, 168, 32, 20, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 96, 32, 96, 128, 32, 128, 34, 168, 118, 8, 8, 24, 8, 96, 32, 232, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 168, 32, 8, 80, 40, 128, 9, 100, 170, 100, 5, 84, 9, 168, 20, 20, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 2, 128, 0, 0, 2, 64, 7, 0, 29, 0, 52, 0, 48, 0, 52, 36, 27, 224, 0, 0, 0, 0},
    {9, 0, 2, 0, 0, 0, 7, 64, 10, 128, 12, 208, 24, 160, 36, 112, 63, 244, 96, 40, 144, 12, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 192, 2, 64, 0, 0, 7, 64, 10, 128, 12, 208, 24, 160, 36, 112, 63, 244, 96, 40, 144, 12, 0, 0, 0, 0, 0, 0, 0, 0},
    {7, 64, 8, 144, 0, 0, 7, 64, 10, 128, 12, 208, 24, 160, 36, 112, 63, 244, 96, 40, 144, 12, 0, 0, 0, 0, 0, 0, 0, 0},
    {10, 32, 21, 144, 0, 0, 7, 64, 10, 128, 12, 208, 24, 160, 36, 112, 63, 244, 96, 40, 144, 12, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 12, 144, 0, 0, 7, 64, 10, 128, 12, 208, 24, 160, 36, 112, 63, 244, 96, 40, 144, 12, 0, 0, 0, 0, 0, 0, 0, 0},
    {1, 0, 10, 128, 8, 128, 7, 128, 10, 128, 12, 208, 24, 160, 36, 112, 63, 244, 96, 40, 144, 12, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 7, 248, 9, 128, 13, 128, 25, 248, 37, 128, 63, 128, 97, 128, 145, 252, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 11, 224, 40, 36, 112, 0, 112, 0, 112, 0, 48, 0, 40, 36, 11, 224, 1, 128, 2, 128, 0, 0, 0, 0},
    {9, 0, 2, 64, 0, 0, 63, 244, 48, 0, 48, 0, 63, 240, 48, 0, 48, 0, 48, 0, 63, 248, 0, 0, 0, 0, 0, 0, 0, 0},
    {1, 192, 2, 64, 0, 0, 63, 244, 48, 0, 48, 0, 63, 240, 48, 0, 48, 0, 48, 0, 63, 248, 0, 0, 0, 0, 0, 0, 0, 0},
    {7, 64, 8, 144, 0, 0, 63, 244, 48, 0, 48, 0, 63, 240, 48, 0, 48, 0, 48, 0, 63, 248, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 12, 144, 0, 0, 63, 244, 48, 0, 48, 0, 63, 240, 48, 0, 48, 0, 48, 0, 63, 248, 0, 0, 0, 0, 0, 0, 0, 0},
    {9, 0, 2, 0, 0, 0, 47, 240, 3, 0, 3, 0, 3, 0, 3, 0, 3, 0, 3, 0, 47, 240, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 208, 2, 64, 0, 0, 47, 240, 3, 0, 3, 0, 3, 0, 3, 0, 3, 0, 3, 0, 47, 240, 0, 0, 0, 0, 0, 0, 0, 0},
    {7, 64, 8, 144, 0, 0, 47, 240, 3, 0, 3, 0, 3, 0, 3, 0, 3, 0, 3, 0, 47, 240, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 12, 144, 0, 0, 47, 240, 3, 0, 3, 0, 3, 0, 3, 0, 3, 0, 3, 0, 47, 240, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 63, 128, 48, 112, 48, 36, 190, 40, 48, 40, 48, 36, 48, 112, 63, 144, 0, 0, 0, 0, 0, 0, 0, 0},
    {10, 32, 21, 144, 0, 0, 52, 36, 60, 36, 57, 36, 51, 36, 50, 100, 49, 164, 48, 180, 48, 116, 0, 0, 0, 0, 0, 0, 0, 0},
    {9, 0, 2, 0, 0, 0, 27, 144, 52, 112, 112, 36, 96, 40, 96, 40, 112, 36, 52, 112, 27, 208, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 208, 2, 64, 0, 0, 27, 144, 52, 112, 112, 36, 96, 40, 96, 40, 112, 36, 52, 112, 27, 208, 0, 0, 0, 0, 0, 0, 0, 0},
    {7, 64, 8, 144, 0, 0, 27, 144, 52, 112, 112, 36, 96, 40, 96, 40, 112, 36, 52, 112, 27, 208, 0, 0, 0, 0, 0, 0, 0, 0},
    {10, 32, 21, 144, 0, 0, 27, 144, 52, 112, 112, 36, 96, 40, 96, 40, 112, 36, 52, 112, 27, 208, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 12, 144, 0, 0, 27, 144, 52, 112, 112, 36, 96, 40, 96, 40, 112, 36, 52, 112, 27, 208, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 36, 32, 9, 144, 7, 64, 13, 208, 36, 32, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 27, 216, 52, 112, 112, 180, 97, 104, 102, 40, 120, 36, 56, 112, 91, 208, 0, 0, 0, 0, 0, 0, 0, 0},
    {13, 0, 2, 0, 0, 0, 112, 36, 112, 36, 112, 36, 112, 36, 112, 36, 48, 36, 52, 112, 31, 208, 0, 0, 0, 0, 0, 0, 0, 0},
    {1, 192, 2, 64, 0, 0, 112, 36, 112, 36, 112, 36, 112, 36, 112, 36, 48, 36, 52, 112, 31, 208, 0, 0, 0, 0, 0, 0, 0, 0},
    {7, 64, 8, 144, 0, 0, 112, 36, 112, 36, 112, 36, 112, 36, 112, 36, 48, 36, 52, 112, 31, 208, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 12, 144, 0, 0, 112, 36, 112, 36, 112, 36, 112, 36, 112, 36, 48, 36, 52, 112, 31, 208, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 208, 2, 64, 0, 0, 96, 40, 36, 112, 13, 208, 7, 128, 3, 0, 3, 0, 3, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 48, 0, 63, 208, 48, 52, 48, 40, 48, 52, 63, 208, 48, 0, 48, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 26, 144, 52, 48, 48, 96, 112, 192, 113, 192, 112, 176, 112, 24, 112, 24, 114, 244, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 13, 0, 2, 0, 0, 0, 26, 144, 36, 96, 0, 112, 26, 176, 48, 112, 112, 176, 46, 120, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 1, 192, 2, 0, 0, 0, 26, 144, 36, 96, 0, 112, 26, 176, 48, 112, 112, 176, 46, 120, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 7, 64, 24, 144, 0, 0, 26, 144, 36, 96, 0, 112, 26, 176, 48, 112, 112, 176, 46, 120, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 9, 32, 17, 144, 0, 0, 26, 144, 36, 96, 0, 112, 26, 176, 48, 112, 112, 176, 46, 120, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 12, 128, 0, 0, 26, 144, 36, 96, 0, 112, 26, 176, 48, 112, 112, 176, 46, 120, 0, 0, 0, 0, 0, 0, 0, 0},
    {6, 128, 8, 128, 6, 128, 0, 0, 26, 144, 36, 96, 0, 112, 26, 176, 48, 112, 112, 176, 46, 120, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 41, 164, 83, 88, 3, 12, 107, 168, 147, 0, 151, 72, 121, 164, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 10, 208, 36, 48, 48, 0, 112, 0, 48, 0, 36, 48, 10, 144, 2, 128, 6, 128, 0, 0, 0, 0},
    {0, 0, 9, 0, 2, 0, 0, 0, 10, 144, 36, 48, 48, 36, 122, 164, 48, 0, 36, 32, 10, 144, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 208, 2, 64, 0, 0, 10, 144, 36, 48, 48, 36, 122, 164, 48, 0, 36, 32, 10, 144, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 7, 128, 8, 144, 0, 0, 10, 144, 36, 48, 48, 36, 122, 164, 48, 0, 36, 32, 10, 144, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 12, 144, 0, 0, 10, 144, 36, 48, 48, 36, 122, 164, 48, 0, 36, 32, 10, 144, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 9, 0, 2, 64, 0, 0, 27, 64, 2, 64, 2, 64, 2, 64, 2, 64, 2, 64, 43, 228, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 208, 2, 64, 0, 0, 27, 64, 2, 64, 2, 64, 2, 64, 2, 64, 2, 64, 43, 228, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 7, 128, 8, 144, 0, 0, 27, 64, 2, 64, 2, 64, 2, 64, 2, 64, 2, 64, 43, 228, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 9, 144, 0, 0, 27, 64, 2, 64, 2, 64, 2, 64, 2, 64, 2, 64, 43, 228, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 10, 144, 10, 128, 0, 160, 26, 176, 52, 52, 112, 36, 112, 36, 52, 48, 26, 144, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 10, 32, 21, 144, 0, 0, 54, 208, 56, 48, 52, 48, 48, 48, 48, 48, 48, 48, 48, 48, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 9, 0, 2, 64, 0, 0, 10, 144, 36, 48, 48, 36, 112, 36, 48, 36, 36, 48, 10, 144, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 208, 2, 64, 0, 0, 10, 144, 36, 48, 48, 36, 112, 36, 48, 36, 36, 48, 10, 144, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 7, 64, 8, 144, 0, 0, 10, 144, 36, 48, 48, 36, 112, 36, 48, 36, 36, 48, 10, 144, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 10, 32, 21, 144, 0, 0, 10, 144, 36, 48, 48, 36, 112, 36, 48, 36, 36, 48, 10, 144, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 12, 144, 0, 0, 10, 144, 36, 48, 48, 36, 112, 36, 48, 36, 36, 48, 10, 144, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 3, 0, 0, 0, 127, 244, 1, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 26, 164, 52, 112, 112, 164, 98, 40, 121, 36, 56, 48, 42, 144, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 9, 0, 2, 0, 0, 0, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 36, 112, 30, 176, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 1, 192, 2, 64, 0, 0, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 36, 112, 30, 176, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 7, 64, 8, 144, 0, 0, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 36, 112, 30, 176, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 12, 144, 0, 0, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 36, 112, 30, 176, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 208, 2, 64, 0, 0, 96, 40, 52, 52, 24, 96, 12, 144, 10, 192, 3, 128, 3, 0, 10, 0, 56, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 48, 0, 48, 0, 54, 208, 56, 48, 52, 36, 48, 36, 52, 36, 56, 48, 58, 208, 48, 0, 48, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 12, 144, 0, 0, 96, 40, 52, 52, 24, 96, 12, 144, 10, 192, 3, 128, 3, 0, 10, 0, 56, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 47, 248, 97, 128, 145, 128, 209, 248, 209, 128, 145, 128, 97, 128, 47, 252, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 41, 164, 147, 88, 147, 76, 146, 232, 147, 64, 147, 72, 41, 180, 0, 0, 0, 0, 0, 0, 0, 0},
    {8, 144, 7, 64, 0, 0, 27, 224, 48, 52, 48, 0, 30, 64, 1, 180, 0, 40, 96, 36, 47, 224, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 8, 144, 7, 128, 0, 0, 26, 144, 36, 48, 41, 0, 11, 208, 0, 112, 32, 48, 26, 144, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 12, 144, 0, 0, 96, 40, 36, 112, 13, 208, 7, 128, 3, 0, 3, 0, 3, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {8, 144, 7, 128, 0, 0, 63, 244, 0, 112, 0, 208, 2, 64, 10, 0, 28, 0, 52, 0, 191, 248, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 8, 144, 7, 64, 0, 0, 42, 240, 0, 160, 1, 128, 7, 0, 13, 0, 40, 0, 62, 164, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 1, 240, 3, 64, 27, 160, 6, 0, 10, 0, 9, 0, 13, 0, 12, 0, 24, 0, 24, 0, 0, 0, 0, 0},
    {0, 0, 7, 64, 8, 144, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 10, 32, 21, 144, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 42, 160, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 170, 169, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 128, 2, 64, 3, 64, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 2, 128, 3, 64, 6, 0, 9, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 64, 7, 0, 9, 0, 8, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 5, 32, 9, 96, 28, 160, 40, 208, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 13, 176, 28, 144, 36, 192, 33, 128, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 13, 176, 28, 144, 36, 192, 33, 128, 0, 0, 0, 0},
    {0, 0, 0, 0, 3, 0, 3, 0, 59, 176, 2, 0, 2, 0, 2, 0, 2, 0, 2, 0, 2, 0, 2, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 3, 0, 3, 0, 59, 176, 2, 0, 2, 0, 2, 0, 2, 0, 59, 176, 3, 0, 3, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 11, 128, 15, 192, 11, 128, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 99, 40, 99, 40, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 164, 0, 136, 0, 138, 0, 172, 0, 46, 104, 166, 152, 22, 152, 10, 40, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 128, 7, 0, 13, 0, 7, 0, 1, 128, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 10, 0, 2, 64, 0, 192, 2, 64, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 11, 228, 40, 0, 126, 128, 36, 0, 126, 128, 40, 0, 28, 0, 7, 228, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 183, 13, 34, 89, 34, 165, 34, 101, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 127, 208, 96, 144, 96, 144, 127, 208, 0, 0, 0, 0, 0, 0, 0, 0},
};

/*========================================================================*/

void w95_font_atlas(uint8_t *alpha){
    if(!alpha){
        return;
    }

    memset(alpha, 0, W95_FONT_WIDTH * W95_FONT_HEIGHT);

    for(size_t i = 0; i < sizeof(w95_glyphs) / sizeof(w95_glyphs[0]); ++i){
        s_w95_rect cell = w95_font_cell((int)i);
        const uint8_t *coverage = w95_glyph_coverage + w95_glyphs[i].offset;

        for(int y = 0; y < cell.h; ++y){
            uint8_t *row = alpha + (cell.y + y) * W95_FONT_WIDTH + cell.x;

            for(int x = 0; x < cell.w; ++x){
                int pixel = y * cell.w + x;
                uint8_t pair = coverage[pixel / 2];
                row[x] = (uint8_t)(17u * ((pixel & 1) ? (pair & 15u) : (pair >> 4)));
            }
        }
    }

    for(size_t i = 0; i < sizeof(w95_mono_coverage) / sizeof(w95_mono_coverage[0]); ++i){
        int left = (int)(i % 32u) * 8;
        int top = 256 + (int)(i / 32u) * 16;

        for(int y = 0; y < 15; ++y){
            for(int x = 0; x < 8; ++x){
                unsigned packed = w95_mono_coverage[i][2 * y + x / 4];
                alpha[(top + y) * W95_FONT_WIDTH + left + x] = (uint8_t)(85u * ((packed >> (6 - 2 * (x % 4))) & 3u));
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
    double *hist_bins;
    size_t hist_cap;
    size_t hist_used;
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
    s_w95_id tab_input_owner;
    bool capture_ctrl_tab;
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
    char *combo_query;
    size_t combo_query_cap;
    s_w95_id combo_rows_owner;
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
        .selection_text = 0xffffffffu, .title = 0x0a246affu, .title_text = 0xffffffffu,
        .inactive_title = 0x808080ffu, .inactive_text = 0xc0c0c0ffu, .desktop = 0x365880ffu,
        .workspace = 0x808080ffu, .alternate = 0xf1f1f1ffu, .tip = 0xffffe1ffu,
        .padding = 6, .spacing = 4, .control_h = 23, .title_h = 19, .scrollbar = 16,
        .icon_size = 16, .check_size = 13, .row_h = 18, .min_thumb = 10, .window_shadows = false,
        .title_end = 0xa6caf0ffu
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
    w95_release(ctx, ctx->combo_query, ctx->combo_query_cap);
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
    if(!ctx->input.key[W95_KEY_TAB] || !ctx->focus_count || (ctx->focus && ctx->focus == ctx->tab_input_owner && (!ctx->input.ctrl || ctx->capture_ctrl_tab))){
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
    ctx->tab_input_owner = 0;
    ctx->capture_ctrl_tab = false;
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
    s_w95_rect rect;
    int glyph;
} s_w95_text_quad;

/*========================================================================*/

static void w95_text_quads(s_w95 *ctx, const s_w95_text_quad *glyphs, unsigned count, s_w95_color color){
    s_w95_vertex *vertices = w95_mesh(ctx, W95_FONT_TEXTURE, count);

    if(!vertices){
        return;
    }

    for(unsigned i = 0; i < count; ++i){
        const s_w95_text_quad *g = &glyphs[i];
        s_w95_rect cell = w95_font_cell(g->glyph);
        w95_picture_vertices(vertices + i * 4u, g->rect, (float)cell.x / W95_FONT_WIDTH, (float)cell.y / W95_FONT_HEIGHT, (float)(cell.x + cell.w) / W95_FONT_WIDTH, (float)(cell.y + cell.h) / W95_FONT_HEIGHT, color);
    }
}

/*========================================================================*/

static int w95_next_tab_stop(int width){
    int tab = 4 * w95_font_advance(' ');

    return w95_coord((int64_t)width + tab - width % tab);
}

typedef enum{
    W95_TEXT_MULTILINE,
    W95_TEXT_LINE_SLICE,
    W95_TEXT_FIRST_LINE
} e_w95_text_run;

/*========================================================================*/

static int w95_run_text(s_w95 *draw, int x, int y, const char *str, size_t n, s_w95_color color, int scale, e_w95_text_run mode){
    s_w95_text_quad batch[32];
    unsigned count = 0;
    int width = 0, widest = 0;
    int64_t right = draw ? (int64_t)draw->clip.x + draw->clip.w : INT64_MAX;
    int64_t bottom = draw ? (int64_t)draw->clip.y + draw->clip.h : INT64_MAX;

    if(draw && (!draw->clip.w || !draw->clip.h || !(color & 255u))){
        return 0;
    }

    for(size_t i = 0; i < n && str[i]; ){
        if(y >= bottom){
            break;
        }

        //<----- the embedded font can extend one pixel left of the pen. only a newline can bring later glyphs back.
        if(draw && x + ((int64_t)width - 1) * scale >= right){
            if(mode != W95_TEXT_MULTILINE || (int64_t)y + W95_FONT_LINE * scale >= bottom){
                break;
            }

            while(i < n && str[i] && str[i] != '\n'){
                ++i;
            }

            if(i == n || !str[i]){
                break;
            }
        }

        uint32_t cp;
        i += w95_decode(str + i, n - i, &cp);

        if(mode == W95_TEXT_FIRST_LINE && (cp == '\r' || cp == '\n')){
            break;
        }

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
            width = w95_next_tab_stop(width);
            continue;
        }

        int index = w95_font_index(cp);
        const s_w95_glyph *glyph = &w95_glyphs[index];

        if(draw && glyph->width){
            int left = w95_coord(x + ((int64_t)width + glyph->left) * scale);
            int top = w95_coord((int64_t)y + glyph->top * scale);
            s_w95_rect rect = {left, top, glyph->width * scale, glyph->height * scale};
            s_w95_rect visible = w95_intersection(rect, draw->clip);

            if(visible.w > 0 && visible.h > 0){
                batch[count++] = (s_w95_text_quad){rect, index};

                if(count == sizeof(batch) / sizeof(batch[0])){
                    w95_text_quads(draw, batch, count, color);
                    count = 0;
                }
            }
        }

        width = w95_coord((int64_t)width + glyph->advance);
    }

    if(count){
        w95_text_quads(draw, batch, count, color);
    }

    return w95_max(width, widest);
}

/*========================================================================*/

int w95_text_width_n(const s_w95 *ctx, const char *str, size_t bytes){
    (void)ctx;
    return str ? w95_run_text(NULL, 0, 0, str, bytes, 0, 1, W95_TEXT_MULTILINE) : 0;
}

/*========================================================================*/

int w95_text_width(const s_w95 *ctx, const char *str){
    return str ? w95_text_width_n(ctx, str, strlen(str)) : 0;
}

/*========================================================================*/

void w95_text_n(s_w95 *ctx, int x, int y, const char *str, size_t n, s_w95_color color){
    if(str){
        w95_run_text(ctx, x, y, str, n, color, 1, W95_TEXT_MULTILINE);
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
        return ctx->owner == wm->popup && (wm->in_popup || (wm->hit == wm->popup_parent && w95_contains(wm->completion_anchor, ctx->input.mx, ctx->input.my)));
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
        wm->completion_anchor = (s_w95_rect){0};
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

    if(wm->layout_capture && ctx->active == wm->layout_capture){
        ctx->input.wheel_x = ctx->input.wheel_y = 0;
    }else{
        wm->layout_capture = 0;
    }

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

    if(wm->popup && wm->completion_anchor.w && in->key[W95_KEY_TAB]){
        w95_popup_close(ctx);
    }

    if(wm->popup){
        bool inside = w95_contains(wm->popup_rect, in->mx, in->my) || (wm->hit == wm->popup_parent && w95_contains(wm->completion_anchor, in->mx, in->my));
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

static void w95_window_title_background(s_w95 *ctx, const s_w95_window_state *win, bool active){
    size_t first = win->title_bg_start;
    size_t end = win->title_bg_end;

    w95_window_recolor(ctx, first, end, active ? ctx->style.title : ctx->style.inactive_title);

    if(first != end && active && ctx->style.title_end){
        //<----- the second and third vertices are the right edge of the title quad.
        w95_window_recolor(ctx, first + 1u, first + 3u, ctx->style.title_end);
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
            w95_window_title_background(ctx, win, active);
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
        r.y = w95_coord((int64_t)r.y + start);
        r.h = len;
    }else{
        r.x = w95_coord((int64_t)r.x + start);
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

static void w95_caption_button(s_w95 *ctx, s_w95_rect r, int kind, bool pressed, bool disabled){
    int x = r.x + (r.w - 8) / 2 + (int)pressed;
    int y = r.y + (r.h - 8) / 2 + (int)pressed;
    s_w95_color ink = disabled ? ctx->style.disabled : ctx->style.text;
    w95_fill(ctx, r, ctx->style.face);
    w95_bevel(ctx, r, pressed);

    if(kind == 0){
        int size = w95_min(7, w95_min(r.w, r.h) - 6);
        x = r.x + (r.w - size - 1) / 2 + (int)pressed;
        y = r.y + (r.h - size) / 2 + (int)pressed;

        for(int i = 0; i < size; ++i){
            w95_fill(ctx, (s_w95_rect){x + i, y + i, 2, 1}, ink);
            w95_fill(ctx, (s_w95_rect){x + size - 1 - i, y + i, 2, 1}, ink);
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
    w95_fill(ctx, r, 0xffffffffu);
    win->title_bg_end = ctx->vertex_count;
    w95_window_title_background(ctx, win, active);
    win->title_text_start = win->title_text_end = ctx->vertex_count;

    for(int i = 0; i < 3; ++i){
        if(!(win->flags & masks[i])){
            continue;
        }

        right -= size;
        s_w95_rect button = {right, r.y + 2, size, w95_max(1, r.h - 4)};
        s_w95_action action = w95_interact(ctx, w95_id(ctx, ids[i]), button, false);
        bool restored = (i == 1 && win->maximized) || (i == 2 && win->minimized);
        w95_caption_button(ctx, button, restored ? 3 : i, action.held && action.hovered, action.disabled);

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

static int w95_label_height(const char *text, size_t n, int width, bool wrap, int max_lines);

/*========================================================================*/

static void w95_dialog_dismiss(s_w95 *ctx, bool *open){
    *open = false;
    ctx->wm.windows[ctx->wm.current].seen = 0;
    ctx->input.key[W95_KEY_ESCAPE] = false;
    ctx->input.key[W95_KEY_ENTER] = false;
    ctx->input.key[W95_KEY_SPACE] = false;
}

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
        int text_h = w95_label_height(text, strlen(text), inner, true, INT_MAX);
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
            w95_dialog_dismiss(ctx, open);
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

static void w95_widget_text(s_w95 *ctx, s_w95_rect r, const char *text, size_t n, e_w95_align align, s_w95_color color, bool disabled, e_w95_text_run mode){
    if(!text || !n || !w95_push_clip(ctx, r)){
        return;
    }

    int width = align == W95_LEFT ? 0 : w95_run_text(NULL, 0, 0, text, n, 0, 1, mode);
    int x = r.x;
    int y = r.y + (r.h - W95_FONT_LINE) / 2;

    if(align == W95_CENTER){
        x += (r.w - width) / 2;
    }else if(align == W95_RIGHT){
        x += r.w - width;
    }

    if(disabled){
        w95_run_text(ctx, x + 1, y + 1, text, n, ctx->style.highlight, 1, mode);
        color = ctx->style.disabled;
    }

    w95_run_text(ctx, x, y, text, n, color, 1, mode);
    w95_pop_clip(ctx);
}

/*========================================================================*/

static void w95_widget_run(s_w95 *ctx, s_w95_rect r, const char *text, size_t n, e_w95_align align, s_w95_color color, bool disabled){
    w95_widget_text(ctx, r, text, n, align, color, disabled, W95_TEXT_MULTILINE);
}

/*========================================================================*/

static void w95_widget_caption(s_w95 *ctx, s_w95_rect r, const char *label, e_w95_align align, bool disabled){
    w95_widget_run(ctx, r, label, w95_visible(label), align, ctx->style.text, disabled);
}

/*========================================================================*/

static size_t w95_label_line(const char *s, size_t n, int limit, bool wrap, size_t *next){
    if(!wrap){
        const char *end = memchr(s, '\n', n);
        size_t count = end ? (size_t)(end - s) : n;
        *next = count + (end != NULL);
        return count;
    }

    size_t i = 0, word_end = 0;
    int width = 0;

    while(i < n && s[i] != '\n'){
        uint32_t cp;
        size_t bytes = w95_decode(s + i, n - i, &cp);
        int next_width = cp == '\t' ? w95_next_tab_stop(width) : w95_coord((int64_t)width + (cp == '\r' ? 0 : w95_font_advance(cp)));

        if(i && next_width > limit){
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

        width = next_width;
        i += bytes;
    }

    *next = i + (i < n);
    return i;
}

/*========================================================================*/

static int w95_label_height(const char *text, size_t n, int width, bool wrap, int max_lines){
    size_t pos = 0, consumed = 0;
    int lines = 1, line_h = W95_FONT_LINE + 1;
    max_lines = w95_min(max_lines, INT_MAX / line_h);

    while(pos < n && lines < max_lines){
        w95_label_line(text + pos, n - pos, width, wrap, &consumed);
        pos += consumed;

        if(pos < n || text[n - 1] == '\n'){
            ++lines;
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

    //<----- with an explicit height, only a single line is vertically centered.
    bool fixed = layout->has_next || (layout->sized && layout->height > 0);
    int height = w95_label_height(text, n, width, wrap, fixed ? 2 : INT_MAX);
    s_w95_rect r = w95_place(ctx, 0, height);

    if(background & 255u){
        w95_fill(ctx, r, background);
    }
    if(!w95_push_clip(ctx, r)){
        return;
    }

    int y = r.y + (height == line_h ? (r.h - line_h) / 2 : 0);

    while(pos < n && ctx->clip.w && y < (int64_t)ctx->clip.y + ctx->clip.h){
        size_t bytes = w95_label_line(text + pos, n - pos, r.w, wrap, &consumed);

        if((int64_t)y + line_h > ctx->clip.y){
            w95_widget_text(ctx, (s_w95_rect){r.x, y, r.w, line_h}, text + pos, bytes, align, foreground, ctx->disabled, W95_TEXT_LINE_SLICE);
        }

        pos += consumed;
        y = w95_coord((int64_t)y + line_h);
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
        w95_run_text(ctx, shadow_x, w95_coord((int64_t)y + 1), text, bytes, ctx->style.highlight, scale, W95_TEXT_LINE_SLICE);
        foreground = ctx->style.disabled;
    }

    w95_run_text(ctx, x, y, text, bytes, foreground, scale, W95_TEXT_LINE_SLICE);
    w95_run_text(ctx, shadow_x, y, text, bytes, foreground, scale, W95_TEXT_LINE_SLICE);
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

static void w95_item_check_mark(s_w95 *ctx, s_w95_rect mark, int value, bool disabled, bool held){
    if(mark.w < 1 || mark.h < 1){
        return;
    }

    int d = mark.w;
    s_w95_color ink = disabled ? ctx->style.shadow : ctx->style.text;
    w95_fill(ctx, mark, disabled || held ? ctx->style.face : ctx->style.field);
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
    if(radio){
        w95_widget_radio_mark(ctx, mark, value != 0, a.disabled);
    }else{
        w95_item_check_mark(ctx, mark, value, a.disabled, a.held);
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
            [W95_LIGHT_RED] = W95_COLOR_RED,    [W95_LIGHT_ORANGE] = W95_COLOR_ORANGE,
            [W95_LIGHT_YELLOW] = W95_COLOR_YELLOW, [W95_LIGHT_GREEN] = W95_COLOR_GREEN,
            [W95_LIGHT_BLUE] = W95_COLOR_BLUE,   [W95_LIGHT_INDIGO] = W95_COLOR_INDIGO,
            [W95_LIGHT_VIOLET] = W95_COLOR_VIOLET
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
    w95_meter_band(ctx, area, vertical, 0, warn, ctx->disabled ? ctx->style.shadow : W95_COLOR_GREEN);
    w95_meter_band(ctx, area, vertical, warn, danger, ctx->disabled ? ctx->style.shadow : W95_COLOR_YELLOW);
    w95_meter_band(ctx, area, vertical, danger, filled, ctx->disabled ? ctx->style.shadow : W95_COLOR_RED);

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

typedef struct{
    s_w95_rect rect;
    s_w95_id id;
    bool pressed;
} s_w95_tab_track;

/*========================================================================*/

static bool w95_tabs_page(s_w95 *ctx, const char *label, const s_w95_tab *tabs, int count, int *selected, int height, const char *const *keys, s_w95_tab_track *tracks){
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

        if(!w95_push_id(ctx, keys ? keys[i] : tab_id)){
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
            int side = w95_min(ctx->style.check_size, w95_max(1, tab.h - 4));
            target.w -= side + 3;
            s_w95_rect close = {target.x + target.w, tab.y + (tab.h - side) / 2, side, side};
            s_w95_action a = w95_interact(ctx, w95_id(ctx, "close"), close, false);
            w95_caption_button(ctx, close, 0, a.held && a.hovered, a.disabled);

            if(a.clicked){
                *tabs[i].open = false;
                if(active){
                    *selected = w95_widget_next_tab(tabs, count, -1, 1);
                }
            }
        }

        s_w95_id choose = w95_id(ctx, "choose");
        s_w95_action a = w95_interact(ctx, choose, target, true);

        if(tracks){
            tracks[i] = (s_w95_tab_track){target, choose, a.pressed};
        }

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

    if(*selected < 0 || !w95_begin_container(ctx, keys ? keys[*selected] : page_id, w95_inset(body, 2), ctx->style.padding)){
        w95_pop_id(ctx);
        return false;
    }

    return true;
}

/*========================================================================*/

bool w95_tabs_begin(s_w95 *ctx, const char *label, const s_w95_tab *tabs, int count, int *selected, int height){
    return w95_tabs_page(ctx, label, tabs, count, selected, height, NULL, NULL);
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

static bool w95_widget_list(s_w95 *ctx, s_w95_rect r, s_w95_id id, const char *const *items, const int *rows, int count, int *selected, s_w95_list_view *view, uint8_t *bits, bool popup, bool new_popup, const s_w95_completion *options, const char *query){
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
            if(options && options->images){
                s_w95_image icon = options->images[index];
                int width = w95_min(row_h, w95_max(0, line.w));
                w95_widget_image(ctx, (s_w95_rect){line.x, line.y, width, row_h}, icon, NULL, 0, W95_CENTER, ctx->style.text, a.disabled);
                line.x += width;
                line.w -= width;
            }

            w95_widget_run(ctx, line, item, strlen(item), W95_LEFT, highlight ? ctx->style.selection_text : ctx->style.text, a.disabled);
            size_t offset, length;

            if(query && *query && options && options->highlight && w95_match_text(item, query, options, &offset, &length)){
                int left = w95_text_width_n(ctx, item, offset);
                int width = w95_text_width_n(ctx, item + offset, length);
                s_w95_rect mark = {w95_coord((int64_t)line.x + left), line.y + (row_h + W95_FONT_LINE) / 2 - 1, width, 1};
                w95_fill(ctx, w95_intersection(mark, line), highlight ? ctx->style.selection_text : ctx->style.selection);
            }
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
            w95_widget_list(ctx, r, id, items, NULL, count, selected, view, NULL, false, false, NULL, NULL);
            changed = *selected != old;
        }else{
            view->candidate = w95_clamp(view->candidate, 0, w95_max(0, count - 1));
            view->anchor = w95_clamp(view->anchor, 0, w95_max(0, count - 1));
            changed = w95_widget_list(ctx, r, id, items, NULL, count, &view->candidate, view, bits, false, false, NULL, NULL) && count > 0;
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

bool w95_bitmap_combo(s_w95 *ctx, const char *label, const char *const *items, const s_w95_image *images, int count, int *selected){
    if(!ctx || count < 0 || (count && !items) || !selected || !w95_push_id(ctx, label)){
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
        s_w95_color ink = a.focused && !open ? ctx->style.selection_text : ctx->style.text;

        if(images){
            w95_widget_image(ctx, w95_inset(field, 2), images[*selected], item, strlen(item), W95_LEFT, ink, a.disabled);
        }else{
            w95_widget_run(ctx, w95_inset(field, 2), item, strlen(item), W95_LEFT, ink, a.disabled);
        }
    }

    s_w95_rect popup;
    if(open && w95_popup_begin(ctx, id, r, r.w, 2 + w95_min(8, count) * ctx->style.row_h, &popup)){
        bool commit = w95_widget_list(ctx, popup, w95_id(ctx, "choices"), items, NULL, count, &view->candidate, view, NULL, true, new_popup, &(s_w95_completion){.images = images}, NULL);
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

bool w95_combo(s_w95 *ctx, const char *label, const char *const *items, int count, int *selected){
    return w95_bitmap_combo(ctx, label, items, NULL, count, selected);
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

static int w95_tree_indent(int depth, int width){
    return w95_clamp(w95_coord(2 + 14LL * depth), 0, width);
}

/*========================================================================*/

static void w95_tree_disclosure(s_w95 *ctx, s_w95_rect line, int indent, bool expanded){
    s_w95_rect box = {w95_coord((int64_t)line.x + indent), w95_coord((int64_t)line.y + (line.h - 9) / 2), 9, 9};
    w95_fill(ctx, box, ctx->style.field);
    w95_outline(ctx, box, ctx->style.shadow);
    w95_fill(ctx, (s_w95_rect){box.x + 2, box.y + 4, 5, 1}, ctx->style.text);

    if(!expanded){
        w95_fill(ctx, (s_w95_rect){box.x + 4, box.y + 2, 1, 5}, ctx->style.text);
    }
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
            int indent = w95_tree_indent(nodes[index].depth, body.w);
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
            int indent = w95_tree_indent(nodes[index].depth, body.w);
            s_w95_color ink = i == row ? ctx->style.selection_text : ctx->style.text;

            if(i == row){
                w95_fill(ctx, line, ctx->style.selection);

                if(action.focused){
                    w95_focus_ring(ctx, line);
                }
            }

            if(w95_tree_branch(nodes, count, index)){
                w95_tree_disclosure(ctx, line, indent, nodes[index].expanded);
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

typedef struct{
    int grab;
    double last_press;
    bool pressed_here;
    bool reset;
} s_w95_divider;

typedef struct{
    int size;
    bool reset;
} s_w95_divider_result;

/*========================================================================*/

static int w95_split_adjust(const s_w95_split_pane *pair, int total, int current, int requested, bool keyboard){
    if(!pair || requested == current){
        return requested;
    }

    int max_left = pair[0].maximum ? pair[0].maximum : INT_MAX;
    int max_right = pair[1].maximum ? pair[1].maximum : INT_MAX;
    int low = w95_max(pair[0].minimum, total - max_right);
    int high = w95_min(max_left, total - pair[1].minimum);
    bool left_zero = pair[0].collapsible && total <= max_right && total >= pair[1].minimum;
    bool right_zero = pair[1].collapsible && total <= max_left && total >= pair[0].minimum;

    if(keyboard && low <= high){
        if(!current && requested > 0 && requested < low){
            return low;
        }
        if(current == total && requested < total && requested > high){
            return high;
        }
        if(current == low && requested < low && left_zero){
            return 0;
        }
        if(current == high && requested > high && right_zero){
            return total;
        }
    }

    int next = low <= high ? w95_clamp(requested, low, high) : current;

    if(left_zero && requested < abs(requested - next)){
        next = 0;
    }

    if(right_zero && total - requested < abs(requested - next)){
        next = total;
    }

    return next;
}

/*========================================================================*/

static s_w95_divider_result w95_split_handle(s_w95 *ctx, s_w95_id id, s_w95_rect rect, bool vertical, int size, int gap, int low, int high, bool deferred, bool resettable, bool locked, const s_w95_split_pane *pair, int total){
    s_w95_rect divider = w95_scroll_segment(rect, !vertical, size, gap);
    s_w95_divider_result result = {.size = size};
    s_w95_action action = {0};

    if(!locked){
        action = w95_interact(ctx, id, divider, true);
    }

    if(action.hovered || action.held){
        w95_set_cursor(ctx, vertical ? W95_CURSOR_SIZE_X : W95_CURSOR_SIZE_Y);
    }

    s_w95_divider *drag = locked ? NULL : w95_state(ctx, id, sizeof(*drag));

    if(drag){
        int pointer = vertical ? ctx->input.mx : ctx->input.my;
        int origin = vertical ? rect.x : rect.y;

        if(action.pressed){
            drag->grab = w95_coord((int64_t)pointer - origin - size);
            drag->reset = resettable && drag->pressed_here && w95_double_clicked(ctx) && ctx->input.time - drag->last_press <= 0.4;
            drag->last_press = ctx->input.time;
            drag->pressed_here = true;
            ctx->wm.layout_capture = id;
            result.reset = drag->reset;
        }

        if((action.held || action.released) && !drag->reset){
            int proposed = w95_clamp(w95_coord((int64_t)pointer - origin - drag->grab), low, high);
            proposed = w95_split_adjust(pair, total, size, proposed, false);

            if(deferred && !action.released && proposed != size){
                s_w95_rect marker = w95_scroll_segment(rect, !vertical, proposed, gap);
                w95_overlay_begin(ctx, w95_intersection(rect, ctx->clip));
                w95_focus_ring(ctx, marker);
                w95_overlay_end(ctx);
            }else{
                result.size = proposed;
            }
        }else if(action.focused && !action.disabled && !action.held && !action.released){
            int delta = ctx->input.key[vertical ? W95_KEY_RIGHT : W95_KEY_DOWN] - ctx->input.key[vertical ? W95_KEY_LEFT : W95_KEY_UP];
            result.size = w95_clamp(w95_coord((int64_t)size + delta * (ctx->input.shift ? 8 : 1)), low, high);

            if(ctx->input.key[W95_KEY_HOME]){
                result.size = low;
            }else if(ctx->input.key[W95_KEY_END]){
                result.size = high;
            }

            result.size = w95_split_adjust(pair, total, size, result.size, true);
        }
    }

    divider = w95_scroll_segment(rect, !vertical, result.size, gap);

    if(divider.w > 0 && divider.h > 0){
        w95_fill(ctx, divider, ctx->style.face);
        w95_bevel(ctx, divider, false);

        if(action.focused){
            w95_focus_ring(ctx, w95_inset(divider, 1));
        }
    }

    return result;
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
    size = w95_split_handle(ctx, w95_id(ctx, label), rect, vertical, size, gap, low, high, false, false, false, NULL, 0).size;
    *first_size = size;
    *first = w95_scroll_segment(rect, !vertical, 0, size);
    *second = w95_scroll_segment(rect, !vertical, size + gap, space - size);

    return size != old;
}

/*========================================================================*/

static int w95_split_max(const s_w95_split_pane *pane){
    return pane->maximum > 0 ? pane->maximum : INT_MAX;
}

/*========================================================================*/

//<----- distribute the remainder among eligible panes, redistributing shares that hit a limit.
static int64_t w95_split_share(const s_w95_split_pane *panes, const s_w95_split_position *positions, int count, s_w95_rect *bounds, int64_t amount, bool proportional, bool grow){
    while(amount > 0){
        long double weights = 0.0L;

        for(int i = 0; i < count; ++i){
            bool eligible = !positions || !positions[i].collapsed;
            bool flexible = panes[i].pixels == 0 && (!positions || !positions[i].set);
            int room = grow ? w95_split_max(&panes[i]) - bounds[i].w : bounds[i].w - panes[i].minimum;

            if(eligible && room > 0 && (!proportional || flexible)){
                weights += grow ? (panes[i].weight ? panes[i].weight : 1u) : (unsigned)room;
            }
        }

        if(weights <= 0.0L){
            break;
        }

        int64_t previous = amount;

        for(int i = 0; i < count && amount > 0; ++i){
            bool flexible = panes[i].pixels == 0 && (!positions || !positions[i].set);
            int room = grow ? w95_split_max(&panes[i]) - bounds[i].w : bounds[i].w - panes[i].minimum;

            if((positions && positions[i].collapsed) || room <= 0 || (proportional && !flexible)){
                continue;
            }

            unsigned weight = grow ? (panes[i].weight ? panes[i].weight : 1u) : (unsigned)room;
            int share = (int)fminl(room, amount * (long double)weight / weights);
            bounds[i].w += grow ? share : -share;
            amount -= share;
            weights -= weight;
        }

        if(previous == amount){
            break;
        }
    }

    return amount;
}

/*========================================================================*/

bool w95_split_measure(s_w95_rect rect, bool vertical, int thickness, const s_w95_split_pane *panes, const s_w95_split_position *positions, int count, s_w95_rect *bounds){
    if(!panes || !bounds || count < 1 || thickness < 1 || rect.w < 0 || rect.h < 0){
        return false;
    }

    int length = vertical ? rect.w : rect.h;
    int gap = count > 1 ? w95_min(thickness, length / (count - 1)) : 0;
    int space = length - gap * (count - 1);
    int64_t minimum = 0;
    int64_t used = 0;

    for(int i = 0; i < count; ++i){
        if(panes[i].pixels < 0 || panes[i].minimum < 0 || panes[i].maximum < 0 || (panes[i].maximum && panes[i].maximum < panes[i].minimum)){
            return false;
        }
        if(positions && ((positions[i].set && positions[i].pixels < 0) || (positions[i].collapsed && !panes[i].collapsible))){
            return false;
        }

        if(!positions || !positions[i].collapsed){
            minimum += panes[i].minimum;
        }
    }

    bool compressed = minimum > space;
    int remaining = space;

    for(int i = 0; i < count; ++i){
        int size = 0;

        if(!positions || !positions[i].collapsed){
            int preferred = positions && positions[i].set ? positions[i].pixels : panes[i].pixels;
            size = w95_clamp(preferred, panes[i].minimum, w95_split_max(&panes[i]));

            if(compressed){
                size = minimum ? (int)((int64_t)remaining * panes[i].minimum / minimum) : 0;
                remaining -= size;
                minimum -= panes[i].minimum;
            }
        }

        bounds[i].w = size;
        used += size;
    }

    space = length - gap * (count - 1);

    if(used > space){
        w95_split_share(panes, positions, count, bounds, used - space, false, false);
    }else if(used < space){
        int64_t rest = w95_split_share(panes, positions, count, bounds, space - used, true, true);
        w95_split_share(panes, positions, count, bounds, rest, false, true);
    }

    int offset = 0;

    for(int i = 0; i < count; ++i){
        int size = bounds[i].w;
        bounds[i] = w95_scroll_segment(rect, !vertical, offset, size);
        offset += size;

        if(i + 1 < count){
            offset += gap;
        }
    }

    return true;
}

/*========================================================================*/

bool w95_splitter_regions(s_w95 *ctx, const char *label, s_w95_rect rect, bool vertical, int thickness, bool deferred, const s_w95_split_pane *panes, s_w95_split_position *positions, int count, s_w95_rect *bounds){
    if(!ctx || !label || !positions || !w95_split_measure(rect, vertical, thickness, panes, positions, count, bounds) || !w95_push_id(ctx, label)){
        return false;
    }

    bool changed = false;
    int gap = count > 1 ? w95_min(thickness, (vertical ? rect.w : rect.h) / (count - 1)) : 0;

    for(int i = 0; i + 1 < count; ++i){
        int size = vertical ? bounds[i].w : bounds[i].h;
        int total = size + (vertical ? bounds[i + 1].w : bounds[i + 1].h);
        int low = w95_max(panes[i].collapsible ? 0 : panes[i].minimum, total - w95_split_max(&panes[i + 1]));
        int high = w95_min(w95_split_max(&panes[i]), total - (panes[i + 1].collapsible ? 0 : panes[i + 1].minimum));
        s_w95_rect pair = bounds[i];

        if(vertical){
            pair.w = total + gap;
        }else{
            pair.h = total + gap;
        }

        bool locked = panes[i].locked || panes[i + 1].locked || low > high;
        s_w95_divider_result result = w95_split_handle(ctx, w95_id(ctx, "divider"), pair, vertical, size, gap, low, high, deferred, true, locked, panes + i, total);

        if(result.reset){
            memset(positions, 0, (size_t)count * sizeof(*positions));
            w95_split_measure(rect, vertical, thickness, panes, positions, count, bounds);
            changed = true;
        }else if(result.size != size){
            int next = result.size;

            //<----- freeze the other panes at their displayed sizes so the immediate drag is local.
            for(int j = 0; j < count; ++j){
                positions[j].pixels = vertical ? bounds[j].w : bounds[j].h;
                positions[j].set = true;
            }

            positions[i] = (s_w95_split_position){next, true, !next && panes[i].collapsible};
            positions[i + 1] = (s_w95_split_position){total - next, true, next == total && panes[i + 1].collapsible};
            bounds[i] = w95_scroll_segment(pair, !vertical, 0, next);
            bounds[i + 1] = w95_scroll_segment(pair, !vertical, next + gap, total - next);
            changed |= next != size;
        }
    }

    w95_pop_id(ctx);

    return changed;
}

/*========================================================================*/

typedef struct{
    uint64_t frame;
    s_w95_id owner;
    s_w95_id grab;
    s_w95_rect host;
    s_w95_rect clip;
    s_w95_rect groups[W95_DOCK_FLOAT];
    s_w95_rect tabs[W95_DOCK_CAPACITY];
    s_w95_window_placement last[W95_DOCK_CAPACITY];
    bool shown[W95_DOCK_CAPACITY];
    int source;
    int press_x;
    int press_y;
    bool dragging;
    bool disabled;
} s_w95_dock_view;

/*========================================================================*/

static bool w95_dock_specs(const s_w95_dock_panel *panels, int count){
    if(count < 0 || count > W95_DOCK_CAPACITY || (count && !panels)){
        return false;
    }

    for(int i = 0; i < count; ++i){
        const s_w95_dock_panel *p = panels + i;

        if(!p->title || !*p->title || (unsigned)p->initial > W95_DOCK_FLOAT || p->min_w < 0 || p->min_h < 0 || p->max_w < 0 || p->max_h < 0 || (p->max_w && p->max_w < p->min_w) || (p->max_h && p->max_h < p->min_h)){
            return false;
        }
    }

    return true;
}

/*========================================================================*/

static bool w95_dock_valid(const s_w95_dock_layout *layout, int count){
    if(!layout || count < 0 || count > W95_DOCK_CAPACITY || layout->count != count){
        return false;
    }

    uint32_t seen = 0u;

    for(int i = 0; i < count; ++i){
        int p = layout->order[i];
        s_w95_rect r = layout->floating[i].bounds;

        if(p < 0 || p >= count || (seen & (UINT32_C(1) << p)) || (unsigned)layout->region[i] > W95_DOCK_FLOAT || r.w < 1 || r.h < 1){
            return false;
        }

        seen |= UINT32_C(1) << p;
    }

    for(int i = 0; i < W95_DOCK_FLOAT; ++i){
        if(layout->selected[i] < -1 || layout->selected[i] >= count || layout->edge[i].pixels < 0 || layout->edge[i].collapsed){
            return false;
        }
    }

    return true;
}

/*========================================================================*/

bool w95_dock_init(s_w95_dock_layout *layout, const s_w95_dock_panel *panels, int count){
    if(!layout || !w95_dock_specs(panels, count)){
        return false;
    }

    for(int i = 0; i < count; ++i){
        for(int j = 0; j < i; ++j){
            if(strcmp(panels[i].title, panels[j].title) == 0){
                return false;
            }
        }
    }

    *layout = (s_w95_dock_layout){.count = count};

    for(int g = 0; g < W95_DOCK_FLOAT; ++g){
        layout->selected[g] = -1;
    }

    for(int i = 0; i < count; ++i){
        e_w95_dock_region g = panels[i].initial;
        layout->order[i] = i;
        layout->region[i] = g;
        layout->floating[i].bounds = (s_w95_rect){24 + i * 6, 32 + i * 6, 320, 220};

        if(g != W95_DOCK_FLOAT && layout->selected[g] < 0){
            layout->selected[g] = i;
        }
    }

    return true;
}

/*========================================================================*/

bool w95_dock_restore(s_w95_dock_layout *layout, const s_w95_dock_layout *saved, int count){
    if(!layout || !w95_dock_valid(saved, count)){
        return false;
    }

    *layout = *saved;

    return true;
}

/*========================================================================*/

static int w95_dock_current(const s_w95_dock_layout *layout, e_w95_dock_region region){
    int selected = layout->selected[region];

    if(selected >= 0 && !layout->hidden[selected] && layout->region[selected] == region){
        return selected;
    }

    for(int i = 0; i < layout->count; ++i){
        int panel = layout->order[i];

        if(!layout->hidden[panel] && layout->region[panel] == region){
            return panel;
        }
    }

    return -1;
}

/*========================================================================*/

bool w95_dock_move(s_w95_dock_layout *layout, int panel, e_w95_dock_region region, int before){
    if(!layout || !w95_dock_valid(layout, layout->count) || panel < 0 || panel >= layout->count || (unsigned)region > W95_DOCK_FLOAT || before < -1 || before >= layout->count){
        return false;
    }
    if(before >= 0 && layout->region[before] != region){
        return false;
    }
    if(before == panel){
        return true;
    }

    e_w95_dock_region old = layout->region[panel];
    int order[W95_DOCK_CAPACITY];
    int n = 0;

    for(int i = 0; i < layout->count; ++i){
        int p = layout->order[i];

        if(p == before){
            order[n++] = panel;
        }

        if(p != panel){
            order[n++] = p;
        }
    }

    if(before < 0){
        order[n++] = panel;
    }

    memcpy(layout->order, order, (size_t)n * sizeof(*order));
    layout->region[panel] = region;

    if(old != W95_DOCK_FLOAT){
        layout->selected[old] = w95_dock_current(layout, old);
    }

    if(region != W95_DOCK_FLOAT && !layout->hidden[panel]){
        layout->selected[region] = panel;
    }

    return true;
}

/*========================================================================*/

static s_w95_dock_view *w95_dock_view(s_w95 *ctx, const char *label){
    return w95_state(ctx, w95_hash(UINT64_C(0x6713f9be1dd8f249), label), sizeof(s_w95_dock_view));
}

/*========================================================================*/

static void w95_dock_content(s_w95 *ctx, const char *label, const s_w95_dock_panel *panels, int p, w95_dock_draw_fn draw, void *user){
    if(draw && w95_push_id(ctx, panels[p].title)){
        //<----- preserve child widget identities while moving between mdi surfaces and tab groups.
        ctx->path[ctx->id_depth - 1] = w95_hash(w95_window_id(label), panels[p].title);
        draw(ctx, p, user);
        w95_pop_id(ctx);
    }
}

/*========================================================================*/

static void w95_dock_press(s_w95 *ctx, s_w95_dock_view *view, int panel, s_w95_id id){
    view->grab = id;
    ctx->wm.layout_capture = id;
    view->source = panel;
    view->press_x = ctx->input.mx;
    view->press_y = ctx->input.my;
    view->dragging = false;
}

/*========================================================================*/

static void w95_dock_group(s_w95 *ctx, const char *label, s_w95_dock_view *view, const s_w95_dock_panel *panels, s_w95_dock_layout *layout, e_w95_dock_region region, w95_dock_draw_fn draw, void *user){
    s_w95_rect rect = view->groups[region];
    const char *const groups[] = {"center", "top", "bottom", "left", "right"};
    int current = layout->selected[region];

    if(current < 0 || rect.w < 1 || rect.h < 1 || !w95_begin_container(ctx, groups[region], rect, 0)){
        return;
    }

    s_w95_tab tabs[W95_DOCK_CAPACITY];
    s_w95_tab_track tracks[W95_DOCK_CAPACITY] = {0};
    const char *keys[W95_DOCK_CAPACITY];
    bool open[W95_DOCK_CAPACITY];
    int ids[W95_DOCK_CAPACITY];
    int n = 0;
    int selected = -1;

    for(int i = 0; i < layout->count; ++i){
        int p = layout->order[i];

        if(!layout->hidden[p] && layout->region[p] == region){
            ids[n] = p;
            keys[n] = panels[p].title;
            open[n] = true;
            tabs[n] = (s_w95_tab){keys[n], 0, (panels[p].flags & W95_DOCK_NO_CLOSE) ? NULL : &open[n]};

            if(p == current){
                selected = n;
            }

            ++n;
        }
    }

    if(n > 0 && w95_tabs_page(ctx, "tabs", tabs, n, &selected, rect.h, keys, tracks)){
        w95_dock_content(ctx, label, panels, ids[selected], draw, user);
        w95_tabs_end(ctx);
    }

    for(int i = 0; i < n; ++i){
        int p = ids[i];
        view->tabs[p] = w95_intersection(tracks[i].rect, ctx->clip);

        if(!open[i]){
            layout->hidden[p] = true;
        }

        if(tracks[i].pressed && !(panels[p].flags & W95_DOCK_NO_MOVE)){
            w95_dock_press(ctx, view, p, tracks[i].id);
        }
    }

    layout->selected[region] = selected >= 0 ? ids[selected] : -1;
    w95_end_container(ctx);
}

/*========================================================================*/

//<----- split the occupied edges around a flexible middle using the same handles as ordinary panes.
static s_w95_rect w95_dock_axis(s_w95 *ctx, s_w95_rect rect, bool vertical, const s_w95_dock_panel *panels, s_w95_dock_layout *layout, s_w95_rect *groups){
    e_w95_dock_region edges[3] = {vertical ? W95_DOCK_LEFT : W95_DOCK_TOP, W95_DOCK_CENTER, vertical ? W95_DOCK_RIGHT : W95_DOCK_BOTTOM};
    s_w95_split_pane specs[3] = {0};
    s_w95_split_position positions[3] = {0};
    s_w95_rect bounds[3] = {0};
    int regions[3];
    int n = 0;

    for(int i = 0; i < 3; ++i){
        int region = edges[i];
        int p = layout->selected[region];

        if(i != 1 && p < 0){
            continue;
        }

        regions[n] = region;

        if(p >= 0){
            specs[n].minimum = vertical ? panels[p].min_w : panels[p].min_h;
            specs[n].maximum = vertical ? panels[p].max_w : panels[p].max_h;
            specs[n].locked = (panels[p].flags & W95_DOCK_NO_RESIZE) != 0;
        }

        if(i == 1 && !vertical){
            //<----- side panels share the middle row; account for their vertical limits together.
            for(int side = W95_DOCK_LEFT; side <= W95_DOCK_RIGHT; ++side){
                int neighbor = layout->selected[side];

                if(neighbor >= 0){
                    specs[n].minimum = w95_max(specs[n].minimum, panels[neighbor].min_h);
                    specs[n].maximum = 0;
                    specs[n].locked |= (panels[neighbor].flags & W95_DOCK_NO_RESIZE) != 0;
                }
            }
        }

        if(i != 1){
            specs[n].pixels = w95_max(1, (vertical ? rect.w : rect.h) / 4);
            positions[n] = layout->edge[region];
        }

        ++n;
    }

    w95_splitter_regions(ctx, vertical ? "left/right" : "top/bottom", rect, vertical, 5, false, specs, positions, n, bounds);
    s_w95_rect middle = {0};

    for(int i = 0; i < n; ++i){
        int region = regions[i];

        if(region == W95_DOCK_CENTER){
            middle = bounds[i];
        }else{
            groups[region] = bounds[i];
            layout->edge[region] = positions[i];
        }
    }

    return middle;
}

/*========================================================================*/

void w95_dockspace(s_w95 *ctx, const char *label, s_w95_rect rect, const s_w95_dock_panel *panels, int count, s_w95_dock_layout *layout, w95_dock_draw_fn draw, void *user){
    if(!ctx || !label || rect.w < 0 || rect.h < 0 || !w95_dock_specs(panels, count) || !w95_dock_valid(layout, count)){
        return;
    }

    s_w95_dock_view *view = w95_dock_view(ctx, label);

    if(!view || !w95_begin_container(ctx, label, rect, 0)){
        return;
    }

    if(view->frame + 1u != ctx->frame){
        view->grab = 0;
    }

    view->frame = ctx->frame;
    view->host = rect;
    view->clip = ctx->clip;
    view->owner = ctx->owner;
    view->disabled = ctx->disabled;
    memset(view->tabs, 0, sizeof(view->tabs));
    memset(view->groups, 0, sizeof(view->groups));

    for(int g = 0; g < W95_DOCK_FLOAT; ++g){
        layout->selected[g] = w95_dock_current(layout, (e_w95_dock_region)g);
    }

    s_w95_rect middle = w95_dock_axis(ctx, rect, false, panels, layout, view->groups);
    view->groups[W95_DOCK_CENTER] = w95_dock_axis(ctx, middle, true, panels, layout, view->groups);

    for(int g = 0; g < W95_DOCK_FLOAT; ++g){
        int p = layout->selected[g];

        if(p >= 0){
            s_w95_rect *r = &view->groups[g];

            if(panels[p].max_w){
                r->w = w95_min(r->w, panels[p].max_w);
            }

            if(panels[p].max_h){
                r->h = w95_min(r->h, panels[p].max_h);
            }

            w95_dock_group(ctx, label, view, panels, layout, (e_w95_dock_region)g, draw, user);
        }
    }

    w95_end_container(ctx);
}

/*========================================================================*/

static bool w95_dock_can_drop(const s_w95_dock_panel *panel, e_w95_dock_region from, e_w95_dock_region to){
    if(panel->flags & W95_DOCK_NO_MOVE){
        return false;
    }
    if(from == to){
        return true;
    }
    if(to == W95_DOCK_FLOAT){
        return !(panel->flags & W95_DOCK_NO_FLOAT);
    }

    return !(panel->flags & W95_DOCK_NO_DOCK) && (!panel->allowed_regions || (panel->allowed_regions & (1u << to)));
}

/*========================================================================*/

static s_w95_id w95_dock_under_pointer(s_w95 *ctx, s_w95_id skip){
    const s_w95_wm *wm = &ctx->wm;

    for(int rank = wm->count - 1; rank >= 0; --rank){
        const s_w95_window_state *w = &wm->windows[wm->order[rank]];

        if(w->id != skip && w->initialized && w->seen + 1u >= wm->frame && w95_contains(w->visible, ctx->input.mx, ctx->input.my)){
            return w->id;
        }
    }

    return 0;
}

/*========================================================================*/

static s_w95_rect w95_dock_edge(s_w95_rect host, e_w95_dock_region region){
    bool vertical = region == W95_DOCK_LEFT || region == W95_DOCK_RIGHT;
    int length = vertical ? host.w : host.h;
    int band = w95_min(40, length / 5);

    return w95_scroll_segment(host, !vertical, region == W95_DOCK_RIGHT || region == W95_DOCK_BOTTOM ? length - band : 0, band);
}

/*========================================================================*/

static void w95_dock_drop(s_w95 *ctx, s_w95_dock_view *view, const s_w95_dock_panel *panels, s_w95_dock_layout *layout){
    if(!view->grab){
        return;
    }

    int p = view->source;
    bool release = ctx->input.released[W95_MOUSE_LEFT];

    if(view->disabled || ctx->disabled || ctx->wm.popup || (ctx->wm.modal && ctx->wm.modal != view->owner) || p < 0 || p >= layout->count || layout->hidden[p] || ctx->input.key[W95_KEY_ESCAPE] || (!release && ctx->active != view->grab)){
        view->grab = 0;
        return;
    }

    int mx = ctx->input.mx;
    int my = ctx->input.my;
    view->dragging |= llabs((int64_t)mx - view->press_x) >= 4 || llabs((int64_t)my - view->press_y) >= 4;

    if(!view->dragging){
        if(release){
            view->grab = 0;
        }

        return;
    }

    ctx->capture_mouse = true;
    ctx->input.wheel_x = ctx->input.wheel_y = 0;
    e_w95_dock_region from = layout->region[p];
    e_w95_dock_region target = W95_DOCK_FLOAT;
    s_w95_id skip = from == W95_DOCK_FLOAT ? w95_window_id(panels[p].title) : 0;
    bool over = !ctx->input.ctrl && w95_contains(view->clip, mx, my) && w95_dock_under_pointer(ctx, skip) == view->owner;
    s_w95_rect marker = {0};
    int before = -1;

    if(over){
        target = W95_DOCK_CENTER;

        for(int g = W95_DOCK_TOP; g < W95_DOCK_FLOAT; ++g){
            s_w95_rect edge = w95_dock_edge(view->host, (e_w95_dock_region)g);

            if(w95_contains(edge, mx, my) || w95_contains(view->groups[g], mx, my)){
                target = (e_w95_dock_region)g;
                break;
            }
        }

        marker = view->groups[target];

        if(!marker.w || !marker.h){
            marker = target == W95_DOCK_CENTER ? view->host : w95_dock_edge(view->host, target);
        }

        for(int i = 0; i < layout->count; ++i){
            int tab = layout->order[i];
            s_w95_rect r = view->tabs[tab];

            if(w95_contains(r, mx, my)){
                target = layout->region[tab];
                before = tab;
                bool after = mx >= (int64_t)r.x + r.w / 2;

                if(after){
                    before = -1;

                    for(int j = i + 1; j < layout->count; ++j){
                        int next = layout->order[j];

                        if(!layout->hidden[next] && layout->region[next] == target){
                            before = next;
                            break;
                        }
                    }
                }

                marker = (s_w95_rect){after ? w95_coord((int64_t)r.x + r.w - 2) : r.x, r.y, 3, r.h};
                break;
            }
        }

        marker = w95_intersection(marker, view->clip);
    }else{
        marker = layout->floating[p].bounds;
        marker.x = w95_coord((int64_t)mx - 22);
        marker.y = w95_coord((int64_t)my - ctx->style.title_h / 2);
    }

    bool allowed = w95_dock_can_drop(panels + p, from, target);

    if(release){
        if(allowed && (target != W95_DOCK_FLOAT || from != target)){
            if(target == W95_DOCK_FLOAT){
                layout->floating[p] = (s_w95_window_placement){.bounds = marker};
                view->shown[p] = false;
            }

            w95_dock_move(layout, p, target, before);
        }

        view->grab = 0;
    }else if(allowed){
        w95_overlay_begin(ctx, ctx->wm.workspace);

        if(over){
            for(int g = W95_DOCK_TOP; g < W95_DOCK_FLOAT; ++g){
                if(w95_dock_can_drop(panels + p, from, (e_w95_dock_region)g)){
                    w95_focus_ring(ctx, w95_intersection(view->clip, w95_dock_edge(view->host, (e_w95_dock_region)g)));
                }
            }
        }

        w95_outline(ctx, marker, ctx->style.selection);
        w95_outline(ctx, w95_inset(marker, 1), ctx->style.selection);
        w95_overlay_end(ctx);
    }
}

/*========================================================================*/

static bool w95_dock_placement_equal(s_w95_window_placement a, s_w95_window_placement b){
    return a.bounds.x == b.bounds.x && a.bounds.y == b.bounds.y && a.bounds.w == b.bounds.w && a.bounds.h == b.bounds.h && a.minimized == b.minimized && a.maximized == b.maximized;
}

/*========================================================================*/

void w95_dock_floats(s_w95 *ctx, const char *label, const s_w95_dock_panel *panels, int count, s_w95_dock_layout *layout, w95_dock_draw_fn draw, void *user){
    if(!ctx || !label || ctx->wm.current >= 0 || ctx->wm.in_popup || !w95_dock_specs(panels, count) || !w95_dock_valid(layout, count)){
        return;
    }

    s_w95_dock_view *view = w95_dock_view(ctx, label);

    if(!view || view->frame != ctx->frame){
        return;
    }

    bool disabled = ctx->disabled;
    ctx->disabled |= view->disabled;

    for(int p = 0; p < count; ++p){
        if(layout->region[p] != W95_DOCK_FLOAT || layout->hidden[p]){
            view->shown[p] = false;
            continue;
        }

        const s_w95_dock_panel *spec = panels + p;
        unsigned flags = W95_WINDOW_BORDER | W95_WINDOW_TITLE;
        flags |= (spec->flags & W95_DOCK_NO_RESIZE) ? 0u : W95_WINDOW_RESIZE;
        flags |= (spec->flags & W95_DOCK_NO_MOVE) ? 0u : W95_WINDOW_MOVE;
        flags |= (spec->flags & W95_DOCK_NO_CLOSE) ? 0u : W95_WINDOW_CLOSE;
        w95_window_limits(ctx, spec->title, w95_max(32, spec->min_w), w95_max(ctx->style.title_h + 6, spec->min_h), spec->max_w, spec->max_h);

        if(!view->shown[p] || !w95_dock_placement_equal(layout->floating[p], view->last[p])){
            w95_window_set_placement(ctx, spec->title, layout->floating[p]);
        }

        bool open = true;

        if(w95_begin_window(ctx, spec->title, layout->floating[p].bounds, &open, flags)){
            if(ctx->input.pressed[W95_MOUSE_LEFT] && ctx->wm.hit == ctx->owner && ctx->wm.drag_id && ctx->active == ctx->wm.drag_id && !ctx->wm.drag_edges && (flags & W95_WINDOW_MOVE)){
                w95_dock_press(ctx, view, p, ctx->wm.drag_id);
            }

            w95_dock_content(ctx, label, panels, p, draw, user);
            w95_end_window(ctx);
        }

        layout->hidden[p] = !open;
        view->shown[p] = w95_window_get_placement(ctx, spec->title, layout->floating + p);
        view->last[p] = layout->floating[p];
    }

    w95_dock_drop(ctx, view, panels, layout);
    ctx->disabled = disabled;
}

/*========================================================================*/

static bool w95_scroll_panel_open(s_w95 *ctx, const char *label, s_w95_rect frame, int content_w, int content_h, s_w95_scroll *offset){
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

bool w95_scroll_panel_begin(s_w95 *ctx, const char *label, int height, int content_w, int content_h, s_w95_scroll *offset){
    if(!ctx || !label || !offset){
        return false;
    }

    return w95_scroll_panel_open(ctx, label, w95_place(ctx, 0, height), content_w, content_h, offset);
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
    bool activate = w95_widget_list(ctx, frame, id, items, NULL, count, selected, &view->list, NULL, false, false, NULL, NULL);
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

        if((levels & (unsigned)row.level) && w95_match_text(row.text ? row.text : "", cache->search ? cache->search : "", NULL, NULL, NULL)){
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
    w95_widget_text(ctx, line, message, SIZE_MAX, W95_LEFT, ink, ctx->disabled, W95_TEXT_FIRST_LINE);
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

static void w95_edit_clipboard_copy(s_w95 *ctx, char *text, size_t start, size_t end){
    char saved = text[end];
    text[end] = 0;
    ctx->platform.set_clipboard(ctx->platform.user, text + start);
    text[end] = saved;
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
            w95_edit_clipboard_copy(ctx, buf, lo, hi);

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

typedef struct{
    unsigned offset;
    int column;
} s_w95_code_stop;

typedef struct{
    size_t count;
    s_w95_code_stop stops[];
} s_w95_code_stops;

typedef struct{
    size_t start;
    s_w95_code_stops *index;
    unsigned lex_in;
    unsigned lex_out;
    unsigned markers;
    s_w95_color color;
    int width;
    int row_end;
    int widest;
    bool simple;
    bool stale;
    bool has_brace;
} s_w95_code_line;

typedef struct{
    int first;
    int last;
    int furthest;
} s_w95_code_fold;

typedef struct{
    size_t offset;
    size_t removed;
    size_t inserted;
    size_t anchor;
    size_t caret;
    char data[];
} s_w95_code_change;

struct s_w95_code{
    s_w95_allocator allocator;
    char *text;
    uint8_t *tokens;
    s_w95_code_line *lines;
    s_w95_code_fold *folds;
    size_t fold_capacity;
    int fold_count;
    s_w95_code_change *history[128];
    size_t length;
    size_t capacity;
    size_t token_capacity;
    size_t line_capacity;
    int line_count;
    int history_count;
    int history_at;
    s_w95_edit_view view;
    w95_code_lexer_fn lexer;
    void *lexer_user;
    int tab;
    int wrap;
    int widest;
    int rows;
    size_t bracket;
    size_t partner;
    size_t bracket_caret;
    int dirty_first;
    int dirty_last;
    bool folding;
    bool find_open;
    bool find_replace;
    bool sensitive;
    bool word;
    char query[256];
    char replacement[256];
    bool reveal;
};

/*========================================================================*/

static void *w95_model_reserve(s_w95_allocator allocator, void *old, size_t *capacity, size_t count, size_t element){
    if(count <= *capacity){
        return old;
    }
    if(count > SIZE_MAX / element){
        return NULL;
    }

    size_t next = *capacity > SIZE_MAX / element / 2u ? count : *capacity * 2u;

    if(next < count){
        next = count;
    }

    void *buffer = allocator.alloc(allocator.user, next * element);

    if(buffer){
        if(old){
            memcpy(buffer, old, *capacity * element);
            allocator.free(allocator.user, old);
        }

        *capacity = next;
    }

    return buffer;
}

/*========================================================================*/

static bool w95_code_storage(s_w95_code *code, size_t length, int lines){
    char *text = w95_model_reserve(code->allocator, code->text, &code->capacity, length + 1u, 1);

    if(!text){
        return false;
    }

    code->text = text;
    uint8_t *tokens = w95_model_reserve(code->allocator, code->tokens, &code->token_capacity, length + 1u, 1);

    if(!tokens){
        return false;
    }

    code->tokens = tokens;
    s_w95_code_line *index = w95_model_reserve(code->allocator, code->lines, &code->line_capacity, (size_t)lines, sizeof(*index));

    if(!index){
        return false;
    }

    code->lines = index;

    return true;
}

/*========================================================================*/

static int w95_code_line_at(const s_w95_code *code, size_t pos){
    int lo = 0, hi = code->line_count;

    while(lo + 1 < hi){
        int mid = lo + (hi - lo) / 2;

        if(code->lines[mid].start <= pos){
            lo = mid;
        }else{
            hi = mid;
        }
    }

    return lo;
}

/*========================================================================*/

static size_t w95_code_end(const s_w95_code *code, int line){
    return line + 1 < code->line_count ? code->lines[line + 1].start - 1u : code->length;
}

/*========================================================================*/

//<----- normalize common file line endings and reject malformed UTF-8 before committing any change.
static bool w95_code_source(const char *text, char *out, size_t *length, int *breaks){
    size_t n = strlen(text), used = 0;
    int lines = 0;

    if(n >= INT_MAX){
        return false;
    }

    for(size_t i = 0; i < n; ){
        uint32_t cp;
        size_t bytes = w95_decode(text + i, n - i, &cp);

        if(bytes == 1u && (unsigned char)text[i] >= 128u){
            return false;
        }

        if(cp == '\r' || cp == '\n'){
            if(out){
                out[used] = '\n';
            }

            ++lines;
            ++used;
            i += cp == '\r' && text[i + 1] == '\n' ? 2u : 1u;
        }else{
            if(out){
                memcpy(out + used, text + i, bytes);
            }

            used += bytes;
            i += bytes;
        }
    }

    *length = used;
    *breaks = lines;

    return true;
}

/*========================================================================*/

s_w95_code *w95_code_create(const char *text, const s_w95_allocator *allocator){
    s_w95_allocator a = allocator ? *allocator : (s_w95_allocator){NULL, w95_default_alloc, w95_default_free};
    size_t length;
    int breaks;
    text = text ? text : "";

    if(!a.alloc || !a.free || !w95_code_source(text, NULL, &length, &breaks)){
        return NULL;
    }

    s_w95_code *code = a.alloc(a.user, sizeof(*code));

    if(!code){
        return NULL;
    }

    *code = (s_w95_code){.allocator = a, .length = length, .line_count = breaks + 1, .bracket_caret = SIZE_MAX, .dirty_last = breaks};

    if(!w95_code_storage(code, length, code->line_count)){
        w95_code_destroy(code);
        return NULL;
    }

    w95_code_source(text, code->text, &length, &breaks);
    code->text[length] = 0;
    code->lines[0] = (s_w95_code_line){.stale = true};
    int row = 1;

    for(size_t i = 0; i < length; ++i){
        if(code->text[i] == '\n'){
            code->lines[row++] = (s_w95_code_line){.start = i + 1u, .stale = true};
        }
    }

    return code;
}

/*========================================================================*/

void w95_code_destroy(s_w95_code *code){
    if(!code){
        return;
    }

    s_w95_allocator a = code->allocator;

    for(int i = 0; i < code->history_count; ++i){
        a.free(a.user, code->history[i]);
    }

    for(int i = 0; code->lines && i < code->line_count; ++i){
        if(code->lines[i].index){
            a.free(a.user, code->lines[i].index);
        }
    }

    if(code->text){
        a.free(a.user, code->text);
    }

    if(code->tokens){
        a.free(a.user, code->tokens);
    }

    if(code->folds){
        a.free(a.user, code->folds);
    }

    if(code->lines){
        a.free(a.user, code->lines);
    }

    a.free(a.user, code);
}

/*========================================================================*/

const char *w95_code_text(const s_w95_code *code){
    return code ? code->text : "";
}

/*========================================================================*/

int w95_code_lines(const s_w95_code *code){
    return code ? code->line_count : 0;
}

/*========================================================================*/

bool w95_code_select(s_w95_code *code, size_t anchor, size_t caret){
    if(!code || anchor > code->length || caret > code->length || ((unsigned char)code->text[anchor] & 0xc0u) == 0x80u || ((unsigned char)code->text[caret] & 0xc0u) == 0x80u){
        return false;
    }

    code->view.anchor = anchor;
    code->view.caret = caret;
    code->reveal = true;

    return true;
}

/*========================================================================*/

void w95_code_selection(const s_w95_code *code, size_t *anchor, size_t *caret){
    if(anchor){
        *anchor = code ? code->view.anchor : 0;
    }

    if(caret){
        *caret = code ? code->view.caret : 0;
    }
}

/*========================================================================*/

static void w95_code_dirty(s_w95_code *code, int first, int last){
    code->dirty_first = w95_min(code->dirty_first, first);
    code->dirty_last = w95_max(code->dirty_last, last);
}

/*========================================================================*/

//<----- starts and prefix maxima are both ordered, including for overlapping folds.
static int w95_code_fold_bound(const s_w95_code *code, int line, bool overlap){
    int lo = 0, hi = code->fold_count;

    while(lo < hi){
        int mid = lo + (hi - lo) / 2;
        int key = overlap ? code->folds[mid].furthest : code->folds[mid].first;

        if(key < line){
            lo = mid + 1;
        }else{
            hi = mid;
        }
    }

    return lo;
}

/*========================================================================*/

static int w95_code_fold_end(const s_w95_code *code, int line){
    int i = w95_code_fold_bound(code, line, false);

    return i < code->fold_count && code->folds[i].first == line ? code->folds[i].last : -1;
}

/*========================================================================*/

//<----- open folds touched by the edit and shift surviving headers with their source lines.
static void w95_code_open_folds(s_w95_code *code, int first, int last, int delta, bool include_header){
    int write = w95_code_fold_bound(code, first, true);

    for(int read = write; read < code->fold_count; ++read){
        s_w95_code_fold fold = code->folds[read];

        if(fold.first > last){
            if(!delta && write == read){
                return;
            }

            fold.first += delta;
            fold.last += delta;
        }else if(fold.last >= first && (include_header || fold.first < first)){
            w95_code_dirty(code, fold.first, fold.last);
            continue;
        }

        fold.furthest = write ? w95_max(code->folds[write - 1].furthest, fold.last) : fold.last;
        code->folds[write++] = fold;
    }

    code->fold_count = write;
}

/*========================================================================*/

//<----- keep unaffected physical lines and token classifications across local edits.
static bool w95_code_splice(s_w95_code *code, size_t lo, size_t remove, const char *insert, size_t bytes, int breaks){
    size_t hi = lo + remove;
    size_t length = code->length - remove + bytes;
    int first = w95_code_line_at(code, lo);
    int last = w95_code_line_at(code, hi);
    int count = code->line_count - (last - first) + breaks;

    if(!w95_code_storage(code, length, count)){
        return false;
    }

    int delta = breaks - (last - first);
    w95_code_open_folds(code, first, last, delta, true);

    if(code->dirty_last >= first){
        code->dirty_last = code->dirty_last > last ? code->dirty_last + delta : first + breaks;
    }

    for(int i = first + 1; i <= last; ++i){
        if(code->lines[i].index){
            code->allocator.free(code->allocator.user, code->lines[i].index);
        }
    }

    if(delta){
        memmove(code->lines + first + breaks + 1, code->lines + last + 1, (size_t)(code->line_count - last - 1) * sizeof(*code->lines));
    }

    if(remove != bytes){
        memmove(code->text + lo + bytes, code->text + hi, code->length - hi + 1u);
        memmove(code->tokens + lo + bytes, code->tokens + hi, code->length - hi);
    }

    memcpy(code->text + lo, insert, bytes);
    code->lines[first].stale = true;
    int row = first;

    for(size_t i = 0; i < bytes; ++i){
        if(insert[i] == '\n'){
            code->lines[++row] = (s_w95_code_line){.start = lo + i + 1u, .stale = true};
        }
    }

    if(remove != bytes){
        for(int i = row + 1; i < count; ++i){
            code->lines[i].start = code->lines[i].start - remove + bytes;
        }
    }

    code->length = length;
    code->line_count = count;
    code->view.anchor = code->view.caret = lo + bytes;
    code->bracket_caret = SIZE_MAX;
    w95_code_dirty(code, first, row);
    code->reveal = true;

    return true;
}

/*========================================================================*/

bool w95_code_replace(s_w95_code *code, const char *text){
    size_t bytes;
    int breaks;

    if(!code || !text || !w95_code_source(text, NULL, &bytes, &breaks)){
        return false;
    }

    size_t lo = code->view.anchor < code->view.caret ? code->view.anchor : code->view.caret;
    size_t hi = code->view.anchor > code->view.caret ? code->view.anchor : code->view.caret;
    size_t removed = hi - lo;

    if((!bytes && !removed) || bytes >= (size_t)INT_MAX - (code->length - removed) || removed > SIZE_MAX - sizeof(s_w95_code_change) - bytes){
        return false;
    }

    s_w95_allocator a = code->allocator;
    s_w95_code_change *edit = a.alloc(a.user, sizeof(*edit) + removed + bytes);

    if(!edit){
        return false;
    }

    *edit = (s_w95_code_change){.offset = lo, .removed = removed, .inserted = bytes, .anchor = code->view.anchor, .caret = code->view.caret};
    memcpy(edit->data, code->text + lo, removed);
    w95_code_source(text, edit->data + removed, &bytes, &breaks);

    if(!w95_code_splice(code, lo, removed, edit->data + removed, bytes, breaks)){
        a.free(a.user, edit);
        return false;
    }

    while(code->history_count > code->history_at){
        a.free(a.user, code->history[--code->history_count]);
    }

    int limit = (int)(sizeof(code->history) / sizeof(code->history[0]));

    if(code->history_count == limit){
        a.free(a.user, code->history[0]);
        memmove(code->history, code->history + 1, (size_t)(limit - 1) * sizeof(*code->history));
        --code->history_count;
    }

    code->history[code->history_count++] = edit;
    code->history_at = code->history_count;

    return true;
}

/*========================================================================*/

static bool w95_code_history(s_w95_code *code, bool redo){
    if(!code || (redo ? code->history_at >= code->history_count : code->history_at == 0)){
        return false;
    }

    s_w95_code_change *edit = code->history[redo ? code->history_at : code->history_at - 1];
    size_t bytes = redo ? edit->inserted : edit->removed;
    const char *data = edit->data + (redo ? edit->removed : 0);
    int breaks = 0;

    for(size_t i = 0; i < bytes; ++i){
        breaks += data[i] == '\n';
    }

    if(!w95_code_splice(code, edit->offset, redo ? edit->removed : edit->inserted, data, bytes, breaks)){
        return false;
    }

    code->history_at += redo ? 1 : -1;

    if(!redo){
        w95_code_select(code, edit->anchor, edit->caret);
    }

    return true;
}

/*========================================================================*/

bool w95_code_undo(s_w95_code *code){
    return w95_code_history(code, false);
}

/*========================================================================*/

bool w95_code_redo(s_w95_code *code){
    return w95_code_history(code, true);
}

/*========================================================================*/

static unsigned char w95_ascii_fold(unsigned char c){
    return c >= 'A' && c <= 'Z' ? (unsigned char)(c + 'a' - 'A') : c;
}

/*========================================================================*/

static bool w95_text_prefix_equal(const char *text, const char *prefix, size_t bytes, bool sensitive){
    for(size_t i = 0; i < bytes; ++i){
        unsigned char a = (unsigned char)text[i], b = (unsigned char)prefix[i];

        if(!a || (sensitive ? a != b : w95_ascii_fold(a) != w95_ascii_fold(b))){
            return false;
        }
    }

    return true;
}

/*========================================================================*/

static bool w95_code_word(unsigned char c){
    return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_' || c >= 128u;
}

/*========================================================================*/

static bool w95_code_match_at(const s_w95_code *code, size_t i, const char *needle, size_t n, bool sensitive, bool word){
    if(n > code->length - i || ((unsigned char)code->text[i + n] & 0xc0u) == 0x80u){
        return false;
    }
    if(word && ((i && w95_code_word((unsigned char)code->text[i - 1])) || w95_code_word((unsigned char)code->text[i + n]))){
        return false;
    }

    return w95_text_prefix_equal(code->text + i, needle, n, sensitive);
}

/*========================================================================*/

bool w95_code_find(s_w95_code *code, const char *needle, bool case_sensitive, bool whole_word){
    if(!code || !needle || !*needle){
        return false;
    }

    size_t n = strlen(needle);
    size_t from = code->view.caret > code->view.anchor ? code->view.caret : code->view.anchor;

    for(int pass = 0; pass < 2; ++pass){
        size_t stop = pass ? from : code->length;

        for(size_t i = pass ? 0u : from; i < stop && n <= code->length - i; i = w95_widget_next(code->text, code->length, i)){
            if(w95_code_match_at(code, i, needle, n, case_sensitive, whole_word)){
                return w95_code_select(code, i, i + n);
            }
        }
    }

    return false;
}

/*========================================================================*/

int w95_code_replace_all(s_w95_code *code, const char *needle, const char *replacement, bool case_sensitive, bool whole_word){
    if(!code || !needle || !*needle || !replacement){
        return 0;
    }

    size_t n = strlen(needle), bytes = strlen(replacement), first = 0, last = 0;
    int count = 0;

    for(size_t i = 0; i < code->length; ){
        if(w95_code_match_at(code, i, needle, n, case_sensitive, whole_word)){
            if(!count){
                first = i;
            }

            ++count;
            i += n;
            last = i;
        }else{
            i = w95_widget_next(code->text, code->length, i);
        }
    }

    size_t kept = last - first - (size_t)count * n;

    if(!count || bytes > ((size_t)INT_MAX - 1u - kept) / (size_t)count){
        return 0;
    }

    char *result = code->allocator.alloc(code->allocator.user, kept + (size_t)count * bytes + 1u);

    if(!result){
        return 0;
    }

    size_t used = 0;

    for(size_t i = first; i < last; ){
        if(w95_code_match_at(code, i, needle, n, case_sensitive, whole_word)){
            memcpy(result + used, replacement, bytes);
            used += bytes;
            i += n;
        }else{
            size_t next = w95_widget_next(code->text, code->length, i);
            memcpy(result + used, code->text + i, next - i);
            used += next - i;
            i = next;
        }
    }

    result[used] = 0;
    size_t anchor = code->view.anchor, caret = code->view.caret;
    w95_code_select(code, first, last);
    bool changed = w95_code_replace(code, result);
    code->allocator.free(code->allocator.user, result);

    if(!changed){
        w95_code_select(code, anchor, caret);
        return 0;
    }

    s_w95_code_change *edit = code->history[code->history_at - 1];
    edit->anchor = anchor;
    edit->caret = caret;

    return count;
}

/*========================================================================*/

void w95_code_open_find(s_w95_code *code, bool replace){
    if(code){
        code->find_open = true;
        code->find_replace = replace;
    }
}

/*========================================================================*/

bool w95_code_find_dialog(s_w95 *ctx, const char *title, s_w95_code *code, bool read_only){
    if(!ctx || !title || !code || !code->find_open){
        return false;
    }

    s_w95_find draft = {.query = code->query, .query_capacity = sizeof(code->query),
                        .replacement = code->find_replace && !read_only ? code->replacement : NULL,
                        .replacement_capacity = sizeof(code->replacement), .case_sensitive = code->sensitive, .whole_word = code->word};
    e_w95_find_action action = w95_find_dialog(ctx, title, &code->find_open, false, &draft);
    code->sensitive = draft.case_sensitive;
    code->word = draft.whole_word;

    if(action == W95_FIND_ALL && !read_only){
        return w95_code_replace_all(code, code->query, code->replacement, code->sensitive, code->word) > 0;
    }

    if(action == W95_FIND_REPLACE && !read_only && *code->query){
        size_t lo = code->view.anchor < code->view.caret ? code->view.anchor : code->view.caret;
        size_t hi = code->view.anchor > code->view.caret ? code->view.anchor : code->view.caret;
        size_t n = strlen(code->query);
        bool match = hi - lo == n && w95_code_match_at(code, lo, code->query, n, code->sensitive, code->word);

        if(match || w95_code_find(code, code->query, code->sensitive, code->word)){
            return w95_code_replace(code, code->replacement);
        }
    }

    if(action == W95_FIND_NEXT){
        w95_code_find(code, code->query, code->sensitive, code->word);
    }

    return false;
}

/*========================================================================*/

bool w95_code_mark(s_w95_code *code, int line, unsigned markers, s_w95_color color){
    if(!code || line < 0 || line >= code->line_count || (markers & ~(W95_CODE_BOOKMARK | W95_CODE_ERROR))){
        return false;
    }

    code->lines[line].markers = markers;
    code->lines[line].color = color;

    return true;
}

/*========================================================================*/

unsigned w95_code_markers(const s_w95_code *code, int line, s_w95_color *color){
    bool valid = code && line >= 0 && line < code->line_count;

    if(color){
        *color = valid ? code->lines[line].color : 0u;
    }

    return valid ? code->lines[line].markers : 0u;
}

/*========================================================================*/

bool w95_code_fold(s_w95_code *code, int first_line, int last_line, bool collapsed){
    if(!code || first_line < 0 || first_line >= code->line_count || last_line <= first_line || last_line >= code->line_count){
        return false;
    }

    int at = w95_code_fold_bound(code, first_line, false);
    bool present = at < code->fold_count && code->folds[at].first == first_line;

    if(!present && !collapsed){
        return true;
    }

    int old_end = present ? code->folds[at].last : first_line;

    if(collapsed && !present){
        s_w95_code_fold *folds = w95_model_reserve(code->allocator, code->folds, &code->fold_capacity, (size_t)code->fold_count + 1u, sizeof(*folds));

        if(!folds){
            return false;
        }

        code->folds = folds;
        memmove(folds + at + 1, folds + at, (size_t)(code->fold_count - at) * sizeof(*folds));
        ++code->fold_count;
    }

    if(collapsed){
        size_t start = code->lines[first_line + 1].start;
        size_t end = w95_code_end(code, last_line);

        if((code->view.caret >= start && code->view.caret <= end) || (code->view.anchor >= start && code->view.anchor <= end)){
            w95_code_select(code, start - 1u, start - 1u);
        }

        if(present && old_end == last_line){
            return true;
        }

        code->folds[at] = (s_w95_code_fold){.first = first_line, .last = last_line};
    }else{
        --code->fold_count;
        memmove(code->folds + at, code->folds + at + 1, (size_t)(code->fold_count - at) * sizeof(*code->folds));
    }

    for(int i = at; i < code->fold_count; ++i){
        int furthest = i ? w95_max(code->folds[i - 1].furthest, code->folds[i].last) : code->folds[i].last;

        if(i > at && code->folds[i].furthest == furthest){
            break;
        }

        code->folds[i].furthest = furthest;
    }

    w95_code_dirty(code, first_line, collapsed ? w95_max(old_end, last_line) : old_end);

    return true;
}

/*========================================================================*/

size_t w95_code_c_token(const char *text, size_t bytes, unsigned *state, e_w95_code_token *token, void *user){
    static const char *const keywords[] = {
        "_Alignas", "_Alignof", "_Atomic", "_BitInt", "_Bool", "_Complex", "_Decimal128", "_Decimal32", "_Decimal64",
        "_Generic", "_Imaginary", "_Noreturn", "_Static_assert", "_Thread_local", "alignas", "alignof", "and",
        "and_eq", "asm", "auto", "bitand", "bitor", "bool", "break", "case", "catch", "char", "char16_t", "char32_t",
        "char8_t", "class", "co_await", "co_return", "co_yield", "compl", "concept", "const", "const_cast", "consteval",
        "constexpr", "constinit", "continue", "decltype", "default", "delete", "do", "double", "dynamic_cast", "else", "enum",
        "explicit", "export", "extern", "false", "final", "float", "for", "friend", "goto", "if", "import", "inline", "int",
        "long", "module", "mutable", "namespace", "new", "noexcept", "not", "not_eq", "nullptr", "operator", "or",
        "or_eq", "override", "private", "protected", "public", "register", "reinterpret_cast", "requires", "restrict",
        "return", "short", "signed", "sizeof", "static", "static_assert", "static_cast", "struct", "switch", "template",
        "this", "thread_local", "throw", "true", "try", "typedef", "typeid", "typename", "typeof", "typeof_unqual",
        "union", "unsigned", "using", "virtual", "void", "volatile", "wchar_t", "while", "xor", "xor_eq"
    };
    (void)user;

    if(!text || !bytes || !state || !token){
        return 0;
    }

    unsigned char c = (unsigned char)text[0];
    size_t i = 1;
    *token = W95_CODE_PLAIN;

    if(*state == 1u || (c == '/' && bytes > 1u && text[1] == '*')){
        i = *state == 1u ? 0u : 2u;
        *state = 1u;
        *token = W95_CODE_COMMENT;

        while(i + 1u < bytes){
            if(text[i] == '*' && text[i + 1] == '/'){
                *state = 0u;
                return i + 2u;
            }

            ++i;
        }

        return bytes;
    }

    if(*state == 4u || (c == '/' && bytes > 1u && text[1] == '/')){
        *token = W95_CODE_COMMENT;
        *state = text[bytes - 1] == '\\' ? 4u : 0u;
        return bytes;
    }

    if(*state == 2u || *state == 3u || c == '"' || c == '\''){
        char quote = *state == 2u ? '"' : *state == 3u ? '\'' : (char)c;
        i = *state ? 0u : 1u;
        *token = W95_CODE_STRING;
        *state = 0u;

        while(i < bytes){
            char current = text[i++];

            if(current == '\\'){
                if(i == bytes){
                    *state = quote == '"' ? 2u : 3u;
                }else{
                    ++i;
                }
            }else if(current == quote){
                break;
            }
        }

        return i;
    }

    if(c == '#'){
        while(i < bytes && (text[i] == ' ' || text[i] == '\t')){
            ++i;
        }

        while(i < bytes && w95_code_word((unsigned char)text[i])){
            ++i;
        }

        *token = W95_CODE_DIRECTIVE;
    }else if(w95_code_word(c) || (c == '.' && bytes > 1u && text[1] >= '0' && text[1] <= '9')){
        bool number = (c >= '0' && c <= '9') || c == '.';

        while(i < bytes){
            unsigned char next = (unsigned char)text[i];

            if(!w95_code_word(next) && !(number && (next == '.' || next == '\'' || ((next == '-' || next == '+') && strchr("eEpP", text[i - 1]))))){
                break;
            }

            ++i;
        }

        if(number){
            *token = W95_CODE_NUMBER;
        }else{
            size_t lo = 0, hi = sizeof(keywords) / sizeof(keywords[0]);

            while(lo < hi){
                size_t mid = lo + (hi - lo) / 2u;
                int order = strncmp(text, keywords[mid], i);

                if(!order && !keywords[mid][i]){
                    *token = W95_CODE_KEYWORD;
                    break;
                }

                if(order <= 0){
                    hi = mid;
                }else{
                    lo = mid + 1u;
                }
            }
        }
    }else if(c == ' ' || c == '\t'){
        while(i < bytes && (text[i] == ' ' || text[i] == '\t')){
            ++i;
        }
    }

    return i;
}

/*========================================================================*/

static int w95_code_advance(int col, char c, int tab){
    return w95_coord((int64_t)col + (c == '\t' ? tab - col % tab : 1));
}

/*========================================================================*/

//<----- sparse checkpoints bound seeking cost on long tabbed or multibyte lines.
static void w95_code_index_columns(s_w95_code *code, s_w95_code_line *row, size_t end){
    size_t bytes = end - row->start;
    size_t count = !row->simple && bytes >= 512u ? 1u + (bytes - 1u) / 256u : 0u;

    if(row->index && row->index->count != count){
        code->allocator.free(code->allocator.user, row->index);
        row->index = NULL;
    }

    if(!count){
        return;
    }

    if(!row->index){
        row->index = code->allocator.alloc(code->allocator.user, sizeof(*row->index) + count * sizeof(*row->index->stops));

        if(!row->index){
            return;
        }
    }

    row->index->count = count;
    int column = 0;
    size_t pos = row->start;

    for(size_t i = 0; i < count; ++i){
        size_t target = row->start + i * 256u;

        while(pos < target){
            column = w95_code_advance(column, code->text[pos], code->tab);
            pos = w95_widget_next(code->text, end, pos);
        }

        row->index->stops[i] = (s_w95_code_stop){(unsigned)(pos - row->start), column};
    }
}

/*========================================================================*/

static void w95_code_measure(s_w95_code *code, int line, unsigned state){
    s_w95_code_line *row = &code->lines[line];
    size_t end = w95_code_end(code, line);
    int open_braces = 0;
    code->tokens[end] = W95_CODE_PLAIN;
    row->lex_in = state;
    row->simple = true;
    row->width = 0;
    row->has_brace = row->stale = false;

    for(size_t i = row->start; i < end; ){
        e_w95_code_token token = W95_CODE_PLAIN;
        size_t bytes = code->lexer(code->text + i, end - i, &state, &token, code->lexer_user);

        if(!bytes || bytes > end - i || ((unsigned char)code->text[i + bytes] & 0xc0u) == 0x80u){
            bytes = w95_widget_next(code->text, end, i) - i;
            token = W95_CODE_PLAIN;
        }

        if(token < W95_CODE_PLAIN || token > W95_CODE_DIRECTIVE){
            token = W95_CODE_PLAIN;
        }

        memset(code->tokens + i, (int)token, bytes);
        size_t limit = i + bytes;

        while(i < limit){
            char c = code->text[i];
            if(token == W95_CODE_PLAIN){
                if(c == '{'){
                    ++open_braces;
                }else if(c == '}' && open_braces){
                    --open_braces;
                }
            }

            row->simple &= c != '\t' && (unsigned char)c < 128u;
            row->width = w95_code_advance(row->width, c, code->tab);
            i = w95_widget_next(code->text, end, i);
        }
    }

    row->lex_out = state;
    row->has_brace = open_braces != 0;
    w95_code_index_columns(code, row, end);
}

/*========================================================================*/

static int w95_code_physical_prefix(const s_w95_code *code, int visual, int count){
    int lo = 0, hi = count - 1;

    while(lo < hi){
        int mid = lo + (hi - lo) / 2;

        if(code->lines[mid].row_end <= visual){
            lo = mid + 1;
        }else{
            hi = mid;
        }
    }

    return lo;
}

/*========================================================================*/

static void w95_code_layout(s_w95_code *code, const s_w95_code_options *opt, int wrap){
    w95_code_lexer_fn lexer = opt->lexer ? opt->lexer : w95_code_c_token;
    int tab = opt->tab_width > 0 ? w95_min(opt->tab_width, 32) : 4;
    bool folding = (opt->flags & W95_CODE_FOLDING) != 0;
    bool measure = code->tab != tab || code->lexer != lexer || code->lexer_user != opt->user;

    bool full = measure || code->wrap != wrap || code->folding != folding;

    if(!full && code->dirty_last < 0){
        return;
    }

    code->tab = tab;
    code->lexer = lexer;
    code->lexer_user = opt->user;
    code->folding = folding;
    code->wrap = wrap;
    code->bracket_caret = SIZE_MAX;
    int first = full ? 0 : code->dirty_first;
    unsigned state = first ? code->lines[first - 1].lex_out : 0u;
    int rows = first ? code->lines[first - 1].row_end : 0;
    int widest = first ? code->lines[first - 1].widest : 0;
    int old_previous = rows;
    int fold = w95_code_fold_bound(code, first, false);
    int hidden = -1;

    if(first && folding && code->fold_count){
        int previous = w95_code_physical_prefix(code, rows - 1, first);
        hidden = w95_code_fold_end(code, previous);
    }

    for(int i = first; i < code->line_count; ++i){
        s_w95_code_line *row = &code->lines[i];
        unsigned old_state = row->lex_out;
        int old_end = row->row_end;
        bool visible = i > hidden;

        if(measure || row->stale || row->lex_in != state){
            w95_code_measure(code, i, state);
        }

        state = row->lex_out;

        if(visible){
            int count = wrap && row->width ? 1 + (row->width - 1) / wrap : 1;
            rows = w95_coord((int64_t)rows + count);
            widest = w95_max(widest, row->width);
        }

        if(fold < code->fold_count && code->folds[fold].first == i){
            if(folding && visible){
                hidden = code->folds[fold].last;
            }

            ++fold;
        }

        //<----- at an unchanged visible line both layouts share the same active fold, if any.
        //<----- the previous cached endpoint must also belong to a surviving suffix line.
        if(!full && i - 1 > code->dirty_last && visible && old_end > old_previous && rows == old_end && widest == row->widest && state == old_state){
            break;
        }

        row->row_end = rows;
        row->widest = widest;
        old_previous = old_end;
    }

    code->rows = code->lines[code->line_count - 1].row_end;
    code->widest = code->lines[code->line_count - 1].widest;
    code->dirty_first = INT_MAX;
    code->dirty_last = -1;
}

/*========================================================================*/

static int w95_code_physical(const s_w95_code *code, int visual){
    return w95_code_physical_prefix(code, visual, code->line_count);
}

/*========================================================================*/

static int w95_code_top(const s_w95_code *code, int line){
    return line ? code->lines[line - 1].row_end : 0;
}

/*========================================================================*/

static int w95_code_column(const s_w95_code *code, int line, size_t pos){
    const s_w95_code_line *row = &code->lines[line];

    if(row->simple){
        return (int)(pos - row->start);
    }

    s_w95_code_stop stop = {0};

    if(row->index){
        size_t bucket = (pos - row->start) / 256u;
        stop = row->index->stops[bucket < row->index->count ? bucket : row->index->count - 1u];
    }

    int col = stop.column;

    for(size_t i = row->start + stop.offset; i < pos; i = w95_widget_next(code->text, pos, i)){
        col = w95_code_advance(col, code->text[i], code->tab);
    }

    return col;
}

/*========================================================================*/

static size_t w95_code_offset(const s_w95_code *code, int line, int target, int *column){
    const s_w95_code_line *row = &code->lines[line];

    if(row->simple){
        *column = w95_clamp(target, 0, row->width);
        return row->start + (size_t)*column;
    }

    s_w95_code_stop stop = {0};

    if(row->index){
        size_t lo = 0, hi = row->index->count;

        while(lo + 1u < hi){
            size_t mid = lo + (hi - lo) / 2u;

            if(row->index->stops[mid].column <= target){
                lo = mid;
            }else{
                hi = mid;
            }
        }

        stop = row->index->stops[lo];
    }

    int col = stop.column;
    size_t i = row->start + stop.offset, end = w95_code_end(code, line);

    while(i < end){
        int next = w95_code_advance(col, code->text[i], code->tab);

        if(next > target){
            break;
        }

        col = next;
        i = w95_widget_next(code->text, end, i);
    }

    *column = col;

    return i;
}

/*========================================================================*/

static size_t w95_code_bracket(const s_w95_code *code, size_t pos){
    const char *pairs = "()[]{}";
    const char *symbol = pos < code->length ? strchr(pairs, code->text[pos]) : NULL;

    if(!symbol || code->tokens[pos] != W95_CODE_PLAIN){
        return SIZE_MAX;
    }

    int index = (int)(symbol - pairs);
    char mate = pairs[index ^ 1];
    size_t depth = 1;

    for(size_t i = pos; (index & 1) ? i > 0 : i + 1u < code->length; ){
        i = (index & 1) ? i - 1u : i + 1u;

        if(code->tokens[i] != W95_CODE_PLAIN){
            continue;
        }

        if(code->text[i] == *symbol){
            ++depth;
        }else if(code->text[i] == mate && !--depth){
            return i;
        }
    }

    return SIZE_MAX;
}

/*========================================================================*/

static void w95_code_brackets(s_w95_code *code){
    size_t pos = code->view.caret;

    if(pos == code->bracket_caret){
        return;
    }

    code->bracket_caret = pos;
    code->bracket = pos;
    code->partner = w95_code_bracket(code, pos);

    if(code->partner == SIZE_MAX && pos){
        code->bracket = pos - 1u;
        code->partner = w95_code_bracket(code, pos - 1u);
    }
}

/*========================================================================*/

static void w95_code_toggle_fold(s_w95_code *code, int line){
    s_w95_code_line *row = &code->lines[line];
    int folded = w95_code_fold_end(code, line);

    if(folded >= 0){
        w95_code_fold(code, line, folded, false);
        return;
    }

    size_t end = w95_code_end(code, line);

    for(size_t i = row->start; i < end; ++i){
        if(code->text[i] != '{' || code->tokens[i] != W95_CODE_PLAIN){
            continue;
        }

        size_t peer = w95_code_bracket(code, i);

        if(peer != SIZE_MAX && peer > end){
            w95_code_fold(code, line, w95_code_line_at(code, peer), true);
            break;
        }
    }
}

/*========================================================================*/

static int w95_code_visual(const s_w95_code *code, int line, int column){
    int top = w95_code_top(code, line);

    return code->wrap ? w95_min(code->lines[line].row_end - 1, w95_coord((int64_t)top + column / code->wrap)) : top;
}

/*========================================================================*/

static bool w95_code_indent(s_w95_code *code, bool automatic){
    size_t at = code->view.anchor < code->view.caret ? code->view.anchor : code->view.caret;
    size_t start = code->lines[w95_code_line_at(code, at)].start;
    size_t end = start;

    while(automatic && end < at && (code->text[end] == ' ' || code->text[end] == '\t')){
        ++end;
    }

    if(end == start){
        return w95_code_replace(code, "\n");
    }

    size_t bytes = end - start;
    char *indent = code->allocator.alloc(code->allocator.user, bytes + 2u);

    if(!indent){
        return false;
    }

    indent[0] = '\n';
    memcpy(indent + 1, code->text + start, bytes);
    indent[bytes + 1] = 0;
    bool changed = w95_code_replace(code, indent);
    code->allocator.free(code->allocator.user, indent);

    return changed;
}

/*========================================================================*/

static bool w95_code_keys(s_w95 *ctx, s_w95_code *code, unsigned flags, int page){
    s_w95_edit_view *v = &code->view;
    const bool *key = ctx->input.key;
    bool writable = !(flags & W95_CODE_READ_ONLY);

    if(key[W95_KEY_UP] || key[W95_KEY_DOWN] || key[W95_KEY_PAGE_UP] || key[W95_KEY_PAGE_DOWN]){
        int line = w95_code_line_at(code, v->caret);
        int column = w95_code_column(code, line, v->caret);
        int row = w95_code_visual(code, line, column);
        int step = key[W95_KEY_UP] ? -1 : key[W95_KEY_DOWN] ? 1 : key[W95_KEY_PAGE_UP] ? -page : page;
        int target = w95_clamp(w95_coord((int64_t)row + step), 0, code->rows - 1);
        int next = w95_code_physical(code, target);
        int next_col = w95_coord((int64_t)column + (int64_t)((target - w95_code_top(code, next)) - (row - w95_code_top(code, line))) * code->wrap);
        v->caret = w95_code_offset(code, next, next_col, &column);

        if(!ctx->input.shift){
            v->anchor = v->caret;
        }
    }else{
        w95_edit_move(ctx, code->text, code->length, v);

        if(code->folding && (key[W95_KEY_LEFT] || key[W95_KEY_RIGHT])){
            int line = w95_code_line_at(code, v->caret);
            int next = code->lines[line].row_end;

            if(next == w95_code_top(code, line)){
                int header = w95_code_physical(code, next - 1);
                v->caret = key[W95_KEY_RIGHT] && next < code->rows ? code->lines[w95_code_physical(code, next)].start : w95_code_end(code, header);

                if(!ctx->input.shift){
                    v->anchor = v->caret;
                }
            }
        }
    }

    size_t start = v->caret < v->anchor ? v->caret : v->anchor;
    size_t end = v->caret > v->anchor ? v->caret : v->anchor;

    if(ctx->input.ctrl){
        if(key[W95_KEY_F] || key[W95_KEY_H]){
            w95_code_open_find(code, writable && key[W95_KEY_H]);
        }else if(key[W95_KEY_A]){
            w95_code_select(code, 0, code->length);
        }else if(key[W95_KEY_Z] || key[W95_KEY_Y]){
            return writable && ((key[W95_KEY_Y] || ctx->input.shift) ? w95_code_redo(code) : w95_code_undo(code));
        }else if((key[W95_KEY_C] || key[W95_KEY_X]) && start < end && ctx->platform.set_clipboard){
            w95_edit_clipboard_copy(ctx, code->text, start, end);

            if(writable && key[W95_KEY_X]){
                return w95_code_replace(code, "");
            }
        }else if(writable && key[W95_KEY_V] && ctx->platform.get_clipboard){
            const char *paste = ctx->platform.get_clipboard(ctx->platform.user);

            return paste && *paste && w95_code_replace(code, paste);
        }

        return false;
    }

    if(!writable){
        return false;
    }

    if(key[W95_KEY_BACKSPACE] || key[W95_KEY_DELETE]){
        size_t saved = v->anchor;

        if(v->caret == v->anchor){
            v->anchor = key[W95_KEY_BACKSPACE] ? w95_widget_prev(code->text, v->caret) : w95_widget_next(code->text, code->length, v->caret);
        }

        if(w95_code_replace(code, "")){
            code->history[code->history_at - 1]->anchor = saved;
            return true;
        }

        v->anchor = saved;
    }else if(key[W95_KEY_ENTER] && (!ctx->input.text[0] || !strcmp(ctx->input.text, "\n") || !strcmp(ctx->input.text, "\r"))){
        return w95_code_indent(code, (flags & W95_CODE_INDENT) != 0);
    }else if(key[W95_KEY_TAB]){
        if(flags & W95_CODE_SPACES){
            char spaces[33];
            int column = w95_code_column(code, w95_code_line_at(code, start), start);
            int count = code->tab - column % code->tab;
            memset(spaces, ' ', (size_t)count);
            spaces[count] = 0;
            return w95_code_replace(code, spaces);
        }

        return w95_code_replace(code, "\t");
    }else if(ctx->input.text[0] && !ctx->input.alt){
        bool changed = w95_code_replace(code, ctx->input.text);

        if(changed && key[W95_KEY_ENTER] && !strpbrk(ctx->input.text, "\r\n")){
            w95_code_indent(code, (flags & W95_CODE_INDENT) != 0);
        }

        return changed;
    }

    return false;
}

/*========================================================================*/

static void w95_code_glyph(s_w95 *ctx, int x, int y, uint32_t cp, s_w95_color color){
    int index = w95_font_index(cp);
    int left = (index % 32) * 8, top = 256 + (index / 32) * 16;
    w95_picture(ctx, (s_w95_rect){x, y, 8, 15}, W95_FONT_TEXTURE, (float)left / W95_FONT_WIDTH, (float)top / W95_FONT_HEIGHT, (float)(left + 8) / W95_FONT_WIDTH, (float)(top + 15) / W95_FONT_HEIGHT, color);
}

/*========================================================================*/

static void w95_code_draw_row(s_w95 *ctx, s_w95_code *code, int line, int visual, int y, s_w95_rect body, unsigned flags, s_w95_action action){
    const s_w95_code_line *row = &code->lines[line];
    int left = code->wrap ? (visual - w95_code_top(code, line)) * code->wrap : code->view.x_scroll;
    int right = w95_coord((int64_t)left + (body.w + 7LL) / 8);
    int col = 0;
    size_t i = w95_code_offset(code, line, left, &col);
    size_t end = w95_code_end(code, line);
    size_t low = code->view.anchor < code->view.caret ? code->view.anchor : code->view.caret;
    size_t high = code->view.anchor > code->view.caret ? code->view.anchor : code->view.caret;
    s_w95_color colors[] = {ctx->style.text, ctx->style.title, W95_COLOR_INDIGO, ctx->style.desktop, ctx->style.shadow, W95_COLOR_VIOLET};

    if(code->wrap){
        right = w95_min(right, w95_coord((int64_t)left + code->wrap));
    }

    if((flags & W95_CODE_CURRENT_LINE) && row->start <= code->view.caret && code->view.caret <= end){
        w95_fill(ctx, (s_w95_rect){body.x, y, body.w, 16}, ctx->style.alternate);
    }

    while(i < end && col < right){
        uint32_t cp;
        size_t bytes = w95_decode(code->text + i, end - i, &cp);
        int next = w95_code_advance(col, code->text[i], code->tab);
        int x = body.x + (col - left) * 8;
        int visible_x = body.x + (w95_max(col, left) - left) * 8;
        int width = (w95_min(next, right) - w95_max(left, col)) * 8;
        bool selected = i >= low && i < high;
        bool bracket = (flags & W95_CODE_BRACKETS) && code->partner != SIZE_MAX && (i == code->bracket || i == code->partner);
        s_w95_color ink = action.disabled ? ctx->style.disabled : colors[code->tokens[i]];

        if(selected){
            w95_fill(ctx, (s_w95_rect){visible_x, y, width, 16}, action.focused ? ctx->style.selection : ctx->style.inactive_title);
            ink = ctx->style.selection_text;
        }else if(bracket){
            w95_outline(ctx, (s_w95_rect){x, y, 8, 15}, ctx->style.selection);
        }

        if(cp == ' ' || cp == '\t'){
            if(flags & W95_CODE_WHITESPACE){
                w95_code_glyph(ctx, x, y, cp == ' ' ? 0xb7u : 0xbbu, selected ? ink : ctx->style.disabled);
            }
        }else{
            w95_code_glyph(ctx, x, y, cp, ink);
        }

        i += bytes;
        col = next;
    }

    if(i == end && col >= left && col < right && end < high && end >= low){
        w95_fill(ctx, (s_w95_rect){body.x + (col - left) * 8, y, 5, 16}, action.focused ? ctx->style.selection : ctx->style.inactive_title);
    }

    if(action.focused && !action.disabled && code->view.caret >= row->start && code->view.caret <= end){
        int caret = w95_code_column(code, line, code->view.caret);

        if(caret >= left && caret <= right && visual == w95_code_visual(code, line, caret)){
            w95_fill(ctx, (s_w95_rect){body.x + w95_min(body.w - 1, (caret - left) * 8), y, 1, 15}, ctx->style.text);
        }
    }
}

/*========================================================================*/

static void w95_code_gutter(s_w95 *ctx, const s_w95_code *code, int line, s_w95_rect r, unsigned flags){
    const s_w95_code_line *row = &code->lines[line];
    bool folded = (flags & W95_CODE_FOLDING) && w95_code_fold_end(code, line) >= 0;
    int x = r.x;

    if(row->markers & W95_CODE_BOOKMARK){
        w95_fill(ctx, (s_w95_rect){x + 1, r.y + 2, 5, 6}, row->color ? row->color : ctx->style.selection);
    }

    if(row->markers & W95_CODE_ERROR){
        w95_triangle(ctx, x + 1, r.y + 13, x + 6, r.y + 13, x + 4, r.y + 8, row->color ? row->color : W95_COLOR_RED);
    }

    if((flags & W95_CODE_FOLDING) && (row->has_brace || folded)){
        x += 8;
        w95_outline(ctx, (s_w95_rect){x, r.y + 4, 9, 9}, ctx->style.shadow);
        w95_fill(ctx, (s_w95_rect){x + 2, r.y + 8, 5, 1}, ctx->style.text);

        if(folded){
            w95_fill(ctx, (s_w95_rect){x + 4, r.y + 6, 1, 5}, ctx->style.text);
        }
    }

    if(flags & W95_CODE_LINES){
        char number[16];
        int n = snprintf(number, sizeof(number), "%d", line + 1);
        w95_text(ctx, r.x + r.w - 3 - w95_text_width_n(ctx, number, (size_t)n), r.y, number, ctx->style.text);
    }
}

/*========================================================================*/

static void w95_code_pointer(s_w95 *ctx, s_w95_code *code, s_w95_rect body, int gutter, s_w95_action a, int page, unsigned flags){
    if(!a.pressed && !a.held){
        return;
    }

    if(!a.pressed && a.held && ctx->click_x < body.x){
        return;
    }

    int row = w95_clamp(w95_coord((int64_t)code->view.first_line + (ctx->input.my - body.y) / 16), 0, code->rows - 1);
    int line = w95_code_physical(code, row);

    if(a.pressed && ctx->input.mx < body.x){
        int x = ctx->input.mx - (body.x - gutter);

        if(x < 8){
            code->lines[line].markers ^= W95_CODE_BOOKMARK;
        }else if((flags & W95_CODE_FOLDING) && x < 19 && (code->lines[line].has_brace || w95_code_fold_end(code, line) >= 0)){
            w95_code_toggle_fold(code, line);
        }else{
            w95_code_select(code, code->lines[line].start, line + 1 < code->line_count ? code->lines[line + 1].start : code->length);
        }

        return;
    }

    if(a.held && !a.pressed){
        if(ctx->input.my < body.y){
            row = w95_max(0, code->view.first_line - 1);
        }else if(ctx->input.my >= body.y + body.h){
            row = w95_min(code->rows - 1, w95_coord((int64_t)code->view.first_line + page));
        }

        line = w95_code_physical(code, row);
    }

    int left = code->wrap ? (row - w95_code_top(code, line)) * code->wrap : code->view.x_scroll;
    int target = w95_coord((int64_t)left + w95_max(0, ctx->input.mx - body.x + 4) / 8);
    int col;
    size_t pos = w95_code_offset(code, line, target, &col);

    if(a.pressed && ctx->double_click){
        size_t lo = pos, hi = pos;

        while(lo && w95_code_word((unsigned char)code->text[lo - 1])){
            lo = w95_widget_prev(code->text, lo);
        }

        while(hi < code->length && w95_code_word((unsigned char)code->text[hi])){
            hi = w95_widget_next(code->text, code->length, hi);
        }

        w95_code_select(code, lo, hi);
    }else if(a.pressed || ctx->input.mx != ctx->click_x || ctx->input.my != ctx->click_y){
        w95_code_select(code, a.pressed && !ctx->input.shift ? pos : code->view.anchor, pos);
    }
}

/*========================================================================*/

bool w95_code_editor(s_w95 *ctx, const char *label, s_w95_code *code, const s_w95_code_options *options, int height){
    const s_w95_code_options defaults = {.flags = W95_CODE_DEFAULT};
    const s_w95_code_options *opt = options ? options : &defaults;

    if(!ctx || !label || !code || !w95_push_id(ctx, label)){
        return false;
    }

    unsigned flags = opt->flags;
    s_w95_rect box = w95_place(ctx, 0, height > 0 ? height : 160);
    w95_fill(ctx, box, ctx->disabled ? ctx->style.face : ctx->style.field);
    w95_bevel(ctx, box, true);
    s_w95_rect area = w95_inset(box, 2);
    int status = (flags & W95_CODE_POSITION) ? w95_min(16, area.h) : 0;
    area.h -= status;
    int vertical = w95_min(area.w, ctx->style.scrollbar);
    int horizontal = (flags & W95_CODE_WRAP) ? 0 : w95_min(area.h, ctx->style.scrollbar);
    area.w -= vertical;
    area.h -= horizontal;
    int gutter = 8 + ((flags & W95_CODE_FOLDING) ? 11 : 0);

    if(flags & W95_CODE_LINES){
        char number[16];
        snprintf(number, sizeof(number), "%d", code->line_count);
        gutter += w95_text_width(ctx, number) + 5;
    }

    gutter = w95_min(area.w, gutter);
    s_w95_rect body = {area.x + gutter, area.y, area.w - gutter, area.h};
    int page = w95_max(1, area.h / 16);
    int columns = w95_max(1, body.w / 8);
    int wrap = (flags & W95_CODE_WRAP) ? columns : 0;
    w95_code_layout(code, opt, wrap);
    s_w95_edit_view *v = &code->view;
    s_w95_id id = w95_id(ctx, "source");
    s_w95_action a = w95_interact(ctx, id, area, true);
    size_t previous = v->caret;

    if(a.hovered && ctx->input.mx >= body.x){
        w95_set_cursor(ctx, W95_CURSOR_TEXT);
    }

    if(!a.disabled && w95_widget_under_mouse(ctx, area)){
        if(ctx->input.wheel_y && code->rows > page && !ctx->input.shift){
            int before = v->first_line;
            v->first_line = w95_clamp(w95_coord((int64_t)v->first_line - 3LL * ctx->input.wheel_y), 0, code->rows - page);

            if(v->first_line != before){
                ctx->input.wheel_y = 0;
            }
        }

        if(!wrap && code->widest >= columns && (ctx->input.wheel_x || (ctx->input.shift && ctx->input.wheel_y))){
            int before = v->x_scroll;
            int wheel = ctx->input.wheel_x ? ctx->input.wheel_x : ctx->input.wheel_y;
            v->x_scroll = w95_clamp(w95_coord((int64_t)v->x_scroll - 3LL * wheel), 0, code->widest - columns + 1);

            if(v->x_scroll != before){
                if(ctx->input.wheel_x){
                    ctx->input.wheel_x = 0;
                }else{
                    ctx->input.wheel_y = 0;
                }
            }
        }
    }

    w95_scrollbar(ctx, "lines", (s_w95_rect){area.x + area.w, area.y, vertical, area.h}, true, &v->first_line, code->rows, page);
    int width = w95_coord((int64_t)code->widest + 1);

    if(horizontal){
        w95_scrollbar(ctx, "columns", (s_w95_rect){body.x, area.y + area.h, body.w, horizontal}, false, &v->x_scroll, width, columns);
    }else{
        v->x_scroll = 0;
    }

    bool changed = false;

    if(!a.disabled){
        w95_code_pointer(ctx, code, body, gutter, a, page, flags);

        if(a.focused){
            if(!(flags & W95_CODE_READ_ONLY)){
                ctx->tab_input_owner = id;
            }

            changed = w95_code_keys(ctx, code, flags, page);
        }
    }

    int line = w95_code_line_at(code, v->caret);

    w95_code_layout(code, opt, wrap);

    if((code->reveal || previous != v->caret) && code->folding && w95_code_top(code, line) == code->lines[line].row_end){
        w95_code_open_folds(code, line, line, 0, false);
        w95_code_layout(code, opt, wrap);
    }

    int column = w95_code_column(code, line, v->caret);

    if(code->reveal || previous != v->caret){
        w95_widget_reveal(&v->first_line, w95_code_visual(code, line, column), page, code->rows);

        if(!wrap){
            w95_widget_reveal(&v->x_scroll, column, columns, w95_coord((int64_t)code->widest + 1));
        }

        code->reveal = false;
    }

    v->first_line = w95_clamp(v->first_line, 0, code->rows - page);
    v->x_scroll = w95_clamp(v->x_scroll, 0, w95_coord((int64_t)code->widest + 1 - columns));

    if(flags & W95_CODE_BRACKETS){
        w95_code_brackets(code);
    }

    if(w95_push_clip(ctx, area)){
        w95_fill(ctx, (s_w95_rect){area.x, area.y, gutter, area.h}, ctx->style.face);

        for(int y = area.y, row = v->first_line; y < area.y + area.h && row < code->rows; y += 16, ++row){
            int physical = w95_code_physical(code, row);

            if(row == w95_code_top(code, physical)){
                w95_code_gutter(ctx, code, physical, (s_w95_rect){area.x, y, gutter, 16}, flags);
            }
        }

        w95_pop_clip(ctx);
    }

    if(w95_push_clip(ctx, body)){
        for(int y = area.y, row = v->first_line; y < area.y + area.h && row < code->rows; y += 16, ++row){
            w95_code_draw_row(ctx, code, w95_code_physical(code, row), row, y, body, flags, a);
        }

        w95_pop_clip(ctx);
    }

    if(status){
        s_w95_rect r = {area.x, area.y + area.h + horizontal, area.w + vertical, status};
        char position[64];
        snprintf(position, sizeof(position), "Ln %d   Col %d", line + 1, w95_coord((int64_t)column + 1));
        w95_fill(ctx, r, ctx->style.face);
        w95_widget_run(ctx, w95_inset(r, 1), position, strlen(position), W95_LEFT, ctx->style.text, a.disabled);
    }

    w95_pop_id(ctx);

    return changed;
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

static bool w95_parse_number(const char *text, int *integer, float *real){
    char *end = NULL;
    int saved_errno = errno;
    errno = 0;

    if(integer){
        long result = strtol(text, &end, 10);
        bool valid = !errno && end != text && !*end && result >= INT_MIN && result <= INT_MAX;
        errno = saved_errno;

        if(valid){
            *integer = (int)result;
            return true;
        }
    }else{
        float result = strtof(text, &end);
        bool valid = !errno && isfinite(result) && end != text && !*end;
        errno = saved_errno;

        if(valid){
            *real = result;
            return true;
        }
    }

    return false;
}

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

    int old_integer = integer ? *integer : 0;
    float old_real = real ? *real : 0;

    return w95_parse_number(v->text, integer, real) && (integer ? old_integer != *integer : old_real != *real);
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

static bool w95_dialog_begin(s_w95 *ctx, const char *title, bool *open, bool modal, bool closable, int width, int height, bool *appearing){
    int slot = w95_window_slot(ctx, w95_window_id(title), false);
    *appearing = slot < 0 || !ctx->wm.windows[slot].initialized || ctx->wm.windows[slot].seen + 1 != ctx->wm.frame;
    s_w95_rect area = ctx->wm.workspace;
    width = w95_min(width, area.w);
    height = w95_min(height, area.h);
    s_w95_rect initial = {area.x + (area.w - width) / 2, area.y + (area.h - height) / 2, width, height};
    unsigned flags = W95_WINDOW_TITLE | W95_WINDOW_BORDER | W95_WINDOW_MOVE | W95_WINDOW_RESIZE | W95_WINDOW_SCROLL_Y;

    return w95_begin_window(ctx, title, initial, open, flags | (modal ? W95_WINDOW_MODAL : 0u) | (closable ? W95_WINDOW_CLOSE : 0u));
}

/*========================================================================*/

static void w95_dialog_focus(s_w95 *ctx, size_t first, bool appearing){
    if(appearing && first < ctx->focus_count && !ctx->wm.popup && ctx->owner == ctx->wm.front && (!ctx->wm.modal || ctx->owner == ctx->wm.modal)){
        ctx->focus = ctx->focus_list[first].id;
        ctx->focus_owner = ctx->owner;
        ctx->focus_seen = true;
    }
}

/*========================================================================*/

e_w95_dialog_result w95_input_dialog(s_w95 *ctx, const char *title, bool *open, bool modal, s_w95_prompt *draft){
    if(!ctx || !title || !open || !*open || !draft){
        return W95_DIALOG_NONE;
    }

    bool appearing;

    if(!w95_dialog_begin(ctx, title, open, modal, true, 330, 158, &appearing)){
        return *open ? W95_DIALOG_NONE : W95_DIALOG_CANCEL;
    }

    bool disabled = ctx->disabled;
    bool keys = !appearing && !disabled && w95_wm_keys(ctx) && !ctx->wm.popup;
    bool valid = true;
    size_t first = ctx->focus_count;
    w95_label(ctx, draft->message ? draft->message : title);

    switch(draft->kind){
        case W95_PROMPT_TEXT:
            valid = draft->text && draft->capacity;

            if(valid){
                w95_edit(ctx, "Value", draft->text, draft->capacity, false);
            }

            break;
        case W95_PROMPT_INTEGER:
        case W95_PROMPT_FLOAT: {
            char *text = w95_state(ctx, w95_id(ctx, "numeric draft"), 64);
            valid = text != NULL;

            if(text){
                bool integer = draft->kind == W95_PROMPT_INTEGER;

                if(appearing){
                    if(integer){
                        snprintf(text, 64, "%d", draft->integer);
                    }else{
                        snprintf(text, 64, "%.9g", draft->real);
                    }
                }

                w95_edit(ctx, "Value", text, 64, false);
                valid = w95_parse_number(text, integer ? &draft->integer : NULL, integer ? NULL : &draft->real);
            }

            break;
        }
        case W95_PROMPT_ITEM:
            w95_combo(ctx, "Choices", draft->items, draft->count, &draft->selected);
            valid = draft->items && draft->selected >= 0 && draft->selected < draft->count && draft->items[draft->selected];
            break;
        default:
            valid = false;
            break;
    }

    w95_dialog_focus(ctx, first, appearing);
    w95_set_disabled(ctx, disabled || !valid);
    bool accept = w95_button_ex(ctx, "OK", W95_BUTTON_DEFAULT);
    w95_set_disabled(ctx, disabled);
    w95_same_line(ctx);
    bool cancel = w95_button(ctx, "Cancel");
    e_w95_dialog_result result = W95_DIALOG_NONE;

    if(cancel || (keys && ctx->input.key[W95_KEY_ESCAPE])){
        result = W95_DIALOG_CANCEL;
    }else if(valid && (accept || (keys && !ctx->wm.popup && ctx->input.key[W95_KEY_ENTER]))){
        result = W95_DIALOG_YES;
    }

    if(result != W95_DIALOG_NONE){
        w95_dialog_dismiss(ctx, open);
    }

    w95_end_window(ctx);

    return result;
}

/*========================================================================*/

e_w95_dialog_result w95_progress_dialog(s_w95 *ctx, const char *title, bool *open, bool modal, const char *message, float fraction, bool cancellable){
    if(!ctx || !title || !open || !*open){
        return W95_DIALOG_NONE;
    }

    bool appearing;

    if(!w95_dialog_begin(ctx, title, open, modal, cancellable, 320, cancellable ? 140 : 112, &appearing)){
        return *open ? W95_DIALOG_NONE : W95_DIALOG_CANCEL;
    }

    w95_label(ctx, message ? message : title);

    if(fraction >= 0){
        w95_progress(ctx, fraction);
    }else{
        w95_activity(ctx, 0, ctx->style.control_h - 4, 12);
    }

    bool cancel = cancellable && (w95_button(ctx, "Cancel") || (!appearing && !ctx->disabled && w95_wm_keys(ctx) && ctx->input.key[W95_KEY_ESCAPE]));
    e_w95_dialog_result result = cancel ? W95_DIALOG_CANCEL : fraction >= 1 ? W95_DIALOG_YES : W95_DIALOG_NONE;

    if(result != W95_DIALOG_NONE){
        w95_dialog_dismiss(ctx, open);
    }

    w95_end_window(ctx);

    return result;
}

/*========================================================================*/

e_w95_find_action w95_find_dialog(s_w95 *ctx, const char *title, bool *open, bool modal, s_w95_find *draft){
    if(!ctx || !title || !open || !*open || !draft || !draft->query || !draft->query_capacity){
        return W95_FIND_NONE;
    }

    bool appearing, replace = draft->replacement && draft->replacement_capacity;

    if(!w95_dialog_begin(ctx, title, open, modal, true, 340, replace ? 220 : 174, &appearing)){
        return *open ? W95_FIND_NONE : W95_FIND_CLOSED;
    }

    bool keys = !appearing && !ctx->disabled && w95_wm_keys(ctx);
    size_t first = ctx->focus_count;
    w95_label(ctx, "Find what");
    w95_edit(ctx, "Find text", draft->query, draft->query_capacity, false);

    w95_dialog_focus(ctx, first, appearing);
    bool text_focus = ctx->focus_count > first && ctx->focus == ctx->focus_list[first].id;

    if(replace){
        w95_label(ctx, "Replace with");
        size_t field = ctx->focus_count;
        w95_edit(ctx, "Replacement", draft->replacement, draft->replacement_capacity, false);
        text_focus |= ctx->focus_count > field && ctx->focus == ctx->focus_list[field].id;
    }

    w95_checkbox(ctx, "Match case", &draft->case_sensitive);
    w95_same_line(ctx);
    w95_checkbox(ctx, "Whole word", &draft->whole_word);
    bool disabled = ctx->disabled;
    w95_set_disabled(ctx, disabled || !draft->query[0]);
    bool next = w95_button_ex(ctx, "Find next", W95_BUTTON_DEFAULT);
    bool one = false, all = false;

    if(replace){
        w95_same_line(ctx);
        one = w95_button(ctx, "Replace");
        w95_same_line(ctx);
        all = w95_button(ctx, "Replace all");
    }

    w95_set_disabled(ctx, disabled);
    w95_same_line(ctx);
    bool close = w95_button(ctx, "Close");
    e_w95_find_action action = W95_FIND_NONE;

    if(close || (keys && ctx->input.key[W95_KEY_ESCAPE])){
        w95_dialog_dismiss(ctx, open);
        action = W95_FIND_CLOSED;
    }else if(all){
        action = W95_FIND_ALL;
    }else if(one){
        action = W95_FIND_REPLACE;
    }else if(next || (keys && text_focus && draft->query[0] && ctx->input.key[W95_KEY_ENTER])){
        action = W95_FIND_NEXT;
    }

    w95_end_window(ctx);

    return action;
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
    uint64_t revision;
    size_t capacity;
    const char *const *items;
    int count;
    int matches;
    int candidate_plus_one;
    e_w95_match mode;
    bool case_sensitive;
    w95_match_fn match;
    void *match_user;
    const int *order;
} s_w95_edit_combo_view;

/*========================================================================*/

bool w95_match_text(const char *item, const char *query, const s_w95_completion *options, size_t *offset, size_t *length){
    if(!item || !query){
        return false;
    }

    size_t start = 0, bytes = strlen(query);
    bool match = !bytes;

    if(!match && options && options->match){
        match = options->match(item, query, &start, &bytes, options->user);
        size_t size = strlen(item);

        if(start > size || bytes > size - start){
            start = bytes = 0;
        }
    }else if(!match){
        e_w95_match mode = options ? options->mode : W95_MATCH_SUBSTRING;
        bool sensitive = options && options->case_sensitive;

        for(; item[start]; ++start){
            match = w95_text_prefix_equal(item + start, query, bytes, sensitive) && (mode != W95_MATCH_EXACT || !item[start + bytes]);

            if(match || mode != W95_MATCH_SUBSTRING){
                break;
            }
        }
    }

    if(offset){
        *offset = match ? start : 0;
    }

    if(length){
        *length = match ? bytes : 0;
    }

    return match;
}

/*========================================================================*/

static bool w95_completion_field(s_w95 *ctx, const char *label, char *buffer, size_t capacity, const char *const *items, int count, int *selected, bool allow_custom, const s_w95_completion *options, bool combo, bool search){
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
    int arrow_w = combo || (options && options->clear_button) ? w95_min(r.w, ctx->style.scrollbar) : 0;
    int icon_w = search || (options && options->images) ? w95_min(r.w - arrow_w, ctx->style.icon_size + 2) : 0;
    s_w95_rect arrow = {r.x + r.w - arrow_w, r.y, arrow_w, r.h};
    s_w95_rect field = {r.x + icon_w, r.y, r.w - arrow_w - icon_w, r.h};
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

    s_w95_id parent = ctx->owner;

    if(open){
        ctx->owner = id;
    }

    bool arrow_clicked = combo && w95_widget_arrow_button(ctx, "open", arrow, 0, 1);
    bool cleared = false;

    if(!combo && arrow_w){
        s_w95_action clear = w95_interact(ctx, w95_id(ctx, "clear"), arrow, false);
        w95_caption_button(ctx, arrow, 0, clear.held && clear.hovered && text[0], ctx->disabled || !text[0]);

        if(clear.clicked && text[0]){
            text[0] = 0;
            ctx->focus = edit;
            ctx->focus_owner = parent;
            cleared = true;
        }
    }

    if(icon_w){
        s_w95_rect icon = {r.x, r.y, icon_w, r.h};

        if(search){
            int x = icon.x + icon.w / 2 - 5, y = icon.y + icon.h / 2 - 5;
            w95_outline(ctx, (s_w95_rect){x + 1, y, 6, 8}, ctx->style.text);
            w95_outline(ctx, (s_w95_rect){x, y + 1, 8, 6}, ctx->style.text);

            for(int i = 0; i < 4; ++i){
                w95_fill(ctx, (s_w95_rect){x + 6 + i, y + 6 + i, 2, 1}, ctx->style.text);
            }
        }else if(*selected >= 0){
            w95_widget_image(ctx, icon, options->images[*selected], NULL, 0, W95_CENTER, ctx->style.text, ctx->disabled);
        }
    }

    w95_next_rect(ctx, (s_w95_rect){icon_w, 0, field.w, field.h});
    bool typed = w95_widget_edit(ctx, edit, text, capacity, false, false, &focus) || cleared;

    if(!text[0] && options && options->placeholder){
        w95_widget_run(ctx, w95_inset(field, 4), options->placeholder, strlen(options->placeholder), W95_LEFT, ctx->style.disabled, false);
    }

    ctx->owner = parent;
    bool open_keys = focus && ctx->input.key[W95_KEY_DOWN];
    bool show_empty = options && options->no_results;
    bool opened = !open && (typed || arrow_clicked || open_keys) && (count || show_empty) && !ctx->disabled && !ctx->wm.in_popup;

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

    if(open && (ctx->disabled || (!count && !show_empty) || (arrow_clicked && !opened))){
        w95_popup_close(ctx);
        open = false;
    }

    if(open){
        int visible = options && options->visible > 0 ? options->visible : 8;
        const char *query = view->filter ? text : "";
        uint64_t revision = options ? options->revision : 0;
        e_w95_match mode = options ? options->mode : W95_MATCH_SUBSTRING;
        bool sensitive = options && options->case_sensitive;
        w95_match_fn matcher = options ? options->match : NULL;
        void *match_user = options ? options->user : NULL;
        const int *order = options ? options->order : NULL;
        bool same_match = view->mode == mode && view->case_sensitive == sensitive && view->match == matcher && view->match_user == match_user && view->order == order;
        bool cached = same_match && revision && revision == view->revision && id == ctx->combo_rows_owner && view->items == items && view->count == count && view->capacity == capacity && !strcmp(ctx->combo_query, query);
        int matches = cached ? view->matches : 0;
        int current = -1;

        if(!cached){
            ctx->combo_rows_owner = 0;
            ctx->combo_rows = w95_grow(ctx, ctx->combo_rows, (size_t)count, &ctx->combo_row_cap, sizeof(*ctx->combo_rows));

            if((size_t)count <= ctx->combo_row_cap){
                for(int slot = 0; slot < count; ++slot){
                    int i = order ? order[slot] : slot;

                    if(i >= 0 && i < count && items[i] && w95_match_text(items[i], query, options, NULL, NULL) && strlen(items[i]) < capacity){
                        if(i == view->candidate_plus_one - 1){
                            current = matches;
                        }

                        ctx->combo_rows[matches++] = i;
                    }
                }

                if(revision){
                    size_t bytes = strlen(query) + 1;
                    ctx->combo_query = w95_grow(ctx, ctx->combo_query, bytes, &ctx->combo_query_cap, 1);

                    if(ctx->combo_query_cap >= bytes){
                        memcpy(ctx->combo_query, query, bytes);
                        view->revision = revision;
                        view->items = items;
                        view->mode = mode;
                        view->case_sensitive = sensitive;
                        view->match = matcher;
                        view->match_user = match_user;
                        view->order = order;
                        view->capacity = capacity;
                        view->count = count;
                        view->matches = matches;
                        ctx->combo_rows_owner = id;
                    }
                }
            }
        }

        if(typed || opened){
            current = -1;

            for(int j = 0; j < matches; ++j){
                int i = ctx->combo_rows[j];

                if(i == *selected || (typed && !strcmp(items[i], text))){
                    current = j;
                    break;
                }
            }

            view->list.candidate = current >= 0 ? current : !allow_custom && matches ? 0 : -1;
            view->list.first = w95_max(0, view->list.candidate - visible + 1);
        }else if(!cached){
            view->list.candidate = current;
        }

        view->list.candidate = w95_clamp(view->list.candidate, -1, matches - 1);
        s_w95_rect panel;
        int height = w95_coord(2 + (int64_t)w95_max(1, w95_min(matches, visible)) * ctx->style.row_h);

        if(!matches && allow_custom && (!options || !options->no_results)){
            w95_popup_close(ctx);
        }else if(w95_popup_begin(ctx, id, r, r.w, height, &panel)){
            //<----- spaces belong to the editor. enter or a list click accepts the highlighted row.
            bool space = ctx->input.key[W95_KEY_SPACE];
            ctx->input.key[W95_KEY_SPACE] = false;
            bool commit = w95_widget_list(ctx, panel, w95_id(ctx, "matches"), items, ctx->combo_rows, matches, &view->list.candidate, &view->list, NULL, true, opened, options, view->filter ? text : NULL);
            ctx->input.key[W95_KEY_SPACE] = space;

            if(!matches){
                w95_widget_caption(ctx, w95_inset(panel, 2), options && options->no_results ? options->no_results : "No matches", W95_LEFT, true);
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
            }else if(typed && ctx->input.text[0] && options && options->complete && matches == 1){
                const char *item = items[ctx->combo_rows[0]];
                size_t prefix = strlen(text), full = strlen(item);
                s_w95_edit_view *cursor = w95_state(ctx, edit, sizeof(*cursor));

                if(cursor && cursor->caret == prefix && prefix && full > prefix && w95_match_text(item, text, &(s_w95_completion){.mode = W95_MATCH_PREFIX, .case_sensitive = options->case_sensitive}, NULL, NULL)){
                    memmove(text, item, full + 1);
                    cursor->anchor = prefix;
                    cursor->caret = full;
                    view->list.candidate = 0;
                }
            }
        }

        view->candidate_plus_one = view->list.candidate >= 0 ? ctx->combo_rows[view->list.candidate] + 1 : 0;
    }

    view->was_open = w95_popup_is_open(ctx, id);

    if(view->was_open){
        ctx->wm.completion_anchor = w95_intersection(r, ctx->clip);
    }

    w95_end_container(ctx);

    return changed || *selected != old;
}

/*========================================================================*/

bool w95_edit_combo_ex(s_w95 *ctx, const char *label, char *buffer, size_t capacity, const char *const *items, int count, int *selected, bool allow_custom, const s_w95_completion *options){
    return w95_completion_field(ctx, label, buffer, capacity, items, count, selected, allow_custom, options, true, false);
}

/*========================================================================*/

bool w95_search_field(s_w95 *ctx, const char *label, char *buffer, size_t capacity, const char *const *items, int count, int *selected, const s_w95_completion *options){
    return w95_completion_field(ctx, label, buffer, capacity, items, count, selected, true, options, false, true);
}

/*========================================================================*/

bool w95_autocomplete(s_w95 *ctx, const char *label, char *buffer, size_t capacity, const char *const *items, int count, int *selected, const s_w95_completion *options){
    return w95_completion_field(ctx, label, buffer, capacity, items, count, selected, true, options, false, false);
}

/*========================================================================*/

bool w95_edit_combo(s_w95 *ctx, const char *label, char *buffer, size_t capacity, const char *const *items, int count, int *selected, bool allow_custom){
    return w95_edit_combo_ex(ctx, label, buffer, capacity, items, count, selected, allow_custom, NULL);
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
        bool commit = w95_widget_list(ctx, panel, w95_id(ctx, "choices"), names, NULL, count, &view->candidate, view, NULL, true, !open, NULL, NULL);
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

static int w95_calendar_week(s_w95_date date){
    int ordinal = date.day;

    for(int m = 1; m < date.month; ++m){
        ordinal += w95_date_days(date.year, m);
    }

    return (ordinal + 6) / 7;
}

/*========================================================================*/

static unsigned w95_calendar_grid(s_w95 *ctx, s_w95_rect panel, s_w95_calendar *calendar, const s_w95_calendar_options *options, s_w95_date lo, s_w95_date hi, bool popup, bool opened){
    static const char *const months[] = {"January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December"};
    static const char *const days[] = {"Mo", "Tu", "We", "Th", "Fr", "Sa", "Su"};
    char date_text[48];
    s_w95_date *cursor = &calendar->cursor;
    s_w95_date before = *cursor;
    bool accept = false, disabled = ctx->disabled;
    int h = ctx->style.control_h;
    int first_weekday = w95_clamp(options->first_weekday, 0, 6);
    int columns = 7 + options->week_numbers;
    w95_fill(ctx, panel, ctx->style.face);
    w95_bevel(ctx, panel, false);
    s_w95_rect body = w95_inset(panel, 3);
    h = w95_min(h, body.h / 4);
    int side = w95_min(h, body.w / 4);
    s_w95_rect prev = {body.x, body.y, side, h}, next = {body.x + body.w - side, body.y, side, h};
    int delta = 0;
    *cursor = w95_date_limit(*cursor, lo, hi);
    w95_set_disabled(ctx, disabled || (cursor->year == lo.year && cursor->month == lo.month));

    if(w95_widget_arrow_button(ctx, "previous month", prev, -1, 0)){
        --delta;
    }

    w95_set_disabled(ctx, disabled || (cursor->year == hi.year && cursor->month == hi.month));

    if(w95_widget_arrow_button(ctx, "next month", next, 1, 0)){
        ++delta;
    }

    w95_set_disabled(ctx, disabled);

    s_w95_rect heading = {body.x + side, body.y, body.w - 2 * side, h};

    if(!popup && heading.w >= 110 + 2 * side){
        s_w95_rect back = {heading.x, body.y, side, h};
        s_w95_rect forward = {heading.x + heading.w - side, body.y, side, h};
        w95_set_disabled(ctx, disabled || cursor->year == lo.year);

        if(w95_widget_arrow_button(ctx, "previous year", back, -1, 0)){
            delta = -12;
        }

        w95_arrow(ctx, (s_w95_rect){back.x - 3, back.y, back.w, back.h}, -1, 0, ctx->disabled ? ctx->style.disabled : ctx->style.text);
        w95_set_disabled(ctx, disabled || cursor->year == hi.year);

        if(w95_widget_arrow_button(ctx, "next year", forward, 1, 0)){
            delta = 12;
        }

        w95_arrow(ctx, (s_w95_rect){forward.x + 3, forward.y, forward.w, forward.h}, 1, 0, ctx->disabled ? ctx->style.disabled : ctx->style.text);
        w95_set_disabled(ctx, disabled);
        heading.x += side;
        heading.w -= 2 * side;
    }

    s_w95_id grid = w95_id(ctx, "calendar grid");
    s_w95_action action = w95_interact(ctx, grid, heading, !popup);
    bool keys = (action.focused || popup) && w95_wm_keys(ctx) && !disabled && !opened;

    if(keys){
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
    w95_widget_caption(ctx, heading, date_text, W95_CENTER, false);
    int start = (w95_date_weekday((s_w95_date){cursor->year, cursor->month, 1}) + 7 - first_weekday) % 7;
    int last = w95_date_days(cursor->year, cursor->month);
    int grid_height = body.h - h;

    for(int i = 0; i < 7 * columns; ++i){
        int col = i % columns, row = i / columns;
        int x = (int)((int64_t)body.w * col / columns), y = (int)((int64_t)grid_height * row / 7);
        s_w95_rect cell = {body.x + x, body.y + h + y, (int)((int64_t)body.w * (col + 1) / columns) - x, (int)((int64_t)grid_height * (row + 1) / 7) - y};
        int weekday = col - options->week_numbers;
        int day = (row - 1) * 7 + weekday - start + 1;

        if(weekday < 0){
            if(row > 0 && day + 1 <= last && day + 7 >= 1){
                int thursday = day + 1 + (3 - first_weekday + 7) % 7;
                s_w95_date date = w95_date_move((s_w95_date){cursor->year, cursor->month, 1}, thursday - 1);
                snprintf(date_text, sizeof(date_text), "%d", w95_calendar_week(date));
                w95_widget_run(ctx, cell, date_text, strlen(date_text), W95_CENTER, ctx->style.shadow, disabled);
            }

            continue;
        }

        if(!row){
            w95_widget_caption(ctx, cell, days[(weekday + first_weekday) % 7], W95_CENTER, disabled);
            continue;
        }

        if(day < 1 || day > last){
            continue;
        }

        s_w95_date candidate = {cursor->year, cursor->month, day};
        bool enabled = !disabled && w95_date_compare(lo, candidate) <= 0 && w95_date_compare(candidate, hi) <= 0;
        bool selected = w95_date_compare(calendar->first, candidate) <= 0 && w95_date_compare(candidate, calendar->last) <= 0;
        bool current = cursor->day == day;
        s_w95_color mark = 0;

        for(int j = 0; j < options->mark_count; ++j){
            if(!w95_date_compare(options->marks[j].date, candidate)){
                mark = options->marks[j].color;
                enabled &= !options->marks[j].disabled;
            }
        }

        snprintf(date_text, sizeof(date_text), "%d", day);
        bool filled = popup ? current : selected;

        if(filled){
            w95_fill(ctx, cell, ctx->style.selection);
        }

        if(!w95_date_compare(candidate, options->today)){
            w95_outline(ctx, w95_inset(cell, 1), filled ? ctx->style.selection_text : ctx->style.title);
        }

        if(current && action.focused){
            w95_focus_ring(ctx, w95_inset(cell, 1));
        }

        if(mark){
            w95_fill(ctx, (s_w95_rect){cell.x + 2, cell.y + cell.h - 3, w95_max(0, cell.w - 4), 2}, mark);
        }

        w95_widget_run(ctx, cell, date_text, strlen(date_text), W95_CENTER, filled ? ctx->style.selection_text : ctx->style.text, !enabled);

        if(enabled && w95_interact(ctx, w95_id(ctx, date_text), cell, false).clicked){
            *cursor = candidate;
            accept = true;

            if(!popup){
                ctx->focus = grid;
                ctx->focus_owner = ctx->owner;
                ctx->focus_seen = true;
            }
        }
    }

    unsigned events = w95_date_compare(before, *cursor) ? W95_CALENDAR_NAVIGATED : 0u;

    if(accept){
        s_w95_date anchor = options->range && calendar->extending ? calendar->first : *cursor;
        s_w95_date low = w95_date_compare(anchor, *cursor) <= 0 ? anchor : *cursor;
        s_w95_date high = w95_date_compare(anchor, *cursor) <= 0 ? *cursor : anchor;

        for(int i = 0; i < options->mark_count; ++i){
            const s_w95_calendar_mark *mark = &options->marks[i];

            if(mark->disabled && w95_date_compare(mark->date, low) >= 0 && w95_date_compare(mark->date, high) <= 0){
                return events;
            }
        }

        if(w95_date_compare(low, lo) >= 0 && w95_date_compare(high, hi) <= 0){
            calendar->first = low;
            calendar->last = high;
            calendar->extending = options->range && !calendar->extending;
            events |= W95_CALENDAR_SELECTED;
            ctx->input.key[W95_KEY_ENTER] = ctx->input.key[W95_KEY_SPACE] = false;
        }
    }

    return events;
}

/*========================================================================*/

unsigned w95_calendar(s_w95 *ctx, const char *label, s_w95_calendar *calendar, const s_w95_calendar_options *options){
    if(!ctx || !calendar || !label || !w95_push_id(ctx, label)){
        return 0;
    }

    const s_w95_calendar_options defaults = {0};
    options = options ? options : &defaults;
    s_w95_date lo = options->minimum.year ? w95_date_normalize(options->minimum) : (s_w95_date){1, 1, 1};
    s_w95_date hi = options->maximum.year ? w95_date_normalize(options->maximum) : (s_w95_date){9999, 12, 31};
    unsigned events = 0;
    s_w95_rect panel = w95_place(ctx, 224, 8 + ctx->style.control_h + 7 * ctx->style.row_h);

    if(w95_date_compare(lo, hi) <= 0 && options->mark_count >= 0 && (!options->mark_count || options->marks) && w95_push_clip(ctx, panel)){
        if(!calendar->cursor.year){
            calendar->cursor = calendar->first.year ? calendar->first : options->today;
        }

        if(!options->range){
            calendar->last = calendar->first;
            calendar->extending = false;
        }

        calendar->cursor = w95_date_normalize(calendar->cursor);
        events = w95_calendar_grid(ctx, panel, calendar, options, lo, hi, false, false);
        w95_pop_clip(ctx);
    }

    w95_pop_id(ctx);

    return events;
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
        s_w95_calendar calendar = {.cursor = *cursor, .first = *value, .last = *value};
        unsigned events = w95_calendar_grid(ctx, panel, &calendar, &(s_w95_calendar_options){0}, lo, hi, true, opened);
        *cursor = calendar.cursor;
        w95_popup_end(ctx);

        if(events & W95_CALENDAR_SELECTED){
            *value = calendar.first;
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

typedef struct{
    const char *label;
    int parent;
    int depth;
    int start;
    int children;
    int slot;
    int row;
    bool expanded;
} s_w95_hierarchy_node;

struct s_w95_hierarchy{
    s_w95_allocator allocator;
    int count;
    int visible;
    int sort_column;
    bool descending;
    bool dirty;
    int *order;
    int *rows;
    s_w95_hierarchy_node nodes[];
};

/*========================================================================*/

static bool w95_hierarchy_valid(const s_w95_hierarchy *tree, int node){
    return tree && node >= 0 && node < tree->count;
}

/*========================================================================*/

s_w95_hierarchy *w95_hierarchy_create(const s_w95_tree_node *nodes, int count, const s_w95_allocator *allocator){
    s_w95_allocator a = allocator ? *allocator : (s_w95_allocator){NULL, w95_default_alloc, w95_default_free};
    size_t base = sizeof(s_w95_hierarchy) + sizeof(s_w95_hierarchy_node);
    size_t stride = sizeof(s_w95_hierarchy_node) + 2 * sizeof(int);

    if(!a.alloc || !a.free || count < 0 || count == INT_MAX || (count && !nodes) || (size_t)count > (SIZE_MAX - base) / stride){
        return NULL;
    }

    for(int i = 0; i < count; ++i){
        if(nodes[i].depth < 0 || nodes[i].depth > (i ? (int64_t)nodes[i - 1].depth + 1 : 0)){
            return NULL;
        }
    }

    size_t bytes = base + (size_t)count * stride;
    s_w95_hierarchy *tree = a.alloc(a.user, bytes);

    if(!tree){
        return NULL;
    }

    memset(tree, 0, bytes);
    tree->allocator = a;
    tree->count = count;
    tree->sort_column = -1;
    tree->dirty = true;
    tree->order = (int *)(tree->nodes + count + 1);
    tree->rows = tree->order + count;
    tree->nodes[count].depth = -1;
    int parent = count;

    for(int i = 0; i < count; ++i){
        while(tree->nodes[parent].depth >= nodes[i].depth){
            parent = tree->nodes[parent].parent;
        }

        tree->nodes[i] = (s_w95_hierarchy_node){.label = nodes[i].label, .parent = parent, .depth = nodes[i].depth, .expanded = nodes[i].expanded};
        tree->nodes[i].slot = tree->nodes[parent].children++;
        parent = i;
    }

    int next = 0;

    for(int i = 0; i <= count; ++i){
        tree->nodes[i].start = next;
        next += tree->nodes[i].children;
    }

    for(int i = 0; i < count; ++i){
        s_w95_hierarchy_node *n = tree->nodes + i;
        n->slot += tree->nodes[n->parent].start;
        tree->order[n->slot] = i;
    }

    return tree;
}

/*========================================================================*/

void w95_hierarchy_destroy(s_w95_hierarchy *tree){
    if(tree){
        tree->allocator.free(tree->allocator.user, tree);
    }
}

/*========================================================================*/

int w95_hierarchy_parent(const s_w95_hierarchy *tree, int node){
    return w95_hierarchy_valid(tree, node) && tree->nodes[node].parent < tree->count ? tree->nodes[node].parent : -1;
}

/*========================================================================*/

int w95_hierarchy_children(const s_w95_hierarchy *tree, int parent){
    if(!tree || parent < -1 || parent >= tree->count){
        return 0;
    }

    return tree->nodes[parent < 0 ? tree->count : parent].children;
}

/*========================================================================*/

int w95_hierarchy_child(const s_w95_hierarchy *tree, int parent, int ordinal){
    if(ordinal < 0 || ordinal >= w95_hierarchy_children(tree, parent)){
        return -1;
    }

    return tree->order[tree->nodes[parent < 0 ? tree->count : parent].start + ordinal];
}

/*========================================================================*/

const char *w95_hierarchy_label(const s_w95_hierarchy *tree, int node){
    return w95_hierarchy_valid(tree, node) && tree->nodes[node].label ? tree->nodes[node].label : "";
}

/*========================================================================*/

bool w95_hierarchy_set_label(s_w95_hierarchy *tree, int node, const char *label){
    if(!w95_hierarchy_valid(tree, node)){
        return false;
    }

    tree->nodes[node].label = label;

    return true;
}

/*========================================================================*/

bool w95_hierarchy_expanded(const s_w95_hierarchy *tree, int node){
    return w95_hierarchy_valid(tree, node) && tree->nodes[node].children && tree->nodes[node].expanded;
}

/*========================================================================*/

bool w95_hierarchy_expand(s_w95_hierarchy *tree, int node, bool expanded){
    if(!w95_hierarchy_valid(tree, node) || !tree->nodes[node].children || tree->nodes[node].expanded == expanded){
        return false;
    }

    tree->nodes[node].expanded = expanded;
    tree->dirty = true;

    return true;
}

/*========================================================================*/

static void w95_hierarchy_index(s_w95_hierarchy *tree){
    if(!tree->dirty){
        return;
    }

    for(int i = 0; i < tree->count; ++i){
        tree->nodes[i].row = -1;
    }

    tree->visible = 0;
    int node = w95_hierarchy_child(tree, -1, 0);

    while(node >= 0){
        s_w95_hierarchy_node *n = tree->nodes + node;
        n->row = tree->visible;
        tree->rows[tree->visible++] = node;

        if(n->expanded && n->children){
            node = tree->order[n->start];
            continue;
        }

        for(;;){
            n = tree->nodes + node;
            s_w95_hierarchy_node *parent = tree->nodes + n->parent;

            if(n->slot + 1 < parent->start + parent->children){
                node = tree->order[n->slot + 1];
                break;
            }

            node = n->parent;

            if(node == tree->count){
                node = -1;
                break;
            }
        }
    }

    tree->dirty = false;
}

/*========================================================================*/

//<----- stable source ids break ties even after a previous sort on a different column.
static bool w95_hierarchy_before(const s_w95_hierarchy *tree, int left, int right, w95_tree_compare_fn compare, void *user){
    int order = 0;

    if(tree->sort_column >= 0){
        order = compare ? compare(left, right, tree->sort_column, user) : strcmp(w95_hierarchy_label(tree, left), w95_hierarchy_label(tree, right));
    }

    return order ? (tree->descending ? order > 0 : order < 0) : left < right;
}

/*========================================================================*/

static void w95_hierarchy_merge(s_w95_hierarchy *tree, int begin, int end, w95_tree_compare_fn compare, void *user){
    if(end - begin < 2){
        return;
    }

    int mid = begin + (end - begin) / 2;
    w95_hierarchy_merge(tree, begin, mid, compare, user);
    w95_hierarchy_merge(tree, mid, end, compare, user);
    int i = begin, j = mid;

    for(int k = begin; k < end; ++k){
        bool take_left = j == end || (i < mid && w95_hierarchy_before(tree, tree->order[i], tree->order[j], compare, user));
        tree->rows[k] = tree->order[take_left ? i++ : j++];
    }

    memcpy(tree->order + begin, tree->rows + begin, (size_t)(end - begin) * sizeof(int));
}

/*========================================================================*/

bool w95_hierarchy_sort(s_w95_hierarchy *tree, int column, bool descending, w95_tree_compare_fn compare, void *user){
    if(!tree || column < -1 || (column > 0 && !compare)){
        return false;
    }

    tree->sort_column = column;
    tree->descending = descending;

    for(int i = 0; i <= tree->count; ++i){
        const s_w95_hierarchy_node *n = tree->nodes + i;
        w95_hierarchy_merge(tree, n->start, n->start + n->children, compare, user);
    }

    for(int i = 0; i < tree->count; ++i){
        tree->nodes[tree->order[i]].slot = i;
    }

    tree->dirty = true;

    return true;
}

/*========================================================================*/

typedef struct{
    const s_w95_hierarchy *tree;
    int visible;
    int count;
    const unsigned *flags;
    const s_w95_check_item *checks;
} s_w95_item_order;

/*========================================================================*/

static bool w95_item_enabled(const s_w95_item_order *order, int node){
    unsigned flags = order->checks ? order->checks[node].flags : order->flags ? order->flags[node] : 0u;

    return !(flags & W95_ITEM_DISABLED);
}

/*========================================================================*/

static bool w95_item_bit(uint8_t *bits, int node, bool selected){
    uint8_t mask = (uint8_t)(1u << (node % 8));
    bool old = (bits[node / 8] & mask) != 0;

    if(old != selected){
        bits[node / 8] ^= mask;
    }

    return old != selected;
}

/*========================================================================*/

//<----- an anchor is a displayed row. the bitset always refers to original model indices.
static bool w95_item_select(const s_w95_input *in, const s_w95_item_order *order, int row, int *anchor, uint8_t *bits, bool click, bool navigate, bool keys){
    if(!bits || !order->visible){
        return false;
    }

    bool all = keys && in->ctrl && in->key[W95_KEY_A];
    bool activate = click || (keys && in->key[W95_KEY_SPACE]);

    if(!all && (row < 0 || !w95_item_enabled(order, order->tree ? order->tree->rows[row] : row) || (!activate && (!navigate || (in->ctrl && !in->shift))))){
        return false;
    }

    if(!order->tree && !order->checks && !order->flags){
        s_w95_list_view list = {.candidate = row, .anchor = w95_clamp(*anchor, 0, order->visible - 1)};
        bool changed = w95_list_select(in, &list, bits, order->count, keys, click, navigate);
        *anchor = list.anchor;

        return changed;
    }

    int lo = all ? 0 : row, hi = all ? order->visible - 1 : row;

    if(!all && in->shift){
        int start = w95_clamp(*anchor, 0, order->visible - 1);
        lo = w95_min(row, start);
        hi = w95_max(row, start);
    }else if(!all){
        *anchor = row;
    }

    if(!all && !in->shift && in->ctrl){
        int node = order->tree ? order->tree->rows[row] : row;

        bits[node / 8] ^= (uint8_t)(1u << (node % 8));

        return true;
    }

    bool changed = false;

    for(int node = 0; node < order->count; ++node){
        int i = order->tree ? order->tree->nodes[node].row : node;
        bool set = i >= lo && i <= hi;

        if((set || !in->ctrl || all) && w95_item_enabled(order, node)){
            changed |= w95_item_bit(bits, node, set);
        }
    }

    return changed;
}

/*========================================================================*/

static void w95_item_check_toggle(int *value, unsigned flags){
    *value = *value == 0 ? 1 : *value == 1 && (flags & W95_ITEM_THREE_STATE) ? 2 : 0;
}

typedef struct{
    int height;
    w95_row_offset_fn offset;
    void *user;
} s_w95_row_geometry;

/*========================================================================*/

static int64_t w95_list_boundary(s_w95_row_geometry rows, int index){
    int64_t y = rows.offset ? rows.offset(index, rows.user) : (int64_t)index * rows.height;

    return y < 0 ? 0 : y > INT64_MAX / 2 ? INT64_MAX / 2 : y;
}

/*========================================================================*/

static int w95_list_row_at(s_w95_row_geometry rows, int count, int64_t y){
    if(!rows.offset){
        return w95_min(w95_coord(y / rows.height), count);
    }

    int lo = 0, hi = count;

    while(lo < hi){
        int mid = lo + (hi - lo) / 2;

        if(w95_list_boundary(rows, mid + 1) <= y){
            lo = mid + 1;
        }else{
            hi = mid;
        }
    }

    return lo;
}

typedef struct{
    int64_t top;
    int anchor;
    int previous_plus_one;
} s_w95_virtual_view;

typedef struct{
    bool focus;
    int direction;
} s_w95_list_navigation;

/*========================================================================*/

static bool w95_virtual_rows(s_w95 *ctx, const char *label, int count, int height, int *current, uint8_t *bits, s_w95_check_item *checks, w95_icon_fn item, s_w95_row_geometry rows, s_w95_list_navigation *navigation){
    if(!ctx || !label || !current || count < 0 || (count && !item && !checks) || !w95_push_id(ctx, label)){
        return false;
    }

    rows.height = w95_max(1, rows.height > 0 ? rows.height : ctx->style.row_h);
    s_w95_id id = w95_id(ctx, "rows");
    s_w95_virtual_view *v = w95_state(ctx, id, sizeof(*v));
    s_w95_rect frame = w95_place(ctx, 0, height > 0 ? height : ctx->style.row_h * 6);
    w95_fill(ctx, frame, ctx->style.field);
    w95_bevel(ctx, frame, true);
    s_w95_rect area = w95_inset(frame, 2);
    int old = *current;
    *current = w95_clamp(old, -1, count - 1);

    if(!v || !area.w || !area.h){
        w95_pop_id(ctx);
        return old != *current;
    }

    int64_t extent = w95_list_boundary(rows, count);
    int64_t limit = extent > area.h ? extent - area.h : 0;
    v->top = v->top < limit ? v->top : limit;

    if(limit){
        int bar = w95_min(area.w, ctx->style.scrollbar);
        area.w -= bar;
        int64_t unit = 1 + (extent - 1) / (INT_MAX - 2);
        int page = w95_max(1, (int)(area.h / unit));
        int max_pos = (int)((limit + unit - 1) / unit);
        int pos = v->top == limit ? max_pos : (int)(v->top / unit);

        if(w95_scrollbar(ctx, "scroll", (s_w95_rect){area.x + area.w, area.y, bar, area.h}, true, &pos, max_pos + page, page)){
            v->top = pos == max_pos ? limit : pos * unit;
        }

        if(w95_widget_under_mouse(ctx, area) && ctx->input.wheel_y && !ctx->input.shift){
            double delta = (double)ctx->input.wheel_y * rows.height * 3.0;
            int64_t next = (int64_t)fmax(0.0, fmin((double)limit, (double)v->top - delta));
            next = next < limit ? next : limit;

            if(next != v->top){
                v->top = next;
                ctx->input.wheel_y = 0;
            }
        }
    }

    if(navigation && navigation->focus && !ctx->disabled && w95_wm_keys(ctx)){
        ctx->focus = id;
        ctx->focus_owner = ctx->owner;
    }

    s_w95_action a = w95_interact(ctx, id, area, true);
    bool keys = a.focused && !a.disabled && count;
    int target = *current;
    bool clicked = false, navigated = false, changed = false;
    s_w95_item_order order = {.visible = count, .count = count, .checks = checks};

    if(navigation && keys && !navigation->focus){
        navigation->direction = ctx->input.key[W95_KEY_RIGHT] - ctx->input.key[W95_KEY_LEFT];
    }

    if(a.pressed){
        int hit = w95_list_row_at(rows, count, v->top + ctx->input.my - area.y);

        if(hit < count && w95_item_enabled(&order, hit)){
            target = hit;
            clicked = true;
        }
    }else if(keys){
        int start = w95_list_row_at(rows, count, v->top);
        int end = w95_list_row_at(rows, count, v->top + area.h);
        int next = w95_widget_list_key(ctx, target, count, w95_max(1, end - start));
        int step = ctx->input.key[W95_KEY_HOME] ? 1 : ctx->input.key[W95_KEY_END] ? -1 : next > target ? 1 : -1;

        if(next != target){
            while(next >= 0 && next < count && !w95_item_enabled(&order, next)){
                next += step;
            }

            if(next >= 0 && next < count){
                target = next;
                navigated = true;
            }
        }
    }

    bool check = checks && target >= 0 && !(checks[target].flags & (W95_ITEM_DISABLED | W95_ITEM_READ_ONLY)) && ((clicked && ctx->input.mx - area.x < ctx->style.check_size + 5) || (keys && ctx->input.key[W95_KEY_SPACE] && !ctx->input.ctrl));

    if(check){
        w95_item_check_toggle(&checks[target].check, checks[target].flags);
        changed = true;
    }

    changed |= w95_item_select(&ctx->input, &order, target, &v->anchor, bits, clicked, navigated, keys && !check);
    *current = target;

    if(target >= 0 && (clicked || navigated || target + 1 != v->previous_plus_one)){
        int64_t top = w95_list_boundary(rows, target), bottom = w95_list_boundary(rows, target + 1);

        if(top < v->top || bottom - top > area.h){
            v->top = top;
        }else if(bottom > v->top + area.h){
            v->top = bottom - area.h;
        }

        v->top = v->top < limit ? v->top : limit;
    }

    v->previous_plus_one = target + 1;

    if(w95_push_clip(ctx, area)){
        s_w95_rect clip = ctx->clip;
        int64_t first_y = v->top + w95_max(0, clip.y - area.y);
        int first = w95_list_row_at(rows, count, first_y);
        int64_t top = w95_list_boundary(rows, first);

        for(int i = first; i < count && clip.h && clip.w && top < first_y + clip.h; ++i){
            int64_t bottom = w95_list_boundary(rows, i + 1);

            if(bottom <= top){
                break;
            }

            bool selected = bits ? (bits[i / 8] & (1u << (i % 8))) != 0 : i == target;
            s_w95_rect r = {area.x, w95_coord(area.y + top - v->top), area.w, w95_coord(bottom - top)};

            if(selected){
                w95_fill(ctx, r, ctx->style.selection);
            }

            if(a.focused && i == target){
                w95_focus_ring(ctx, r);
            }

            r = w95_inset(r, 1);
            s_w95_icon icon = checks ? (s_w95_icon){.label = checks[i].label} : item(i, rows.user);
            bool disabled = ctx->disabled || !w95_item_enabled(&order, i);

            if(checks){
                int d = w95_min(r.h, w95_min(r.w, ctx->style.check_size));
                w95_item_check_mark(ctx, (s_w95_rect){r.x + 1, r.y + (r.h - d) / 2, d, d}, checks[i].check, disabled, false);
                int skip = w95_min(r.w, d + 4);
                r.x += skip;
                r.w -= skip;
            }

            w95_widget_image(ctx, r, icon.image, icon.label, icon.label ? strlen(icon.label) : 0, W95_LEFT, selected ? ctx->style.selection_text : ctx->style.text, disabled);
            top = bottom;
        }

        w95_pop_clip(ctx);
    }

    w95_pop_id(ctx);

    return changed || old != *current;
}

/*========================================================================*/

bool w95_virtual_list(s_w95 *ctx, const char *label, int count, int row_height, int height, int *selected, uint8_t *selection, w95_icon_fn item, w95_row_offset_fn offset, void *user){
    return w95_virtual_rows(ctx, label, count, height, selected, selection, NULL, item, (s_w95_row_geometry){row_height, offset, user}, NULL);
}

/*========================================================================*/

bool w95_checklist(s_w95 *ctx, const char *label, s_w95_check_item *items, int count, int height, int *selected, uint8_t *selection){
    return w95_virtual_rows(ctx, label, count, height, selected, selection, items, NULL, (s_w95_row_geometry){0}, NULL);
}

/*========================================================================*/

typedef struct{
    const s_w95_hierarchy *tree;
    int parent;
} s_w95_sibling_column;

/*========================================================================*/

static s_w95_icon w95_sibling_item(int index, void *user){
    const s_w95_sibling_column *column = user;
    int node = w95_hierarchy_child(column->tree, column->parent, index);

    return (s_w95_icon){.label = w95_hierarchy_label(column->tree, node)};
}

typedef struct{
    s_w95_scroll scroll;
    int previous_plus_one;
    int focus_level_plus_one;
} s_w95_column_browser;

/*========================================================================*/

bool w95_column_view(s_w95 *ctx, const char *label, const s_w95_hierarchy *tree, int column_width, int height, int *selected){
    if(!ctx || !label || !tree || !selected || column_width < 1 || !w95_push_id(ctx, label)){
        return false;
    }

    s_w95_column_browser *view = w95_state(ctx, w95_id(ctx, "browser"), sizeof(*view));
    int old = *selected;
    int current = w95_hierarchy_valid(tree, old) ? old : -1;
    *selected = current;
    int depth = current < 0 ? 0 : tree->nodes[current].depth;
    bool branch = current >= 0 && tree->nodes[current].children;
    int right = depth + branch;
    int content = w95_coord(((int64_t)right + 1) * column_width);

    s_w95_rect frame = w95_place(ctx, 0, height);
    int page = w95_max(1, frame.w - 4);

    if(view && (current + 1 != view->previous_plus_one || view->focus_level_plus_one)){
        int column = view->focus_level_plus_one ? view->focus_level_plus_one - 1 : right;
        int left = w95_coord((int64_t)column * column_width);
        int limit = w95_coord((int64_t)left + w95_min(page, column_width) - page);
        view->scroll.x = w95_clamp(view->scroll.x, w95_max(0, limit), left);
        view->previous_plus_one = current + 1;
    }

    if(view && w95_scroll_panel_open(ctx, "columns", frame, content, 0, &view->scroll)){
        s_w95_rect canvas = w95_available(ctx);
        int child = branch ? -1 : current;
        int parent = branch ? current : w95_hierarchy_parent(tree, child);

        for(int level = right; level >= 0; --level){
            int x = w95_coord((int64_t)level * column_width);
            s_w95_rect rect = {w95_coord((int64_t)canvas.x + x), canvas.y, column_width, canvas.h};
            s_w95_rect clip = w95_intersection(rect, ctx->clip);

            if(clip.w && clip.h){
                int p = parent < 0 ? tree->count : parent;
                int ordinal = child < 0 ? -1 : tree->nodes[child].slot - tree->nodes[p].start;
                int before = ordinal;
                s_w95_sibling_column col = {tree, parent};
                char key[32];
                snprintf(key, sizeof(key), "depth %d", level);
                w95_next_rect(ctx, (s_w95_rect){x, 0, column_width, canvas.h});
                s_w95_list_navigation nav = {.focus = view->focus_level_plus_one == level + 1};
                w95_virtual_rows(ctx, key, tree->nodes[p].children, canvas.h, &ordinal, NULL, NULL, w95_sibling_item, (s_w95_row_geometry){.user = &col}, &nav);

                if(nav.focus){
                    view->focus_level_plus_one = 0;
                }

                int target = w95_hierarchy_child(tree, parent, ordinal);

                if(nav.direction < 0 && parent >= 0){
                    *selected = parent;
                    view->focus_level_plus_one = level;
                }else if(nav.direction > 0 && target >= 0 && tree->nodes[target].children){
                    *selected = w95_hierarchy_child(tree, target, 0);
                    view->focus_level_plus_one = level + 2;
                }else if(target >= 0 && ordinal != before){
                    *selected = target;
                }
            }

            child = parent;
            parent = w95_hierarchy_parent(tree, child);
        }

        w95_scroll_panel_end(ctx);
    }

    w95_pop_id(ctx);

    return *selected != old;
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

static void w95_table_grid(s_w95 *ctx, s_w95_rect r, unsigned flags, s_w95_color border){
    if(flags & W95_TABLE_HLINES){
        w95_fill(ctx, (s_w95_rect){r.x, r.y + r.h - 1, r.w, 1}, border);
    }

    if(flags & W95_TABLE_VLINES){
        w95_fill(ctx, (s_w95_rect){w95_coord((int64_t)r.x + r.w - 1), r.y, 1, r.h}, border);
    }
}

/*========================================================================*/

static void w95_table_header_face(s_w95 *ctx, s_w95_rect r, bool recessed){
    w95_fill(ctx, r, ctx->style.face);
    w95_bevel(ctx, r, recessed);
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
        w95_table_header_face(ctx, r, selected);
        char text[24];
        snprintf(text, sizeof(text), "%d", i + 1);
        w95_widget_run(ctx, r, text, strlen(text), W95_CENTER, ctx->style.text, ctx->disabled);
    }

    w95_pop_clip(ctx);
}

/*========================================================================*/

static bool w95_table_heading(s_w95 *ctx, s_w95_rect r, s_w95_column *col, int index, unsigned flags, s_w95_table_view *view, s_w95_table_state *state){
    bool sort = false;
    w95_table_header_face(ctx, r, false);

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

static bool w95_table_cell_begin(s_w95 *ctx, const char *key, s_w95_rect inner, bool selected){
    if(!w95_begin_container(ctx, key, inner, 0)){
        return false;
    }

    ctx->layouts[ctx->layout_depth - 1].selected_cell = selected;

    return true;
}

/*========================================================================*/

typedef struct{
    int anchor_node_plus_one;
    int editing_plus_one;
    int editing_column;
    int previous_plus_one;
    int previous_row_plus_one;
} s_w95_tree_control;

typedef struct{
    s_w95_hierarchy *tree;
    s_w95_tree_view *config;
    s_w95_tree_control *control;
    s_w95_id id;
    s_w95_id editor;
    int point_row;
    int point_column;
    bool changed;
    bool focus_editor;
} s_w95_tree_run;

/*========================================================================*/

static s_w95_item_cell w95_tree_item(s_w95_tree_run *run, int node, int column){
    s_w95_tree_view *cfg = run->config;
    s_w95_item_cell cell = cfg->cell ? cfg->cell(node, column, cfg->user) : (s_w95_item_cell){0};

    if(cfg->row_flags){
        cell.flags |= cfg->row_flags[node];
    }

    if(cfg->column_flags){
        cell.flags |= cfg->column_flags[column];
    }

    if(!cell.text){
        cell.text = column ? "" : w95_hierarchy_label(run->tree, node);
    }

    return cell;
}

/*========================================================================*/

static void w95_tree_choose(s_w95 *ctx, s_w95_tree_run *run, int row, int column, bool click, bool navigate, bool keys){
    if(row < 0 || column < 0){
        return;
    }

    s_w95_hierarchy *tree = run->tree;
    s_w95_tree_view *cfg = run->config;
    int node = tree->rows[row];
    s_w95_item_order order = {tree, tree->visible, tree->count, cfg->row_flags, NULL};
    int anchor_node = run->control->anchor_node_plus_one - 1;
    int anchor = w95_hierarchy_valid(tree, anchor_node) ? tree->nodes[anchor_node].row : row;
    anchor = anchor < 0 ? row : anchor;
    run->changed |= w95_item_select(&ctx->input, &order, row, &anchor, cfg->selection, click, navigate, keys);
    run->control->anchor_node_plus_one = tree->rows[anchor] + 1;
    run->changed |= cfg->node != node || cfg->column != column;
    cfg->node = node;
    cfg->column = column;
}

/*========================================================================*/

static bool w95_tree_key(s_w95 *ctx, s_w95_tree_run *run, int *row, int *column, int columns, int page){
    s_w95_hierarchy *tree = run->tree;
    const bool *key = ctx->input.key;
    int old_row = *row;
    bool navigating = key[W95_KEY_LEFT] || key[W95_KEY_RIGHT] || key[W95_KEY_UP] || key[W95_KEY_DOWN] || key[W95_KEY_HOME] || key[W95_KEY_END] || key[W95_KEY_PAGE_UP] || key[W95_KEY_PAGE_DOWN];

    if(!navigating && !key[W95_KEY_SPACE] && !(ctx->input.ctrl && key[W95_KEY_A])){
        return false;
    }

    int node = old_row < 0 ? -1 : tree->rows[old_row];
    bool left = key[W95_KEY_LEFT], right = key[W95_KEY_RIGHT];
    bool branch_keys = (left || right) && *column == 0 && node >= 0 && !ctx->input.ctrl && !(w95_tree_item(run, node, 0).flags & W95_ITEM_DISABLED);

    if(branch_keys && ((right && tree->nodes[node].children) || left)){
        if(left && w95_hierarchy_expanded(tree, node)){
            run->changed |= w95_hierarchy_expand(tree, node, false);
        }else if(right && !w95_hierarchy_expanded(tree, node)){
            run->changed |= w95_hierarchy_expand(tree, node, true);
        }else{
            int target = left ? w95_hierarchy_parent(tree, node) : w95_hierarchy_child(tree, node, 0);

            if(target >= 0){
                *row = tree->nodes[target].row;
            }
        }
    }else if(left || right){
        int step = right ? 1 : -1;
        *row = w95_max(*row, 0);

        for(int next = *column + step; next >= 0 && next < columns; next += step){
            if(!(w95_tree_item(run, tree->rows[*row], next).flags & W95_ITEM_DISABLED)){
                *column = next;
                break;
            }
        }
    }else{
        *row = w95_widget_list_key(ctx, old_row, tree->visible, page);

        if(*row < 0 && !navigating){
            *row = 0;
        }
    }

    int step = key[W95_KEY_HOME] || old_row < 0 ? 1 : key[W95_KEY_END] ? -1 : *row > old_row ? 1 : -1;

    while(*row >= 0 && *row < tree->visible && (w95_tree_item(run, tree->rows[*row], *column).flags & W95_ITEM_DISABLED)){
        if(left || right || *row == old_row){
            return false;
        }

        *row += step;
    }

    return *row >= 0 && *row < tree->visible;
}

/*========================================================================*/

static void w95_tree_cell_paint(s_w95 *ctx, s_w95_tree_run *run, s_w95_rect rect, int row, int col, unsigned grid){
    s_w95_hierarchy *tree = run->tree;
    s_w95_tree_view *cfg = run->config;
    int node = tree->rows[row];
    s_w95_item_cell cell = w95_tree_item(run, node, col);
    bool selected = cfg->selection ? (cfg->selection[node / 8] & (1u << (node % 8))) != 0 : cfg->node == node;
    bool active = cfg->node == node && cfg->column == col;
    bool disabled = ctx->disabled || (cell.flags & W95_ITEM_DISABLED);
    bool writable = !disabled && !(cell.flags & W95_ITEM_READ_ONLY);
    bool pointed = run->point_row == row && run->point_column == col && !disabled;
    bool keys = active && !disabled && ctx->focus == run->id && w95_wm_keys(ctx);
    s_w95_color ink = selected ? ctx->style.selection_text : cell.foreground ? cell.foreground : ctx->style.text;
    w95_fill(ctx, rect, selected ? ctx->style.selection : cell.background ? cell.background : ctx->style.field);
    w95_table_grid(ctx, rect, grid, ctx->style.face);

    if(active && ctx->focus == run->id && w95_wm_keys(ctx)){
        w95_focus_ring(ctx, w95_inset(rect, 1));
    }

    s_w95_rect line = w95_inset(rect, 2);

    if(!col){
        int indent = w95_tree_indent(tree->nodes[node].depth, line.w);
        int skip = w95_min(line.w, w95_coord((int64_t)indent + 13));

        if(tree->nodes[node].children){
            w95_tree_disclosure(ctx, line, indent, tree->nodes[node].expanded);
            bool disclosure = pointed && ctx->input.mx >= line.x + indent && ctx->input.mx < line.x + skip;

            if(disclosure || (keys && ctx->input.key[W95_KEY_ENTER] && !cell.edit)){
                run->changed |= w95_hierarchy_expand(tree, node, !tree->nodes[node].expanded);
                pointed = false;
            }
        }

        line.x += skip;
        line.w -= skip;
    }

    if(cell.check){
        int d = w95_min(line.w, w95_min(line.h, ctx->style.check_size));
        int skip = w95_min(line.w, d + 3);
        w95_item_check_mark(ctx, (s_w95_rect){line.x, line.y + (line.h - d) / 2, d, d}, *cell.check, disabled, false);
        bool box = pointed && ctx->input.mx >= line.x && ctx->input.mx < line.x + skip;

        if(writable && (box || (keys && ctx->input.key[W95_KEY_SPACE] && !ctx->input.ctrl))){
            w95_item_check_toggle(cell.check, cell.flags);
            run->changed = true;
            pointed = false;
        }

        line.x += skip;
        line.w -= skip;
    }

    bool editable = writable && cell.edit && cell.capacity;
    bool start = editable && ((pointed && w95_double_clicked(ctx)) || (keys && (ctx->input.key[W95_KEY_F2] || ctx->input.key[W95_KEY_ENTER])));
    s_w95_tree_control *ctl = run->control;

    if(start){
        s_w95_edit_view *v = w95_state(ctx, run->editor, sizeof(*v));

        if(v){
            *v = (s_w95_edit_view){.caret = cell.capacity};
            ctl->editing_plus_one = node + 1;
            ctl->editing_column = col;
            ctx->focus = run->editor;
            ctx->focus_owner = ctx->owner;
            run->focus_editor = true;
        }
    }

    if(ctl->editing_plus_one == node + 1 && ctl->editing_column == col){
        if(!active || !editable || ctx->focus != run->editor || (!start && w95_wm_keys(ctx) && (ctx->input.key[W95_KEY_ENTER] || ctx->input.key[W95_KEY_ESCAPE]))){
            ctl->editing_plus_one = 0;

            if(ctx->focus == run->editor){
                ctx->focus = run->id;
            }
        }else if(w95_begin_container(ctx, "cell editor", line, 0)){
            bool focused = false;
            w95_next_size(ctx, line.w, line.h);
            run->changed |= w95_widget_edit(ctx, run->editor, cell.edit, cell.capacity, false, false, &focused);
            w95_end_container(ctx);
            return;
        }
    }

    const char *caption = cell.edit && cell.capacity ? cell.edit : cell.text;
    size_t bytes = 0;

    if(caption == cell.edit && cell.capacity){
        const char *end = memchr(caption, 0, cell.capacity);
        bytes = end ? (size_t)(end - caption) : cell.capacity;
    }else{
        bytes = strlen(caption);
    }

    w95_widget_image(ctx, line, cell.image, caption, bytes, W95_LEFT, ink, disabled);
}

/*========================================================================*/

static void w95_table_cells(s_w95 *ctx, s_w95_rect r, int column, int first, int end, unsigned flags, s_w95_table_state *state, w95_cell_fn cell, void *user, s_w95_tree_run *tree){
    s_w95_rect clip = ctx->clip;
    int64_t skip = clip.y > r.y ? ((int64_t)clip.y - r.y) / r.h : 0;
    int origin = r.y;

    for(int i = w95_coord(first + skip); i < end && clip.w && clip.h; ++i){
        r.y = w95_coord((int64_t)origin + (int64_t)(i - first) * r.h);

        if(r.y >= (int64_t)clip.y + clip.h){
            break;
        }

        s_w95_rect visible = w95_intersection(clip, r);

        if(visible.h <= 0 || visible.w <= 0){
            continue;
        }

        if(tree){
            if(w95_push_clip(ctx, r)){
                w95_tree_cell_paint(ctx, tree, r, i, column, flags);
                w95_pop_clip(ctx);
            }

            continue;
        }

        bool selected = state && state->selected_row == i && ((flags & W95_TABLE_SELECT_ROW) || ((flags & W95_TABLE_SELECT_CELL) && state->selected_column == column));
        s_w95_color bg = selected ? ctx->style.selection : (flags & W95_TABLE_STRIPED) && (i & 1) ? ctx->style.alternate : ctx->style.field;
        w95_fill(ctx, r, bg);

        w95_table_grid(ctx, r, flags, ctx->style.face);

        char key[24];
        snprintf(key, sizeof(key), "row %d", i);
        s_w95_rect inner = {r.x + 3, r.y + 1, w95_max(0, r.w - 6), w95_max(0, r.h - 2)};

        if(cell && w95_table_cell_begin(ctx, key, inner, selected)){
            cell(ctx, i, column, user);
            w95_end_container(ctx);
        }
    }
}

/*========================================================================*/

static void w95_table_wheel(s_w95 *ctx, s_w95_table_view *view, s_w95_rect r, bool horizontal, bool vertical, int x_limit, int y_limit, int bar){
    if(!w95_widget_under_mouse(ctx, r)){
        return;
    }

    int *wheel = ctx->input.shift && !ctx->input.wheel_x ? &ctx->input.wheel_y : &ctx->input.wheel_x;

    if(horizontal && *wheel){
        int next = w95_clamp(w95_coord((int64_t)view->left - (int64_t)*wheel * 3 * bar), 0, x_limit);

        if(next != view->left){
            view->left = next;
            *wheel = 0;
        }
    }

    if(vertical && ctx->input.wheel_y && !ctx->input.shift){
        int next = w95_clamp(w95_coord((int64_t)view->first - 3LL * ctx->input.wheel_y), 0, y_limit);

        if(next != view->first){
            view->first = next;
            ctx->input.wheel_y = 0;
        }
    }
}

/*========================================================================*/

static bool w95_table_core(s_w95 *ctx, const char *label, s_w95_column *columns, int column_count, int row_count, int row_height, int height, unsigned flags, s_w95_table_state *state, w95_cell_fn cell, void *user, s_w95_tree_run *tree){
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

    if(tree){
        tree->id = table_id;
        tree->editor = w95_hash(table_id, "inline tree editor");
    }

    bool keys = selectable && row_count && ctx->focus == table_id && w95_wm_keys(ctx) && !ctx->disabled;
    bool reveal = tree && (tree->control->previous_plus_one != tree->config->node + 1 || tree->control->previous_row_plus_one != state->selected_row + 1);

    if(keys || reveal){
        int row = state->selected_row;
        int column = state->selected_column;

        if(tree && keys){
            if(w95_tree_key(ctx, tree, &row, &column, column_count, page)){
                bool select_key = !ctx->input.key[W95_KEY_SPACE] || ctx->input.ctrl || !w95_tree_item(tree, tree->tree->rows[row], column).check;
                w95_tree_choose(ctx, tree, row, column, false, row != state->selected_row, select_key);
            }else{
                row = state->selected_row;
                column = state->selected_column;
            }
        }else if(keys){
            row = w95_widget_list_key(ctx, row, row_count, page);

            if(ctx->input.key[W95_KEY_LEFT] || ctx->input.key[W95_KEY_RIGHT]){
                int direction = ctx->input.key[W95_KEY_RIGHT] ? 1 : -1;
                column = w95_clamp(w95_coord((int64_t)column + direction), 0, column_count - 1);
                row = w95_clamp(row, 0, row_count - 1);
            }
        }

        if(row >= 0 && (reveal || row != state->selected_row || column != state->selected_column)){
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
                    if(tree){
                        int node = tree->tree->rows[pointed];

                        if(w95_tree_item(tree, node, c).flags & W95_ITEM_DISABLED){
                            break;
                        }

                        tree->point_row = pointed;
                        tree->point_column = c;
                        w95_tree_choose(ctx, tree, pointed, c, true, false, false);
                    }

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
            w95_table_header_face(ctx, corner, false);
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
                bool disabled = ctx->disabled;
                unsigned heading_flags = flags;

                if(tree){
                    ctx->disabled |= tree->config->column_flags && (tree->config->column_flags[c] & W95_ITEM_DISABLED);

                    if(c && !tree->config->compare){
                        heading_flags &= ~W95_TABLE_SORT;
                    }
                }

                sorted |= w95_table_heading(ctx, (s_w95_rect){left, area.y, width, head_h}, col, c, heading_flags, view, state);
                ctx->disabled = disabled;
            }

            w95_table_cells(ctx, (s_w95_rect){left, data.y, width, row_height}, c, first, last, flags, state, cell, user, tree);
            w95_pop_id(ctx);
        }

        w95_pop_clip(ctx);
    }

    if(flags & W95_TABLE_CHILD_WHEEL){
        w95_table_wheel(ctx, view, r, horizontal, vertical, content_w - data_w, total - page, bar);
    }

    if(selectable){
        w95_interact(ctx, table_id, data, true);

        if(tree && tree->focus_editor){
            ctx->focus = tree->editor;
            ctx->focus_owner = ctx->owner;
        }
    }

    w95_pop_id(ctx);
    return sorted;
}

/*========================================================================*/

bool w95_table(s_w95 *ctx, const char *label, s_w95_column *columns, int column_count, int row_count, int row_height, int height, unsigned flags, s_w95_table_state *state, w95_cell_fn cell, void *user){
    return w95_table_core(ctx, label, columns, column_count, row_count, row_height, height, flags, state, cell, user, NULL);
}

/*========================================================================*/

bool w95_tree_table(s_w95 *ctx, const char *label, s_w95_hierarchy *tree, s_w95_column *columns, int column_count, int row_height, int height, s_w95_tree_view *config){
    if(!ctx || !label || !tree || !config || !columns || column_count < 1 || !w95_push_id(ctx, label)){
        return false;
    }

    s_w95_tree_control *control = w95_state(ctx, w95_id(ctx, "tree control"), sizeof(*control));

    if(!control){
        w95_pop_id(ctx);
        return false;
    }

    w95_hierarchy_index(tree);
    int old = config->node;
    int node = w95_hierarchy_valid(tree, old) ? old : -1;

    while(node >= 0 && tree->nodes[node].row < 0){
        node = w95_hierarchy_parent(tree, node);
    }

    config->node = node;
    config->column = w95_clamp(config->column, 0, column_count - 1);
    s_w95_table_state state = {node < 0 ? -1 : tree->nodes[node].row, config->column, tree->sort_column, tree->descending};
    s_w95_tree_run run = {.tree = tree, .config = config, .control = control, .point_row = -1, .point_column = -1};
    unsigned flags = W95_TABLE_HEADER | W95_TABLE_FIXED_HEADER | W95_TABLE_RESIZE | W95_TABLE_SORT | W95_TABLE_SELECT_ROW | W95_TABLE_VLINES;
    bool sorted = w95_table_core(ctx, "grid", columns, column_count, tree->visible, row_height, height, flags, &state, NULL, NULL, &run);

    if(sorted){
        w95_hierarchy_sort(tree, state.sort_column, state.descending, config->compare, config->user);
    }

    control->previous_plus_one = config->node + 1;
    control->previous_row_plus_one = state.selected_row + 1;
    w95_pop_id(ctx);

    return sorted || run.changed || old != config->node;
}

/*========================================================================*/

//<----- a sorted sparse vector keeps empty dimensions free and ordinary cell lookup logarithmic.
typedef struct{
    int row;
    int column;
    s_w95_sheet_value value;
} s_w95_sheet_entry;

typedef struct{
    s_w95_sheet_range range;
    s_w95_sheet_style style;
    e_w95_sheet_access access;
    bool styled;
} s_w95_sheet_rule;

enum{
    W95_SHEET_RULE_STYLE = 1u,
    W95_SHEET_RULE_ACCESS = 2u,
    W95_SHEET_RULE_BLOCKED = 4u,
    W95_SHEET_RULE_HIDDEN_ROWS = 8u,
    W95_SHEET_RULE_HIDDEN_COLUMNS = 16u
};

#define W95_SHEET_RULE_GROUP_SIZE 32u

typedef struct{
    s_w95_sheet_range range;
    unsigned kinds;
} s_w95_sheet_rule_bounds;

typedef struct{
    s_w95_sheet_rule_bounds all;
    s_w95_sheet_rule_bounds *groups;
    size_t capacity;
} s_w95_sheet_rule_index;

typedef struct{
    int index;
    bool rows;
    s_w95_sheet_axis axis;
} s_w95_sheet_heading;

struct s_w95_sheet{
    uint64_t revision;
    void *control;
    s_w95_allocator allocator;
    int rows;
    int columns;
    s_w95_sheet_entry *entries;
    size_t entry_count;
    size_t entry_cap;
    s_w95_sheet_rule *rules;
    size_t rule_count;
    size_t rule_cap;
    s_w95_sheet_rule_index rule_index;
    s_w95_sheet_heading *headings;
    size_t heading_count;
    size_t heading_cap;
};

static void w95_sheet_control_free(s_w95_sheet *sheet);
static int w95_sheet_entry_order(const void *left, const void *right);

/*========================================================================*/

static void w95_sheet_free(s_w95_sheet *sheet, const void *ptr){
    if(ptr){
        sheet->allocator.free(sheet->allocator.user, (void *)ptr);
    }
}

/*========================================================================*/

static void *w95_sheet_reserve(s_w95_sheet *sheet, void *old, size_t *capacity, size_t count, size_t bytes){
    return w95_model_reserve(sheet->allocator, old, capacity, count, bytes);
}

/*========================================================================*/

static char *w95_sheet_dup(s_w95_sheet *sheet, const char *text){
    size_t n = strlen(text) + 1u;
    char *copy = sheet->allocator.alloc(sheet->allocator.user, n);

    if(copy){
        memcpy(copy, text, n);
    }

    return copy;
}

/*========================================================================*/

s_w95_sheet *w95_sheet_create_ex(int rows, int columns, const s_w95_allocator *allocator){
    s_w95_allocator a = allocator ? *allocator : (s_w95_allocator){NULL, w95_default_alloc, w95_default_free};

    if(rows < 0 || columns < 0 || !a.alloc || !a.free){
        return NULL;
    }

    s_w95_sheet *sheet = a.alloc(a.user, sizeof(*sheet));

    if(sheet){
        *sheet = (s_w95_sheet){.allocator = a, .rows = rows, .columns = columns};
    }

    return sheet;
}

/*========================================================================*/

s_w95_sheet *w95_sheet_create(int rows, int columns){
    return w95_sheet_create_ex(rows, columns, NULL);
}

/*========================================================================*/

void w95_sheet_destroy(s_w95_sheet *sheet){
    if(!sheet){
        return;
    }

    w95_sheet_control_free(sheet);

    for(size_t i = 0; i < sheet->entry_count; ++i){
        w95_sheet_free(sheet, sheet->entries[i].value.text);
    }

    for(size_t i = 0; i < sheet->heading_count; ++i){
        w95_sheet_free(sheet, sheet->headings[i].axis.label);
    }

    w95_sheet_free(sheet, sheet->entries);
    w95_sheet_free(sheet, sheet->rules);
    w95_sheet_free(sheet, sheet->rule_index.groups);
    w95_sheet_free(sheet, sheet->headings);
    w95_sheet_free(sheet, sheet);
}

/*========================================================================*/

int w95_sheet_rows(const s_w95_sheet *sheet){
    return sheet ? sheet->rows : 0;
}

/*========================================================================*/

int w95_sheet_columns(const s_w95_sheet *sheet){
    return sheet ? sheet->columns : 0;
}

/*========================================================================*/

static bool w95_sheet_valid(const s_w95_sheet *sheet, int row, int column){
    return sheet && (unsigned)row < (unsigned)sheet->rows && (unsigned)column < (unsigned)sheet->columns;
}

/*========================================================================*/

static bool w95_sheet_interval(int first, int last, int count, bool wildcard){
    return (wildcard && first == -1 && last == -1) || (first >= 0 && first <= last && last < count);
}

/*========================================================================*/

static bool w95_sheet_range_valid(const s_w95_sheet *sheet, s_w95_sheet_range r, bool wildcard){
    return sheet && w95_sheet_interval(r.row0, r.row1, sheet->rows, wildcard) && w95_sheet_interval(r.col0, r.col1, sheet->columns, wildcard);
}

/*========================================================================*/

static bool w95_sheet_covers(s_w95_sheet_range r, int row, int column){
    return (r.row0 == -1 || (row >= r.row0 && row <= r.row1)) && (r.col0 == -1 || (column >= r.col0 && column <= r.col1));
}

/*========================================================================*/

static size_t w95_sheet_find(const s_w95_sheet *sheet, int row, int column){
    size_t lo = 0, hi = sheet->entry_count;

    while(lo < hi){
        size_t mid = lo + (hi - lo) / 2u;
        const s_w95_sheet_entry *entry = &sheet->entries[mid];

        if(entry->row < row || (entry->row == row && entry->column < column)){
            lo = mid + 1u;
        }else{
            hi = mid;
        }
    }

    return lo;
}

/*========================================================================*/

s_w95_sheet_value w95_sheet_get(const s_w95_sheet *sheet, int row, int column){
    if(w95_sheet_valid(sheet, row, column)){
        size_t i = w95_sheet_find(sheet, row, column);

        if(i < sheet->entry_count && sheet->entries[i].row == row && sheet->entries[i].column == column){
            return sheet->entries[i].value;
        }
    }

    return (s_w95_sheet_value){0};
}

/*========================================================================*/

static bool w95_sheet_copy_value(s_w95_sheet *sheet, s_w95_sheet_value value, s_w95_sheet_value *out){
    if((unsigned)value.type > W95_SHEET_BOOLEAN || (value.type == W95_SHEET_NUMBER && !isfinite(value.number))){
        return false;
    }

    *out = value;
    out->text = NULL;

    if(value.type == W95_SHEET_TEXT){
        out->text = w95_sheet_dup(sheet, value.text ? value.text : "");
        return out->text != NULL;
    }

    return true;
}

/*========================================================================*/

static bool w95_sheet_room(s_w95_sheet *sheet, size_t count){
    if(count <= sheet->entry_cap){
        return true;
    }

    s_w95_sheet_entry *next = w95_sheet_reserve(sheet, sheet->entries, &sheet->entry_cap, count, sizeof(*next));

    if(!next){
        return false;
    }

    sheet->entries = next;

    return true;
}

/*========================================================================*/

//<----- takes ownership of an already staged value after storage has been reserved.
static void w95_sheet_store(s_w95_sheet *sheet, int row, int column, s_w95_sheet_value value){
    size_t i = w95_sheet_find(sheet, row, column);
    bool exists = i < sheet->entry_count && sheet->entries[i].row == row && sheet->entries[i].column == column;

    if(exists){
        w95_sheet_free(sheet, sheet->entries[i].value.text);

        if(value.type != W95_SHEET_EMPTY){
            sheet->entries[i].value = value;
        }else{
            --sheet->entry_count;
            memmove(&sheet->entries[i], &sheet->entries[i + 1u], (sheet->entry_count - i) * sizeof(*sheet->entries));
        }
    }else if(value.type != W95_SHEET_EMPTY){
        memmove(&sheet->entries[i + 1u], &sheet->entries[i], (sheet->entry_count - i) * sizeof(*sheet->entries));
        sheet->entries[i] = (s_w95_sheet_entry){row, column, value};
        ++sheet->entry_count;
    }
}

/*========================================================================*/

bool w95_sheet_set(s_w95_sheet *sheet, int row, int column, s_w95_sheet_value value){
    if(!w95_sheet_valid(sheet, row, column)){
        return false;
    }

    s_w95_sheet_value copy;

    if(!w95_sheet_copy_value(sheet, value, &copy)){
        return false;
    }

    if(copy.type != W95_SHEET_EMPTY && w95_sheet_get(sheet, row, column).type == W95_SHEET_EMPTY && !w95_sheet_room(sheet, sheet->entry_count + 1u)){
        w95_sheet_free(sheet, copy.text);
        return false;
    }

    w95_sheet_store(sheet, row, column, copy);
    ++sheet->revision;

    return true;
}

/*========================================================================*/

static size_t w95_sheet_range_count(const s_w95_sheet *sheet, s_w95_sheet_range r){
    if(!w95_sheet_range_valid(sheet, r, false)){
        return 0;
    }

    size_t rows = (size_t)(r.row1 - r.row0) + 1u, cols = (size_t)(r.col1 - r.col0) + 1u;

    return rows <= SIZE_MAX / cols ? rows * cols : 0;
}

/*========================================================================*/

bool w95_sheet_get_range(const s_w95_sheet *sheet, s_w95_sheet_range range, s_w95_sheet_value *values, size_t count){
    size_t needed = w95_sheet_range_count(sheet, range);

    if(!needed || needed > count || !values){
        return false;
    }

    for(int r = range.row0; r <= range.row1; ++r){
        for(int c = range.col0; c <= range.col1; ++c){
            *values++ = w95_sheet_get(sheet, r, c);
        }
    }

    return true;
}

/*========================================================================*/

//<----- all batch producers visit distinct cells in row-major order. reserve space for insertions
//<----- before committing so the write cursor can never overtake the original entries.
static void w95_sheet_merge(s_w95_sheet *sheet, const s_w95_sheet_entry *edits, size_t count, size_t additions){
    size_t dst = w95_sheet_find(sheet, edits[0].row, edits[0].column);
    size_t src = dst + additions;
    size_t end = sheet->entry_count + additions;
    s_w95_sheet_entry *entries = sheet->entries;

    if(additions && dst < sheet->entry_count){
        memmove(entries + src, entries + dst, (sheet->entry_count - dst) * sizeof(*entries));
    }

    for(size_t i = 0; i < count; ++i){
        size_t first = src;

        while(src < end && w95_sheet_entry_order(entries + src, edits + i) < 0){
            ++src;
        }

        if(src > first){
            if(dst != first){
                memmove(entries + dst, entries + first, (src - first) * sizeof(*entries));
            }

            dst += src - first;
        }

        if(src < end && entries[src].row == edits[i].row && entries[src].column == edits[i].column){
            w95_sheet_free(sheet, entries[src++].value.text);
        }

        if(edits[i].value.type != W95_SHEET_EMPTY){
            entries[dst++] = edits[i];
        }
    }

    if(dst != src && src < end){
        memmove(entries + dst, entries + src, (end - src) * sizeof(*entries));
    }

    sheet->entry_count = dst + (end - src);
}

/*========================================================================*/

//<----- stage all input strings before replacing any cells, including aliased source values.
static bool w95_sheet_batch(s_w95_sheet *sheet, const s_w95_sheet_entry *edits, size_t count, const s_w95_sheet_value *values, s_w95_sheet_range range){
    if(!sheet || (count && !edits && !values) || count > SIZE_MAX / sizeof(s_w95_sheet_entry)){
        return false;
    }
    if(!count){
        return true;
    }
    if(count == 1u){
        return edits ? w95_sheet_set(sheet, edits->row, edits->column, edits->value) : w95_sheet_set(sheet, range.row0, range.col0, values[0]);
    }

    s_w95_sheet_entry *stage = sheet->allocator.alloc(sheet->allocator.user, count * sizeof(*stage));

    if(!stage){
        return false;
    }

    size_t n = 0, additions = 0;
    size_t width = (size_t)(range.col1 - range.col0) + 1u;

    while(n < count){
        int row = edits ? edits[n].row : range.row0 + (int)(n / width);
        int col = edits ? edits[n].column : range.col0 + (int)(n % width);
        s_w95_sheet_value value = edits ? edits[n].value : values[n];

        if(!w95_sheet_valid(sheet, row, col) || !w95_sheet_copy_value(sheet, value, &stage[n].value)){
            break;
        }

        stage[n].row = row;
        stage[n].column = col;
        additions += stage[n].value.type != W95_SHEET_EMPTY && w95_sheet_get(sheet, row, col).type == W95_SHEET_EMPTY;
        ++n;
    }

    bool ok = n == count && additions <= SIZE_MAX - sheet->entry_count && w95_sheet_room(sheet, sheet->entry_count + additions);

    if(ok){
        w95_sheet_merge(sheet, stage, n, additions);
        ++sheet->revision;
    }else{
        for(size_t i = 0; i < n; ++i){
            w95_sheet_free(sheet, stage[i].value.text);
        }
    }

    w95_sheet_free(sheet, stage);

    return ok;
}

/*========================================================================*/

static bool w95_sheet_apply(s_w95_sheet *sheet, const s_w95_sheet_entry *edits, size_t count){
    for(size_t i = 0; i < count; ++i){
        if(edits[i].value.type != W95_SHEET_EMPTY){
            return w95_sheet_batch(sheet, edits, count, NULL, (s_w95_sheet_range){0});
        }
    }

    //<----- validated erase entries own no new strings. compact directly after the inverse is ready.
    if(count){
        w95_sheet_merge(sheet, edits, count, 0u);
        ++sheet->revision;
    }

    return true;
}

/*========================================================================*/

bool w95_sheet_set_range(s_w95_sheet *sheet, s_w95_sheet_range range, const s_w95_sheet_value *values, size_t count){
    size_t needed = w95_sheet_range_count(sheet, range);

    return needed && needed <= count && values && w95_sheet_batch(sheet, NULL, needed, values, range);
}

/*========================================================================*/

bool w95_sheet_clear(s_w95_sheet *sheet, s_w95_sheet_range range){
    if(!w95_sheet_range_valid(sheet, range, true)){
        return false;
    }

    size_t keep = 0;

    for(size_t i = 0; i < sheet->entry_count; ++i){
        s_w95_sheet_entry e = sheet->entries[i];

        if(w95_sheet_covers(range, e.row, e.column)){
            w95_sheet_free(sheet, e.value.text);
        }else{
            sheet->entries[keep++] = e;
        }
    }

    sheet->entry_count = keep;
    ++sheet->revision;

    return true;
}

/*========================================================================*/

bool w95_sheet_last(const s_w95_sheet *sheet, int *row, int *column){
    if(!sheet || !sheet->entry_count || !row || !column){
        return false;
    }

    const s_w95_sheet_entry *e = &sheet->entries[sheet->entry_count - 1u];
    *row = e->row;
    *column = e->column;

    return true;
}

/*========================================================================*/

static unsigned w95_sheet_rule_kinds(const s_w95_sheet_rule *rule){
    if(rule->styled){
        return W95_SHEET_RULE_STYLE;
    }

    unsigned kinds = W95_SHEET_RULE_ACCESS;

    if(rule->access >= W95_SHEET_DISABLED){
        kinds |= W95_SHEET_RULE_BLOCKED;
    }

    if(rule->access == W95_SHEET_HIDDEN){
        kinds |= rule->range.col0 < 0 ? W95_SHEET_RULE_HIDDEN_ROWS : 0u;
        kinds |= rule->range.row0 < 0 ? W95_SHEET_RULE_HIDDEN_COLUMNS : 0u;
    }

    return kinds;
}

/*========================================================================*/

static void w95_sheet_bounds_add(s_w95_sheet_rule_bounds *bounds, s_w95_sheet_range range, unsigned kinds){
    if(bounds->kinds){
        range.row0 = w95_min(range.row0, bounds->range.row0);
        range.row1 = w95_max(range.row1, bounds->range.row1);
        range.col0 = w95_min(range.col0, bounds->range.col0);
        range.col1 = w95_max(range.col1, bounds->range.col1);
    }

    bounds->range = range;
    bounds->kinds |= kinds;
}

/*========================================================================*/

static void w95_sheet_index_rule(s_w95_sheet *sheet, size_t i){
    const s_w95_sheet_rule *rule = &sheet->rules[i];
    s_w95_sheet_range range = rule->range;
    unsigned kinds = w95_sheet_rule_kinds(rule);
    range.row1 = range.row1 < 0 ? INT_MAX : range.row1;
    range.col1 = range.col1 < 0 ? INT_MAX : range.col1;
    w95_sheet_bounds_add(&sheet->rule_index.all, range, kinds);

    if(sheet->rule_index.groups){
        s_w95_sheet_rule_bounds *group = &sheet->rule_index.groups[i / W95_SHEET_RULE_GROUP_SIZE];

        if(i % W95_SHEET_RULE_GROUP_SIZE == 0){
            group->kinds = 0u;
        }

        w95_sheet_bounds_add(group, range, kinds);
    }
}

/*========================================================================*/

static void w95_sheet_reindex_rules(s_w95_sheet *sheet){
    sheet->rule_index.all.kinds = 0u;

    for(size_t i = 0; i < sheet->rule_count; ++i){
        w95_sheet_index_rule(sheet, i);
    }
}

typedef struct{
    const s_w95_sheet *sheet;
    size_t end;
    size_t begin;
    int row;
    int column;
    unsigned kinds;
} s_w95_sheet_matches;

/*========================================================================*/

static bool w95_sheet_bounds_match(s_w95_sheet_rule_bounds bounds, int row, int column, unsigned kinds){
    return (bounds.kinds & kinds) && row >= bounds.range.row0 && row <= bounds.range.row1 && column >= bounds.range.col0 && column <= bounds.range.col1;
}

/*========================================================================*/

static s_w95_sheet_matches w95_sheet_matches(const s_w95_sheet *sheet, int row, int column, unsigned kinds){
    size_t end = w95_sheet_bounds_match(sheet->rule_index.all, row, column, kinds) ? sheet->rule_count : 0u;

    return (s_w95_sheet_matches){sheet, end, end, row, column, kinds};
}

/*========================================================================*/

//<----- walk matching groups newest first to retain style precedence after compaction and sorting.
static const s_w95_sheet_rule *w95_sheet_match_next(s_w95_sheet_matches *it){
    const s_w95_sheet *sheet = it->sheet;

    while(it->end){
        if(it->end == it->begin){
            size_t group = (it->end - 1u) / W95_SHEET_RULE_GROUP_SIZE;
            it->begin = group * W95_SHEET_RULE_GROUP_SIZE;

            if(sheet->rule_index.groups && !w95_sheet_bounds_match(sheet->rule_index.groups[group], it->row, it->column, it->kinds)){
                it->end = it->begin;
                continue;
            }
        }

        const s_w95_sheet_rule *rule = &sheet->rules[--it->end];

        if((w95_sheet_rule_kinds(rule) & it->kinds) && w95_sheet_covers(rule->range, it->row, it->column)){
            return rule;
        }
    }

    return NULL;
}

/*========================================================================*/

static bool w95_sheet_append_rule(s_w95_sheet *sheet, s_w95_sheet_rule rule){
    size_t i = sheet->rule_count;
    s_w95_sheet_rule *rules = w95_sheet_reserve(sheet, sheet->rules, &sheet->rule_cap, i + 1u, sizeof(*rules));

    if(!rules){
        return false;
    }

    sheet->rules = rules;

    if(i >= W95_SHEET_RULE_GROUP_SIZE){
        s_w95_sheet_rule_index *index = &sheet->rule_index;
        s_w95_sheet_rule_bounds *groups = w95_sheet_reserve(sheet, index->groups, &index->capacity, i / W95_SHEET_RULE_GROUP_SIZE + 1u, sizeof(*groups));

        if(!groups){
            return false;
        }

        index->groups = groups;

        if(i == W95_SHEET_RULE_GROUP_SIZE){
            groups[0] = index->all;
        }
    }

    sheet->rules[i] = rule;
    ++sheet->rule_count;
    w95_sheet_index_rule(sheet, i);

    return true;
}

/*========================================================================*/

static bool w95_sheet_rule(s_w95_sheet *sheet, s_w95_sheet_range range, const s_w95_sheet_style *style, bool styled, e_w95_sheet_access access){
    if(!w95_sheet_range_valid(sheet, range, true) || (unsigned)access > W95_SHEET_HIDDEN){
        return false;
    }

    bool add = style || access != W95_SHEET_EDITABLE;
    s_w95_sheet_rule replacement = {range, style ? *style : (s_w95_sheet_style){0}, access, styled};
    s_w95_sheet_matches it = w95_sheet_matches(sheet, range.row0, range.col0, styled ? W95_SHEET_RULE_STYLE : W95_SHEET_RULE_ACCESS);
    const s_w95_sheet_rule *match;

    //<----- a splice or sort can map several former ranges onto the same rectangle.
    while((match = w95_sheet_match_next(&it)) != NULL){
        s_w95_sheet_range r = match->range;

        if(r.row0 == range.row0 && r.row1 == range.row1 && r.col0 == range.col0 && r.col1 == range.col1){
            break;
        }
    }

    if(match){
        size_t keep = 0;

        for(size_t i = 0; i < sheet->rule_count; ++i){
            s_w95_sheet_rule *rule = &sheet->rules[i];
            s_w95_sheet_range r = rule->range;

            if(rule->styled != styled || r.row0 != range.row0 || r.row1 != range.row1 || r.col0 != range.col0 || r.col1 != range.col1){
                if(keep != i){
                    sheet->rules[keep] = *rule;
                }

                ++keep;
            }
        }

        sheet->rule_count = keep;
        w95_sheet_reindex_rules(sheet);
    }

    if(add && !w95_sheet_append_rule(sheet, replacement)){
        return false;
    }

    ++sheet->revision;

    return true;
}

/*========================================================================*/

bool w95_sheet_set_style(s_w95_sheet *sheet, s_w95_sheet_range range, const s_w95_sheet_style *style){
    return w95_sheet_rule(sheet, range, style, true, W95_SHEET_EDITABLE);
}

/*========================================================================*/

s_w95_sheet_style w95_sheet_style(const s_w95_sheet *sheet, int row, int column){
    if(w95_sheet_valid(sheet, row, column)){
        s_w95_sheet_matches it = w95_sheet_matches(sheet, row, column, W95_SHEET_RULE_STYLE);
        const s_w95_sheet_rule *rule = w95_sheet_match_next(&it);

        if(rule){
            return rule->style;
        }
    }

    return (s_w95_sheet_style){0};
}

/*========================================================================*/

bool w95_sheet_set_access(s_w95_sheet *sheet, s_w95_sheet_range range, e_w95_sheet_access access){
    return w95_sheet_rule(sheet, range, NULL, false, access);
}

/*========================================================================*/

e_w95_sheet_access w95_sheet_access(const s_w95_sheet *sheet, int row, int column){
    if(!sheet || row < -1 || column < -1 || row >= sheet->rows || column >= sheet->columns){
        return W95_SHEET_HIDDEN;
    }

    e_w95_sheet_access access = W95_SHEET_EDITABLE;
    s_w95_sheet_matches it = w95_sheet_matches(sheet, row, column, W95_SHEET_RULE_ACCESS);
    const s_w95_sheet_rule *rule;

    while(access != W95_SHEET_HIDDEN && (rule = w95_sheet_match_next(&it)) != NULL){
        if(rule->access > access){
            access = rule->access;
        }
    }

    return access;
}

/*========================================================================*/

static int w95_sheet_seek(const s_w95_sheet *sheet, bool rows, int fixed, int index, int direction, unsigned kinds){
    int count = rows ? sheet->rows : sheet->columns;

    while(index >= 0 && index < count){
        int next = index;
        s_w95_sheet_matches it = w95_sheet_matches(sheet, rows ? index : fixed, rows ? fixed : index, kinds);
        const s_w95_sheet_rule *rule;

        while((rule = w95_sheet_match_next(&it)) != NULL){
            int lo = rows ? rule->range.row0 : rule->range.col0;
            int hi = rows ? rule->range.row1 : rule->range.col1;

            if(lo == -1){
                return -1;
            }

            next = direction > 0 ? w95_max(next, hi + 1) : w95_min(next, lo - 1);
        }

        if(next == index){
            return index;
        }

        index = next;
    }

    return -1;
}

/*========================================================================*/

int w95_sheet_next_axis(const s_w95_sheet *sheet, bool rows, int index, int direction){
    if(!sheet || (direction != -1 && direction != 1)){
        return -1;
    }

    return w95_sheet_seek(sheet, rows, -1, index, direction, rows ? W95_SHEET_RULE_HIDDEN_ROWS : W95_SHEET_RULE_HIDDEN_COLUMNS);
}

/*========================================================================*/

static size_t w95_sheet_find_heading(const s_w95_sheet *sheet, bool rows, int index){
    for(size_t i = 0; i < sheet->heading_count; ++i){
        if(sheet->headings[i].rows == rows && sheet->headings[i].index == index){
            return i;
        }
    }

    return sheet->heading_count;
}

/*========================================================================*/

s_w95_sheet_axis w95_sheet_axis(const s_w95_sheet *sheet, bool rows, int index){
    if(sheet){
        size_t i = w95_sheet_find_heading(sheet, rows, index);

        if(i < sheet->heading_count){
            return sheet->headings[i].axis;
        }
    }

    return (s_w95_sheet_axis){0};
}

/*========================================================================*/

bool w95_sheet_set_axis(s_w95_sheet *sheet, bool rows, int index, s_w95_sheet_axis axis){
    if(!sheet || index < 0 || index >= (rows ? sheet->rows : sheet->columns) || axis.size < 0){
        return false;
    }

    size_t i = w95_sheet_find_heading(sheet, rows, index);

    if(!axis.size && !axis.label){
        if(i < sheet->heading_count){
            w95_sheet_free(sheet, sheet->headings[i].axis.label);
            sheet->headings[i] = sheet->headings[--sheet->heading_count];
        }

        return true;
    }

    if(axis.label){
        axis.label = w95_sheet_dup(sheet, axis.label);

        if(!axis.label){
            return false;
        }
    }

    if(i == sheet->heading_count){
        s_w95_sheet_heading *next = w95_sheet_reserve(sheet, sheet->headings, &sheet->heading_cap, i + 1u, sizeof(*next));

        if(!next){
            w95_sheet_free(sheet, axis.label);
            return false;
        }

        sheet->headings = next;
        ++sheet->heading_count;
    }else{
        w95_sheet_free(sheet, sheet->headings[i].axis.label);
    }

    sheet->headings[i] = (s_w95_sheet_heading){index, rows, axis};

    return true;
}

/*========================================================================*/

//<----- move an inclusive interval through an insertion or deletion; wildcards span future dimensions.
static bool w95_sheet_shift_interval(int *lo, int *hi, int first, int count, bool insert){
    if(*lo < 0 || *hi < first){
        return true;
    }

    if(insert){
        if(*lo >= first){
            *lo += count;
        }

        *hi += count;
    }else if(*lo >= first + count){
        *lo -= count;
        *hi -= count;
    }else if(*lo >= first && *hi < first + count){
        return false;
    }else{
        *lo = w95_min(*lo, first);
        *hi = *hi < first + count ? first - 1 : *hi - count;
    }

    return true;
}

/*========================================================================*/

static bool w95_sheet_splice(s_w95_sheet *sheet, bool rows, int first, int count, bool insert){
    if(!sheet || first < 0 || count < 0){
        return false;
    }

    int *dimension = rows ? &sheet->rows : &sheet->columns;

    if(first > *dimension || count > (insert ? INT_MAX - *dimension : *dimension - first)){
        return false;
    }
    if(!count){
        return true;
    }

    size_t keep = 0;

    for(size_t i = 0; i < sheet->entry_count; ++i){
        s_w95_sheet_entry e = sheet->entries[i];
        int *index = rows ? &e.row : &e.column;
        int hi = *index;

        if(w95_sheet_shift_interval(index, &hi, first, count, insert)){
            sheet->entries[keep++] = e;
        }else{
            w95_sheet_free(sheet, e.value.text);
        }
    }

    sheet->entry_count = keep;
    keep = 0;

    for(size_t i = 0; i < sheet->rule_count; ++i){
        s_w95_sheet_rule rule = sheet->rules[i];
        s_w95_sheet_range *r = &rule.range;

        if(w95_sheet_shift_interval(rows ? &r->row0 : &r->col0, rows ? &r->row1 : &r->col1, first, count, insert)){
            sheet->rules[keep++] = rule;
        }
    }

    sheet->rule_count = keep;
    w95_sheet_reindex_rules(sheet);
    keep = 0;

    for(size_t i = 0; i < sheet->heading_count; ++i){
        s_w95_sheet_heading heading = sheet->headings[i];
        int hi = heading.index;

        if(rows != heading.rows || w95_sheet_shift_interval(&heading.index, &hi, first, count, insert)){
            sheet->headings[keep++] = heading;
        }else{
            w95_sheet_free(sheet, heading.axis.label);
        }
    }

    sheet->heading_count = keep;
    *dimension += insert ? count : -count;
    ++sheet->revision;

    return true;
}

/*========================================================================*/

bool w95_sheet_insert(s_w95_sheet *sheet, bool rows, int first, int count){
    return w95_sheet_splice(sheet, rows, first, count, true);
}

/*========================================================================*/

bool w95_sheet_remove(s_w95_sheet *sheet, bool rows, int first, int count){
    return w95_sheet_splice(sheet, rows, first, count, false);
}

/*========================================================================*/

bool w95_sheet_resize(s_w95_sheet *sheet, int rows, int columns){
    if(!sheet || rows < 0 || columns < 0){
        return false;
    }

    if(rows < sheet->rows){
        w95_sheet_remove(sheet, true, rows, sheet->rows - rows);
    }

    if(columns < sheet->columns){
        w95_sheet_remove(sheet, false, columns, sheet->columns - columns);
    }

    sheet->rows = rows;
    sheet->columns = columns;
    ++sheet->revision;

    return true;
}

/*========================================================================*/

const char *w95_sheet_format(s_w95_sheet_value value, s_w95_sheet_style style, char *buffer, size_t capacity){
    if(value.type == W95_SHEET_TEXT){
        return value.text ? value.text : "";
    }
    if(value.type == W95_SHEET_BOOLEAN){
        return value.boolean ? "TRUE" : "FALSE";
    }
    if((value.type != W95_SHEET_NUMBER && value.type != W95_SHEET_INTEGER) || !buffer || !capacity){
        return "";
    }

    int precision = w95_clamp(style.precision, 0, 15);
    const char *zeros = "000000000000000";
    const char *point = precision ? "." : "";

    if(value.type == W95_SHEET_INTEGER){
        bool fixed = style.format >= W95_SHEET_DECIMAL && style.format <= W95_SHEET_CURRENCY;
        bool percent = style.format == W95_SHEET_PERCENT;

        snprintf(buffer, capacity, "%s%lld%s%s%.*s%s", style.format == W95_SHEET_CURRENCY ? "$" : "", (long long)value.integer, percent && value.integer ? "00" : "", fixed ? point : "", fixed ? precision : 0, zeros, percent ? "%" : "");
        return buffer;
    }

    switch(style.format){
        case W95_SHEET_DECIMAL:
            snprintf(buffer, capacity, "%.*f", precision, value.number);
            break;
        case W95_SHEET_PERCENT:
            if(fabs(value.number) >= DBL_MAX / 100.0){
                //<----- such a double already represents an integer; append two digits without multiplying.
                snprintf(buffer, capacity, "%.0f00%s%.*s%%", value.number, point, precision, zeros);
            }else{
                snprintf(buffer, capacity, "%.*f%%", precision, value.number * 100.0);
            }
            break;
        case W95_SHEET_CURRENCY:
            snprintf(buffer, capacity, "$%.*f", precision, value.number);
            break;
        default:
            snprintf(buffer, capacity, "%.17g", value.number);
            break;
    }

    return buffer;
}

/*========================================================================*/

bool w95_sheet_parse(const char *text, e_w95_sheet_type type, s_w95_sheet_value *value){
    if(!text || !value || (unsigned)type > W95_SHEET_BOOLEAN){
        return false;
    }
    if(!*text){
        *value = (s_w95_sheet_value){0};
        return true;
    }

    if(type == W95_SHEET_EMPTY || type == W95_SHEET_BOOLEAN){
        bool yes = !strcmp(text, "TRUE") || !strcmp(text, "true");
        bool no = !strcmp(text, "FALSE") || !strcmp(text, "false");

        if(yes || no){
            *value = (s_w95_sheet_value){.type = W95_SHEET_BOOLEAN, .boolean = yes};
            return true;
        }
    }

    if(type == W95_SHEET_INTEGER || type == W95_SHEET_EMPTY){
        char *end;
        errno = 0;
        long long n = strtoll(text, &end, 10);

        if(!errno && end != text && !*end && n >= INT64_MIN && n <= INT64_MAX){
            *value = (s_w95_sheet_value){.type = W95_SHEET_INTEGER, .integer = (int64_t)n};
            return true;
        }
    }

    if(type == W95_SHEET_NUMBER || type == W95_SHEET_EMPTY){
        char *end;
        errno = 0;
        double n = strtod(text, &end);

        //<----- some libraries report range error even for a representable nonzero subnormal.
        bool representable = !errno || (errno == ERANGE && n != 0.0 && fabs(n) <= DBL_MIN);

        if(representable && end != text && !*end && isfinite(n)){
            *value = (s_w95_sheet_value){.type = W95_SHEET_NUMBER, .number = n};
            return true;
        }
    }

    if(type == W95_SHEET_EMPTY || type == W95_SHEET_TEXT){
        *value = (s_w95_sheet_value){.type = W95_SHEET_TEXT, .text = text};
        return true;
    }

    return false;
}

/*========================================================================*/

//<----- move the decimal point before accumulating integer digits, so every int64_t remains exact.
static bool w95_sheet_fixed_integer(const char *digits, const char *point, const char *end, bool negative, bool percent, int64_t *value){
    const char *whole = percent ? (point - digits >= 2 ? point - 2 : digits) : point;
    uint64_t limit = (uint64_t)INT64_MAX + (negative ? 1u : 0u);
    uint64_t n = 0u;

    for(const char *p = digits; p < end; ++p){
        if(*p == '.'){
            continue;
        }

        unsigned digit = (unsigned)(*p - '0');

        if(p >= whole){
            if(digit){
                return false;
            }
        }else if(n > (limit - digit) / 10u){
            return false;
        }else{
            n = n * 10u + digit;
        }
    }

    *value = n > (uint64_t)INT64_MAX ? INT64_MIN : negative ? -(int64_t)n : (int64_t)n;

    return true;
}

/*========================================================================*/

bool w95_sheet_parse_cell(const char *text, e_w95_sheet_type type, s_w95_sheet_style style, s_w95_sheet_value *value){
    if(!text || !value || (unsigned)type > W95_SHEET_BOOLEAN){
        return false;
    }

    if(!*text || type == W95_SHEET_TEXT || type == W95_SHEET_BOOLEAN){
        return w95_sheet_parse(text, type, value);
    }

    size_t length = strlen(text);
    bool percent = style.format == W95_SHEET_PERCENT && text[length - 1u] == '%';
    bool currency = style.format == W95_SHEET_CURRENCY && *text == '$';

    if(!percent && !currency){
        return w95_sheet_parse(text, type, value);
    }

    const char *start = text + (currency ? 1 : 0);
    const char *end = text + length - (percent ? 1 : 0);
    const char *digits = start + (*start == '+' || *start == '-' ? 1 : 0);
    const char *point = end;
    bool any = false;

    for(const char *p = digits; p < end; ++p){
        if(*p == '.' && point == end){
            point = p;
        }else if(*p >= '0' && *p <= '9'){
            any = true;
        }else{
            return false;
        }
    }

    if(!any){
        return false;
    }

    int64_t integer;

    if(type != W95_SHEET_NUMBER && w95_sheet_fixed_integer(digits, point, end, *start == '-', percent, &integer)){
        *value = (s_w95_sheet_value){.type = W95_SHEET_INTEGER, .integer = integer};
        return true;
    }
    if(type == W95_SHEET_INTEGER){
        return false;
    }

    //<----- append a decimal exponent before converting, so a large percentage cannot overflow before scaling.
    char local[128];
    char *scaled = local;

    if(percent){
        size_t bytes = (size_t)(end - start);

        if(bytes > SIZE_MAX - 4u){
            return false;
        }

        if(bytes + 4u > sizeof(local)){
            scaled = malloc(bytes + 4u);

            if(!scaled){
                return false;
            }
        }

        memcpy(scaled, start, bytes);
        memcpy(scaled + bytes, "e-2", 4u);
        start = scaled;
    }

    bool ok = w95_sheet_parse(start, W95_SHEET_NUMBER, value);

    if(scaled != local){
        free(scaled);
    }

    return ok;
}

/*========================================================================*/

typedef struct{
    int source;
    s_w95_sheet_value key;
} s_w95_sheet_sort_key;

/*========================================================================*/

static int w95_sheet_compare_number(int64_t integer, double number){
    if(number >= 0x1p63){
        return -1;
    }
    if(number < -0x1p63){
        return 1;
    }

    int64_t whole = (int64_t)number;

    if(integer != whole){
        return (integer > whole) - (integer < whole);
    }

    return ((double)whole > number) - ((double)whole < number);
}

/*========================================================================*/

static int w95_sheet_compare_key(const void *left, const void *right, bool descending){
    const s_w95_sheet_sort_key *a = left;
    const s_w95_sheet_sort_key *b = right;
    s_w95_sheet_value x = a->key, y = b->key;
    int order = 0;

    if((x.type == W95_SHEET_EMPTY) != (y.type == W95_SHEET_EMPTY)){
        return x.type == W95_SHEET_EMPTY ? 1 : -1;
    }

    bool xn = x.type == W95_SHEET_INTEGER || x.type == W95_SHEET_NUMBER;
    bool yn = y.type == W95_SHEET_INTEGER || y.type == W95_SHEET_NUMBER;

    if(x.type == W95_SHEET_INTEGER && y.type == W95_SHEET_INTEGER){
        order = (x.integer > y.integer) - (x.integer < y.integer);
    }else if(xn && yn){
        if(x.type == W95_SHEET_INTEGER){
            order = w95_sheet_compare_number(x.integer, y.number);
        }else if(y.type == W95_SHEET_INTEGER){
            order = -w95_sheet_compare_number(y.integer, x.number);
        }else{
            order = (x.number > y.number) - (x.number < y.number);
        }
    }else if(x.type != y.type){
        order = (x.type > y.type) - (x.type < y.type);
    }else if(x.type == W95_SHEET_TEXT){
        int cmp = strcmp(x.text, y.text);
        order = (cmp > 0) - (cmp < 0);
    }else if(x.type == W95_SHEET_BOOLEAN){
        order = (int)x.boolean - (int)y.boolean;
    }

    if(order){
        return descending ? -order : order;
    }

    return (a->source > b->source) - (a->source < b->source);
}

/*========================================================================*/

static int w95_sheet_sort_ascending(const void *a, const void *b){
    return w95_sheet_compare_key(a, b, false);
}

/*========================================================================*/

static int w95_sheet_sort_descending(const void *a, const void *b){
    return w95_sheet_compare_key(a, b, true);
}

/*========================================================================*/

static int w95_sheet_entry_order(const void *left, const void *right){
    const s_w95_sheet_entry *a = left;
    const s_w95_sheet_entry *b = right;

    if(a->row != b->row){
        return (a->row > b->row) - (a->row < b->row);
    }

    return (a->column > b->column) - (a->column < b->column);
}

/*========================================================================*/

//<----- move each covered source row with its record, coalescing adjacent destination rows.
static bool w95_sheet_sort_rule(s_w95_sheet *stage, s_w95_sheet_rule rule, const s_w95_sheet_sort_key *order, int first, int end){
    int lo = rule.range.row0;
    int hi = rule.range.row1;

    if(lo < 0 || hi < first || lo >= end || (lo <= first && hi >= end - 1)){
        return w95_sheet_append_rule(stage, rule);
    }

    int run = lo < first ? lo : -1;

    for(int row = first; row < end; ++row){
        int source = order[row - first].source;

        if(source >= lo && source <= hi){
            if(run < 0){
                run = row;
            }
        }else if(run >= 0){
            rule.range.row0 = run;
            rule.range.row1 = row - 1;

            if(!w95_sheet_append_rule(stage, rule)){
                return false;
            }

            run = -1;
        }
    }

    if(run < 0 && hi >= end){
        run = end;
    }

    if(run >= 0){
        rule.range.row0 = run;
        rule.range.row1 = w95_max(hi, end - 1);

        return w95_sheet_append_rule(stage, rule);
    }

    return true;
}

/*========================================================================*/

bool w95_sheet_sort(s_w95_sheet *sheet, int column, int first_row, int row_count, bool descending){
    if(!sheet || (unsigned)column >= (unsigned)sheet->columns || first_row < 0 || row_count < 0 || first_row > sheet->rows - row_count){
        return false;
    }
    if(row_count < 2){
        return true;
    }

    size_t count = (size_t)row_count;

    if(count > SIZE_MAX / sizeof(s_w95_sheet_sort_key)){
        return false;
    }

    s_w95_sheet_sort_key *order = sheet->allocator.alloc(sheet->allocator.user, count * sizeof(*order));
    int *destination = sheet->allocator.alloc(sheet->allocator.user, count * sizeof(*destination));
    s_w95_sheet stage = {.allocator = sheet->allocator};
    int end = first_row + row_count;
    bool ok = order && destination;

    if(ok){
        for(int i = 0; i < row_count; ++i){
            order[i] = (s_w95_sheet_sort_key){first_row + i, w95_sheet_get(sheet, first_row + i, column)};
        }

        qsort(order, count, sizeof(*order), descending ? w95_sheet_sort_descending : w95_sheet_sort_ascending);

        for(int i = 0; i < row_count; ++i){
            destination[order[i].source - first_row] = first_row + i;
        }

        for(size_t i = 0; i < sheet->rule_count && ok; ++i){
            ok = w95_sheet_sort_rule(&stage, sheet->rules[i], order, first_row, end);
        }
    }

    if(ok){
        size_t first = w95_sheet_find(sheet, first_row, 0);
        size_t last = w95_sheet_find(sheet, end, 0);

        for(size_t i = first; i < last; ++i){
            sheet->entries[i].row = destination[sheet->entries[i].row - first_row];
        }

        if(last > first){
            qsort(sheet->entries + first, last - first, sizeof(*sheet->entries), w95_sheet_entry_order);
        }

        for(size_t i = 0; i < sheet->heading_count; ++i){
            s_w95_sheet_heading *h = &sheet->headings[i];

            if(h->rows && h->index >= first_row && h->index < end){
                h->index = destination[h->index - first_row];
            }
        }

        w95_sheet_free(sheet, sheet->rules);
        w95_sheet_free(sheet, sheet->rule_index.groups);
        ++sheet->revision;
        sheet->rules = stage.rules;
        sheet->rule_count = stage.rule_count;
        sheet->rule_cap = stage.rule_cap;
        sheet->rule_index = stage.rule_index;
    }else{
        w95_sheet_free(sheet, stage.rules);
        w95_sheet_free(sheet, stage.rule_index.groups);
    }

    w95_sheet_free(sheet, destination);
    w95_sheet_free(sheet, order);

    return ok;
}

/*========================================================================*/

//<----- history stores inverse operations, so an entire paste, cut or erase is one step.
#define W95_SHEET_HISTORY_LIMIT 32
#define W95_SHEET_CLIP_LIMIT (64u * 1024u * 1024u)

typedef struct{
    s_w95_sheet_entry *entries;
    size_t count;
    size_t capacity;
} s_w95_sheet_batch;

typedef struct{
    s_w95_sheet_batch history[W95_SHEET_HISTORY_LIMIT];
    int cursor;
    int count;
    uint64_t revision;
    bool callback;
    char *buffer;
    size_t capacity;
    s_w95_id editor;
    int row;
    int column;
} s_w95_sheet_control;

/*========================================================================*/

static void w95_sheet_notify(const s_w95_sheet_config *config, s_w95_sheet *sheet, e_w95_sheet_event event, int row, int column){
    if(config && config->event){
        s_w95_sheet_control *control = sheet->control;
        bool nested = control && control->callback;

        if(control){
            control->callback = true;
        }

        config->event(sheet, event, row, column, config->user);

        if(control){
            control->callback = nested;
        }
    }
}

/*========================================================================*/

static void w95_sheet_discard(s_w95_sheet *sheet, s_w95_sheet_batch *batch){
    for(size_t i = 0; i < batch->count; ++i){
        w95_sheet_free(sheet, batch->entries[i].value.text);
    }

    w95_sheet_free(sheet, batch->entries);
    *batch = (s_w95_sheet_batch){0};
}

/*========================================================================*/

static void w95_sheet_control_free(s_w95_sheet *sheet){
    s_w95_sheet_control *control = sheet->control;

    if(control){
        for(int i = 0; i < control->count; ++i){
            w95_sheet_discard(sheet, &control->history[i]);
        }

        w95_sheet_free(sheet, control->buffer);
        w95_sheet_free(sheet, control);
        sheet->control = NULL;
    }
}

/*========================================================================*/

static s_w95_sheet_control *w95_sheet_control(s_w95_sheet *sheet){
    s_w95_sheet_control *control = sheet->control;

    if(!control){
        control = sheet->allocator.alloc(sheet->allocator.user, sizeof(*control));

        if(!control){
            return NULL;
        }

        *control = (s_w95_sheet_control){.revision = sheet->revision};
        sheet->control = control;
    }

    if(control->revision != sheet->revision){
        for(int i = 0; i < control->count; ++i){
            w95_sheet_discard(sheet, &control->history[i]);
        }

        control->count = control->cursor = 0;
        control->revision = sheet->revision;
        control->editor = 0;
    }

    return control;
}

/*========================================================================*/

static bool w95_sheet_batch_add(s_w95_sheet *sheet, s_w95_sheet_batch *batch, int row, int column, s_w95_sheet_value value){
    s_w95_sheet_entry *entries = w95_sheet_reserve(sheet, batch->entries, &batch->capacity, batch->count + 1u, sizeof(*entries));

    if(!entries){
        return false;
    }

    batch->entries = entries;
    entries[batch->count++] = (s_w95_sheet_entry){row, column, value};

    return true;
}

/*========================================================================*/

static bool w95_sheet_modify(s_w95_sheet *sheet, const s_w95_sheet_config *config, const s_w95_sheet_batch *batch, int direction){
    s_w95_sheet_control *control = w95_sheet_control(sheet);
    s_w95_sheet_batch inverse = {0};

    if(!control || !batch->count){
        return false;
    }

    for(size_t i = 0; i < batch->count; ++i){
        s_w95_sheet_entry e = batch->entries[i];
        bool accepted = w95_sheet_access(sheet, e.row, e.column) == W95_SHEET_EDITABLE;

        if(accepted && config && config->validate){
            uint64_t revision = sheet->revision;
            control->callback = true;
            accepted = config->validate(sheet, e.row, e.column, e.value, config->user);
            control->callback = false;
            accepted = accepted && sheet->revision == revision;
        }

        if(!accepted){
            w95_sheet_notify(config, sheet, W95_SHEET_VALIDATION_FAILED, e.row, e.column);
            w95_sheet_discard(sheet, &inverse);
            return false;
        }

        s_w95_sheet_value copy;

        if(!w95_sheet_copy_value(sheet, w95_sheet_get(sheet, e.row, e.column), &copy)){
            w95_sheet_discard(sheet, &inverse);
            return false;
        }

        if(!w95_sheet_batch_add(sheet, &inverse, e.row, e.column, copy)){
            w95_sheet_free(sheet, copy.text);
            w95_sheet_discard(sheet, &inverse);
            return false;
        }
    }

    if(!w95_sheet_apply(sheet, batch->entries, batch->count)){
        w95_sheet_discard(sheet, &inverse);
        return false;
    }

    control->revision = sheet->revision;

    if(direction){
        int index = direction < 0 ? --control->cursor : control->cursor++;
        w95_sheet_discard(sheet, &control->history[index]);
        control->history[index] = inverse;
    }else{
        while(control->count > control->cursor){
            w95_sheet_discard(sheet, &control->history[--control->count]);
        }

        if(control->count == W95_SHEET_HISTORY_LIMIT){
            w95_sheet_discard(sheet, &control->history[0]);
            --control->count;
            memmove(control->history, control->history + 1, (size_t)control->count * sizeof(inverse));
        }

        control->history[control->count++] = inverse;
        control->cursor = control->count;
    }

    for(size_t i = 0; i < inverse.count; ++i){
        w95_sheet_notify(config, sheet, W95_SHEET_VALUE_CHANGED, inverse.entries[i].row, inverse.entries[i].column);
    }

    return true;
}

/*========================================================================*/

bool w95_sheet_change(s_w95_sheet *sheet, int row, int column, s_w95_sheet_value value, const s_w95_sheet_config *config){
    if(!w95_sheet_valid(sheet, row, column)){
        return false;
    }

    s_w95_sheet_control *control = sheet->control;

    if(control && control->callback){
        return false;
    }

    s_w95_sheet_entry entry = {row, column, value};
    s_w95_sheet_batch change = {&entry, 1u, 1u};

    return w95_sheet_modify(sheet, config, &change, 0);
}

/*========================================================================*/

typedef struct{
    char *data;
    size_t size;
    size_t capacity;
} s_w95_sheet_clip;

/*========================================================================*/

static bool w95_sheet_clip_append(s_w95_sheet *sheet, s_w95_sheet_clip *clip, const char *text, size_t count){
    if(count > W95_SHEET_CLIP_LIMIT - clip->size){
        return false;
    }

    char *next = w95_sheet_reserve(sheet, clip->data, &clip->capacity, clip->size + count + 1u, 1);

    if(!next){
        return false;
    }

    clip->data = next;
    memcpy(next + clip->size, text, count);
    clip->size += count;
    next[clip->size] = 0;

    return true;
}

/*========================================================================*/

static bool w95_sheet_clip_field(s_w95_sheet *sheet, s_w95_sheet_clip *clip, const char *field){
    if(!strpbrk(field, "\t\r\n\"")){
        return w95_sheet_clip_append(sheet, clip, field, strlen(field));
    }
    if(!w95_sheet_clip_append(sheet, clip, "\"", 1u)){
        return false;
    }

    const char *quote;

    while((quote = strchr(field, '"')) != NULL){
        if(!w95_sheet_clip_append(sheet, clip, field, (size_t)(quote - field) + 1u) || !w95_sheet_clip_append(sheet, clip, "\"", 1u)){
            return false;
        }

        field = quote + 1;
    }

    return w95_sheet_clip_append(sheet, clip, field, strlen(field)) && w95_sheet_clip_append(sheet, clip, "\"", 1u);
}

/*========================================================================*/

static bool w95_sheet_copy_selection(s_w95 *ctx, s_w95_sheet *sheet, const s_w95_sheet_view *view){
    if(!ctx->platform.set_clipboard || !view->range_count){
        return false;
    }

    s_w95_sheet_range box = view->ranges[0];

    for(int i = 1; i < view->range_count; ++i){
        s_w95_sheet_range range = view->ranges[i];
        box.row0 = w95_min(box.row0, range.row0);
        box.col0 = w95_min(box.col0, range.col0);
        box.row1 = w95_max(box.row1, range.row1);
        box.col1 = w95_max(box.col1, range.col1);
    }

    box.row1 = w95_min(sheet->rows - 1, box.row1);
    box.col1 = w95_min(sheet->columns - 1, box.col1);
    bool hidden_axes = (sheet->rule_index.all.kinds & (W95_SHEET_RULE_HIDDEN_ROWS | W95_SHEET_RULE_HIDDEN_COLUMNS)) != 0u;

    if(!hidden_axes && box.row0 >= 0 && box.col0 >= 0 && box.row0 <= box.row1 && box.col0 <= box.col1){
        uint64_t rows = (uint64_t)(box.row1 - box.row0) + 1u;
        uint64_t cols = (uint64_t)(box.col1 - box.col0) + 1u;

        if(rows * (cols - 1u) + 2u * (rows - 1u) > W95_SHEET_CLIP_LIMIT){
            return false;
        }
    }

    int first_row = w95_sheet_next_axis(sheet, true, w95_max(0, box.row0), 1);
    int first_col = w95_sheet_next_axis(sheet, false, w95_max(0, box.col0), 1);
    s_w95_sheet_clip clip = {0};
    bool ok = first_row >= 0 && first_col >= 0 && first_row <= box.row1 && first_col <= box.col1;

    for(int r = first_row; ok && r >= 0 && r <= box.row1; r = w95_sheet_next_axis(sheet, true, r + 1, 1)){
        if(r != first_row){
            ok = w95_sheet_clip_append(sheet, &clip, "\r\n", 2u);
        }

        for(int c = first_col; ok && c >= 0 && c <= box.col1; c = w95_sheet_next_axis(sheet, false, c + 1, 1)){
            if(c != first_col && !w95_sheet_clip_append(sheet, &clip, "\t", 1u)){
                ok = false;
                break;
            }

            if(w95_sheet_selected(view, r, c) && w95_sheet_access(sheet, r, c) <= W95_SHEET_READ_ONLY){
                char buffer[96];
                const char *field = w95_sheet_format(w95_sheet_get(sheet, r, c), (s_w95_sheet_style){0}, buffer, sizeof(buffer));
                ok = w95_sheet_clip_field(sheet, &clip, field);
            }
        }
    }

    if(ok){
        ctx->platform.set_clipboard(ctx->platform.user, clip.data ? clip.data : "");
    }

    w95_sheet_free(sheet, clip.data);

    return ok;
}

/*========================================================================*/

static bool w95_sheet_read_input(s_w95_sheet *sheet, int row, int column, const s_w95_sheet_config *config, const char *text, s_w95_sheet_value *value){
    s_w95_sheet_style style = w95_sheet_style(sheet, row, column);

    if(config && config->style){
        config->style(sheet, row, column, &style, config->user);
    }

    return w95_sheet_parse_cell(text, w95_sheet_get(sheet, row, column).type, style, value);
}

/*========================================================================*/

//<----- decode fields in place, keeping trailing empty fields but ignoring the final record terminator.
static bool w95_sheet_paste(s_w95 *ctx, s_w95_sheet *sheet, const s_w95_sheet_view *view, const s_w95_sheet_config *config){
    const char *source = ctx->platform.get_clipboard ? ctx->platform.get_clipboard(ctx->platform.user) : NULL;

    if(!source || strlen(source) > W95_SHEET_CLIP_LIMIT || !w95_sheet_valid(sheet, view->row, view->column)){
        return false;
    }

    char *data = w95_sheet_dup(sheet, source);

    if(!data){
        return false;
    }

    char *src = data, *dst = data;
    int row = w95_sheet_next_axis(sheet, true, view->row, 1);
    int origin = w95_sheet_next_axis(sheet, false, view->column, 1);
    int column = origin;
    s_w95_sheet_batch edits = {0};
    bool ok = true;

    while(ok && row >= 0){
        char *field = dst;

        if(*src == '"'){
            ++src;

            for(;;){
                if(!*src){
                    ok = false;
                    break;
                }

                if(*src == '"'){
                    ++src;

                    if(*src != '"'){
                        break;
                    }
                }

                *dst++ = *src++;
            }
        }else{
            while(*src && *src != '\t' && *src != '\r' && *src != '\n'){
                *dst++ = *src++;
            }
        }

        char sep = *src;

        if(!ok || (sep && sep != '\t' && sep != '\r' && sep != '\n')){
            ok = false;
            break;
        }

        if(sep){
            ++src;

            if(sep == '\r' && *src == '\n'){
                ++src;
            }
        }

        *dst++ = 0;

        if(column >= 0 && w95_sheet_access(sheet, row, column) == W95_SHEET_EDITABLE){
            s_w95_sheet_value proposed;

            if(!w95_sheet_read_input(sheet, row, column, config, field, &proposed)){
                w95_sheet_notify(config, sheet, W95_SHEET_VALIDATION_FAILED, row, column);
                ok = false;
                break;
            }

            ok = w95_sheet_batch_add(sheet, &edits, row, column, proposed);
        }

        if(!sep || (sep != '\t' && !*src)){
            break;
        }

        if(sep == '\t'){
            column = column < 0 ? -1 : w95_sheet_next_axis(sheet, false, column + 1, 1);
        }else{
            row = w95_sheet_next_axis(sheet, true, row + 1, 1);
            column = origin;
        }
    }

    ok = ok && w95_sheet_modify(sheet, config, &edits, 0);
    w95_sheet_free(sheet, edits.entries);
    w95_sheet_free(sheet, data);

    return ok;
}

/*========================================================================*/

bool w95_sheet_command(s_w95 *ctx, s_w95_sheet *sheet, s_w95_sheet_view *view, const s_w95_sheet_config *config, e_w95_sheet_command command){
    if(!ctx || !sheet || !view || ctx->disabled || view->editing || view->range_count < 1 || view->range_count > W95_SHEET_MAX_RANGES){
        return false;
    }

    s_w95_sheet_control *control = sheet->control;

    if(control && control->callback){
        return false;
    }

    if(command == W95_SHEET_COPY || command == W95_SHEET_CUT){
        bool copied = w95_sheet_copy_selection(ctx, sheet, view);

        if(!copied || command == W95_SHEET_COPY){
            return copied;
        }
    }

    if(command == W95_SHEET_PASTE){
        return w95_sheet_paste(ctx, sheet, view, config);
    }

    if(command == W95_SHEET_CUT || command == W95_SHEET_ERASE){
        s_w95_sheet_batch edits = {0};
        bool ok = true;

        for(size_t i = 0; ok && i < sheet->entry_count; ++i){
            int row = sheet->entries[i].row;
            int column = sheet->entries[i].column;

            if(w95_sheet_selected(view, row, column) && w95_sheet_access(sheet, row, column) == W95_SHEET_EDITABLE){
                ok = w95_sheet_batch_add(sheet, &edits, row, column, (s_w95_sheet_value){0});
            }
        }

        ok = ok && w95_sheet_modify(sheet, config, &edits, 0);
        w95_sheet_free(sheet, edits.entries);

        return ok;
    }

    control = w95_sheet_control(sheet);

    if(command == W95_SHEET_UNDO && control && control->cursor){
        return w95_sheet_modify(sheet, config, &control->history[control->cursor - 1], -1);
    }
    if(command == W95_SHEET_REDO && control && control->cursor < control->count){
        return w95_sheet_modify(sheet, config, &control->history[control->cursor], 1);
    }

    return false;
}

/*========================================================================*/

static bool w95_sheet_finish_edit(s_w95 *ctx, s_w95_sheet *sheet, s_w95_sheet_view *view, const s_w95_sheet_config *config, s_w95_id id, bool commit){
    s_w95_sheet_control *control = sheet->control;
    s_w95_id editor = w95_hash(id, "inline");

    if(!view->editing){
        return true;
    }

    if(!control || control->editor != editor){
        view->editing = false;

        if(ctx->focus == editor){
            ctx->focus = ctx->tab_input_owner = id;
            ctx->focus_owner = ctx->owner;
        }

        w95_sheet_notify(config, sheet, W95_SHEET_EDIT_CANCELLED, view->row, view->column);
        return true;
    }

    int row = control->row;
    int column = control->column;
    bool allowed = !ctx->disabled && control->revision == sheet->revision && w95_sheet_access(sheet, row, column) == W95_SHEET_EDITABLE;

    if(commit && allowed){
        s_w95_sheet_value value;

        if(!w95_sheet_read_input(sheet, row, column, config, control->buffer, &value)){
            w95_sheet_notify(config, sheet, W95_SHEET_VALIDATION_FAILED, row, column);
            return false;
        }

        if(!w95_sheet_change(sheet, row, column, value, config)){
            return false;
        }
    }

    if(ctx->focus == control->editor){
        ctx->focus = id;
        ctx->focus_owner = ctx->owner;
        ctx->tab_input_owner = id;
    }

    control->editor = 0;
    view->editing = false;
    w95_sheet_notify(config, sheet, commit && allowed ? W95_SHEET_EDIT_COMMITTED : W95_SHEET_EDIT_CANCELLED, row, column);

    return true;
}

/*========================================================================*/

static bool w95_sheet_edit_room(s_w95_sheet *sheet, s_w95_sheet_control *control, size_t needed){
    char *next = w95_sheet_reserve(sheet, control->buffer, &control->capacity, needed, 1u);

    if(next){
        control->buffer = next;
    }

    return next != NULL;
}

/*========================================================================*/

static void w95_sheet_begin_edit(s_w95 *ctx, s_w95_sheet *sheet, s_w95_sheet_view *view, const s_w95_sheet_config *config, s_w95_id id, bool replace){
    if(w95_sheet_access(sheet, view->row, view->column) != W95_SHEET_EDITABLE){
        return;
    }

    s_w95_sheet_control *control = w95_sheet_control(sheet);
    s_w95_id editor = w95_hash(id, "inline");
    s_w95_edit_view *cursor = w95_state(ctx, editor, sizeof(*cursor));
    char temporary[96];
    const char *initial = replace ? "" : w95_sheet_format(w95_sheet_get(sheet, view->row, view->column), (s_w95_sheet_style){0}, temporary, sizeof(temporary));
    size_t bytes = strlen(initial);

    if(!control || !cursor || bytes > SIZE_MAX - 512u || !w95_sheet_edit_room(sheet, control, bytes + 512u)){
        return;
    }

    memcpy(control->buffer, initial, bytes + 1u);
    control->row = view->row;
    control->column = view->column;
    control->editor = editor;
    *cursor = (s_w95_edit_view){.caret = bytes, .anchor = bytes};
    ctx->focus = ctx->tab_input_owner = editor;
    ctx->focus_owner = ctx->owner;
    view->editing = true;
    w95_sheet_notify(config, sheet, W95_SHEET_EDIT_STARTED, view->row, view->column);
}

/*========================================================================*/

static void w95_sheet_editor(s_w95 *ctx, s_w95_sheet *sheet, s_w95_sheet_view *view, const s_w95_sheet_config *config, s_w95_id id, s_w95_rect rect){
    s_w95_sheet_control *control = sheet->control;

    if(!control || control->editor != w95_hash(id, "inline")){
        view->editing = false;
        return;
    }

    size_t length = strlen(control->buffer);
    size_t extra = sizeof(ctx->input.text);
    bool paste = ctx->input.ctrl && ctx->input.key[W95_KEY_V] && ctx->platform.get_clipboard;

    if(paste){
        const char *clip = ctx->platform.get_clipboard(ctx->platform.user);
        extra = clip ? strlen(clip) : 0u;
    }

    if(extra >= SIZE_MAX - length || !w95_sheet_edit_room(sheet, control, length + extra + 1u)){
        ctx->error = "sheet editor allocation failed";
        return;
    }

    if(w95_begin_container(ctx, "inline cell", rect, 0)){
        bool focused = false;
        w95_next_rect(ctx, (s_w95_rect){0, 0, rect.w, rect.h});
        w95_widget_edit(ctx, control->editor, control->buffer, control->capacity, false, false, &focused);

        if(focused){
            ctx->tab_input_owner = control->editor;
        }

        w95_end_container(ctx);
    }

    (void)config;
}

/*========================================================================*/

//<----- jump over entire blocked intervals, including disabled or hidden cell ranges.
static int w95_sheet_reachable(const s_w95_sheet *sheet, bool rows, int fixed, int index, int direction){
    return w95_sheet_seek(sheet, rows, fixed, index, direction, W95_SHEET_RULE_BLOCKED);
}

/*========================================================================*/

static void w95_sheet_keyboard(s_w95 *ctx, s_w95_sheet *sheet, s_w95_sheet_view *view, const s_w95_sheet_config *config, s_w95_id id, int page_rows){
    bool request = view->edit_requested;
    view->edit_requested = false;
    s_w95_id editor = w95_hash(id, "inline");
    bool keys = (ctx->focus == id || ctx->focus == editor) && w95_wm_keys(ctx) && !ctx->disabled;
    const bool *key = ctx->input.key;
    bool tab = !ctx->input.ctrl && key[W95_KEY_TAB];
    bool enter = key[W95_KEY_ENTER];

    if(view->editing){
        s_w95_sheet_control *control = sheet->control;
        bool valid = control && control->editor == editor && control->revision == sheet->revision && control->row == view->row && control->column == view->column;

        if(!keys || !valid || key[W95_KEY_ESCAPE]){
            if(keys && key[W95_KEY_ESCAPE]){
                ctx->input.key[W95_KEY_ESCAPE] = false;
            }

            w95_sheet_finish_edit(ctx, sheet, view, config, id, false);
            return;
        }

        if(!enter && !tab){
            ctx->tab_input_owner = editor;
            return;
        }

        if(!w95_sheet_finish_edit(ctx, sheet, view, config, id, true)){
            return;
        }
    }

    if(!keys || !sheet->rows || !sheet->columns){
        return;
    }

    ctx->tab_input_owner = id;
    int row = view->row;
    int column = view->column;

    if(!view->range_count){
        row = w95_sheet_next_axis(sheet, true, 0, 1);
        column = row < 0 ? -1 : w95_sheet_reachable(sheet, false, row, 0, 1);

        if(column < 0){
            return;
        }

        w95_sheet_select(view, row, column, false, false);
        w95_sheet_notify(config, sheet, W95_SHEET_SELECTION_CHANGED, row, column);
    }

    if(ctx->input.ctrl && key[W95_KEY_A]){
        view->range_count = 1;
        view->ranges[0] = (s_w95_sheet_range){0, 0, sheet->rows - 1, sheet->columns - 1};
        w95_sheet_notify(config, sheet, W95_SHEET_SELECTION_CHANGED, row, column);
        return;
    }

    if(ctx->input.ctrl){
        static const e_w95_key shortcuts[] = {W95_KEY_C, W95_KEY_X, W95_KEY_V, W95_KEY_Z, W95_KEY_Y};
        static const e_w95_sheet_command commands[] = {W95_SHEET_COPY, W95_SHEET_CUT, W95_SHEET_PASTE, W95_SHEET_UNDO, W95_SHEET_REDO};

        for(size_t i = 0; i < sizeof(shortcuts) / sizeof(shortcuts[0]); ++i){
            if(key[shortcuts[i]]){
                w95_sheet_command(ctx, sheet, view, config, commands[i]);
                return;
            }
        }
    }

    if(key[W95_KEY_DELETE]){
        w95_sheet_command(ctx, sheet, view, config, W95_SHEET_ERASE);
        return;
    }

    bool typed = config && config->type_to_edit && ctx->input.text[0] && !ctx->input.ctrl && !ctx->input.alt && !enter && !tab;

    if(request || key[W95_KEY_F2] || typed){
        w95_sheet_begin_edit(ctx, sheet, view, config, id, typed);
        return;
    }

    int dr = key[W95_KEY_DOWN] - key[W95_KEY_UP];
    int dc = key[W95_KEY_RIGHT] - key[W95_KEY_LEFT];
    int direction = ctx->input.shift ? -1 : 1;
    bool extend = ctx->input.shift && !enter && !tab;

    if(enter){
        dr = direction;
        ctx->input.key[W95_KEY_ENTER] = false;
    }else if(tab){
        dc = direction;
    }else if(key[W95_KEY_PAGE_DOWN] || key[W95_KEY_PAGE_UP]){
        dr = key[W95_KEY_PAGE_DOWN] ? page_rows : -page_rows;
    }

    if(key[W95_KEY_HOME] || key[W95_KEY_END]){
        bool end = key[W95_KEY_END];
        int step = end ? -1 : 1;
        column = end ? sheet->columns - 1 : 0;

        if(ctx->input.ctrl){
            row = column = 0;

            if(end){
                w95_sheet_last(sheet, &row, &column);
            }

            row = w95_sheet_next_axis(sheet, true, row, step);
        }

        if(row >= 0){
            column = w95_sheet_reachable(sheet, false, row, column, step);
        }
    }else if(dr){
        int wanted = w95_clamp(w95_coord((int64_t)row + dr), 0, sheet->rows - 1);
        row = w95_sheet_reachable(sheet, true, column, wanted, dr > 0 ? 1 : -1);
    }else if(dc){
        int wanted = w95_clamp(w95_coord((int64_t)column + dc), 0, sheet->columns - 1);
        column = w95_sheet_reachable(sheet, false, row, wanted, dc > 0 ? 1 : -1);
    }else{
        return;
    }

    if(row >= 0 && column >= 0 && (row != view->row || column != view->column || (!extend && view->range_count != 1))){
        w95_sheet_select(view, row, column, extend, false);
        w95_sheet_notify(config, sheet, W95_SHEET_SELECTION_CHANGED, row, column);
    }
}

/*========================================================================*/

bool w95_sheet_select(s_w95_sheet_view *view, int row, int column, bool extend, bool append){
    if(!view || row < 0 || column < 0 || view->range_count < 0 || view->range_count > W95_SHEET_MAX_RANGES){
        return false;
    }

    if(!extend || !view->range_count){
        if(!append){
            view->range_count = 0;
        }else if(view->range_count == W95_SHEET_MAX_RANGES){
            return false;
        }

        view->anchor_row = row;
        view->anchor_column = column;
        ++view->range_count;
    }

    view->row = row;
    view->column = column;
    view->ranges[view->range_count - 1] = (s_w95_sheet_range){w95_min(row, view->anchor_row), w95_min(column, view->anchor_column), w95_max(row, view->anchor_row), w95_max(column, view->anchor_column)};

    return true;
}

/*========================================================================*/

bool w95_sheet_active(const s_w95_sheet_view *view, int *row, int *column){
    if(!view || !view->range_count){
        return false;
    }

    if(row){
        *row = view->row;
    }

    if(column){
        *column = view->column;
    }

    return true;
}

/*========================================================================*/

const s_w95_sheet_range *w95_sheet_selection(const s_w95_sheet_view *view, int *count){
    if(count){
        *count = view ? view->range_count : 0;
    }

    return view && view->range_count ? view->ranges : NULL;
}

/*========================================================================*/

bool w95_sheet_selected(const s_w95_sheet_view *view, int row, int column){
    if(!view || view->range_count < 1 || view->range_count > W95_SHEET_MAX_RANGES){
        return false;
    }

    for(int i = 0; i < view->range_count; ++i){
        s_w95_sheet_range r = view->ranges[i];

        if(row >= r.row0 && row <= r.row1 && column >= r.col0 && column <= r.col1){
            return true;
        }
    }

    return false;
}

/*========================================================================*/

//<----- scrolling uses logical indices so even an INT_MAX-row sheet fits the scrollbar.
typedef struct{
    const s_w95_sheet *sheet;
    int count;
    int base;
    int minimum;
    int maximum;
    int frozen;
    int first;
    int origin;
    int length;
    int scroll_origin;
    int limit;
    bool rows;
} s_w95_sheet_span;

typedef struct{
    int index;
    int pos;
    int size;
} s_w95_sheet_slot;

/*========================================================================*/

static int w95_sheet_slot_size(const s_w95_sheet_span *span, int index){
    int size = w95_sheet_axis(span->sheet, span->rows, index).size;

    return w95_clamp(size > 0 ? size : span->base, span->minimum, span->maximum);
}

/*========================================================================*/

static int w95_sheet_fit_start(const s_w95_sheet_span *span, int last){
    int first = last;
    int64_t space = span->origin + (int64_t)span->length - span->scroll_origin - w95_sheet_slot_size(span, last);

    while(first > span->frozen && space > 0){
        int prev = w95_sheet_next_axis(span->sheet, span->rows, first - 1, -1);

        if(prev < span->frozen){
            break;
        }

        space -= w95_sheet_slot_size(span, prev);

        if(space < 0){
            break;
        }

        first = prev;
    }

    return first;
}

/*========================================================================*/

static void w95_sheet_span_layout(s_w95_sheet_span *span, int length){
    span->length = w95_max(0, length);
    int end = w95_coord((int64_t)span->origin + span->length);
    int pos = span->origin;
    int index = w95_sheet_next_axis(span->sheet, span->rows, 0, 1);

    while(index >= 0 && index < span->frozen && pos < end){
        pos = w95_coord((int64_t)pos + w95_sheet_slot_size(span, index));
        index = w95_sheet_next_axis(span->sheet, span->rows, index + 1, 1);
    }

    span->scroll_origin = w95_min(pos, end);
    int last = w95_sheet_next_axis(span->sheet, span->rows, span->count - 1, -1);
    span->limit = last >= span->frozen && pos < end ? w95_sheet_fit_start(span, last) : span->frozen;
}

/*========================================================================*/

static int w95_sheet_span_scroll(s_w95_sheet_span *span, int requested){
    int index = w95_clamp(requested, span->frozen, span->limit);
    int next = w95_sheet_next_axis(span->sheet, span->rows, index, 1);
    span->first = next >= 0 ? w95_min(next, span->limit) : span->limit;

    return span->first;
}

/*========================================================================*/

//<----- slot iteration visits frozen indices followed by visible scrolling indices only.
static bool w95_sheet_slot_next(const s_w95_sheet_span *span, s_w95_sheet_slot *slot){
    int next = slot->index + 1;
    int pos = w95_coord((int64_t)slot->pos + slot->size);

    if(pos >= (int64_t)span->origin + span->length){
        return false;
    }

    next = w95_sheet_next_axis(span->sheet, span->rows, next < span->frozen ? next : w95_max(next, span->first), 1);

    if(next >= span->frozen && next < span->first){
        next = w95_sheet_next_axis(span->sheet, span->rows, span->first, 1);
    }
    if(next < 0){
        return false;
    }

    *slot = (s_w95_sheet_slot){next, pos, w95_sheet_slot_size(span, next)};

    return true;
}

/*========================================================================*/

static s_w95_sheet_slot w95_sheet_hit_slot(const s_w95_sheet_span *span, int pixel){
    s_w95_sheet_slot slot = {-1, span->origin, 0};

    if(pixel >= span->origin && pixel < (int64_t)span->origin + span->length){
        while(w95_sheet_slot_next(span, &slot)){
            if(pixel < (int64_t)slot.pos + slot.size){
                return slot;
            }
        }
    }

    return (s_w95_sheet_slot){.index = -1};
}

/*========================================================================*/

static void w95_sheet_reveal_slot(s_w95_sheet_span *span, int index){
    if(index >= span->frozen && index < span->count){
        w95_sheet_span_scroll(span, w95_clamp(span->first, w95_sheet_fit_start(span, index), index));
    }
}

/*========================================================================*/

static const char *w95_sheet_heading_label(const s_w95_sheet_span *span, int index, char buf[24]){
    const char *label = w95_sheet_axis(span->sheet, span->rows, index).label;

    if(label){
        return label;
    }

    if(span->rows){
        snprintf(buf, 24, "%d", index + 1);
        return buf;
    }

    unsigned num = (unsigned)index + 1u;
    int pos = 23;
    buf[pos] = '\0';

    while(num){
        --num;
        buf[--pos] = (char)('A' + num % 26u);
        num /= 26u;
    }

    return buf + pos;
}

/*========================================================================*/

static const char *w95_sheet_content(s_w95 *ctx, s_w95_sheet *sheet, const s_w95_sheet_config *cfg, int row, int column, s_w95_rect rect, bool selected, bool hovered, bool active){
    e_w95_sheet_access access = w95_sheet_access(sheet, row, column);

    if(access == W95_SHEET_HIDDEN){
        return NULL;
    }

    s_w95_sheet_style style = w95_sheet_style(sheet, row, column);

    if(cfg->style){
        cfg->style(sheet, row, column, &style, cfg->user);
    }

    bool disabled = ctx->disabled || access == W95_SHEET_DISABLED;
    selected &= !disabled;
    s_w95_color bg = selected ? ctx->style.selection : style.background ? style.background : (cfg->flags & W95_SHEET_STRIPED) && (row & 1) ? ctx->style.alternate : ctx->style.field;
    s_w95_color fg = selected ? ctx->style.selection_text : style.foreground ? style.foreground : ctx->style.text;
    w95_fill(ctx, rect, disabled ? ctx->style.face : bg);

    if(!(cfg->flags & W95_SHEET_NO_GRID) || style.border){
        w95_table_grid(ctx, rect, W95_TABLE_HLINES | W95_TABLE_VLINES, style.border ? style.border : ctx->style.face);
    }

    int pad = w95_clamp(style.padding, 0, w95_min(rect.w, rect.h) / 2);
    s_w95_rect inner = w95_inset(rect, pad);
    bool drawn = false;

    if(cfg->draw){
        char key[56];
        snprintf(key, sizeof(key), "cell %d %d", row, column);

        if(w95_table_cell_begin(ctx, key, inner, selected)){
            bool was_disabled = ctx->disabled;
            ctx->disabled = was_disabled || access != W95_SHEET_EDITABLE;
            drawn = cfg->draw(ctx, sheet, row, column, selected, cfg->user);
            ctx->disabled = was_disabled;
            w95_end_container(ctx);
        }
    }

    if(!drawn){
        char buf[384];
        const char *text = w95_sheet_format(w95_sheet_get(sheet, row, column), style, buf, sizeof(buf));
        size_t bytes = text ? strlen(text) : 0u;
        int line_h = w95_min(inner.h, w95_max(W95_FONT_LINE, style.image.texture ? style.image.height : 0));

        if(style.valign != W95_SHEET_MIDDLE && (style.image.texture || !bytes || !memchr(text, '\n', bytes))){
            if(style.valign == W95_SHEET_BOTTOM){
                inner.y += inner.h - line_h;
            }

            inner.h = line_h;
        }

        if(style.image.texture){
            w95_widget_image(ctx, inner, style.image, text, bytes, style.image_align, fg, disabled);
        }else{
            if(bytes && memchr(text, '\n', bytes)){
                int block = w95_label_height(text, bytes, 0, false, INT_MAX);
                int y = inner.y;
                size_t used = 0u;

                if(style.valign != W95_SHEET_TOP && block < inner.h){
                    y += style.valign == W95_SHEET_BOTTOM ? inner.h - block : (inner.h - block) / 2;
                }

                while(used < bytes && y < (int64_t)inner.y + inner.h){
                    size_t consumed = 0u;
                    size_t n = w95_label_line(text + used, bytes - used, 0, false, &consumed);
                    s_w95_rect line = {inner.x, y, inner.w, w95_min(W95_FONT_LINE, inner.y + inner.h - y)};
                    w95_widget_run(ctx, line, text + used, n, style.align, fg, disabled);
                    used += consumed;
                    y = w95_coord((int64_t)y + W95_FONT_LINE + 1);
                }
            }else{
                w95_widget_run(ctx, inner, text, bytes, style.align, fg, disabled);
            }
        }
    }

    if(active && !disabled){
        w95_outline(ctx, rect, ctx->style.dark);
        w95_outline(ctx, w95_inset(rect, 1), ctx->style.highlight);
    }else if(hovered && !disabled){
        w95_focus_ring(ctx, w95_inset(rect, 1));
    }

    return hovered ? style.tooltip : NULL;
}

/*========================================================================*/

static bool w95_sheet_axis_marked(const s_w95_sheet_view *view, bool rows, int index){
    for(int i = 0; i < view->range_count; ++i){
        s_w95_sheet_range range = view->ranges[i];

        if(rows ? index >= range.row0 && index <= range.row1 : index >= range.col0 && index <= range.col1){
            return true;
        }
    }

    return false;
}

/*========================================================================*/

static void w95_sheet_draw_head(s_w95 *ctx, const s_w95_sheet_span *span, s_w95_sheet_slot slot, s_w95_rect r, const s_w95_sheet_view *view){
    char label[24];
    const char *title = w95_sheet_heading_label(span, slot.index, label);
    w95_table_header_face(ctx, r, w95_sheet_axis_marked(view, span->rows, slot.index));
    w95_widget_run(ctx, w95_inset(r, 2), title, strlen(title), W95_CENTER, ctx->style.text, ctx->disabled);
}

/*========================================================================*/

//<----- measure stored values on explicit auto-fit, independent of the sheet's logical dimensions.
static int w95_sheet_auto_size(s_w95 *ctx, s_w95_sheet *sheet, const s_w95_sheet_span *span, int index, const s_w95_sheet_config *cfg){
    char title[24];
    int result = span->rows ? W95_FONT_LINE + 4 : w95_coord((int64_t)w95_text_width(ctx, w95_sheet_heading_label(span, index, title)) + 8);

    for(size_t i = 0; i < sheet->entry_count; ++i){
        const s_w95_sheet_entry *entry = &sheet->entries[i];

        if((span->rows ? entry->row : entry->column) != index || w95_sheet_access(sheet, entry->row, entry->column) == W95_SHEET_HIDDEN){
            continue;
        }

        s_w95_sheet_style style = w95_sheet_style(sheet, entry->row, entry->column);

        if(cfg->style){
            cfg->style(sheet, entry->row, entry->column, &style, cfg->user);
        }

        char buf[384];
        const char *text = w95_sheet_format(entry->value, style, buf, sizeof(buf));
        int64_t size = span->rows ? w95_label_height(text, strlen(text), 0, false, INT_MAX) : w95_text_width(ctx, text);

        if(style.image.texture){
            size = span->rows ? w95_max(w95_coord(size), style.image.height) : size + w95_max(0, style.image.width) + ctx->style.spacing;
        }

        result = w95_max(result, w95_coord(size + 2LL * w95_max(0, style.padding) + 2));
    }

    for(size_t i = 0; i < sheet->rule_count; ++i){
        const s_w95_sheet_rule *rule = &sheet->rules[i];
        int start = span->rows ? rule->range.row0 : rule->range.col0;
        int end = span->rows ? rule->range.row1 : rule->range.col1;

        if(rule->styled && rule->style.image.texture && (start < 0 || (start <= index && end >= index))){
            int size = span->rows ? rule->style.image.height : rule->style.image.width;
            result = w95_max(result, w95_coord((int64_t)size + 2LL * w95_max(0, rule->style.padding) + 2));
        }
    }

    return w95_clamp(result, span->minimum, span->maximum);
}

/*========================================================================*/

static void w95_sheet_resize_axis(s_w95 *ctx, s_w95_sheet *sheet, const s_w95_sheet_span *span, int index, int size){
    s_w95_sheet_axis axis = w95_sheet_axis(sheet, span->rows, index);
    size = w95_clamp(size, span->minimum, span->maximum);

    if(axis.size != size){
        axis.size = size;

        if(!w95_sheet_set_axis(sheet, span->rows, index, axis)){
            ctx->error = "could not resize spreadsheet heading";
        }
    }
}

/*========================================================================*/

typedef enum{
    W95_SHEET_DRAG_NONE,
    W95_SHEET_DRAG_CELLS,
    W95_SHEET_DRAG_ROWS,
    W95_SHEET_DRAG_COLS,
    W95_SHEET_DRAG_ALL,
    W95_SHEET_SIZE_ROW,
    W95_SHEET_SIZE_COL
} e_w95_sheet_drag;

/*========================================================================*/

static void w95_sheet_point_select(s_w95_sheet *sheet, s_w95_sheet_view *view, const s_w95_sheet_config *cfg, int row, int col, int mode, bool extend, bool append){
    int rows = w95_sheet_rows(sheet);
    int cols = w95_sheet_columns(sheet);

    if(!rows || !cols){
        return;
    }

    if(mode == W95_SHEET_DRAG_ROWS || mode == W95_SHEET_DRAG_ALL){
        col = w95_sheet_next_axis(sheet, false, 0, 1);
    }

    if(mode == W95_SHEET_DRAG_COLS || mode == W95_SHEET_DRAG_ALL){
        row = w95_sheet_next_axis(sheet, true, 0, 1);
    }

    if(row >= 0 && mode == W95_SHEET_DRAG_ROWS){
        col = w95_sheet_reachable(sheet, false, row, 0, 1);
    }

    if(col >= 0 && mode == W95_SHEET_DRAG_COLS){
        row = w95_sheet_reachable(sheet, true, col, 0, 1);
    }

    if(row < 0 || col < 0 || (mode == W95_SHEET_DRAG_CELLS && w95_sheet_access(sheet, row, col) >= W95_SHEET_DISABLED)){
        return;
    }

    int before_count = view->range_count;
    s_w95_sheet_range before = before_count ? view->ranges[before_count - 1] : (s_w95_sheet_range){0};
    int before_row = view->row;
    int before_col = view->column;

    if(!w95_sheet_select(view, row, col, extend, append)){
        return;
    }

    s_w95_sheet_range *r = &view->ranges[view->range_count - 1];

    if(mode == W95_SHEET_DRAG_ROWS || mode == W95_SHEET_DRAG_ALL){
        r->col0 = 0;
        r->col1 = cols - 1;
    }

    if(mode == W95_SHEET_DRAG_COLS || mode == W95_SHEET_DRAG_ALL){
        r->row0 = 0;
        r->row1 = rows - 1;
    }

    if(before_count != view->range_count || before_row != row || before_col != col || before.row0 != r->row0 || before.col0 != r->col0 || before.row1 != r->row1 || before.col1 != r->col1){
        w95_sheet_notify(cfg, sheet, W95_SHEET_SELECTION_CHANGED, row, col);
    }
}

/*========================================================================*/

static void w95_sheet_pointer(s_w95 *ctx, s_w95_sheet *sheet, s_w95_sheet_view *view, const s_w95_sheet_config *cfg, s_w95_id id, s_w95_rect area, s_w95_sheet_span *rows, s_w95_sheet_span *cols){
    if(ctx->disabled){
        view->drag_mode = W95_SHEET_DRAG_NONE;
        return;
    }

    s_w95_input *in = &ctx->input;
    bool held = ctx->active == id && (in->down[W95_MOUSE_LEFT] || in->released[W95_MOUSE_LEFT]);
    bool over = w95_widget_under_mouse(ctx, area);
    bool pressed = over && !ctx->active && in->pressed[W95_MOUSE_LEFT];

    if(!held){
        view->drag_mode = W95_SHEET_DRAG_NONE;
    }
    if(!held && !over){
        return;
    }

    int mx = in->mx;
    int my = in->my;
    int mode = view->drag_mode;
    bool drag = held && mode >= W95_SHEET_DRAG_CELLS && mode <= W95_SHEET_DRAG_COLS;

    if(drag){
        int right = w95_coord((int64_t)cols->origin + cols->length);
        int bottom = w95_coord((int64_t)rows->origin + rows->length);

        if(mode != W95_SHEET_DRAG_ROWS){
            int dir = mx < cols->origin ? -1 : mx >= right;

            if(dir){
                int first = w95_sheet_next_axis(sheet, false, w95_coord((int64_t)cols->first + dir), dir);

                if(first >= 0){
                    w95_sheet_span_scroll(cols, first);
                }
            }

            mx = w95_clamp(mx, cols->origin, right - 1);
        }

        if(mode != W95_SHEET_DRAG_COLS){
            int dir = my < rows->origin ? -1 : my >= bottom;

            if(dir){
                int first = w95_sheet_next_axis(sheet, true, w95_coord((int64_t)rows->first + dir), dir);

                if(first >= 0){
                    w95_sheet_span_scroll(rows, first);
                }
            }

            my = w95_clamp(my, rows->origin, bottom - 1);
        }
    }

    s_w95_sheet_slot row = w95_sheet_hit_slot(rows, my);
    s_w95_sheet_slot col = w95_sheet_hit_slot(cols, mx);
    bool rh = mx < cols->origin;
    bool ch = my < rows->origin;
    bool size_row = rh && row.index >= 0 && (int64_t)my + 3 >= (int64_t)row.pos + row.size;
    bool size_col = ch && col.index >= 0 && (int64_t)mx + 3 >= (int64_t)col.pos + col.size;
    bool grip = (size_row || size_col) && !(cfg->flags & W95_SHEET_FIXED_SIZES);

    if((!held && grip) || mode == W95_SHEET_SIZE_ROW || mode == W95_SHEET_SIZE_COL){
        bool vertical = held ? mode == W95_SHEET_SIZE_ROW : size_row;
        s_w95_sheet_span *span = vertical ? rows : cols;
        s_w95_sheet_slot slot = vertical ? row : col;
        int pos = vertical ? my : mx;
        w95_set_cursor(ctx, vertical ? W95_CURSOR_SIZE_Y : W95_CURSOR_SIZE_X);

        if(pressed){
            if(w95_double_clicked(ctx)){
                w95_sheet_resize_axis(ctx, sheet, span, slot.index, w95_sheet_auto_size(ctx, sheet, span, slot.index, cfg));
            }else{
                view->drag_mode = vertical ? W95_SHEET_SIZE_ROW : W95_SHEET_SIZE_COL;
                view->drag_index = slot.index;
                view->drag_origin = pos;
                view->drag_size = slot.size;
            }
        }else if(held && view->drag_index < span->count){
            w95_sheet_resize_axis(ctx, sheet, span, view->drag_index, w95_coord((int64_t)view->drag_size + pos - view->drag_origin));
        }

        return;
    }

    if(pressed){
        mode = rh && ch ? W95_SHEET_DRAG_ALL : rh ? W95_SHEET_DRAG_ROWS : ch ? W95_SHEET_DRAG_COLS : W95_SHEET_DRAG_CELLS;

        if((!rh && col.index < 0) || (!ch && row.index < 0)){
            return;
        }

        bool same = mode == W95_SHEET_DRAG_CELLS && view->row == row.index && view->column == col.index && view->range_count;

        if(view->editing){
            if(same || !w95_sheet_finish_edit(ctx, sheet, view, cfg, id, true)){
                return;
            }
        }

        if(mode == W95_SHEET_DRAG_CELLS && w95_sheet_access(sheet, row.index, col.index) >= W95_SHEET_DISABLED){
            return;
        }

        view->drag_mode = mode;
        w95_sheet_point_select(sheet, view, cfg, row.index, col.index, mode, in->shift, in->ctrl);

        if(same && w95_double_clicked(ctx) && w95_sheet_access(sheet, row.index, col.index) == W95_SHEET_EDITABLE){
            view->edit_requested = true;
        }
    }else if(drag){
        w95_sheet_point_select(sheet, view, cfg, row.index, col.index, mode, true, false);
    }
}

/*========================================================================*/

static s_w95_sheet_span w95_sheet_span_make(s_w95_sheet *sheet, bool rows, int origin, int base, int minimum, int maximum, int frozen){
    s_w95_sheet_span span = {.sheet = sheet, .rows = rows, .origin = origin, .base = base};
    span.count = rows ? w95_sheet_rows(sheet) : w95_sheet_columns(sheet);
    span.minimum = w95_clamp(minimum > 0 ? minimum : 8, 1, 32767);
    span.maximum = w95_clamp(maximum > 0 ? maximum : 32767, span.minimum, 32767);
    span.frozen = w95_clamp(frozen, 0, span.count);
    span.base = w95_clamp(base, span.minimum, span.maximum);

    return span;
}

/*========================================================================*/

static void w95_sheet_scroll_axis(s_w95 *ctx, s_w95_sheet_span *span, s_w95_rect rect, int *first, int wheel){
    int start = w95_sheet_next_axis(span->sheet, span->rows, span->frozen, 1);
    int index = *first;

    if(start >= 0 && span->limit > start){
        int page = w95_max(1, span->count - span->limit);
        int offset = w95_clamp(w95_coord((int64_t)index - start - 3LL * wheel), 0, span->limit - start);
        w95_scrollbar(ctx, span->rows ? "rows" : "columns", rect, span->rows, &offset, span->limit - start + page, page);
        index = start + offset;

        if(index < *first){
            int prev = w95_sheet_next_axis(span->sheet, span->rows, index, -1);

            if(prev >= start){
                index = prev;
            }
        }
    }

    *first = w95_sheet_span_scroll(span, index);
}

/*========================================================================*/

static void w95_sheet_clip_selection(s_w95_sheet_view *view, int rows, int columns){
    int count = 0;

    for(int i = 0; i < view->range_count; ++i){
        s_w95_sheet_range range = view->ranges[i];

        if(range.row0 >= 0 && range.row0 < rows && range.col0 >= 0 && range.col0 < columns){
            range.row1 = w95_min(rows - 1, range.row1);
            range.col1 = w95_min(columns - 1, range.col1);
            view->ranges[count++] = range;
        }
    }

    view->range_count = count;
    view->row = w95_clamp(view->row, 0, rows - 1);
    view->column = w95_clamp(view->column, 0, columns - 1);
    view->anchor_row = w95_clamp(view->anchor_row, 0, rows - 1);
    view->anchor_column = w95_clamp(view->anchor_column, 0, columns - 1);
}

/*========================================================================*/

void w95_sheet_view(s_w95 *ctx, const char *label, s_w95_sheet *sheet, int height, s_w95_sheet_view *view, const s_w95_sheet_config *config){
    if(!ctx || !sheet || !view || !label || view->range_count < 0 || view->range_count > W95_SHEET_MAX_RANGES || !w95_push_id(ctx, label)){
        return;
    }

    const s_w95_sheet_config defaults = {0};
    const s_w95_sheet_config *cfg = config ? config : &defaults;
    s_w95_rect frame = w95_place(ctx, 0, height > 0 ? height : ctx->style.row_h * 6);
    w95_fill(ctx, frame, ctx->style.field);
    w95_bevel(ctx, frame, true);
    frame = w95_inset(frame, 2);

    if(frame.w < 1 || frame.h < 1 || !w95_push_clip(ctx, frame)){
        w95_pop_id(ctx);
        return;
    }

    char number[24];
    snprintf(number, sizeof(number), "%d", w95_sheet_rows(sheet));
    int gutter = cfg->flags & W95_SHEET_NO_ROW_HEADER ? 0 : w95_min(frame.w, w95_max(36, w95_text_width(ctx, number) + 8));
    int row_h = cfg->row_height > 0 ? cfg->row_height : ctx->style.control_h;
    int head = cfg->flags & W95_SHEET_NO_COLUMN_HEADER ? 0 : w95_min(frame.h, w95_clamp(row_h, 8, 32767));
    s_w95_sheet_span rows = w95_sheet_span_make(sheet, true, frame.y + head, row_h, cfg->min_row_height, cfg->max_row_height, cfg->frozen_rows);
    s_w95_sheet_span cols = w95_sheet_span_make(sheet, false, frame.x + gutter, cfg->column_width > 0 ? cfg->column_width : 88, cfg->min_column_width, cfg->max_column_width, cfg->frozen_columns);
    int bar = w95_clamp(ctx->style.scrollbar, 1, w95_min(frame.w, frame.h));
    int row_start = w95_sheet_next_axis(sheet, true, rows.frozen, 1);
    int col_start = w95_sheet_next_axis(sheet, false, cols.frozen, 1);
    bool horiz = false;
    bool vert = false;

    for(int pass = 0; pass < 3; ++pass){
        w95_sheet_span_layout(&rows, frame.h - head - (horiz ? bar : 0));
        w95_sheet_span_layout(&cols, frame.w - gutter - (vert ? bar : 0));
        horiz |= col_start >= 0 && cols.limit > col_start;
        vert |= row_start >= 0 && rows.limit > row_start;
    }

    s_w95_rect area = {frame.x, frame.y, frame.w - (vert ? bar : 0), frame.h - (horiz ? bar : 0)};
    bool over = w95_widget_under_mouse(ctx, frame);
    int dx = over && horiz ? (ctx->input.wheel_x ? ctx->input.wheel_x : ctx->input.shift ? ctx->input.wheel_y : 0) : 0;
    int dy = over && vert && !ctx->input.shift ? ctx->input.wheel_y : 0;
    w95_sheet_scroll_axis(ctx, &rows, (s_w95_rect){frame.x + area.w, frame.y, vert ? bar : 0, area.h}, &view->first_row, dy);
    w95_sheet_scroll_axis(ctx, &cols, (s_w95_rect){frame.x, frame.y + area.h, area.w, horiz ? bar : 0}, &view->first_column, dx);

    if(dx){
        ctx->input.wheel_x = 0;
    }

    if(dy || (dx && ctx->input.shift)){
        ctx->input.wheel_y = 0;
    }

    if(horiz && vert){
        w95_fill(ctx, (s_w95_rect){frame.x + area.w, frame.y + area.h, bar, bar}, ctx->style.face);
    }

    w95_sheet_clip_selection(view, rows.count, cols.count);
    s_w95_id id = w95_id(ctx, "selection");
    w95_sheet_pointer(ctx, sheet, view, cfg, id, area, &rows, &cols);

    int old_row = view->row;
    int old_col = view->column;
    w95_sheet_keyboard(ctx, sheet, view, cfg, id, w95_max(1, rows.length / rows.base));

    if(old_row != view->row || old_col != view->column || view->editing){
        w95_sheet_reveal_slot(&rows, view->row);
        w95_sheet_reveal_slot(&cols, view->column);
    }

    view->first_row = rows.first;
    view->first_column = cols.first;

    const char *tooltip = NULL;
    int hover_row = -1;
    int hover_column = -1;

    if(w95_push_clip(ctx, area)){
        if(head && gutter){
            w95_table_header_face(ctx, (s_w95_rect){area.x, area.y, gutter, head}, false);
        }

        s_w95_sheet_slot col = {-1, cols.origin, 0};

        while(head && w95_sheet_slot_next(&cols, &col)){
            w95_sheet_draw_head(ctx, &cols, col, (s_w95_rect){col.pos, area.y, col.size, head}, view);
        }

        s_w95_sheet_slot row = {-1, rows.origin, 0};

        while(w95_sheet_slot_next(&rows, &row)){
            if(gutter){
                w95_sheet_draw_head(ctx, &rows, row, (s_w95_rect){area.x, row.pos, gutter, row.size}, view);
            }

            col = (s_w95_sheet_slot){-1, cols.origin, 0};

            while(w95_sheet_slot_next(&cols, &col)){
                s_w95_rect r = {col.pos, row.pos, col.size, row.size};
                bool active = view->range_count && row.index == view->row && col.index == view->column;

                if(active && view->editing){
                    w95_sheet_editor(ctx, sheet, view, cfg, id, r);
                }else if(w95_intersection(r, ctx->clip).w > 0 && w95_intersection(r, ctx->clip).h > 0){
                    bool hovered = w95_widget_under_mouse(ctx, r);
                    const char *tip = w95_sheet_content(ctx, sheet, cfg, row.index, col.index, r, w95_sheet_selected(view, row.index, col.index), hovered, active);

                    if(hovered){
                        hover_row = row.index;
                        hover_column = col.index;
                        tooltip = tip;
                    }
                }
            }
        }

        w95_pop_clip(ctx);
    }

    if((cfg->flags & W95_SHEET_CONTEXT_MENU) && !view->editing && !ctx->disabled){
        static const s_w95_menu commands[] = {
            {.label = "Cu&t", .command = W95_SHEET_CUT + 1},
            {.label = "&Copy", .command = W95_SHEET_COPY + 1},
            {.label = "&Paste", .command = W95_SHEET_PASTE + 1},
            {.label = "C&lear contents", .command = W95_SHEET_ERASE + 1},
            {.label = "&Undo", .command = W95_SHEET_UNDO + 1},
            {.label = "&Redo", .command = W95_SHEET_REDO + 1}
        };
        s_w95_rect body = {cols.origin, rows.origin, cols.length, rows.length};
        bool valid = true;

        if(ctx->input.pressed[W95_MOUSE_RIGHT] && !ctx->active && w95_widget_under_mouse(ctx, body)){
            int row = w95_sheet_hit_slot(&rows, ctx->input.my).index;
            int col = w95_sheet_hit_slot(&cols, ctx->input.mx).index;
            valid = row >= 0 && col >= 0 && w95_sheet_access(sheet, row, col) < W95_SHEET_DISABLED;

            if(valid && !w95_sheet_selected(view, row, col)){
                w95_sheet_point_select(sheet, view, cfg, row, col, W95_SHEET_DRAG_CELLS, false, false);
            }
        }

        int cmd = w95_context_menu(ctx, "commands", body, commands, valid && view->range_count ? (int)(sizeof(commands) / sizeof(commands[0])) : 0);

        if(cmd){
            w95_sheet_command(ctx, sheet, view, cfg, (e_w95_sheet_command)(cmd - 1));
            ctx->focus = id;
            ctx->focus_owner = ctx->owner;
        }
    }

    if(!view->editing){
        s_w95_action action = w95_interact(ctx, id, area, true);

        if(action.focused){
            ctx->tab_input_owner = id;
        }
    }

    if(view->hover_row != hover_row + 1 || view->hover_column != hover_column + 1){
        view->hover_row = hover_row + 1;
        view->hover_column = hover_column + 1;
        view->hover_since = ctx->input.time;
    }

    if(tooltip){
        double since = ctx->hover_since;
        bool hovered = ctx->last_hovered;
        ctx->hover_since = view->hover_since;
        ctx->last_hovered = true;
        w95_tooltip(ctx, tooltip);
        ctx->last_hovered = hovered;
        ctx->hover_since = since;
    }

    w95_pop_clip(ctx);
    w95_pop_id(ctx);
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
    int folder_id;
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
        if(!listing->names[i] || strcmp(name, listing->names[i])){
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

static e_w95_dialog_result w95_file_browser(s_w95 *ctx, const char *title, bool *open, bool modal, bool folders, e_w95_file_mode mode, int *directory, char *name, size_t capacity, w95_files_fn files, void *user){
    if(!ctx || !title || !open || !*open || !directory || (!folders && (!name || !capacity)) || !files){
        return W95_DIALOG_NONE;
    }

    if(!folders && !memchr(name, 0, capacity)){
        name[capacity - 1] = 0;
    }

    bool new_window;

    if(!w95_dialog_begin(ctx, title, open, modal, true, 430, 330, &new_window)){
        return *open ? W95_DIALOG_NONE : W95_DIALOG_CANCEL;
    }

    s_w95_file_view *view = w95_state(ctx, w95_id(ctx, "file browser"), sizeof(*view));

    if(!view){
        w95_end_window(ctx);
        return W95_DIALOG_NONE;
    }

    bool appearing = new_window || !view->frame || view->frame + 1 != ctx->frame;
    bool had_popup = ctx->wm.popup != 0;

    if(appearing || view->directory != *directory){
        *view = (s_w95_file_view){.directory = *directory, .table.selected_row = -1, .suggestion = -1, .folder_id = -1, .last_pressed = -1, .details = view->details};
    }

    view->frame = ctx->frame;
    s_w95_file_listing listing;
    bool available = w95_file_listing(files, user, *directory, &listing);
    int row = view->table.selected_row;

    //<----- a refreshed directory can put a different entry under the previous row index.
    bool same_row = row >= 0 && row < listing.count && listing.names[row];

    if(same_row){
        int folder_id = listing.directories ? listing.directories[row] : -1;
        same_row = folders ? view->folder_id == folder_id : strcmp(name, listing.names[row]) == 0;
    }

    if(row >= 0 && !same_row){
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
    bool valid_entry = selected >= 0 && selected < listing.count && listing.names[selected];

    if(valid_entry && (previous != selected || activated >= 0)){
        const char *entry = listing.names[selected];
        size_t length = folders ? 0u : strlen(entry);
        view->notice = NULL;
        view->replace = 0;
        view->suggestion = selected;

        if(folders){
            view->folder_id = listing.directories ? listing.directories[selected] : -1;
            view->suggestion = -1;
        }else if(length < capacity){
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

    if(!folders){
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
    }

    bool folder_selected = valid_entry && listing.directories && listing.directories[selected] >= 0;
    bool can_accept = folders ? selected < 0 || folder_selected : name[0] != 0;
    w95_set_disabled(ctx, disabled || !available || !can_accept);
    const char *action = folders ? "Select folder" : mode == W95_FILE_OPEN ? "Open" : view->replace ? "Replace" : "Save";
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
        if(folders){
            if(can_accept){
                if(folder_selected){
                    next_dir = listing.directories[selected];
                }

                result = W95_DIALOG_YES;
            }
        }else{
            result = w95_file_choose(view, &listing, name, mode, &next_dir);
        }
    }

    if(next_dir >= 0){
        if(w95_file_listing(files, user, next_dir, &listing)){
            *directory = next_dir;

            if(!folders){
                name[0] = 0;
            }

            view->frame = 0;
            view->notice = NULL;
        }else{
            view->notice = "Could not open that folder.";
            result = W95_DIALOG_NONE;
        }
    }

    if(!available || view->notice){
        w95_label(ctx, available ? view->notice : "Could not read this folder.");
    }

    if(result != W95_DIALOG_NONE){
        view->frame = 0;
        w95_dialog_dismiss(ctx, open);
    }

    w95_end_window(ctx);

    return result;
}

/*========================================================================*/

e_w95_dialog_result w95_file_dialog(s_w95 *ctx, const char *title, bool *open, e_w95_file_mode mode, int *directory, char *name, size_t capacity, w95_files_fn files, void *user){
    return w95_file_browser(ctx, title, open, true, false, mode, directory, name, capacity, files, user);
}

/*========================================================================*/

e_w95_dialog_result w95_directory_dialog(s_w95 *ctx, const char *title, bool *open, bool modal, int *directory, w95_files_fn files, void *user){
    return w95_file_browser(ctx, title, open, modal, true, W95_FILE_OPEN, directory, NULL, 0, files, user);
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
            .selection = 0x00339945u, .thickness = 1.5f, .antialias = true, .marker_size = 4, .padding = 5, .tick_length = 4,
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
    bool smooth = ctx->plot_style.antialias;
    double outer = radius, inner = 0;
    s_w95_color edge = color;
    unsigned strips = 1;

    if(smooth){
        //<----- center a one-pixel coverage ramp on each edge to preserve the requested line weight.
        outer = radius + 0.5;
        inner = fabs(radius - 0.5);
        edge = color & ~255u;
        strips = inner > 0 ? 3u : 2u;

        if(radius < 0.5){
            color = edge | (uint32_t)lround((color & 255u) * (2 * radius));
        }
    }

    s_w95_vertex *v = w95_mesh(ctx, W95_FONT_TEXTURE, strips);

    if(!v){
        return;
    }

    s_w95_vertex p = w95_plot_vertex((s_w95_point){a.x + nx * outer, a.y + ny * outer}, edge);
    s_w95_vertex q = w95_plot_vertex((s_w95_point){b.x + nx * outer, b.y + ny * outer}, edge);

    for(unsigned i = 0; i < strips; ++i){
        bool last = i + 1 == strips;
        double offset = last ? -outer : i == 0 ? inner : -inner;
        s_w95_color ink = last ? edge : color;
        v[0] = p;
        v[1] = q;
        q = w95_plot_vertex((s_w95_point){b.x + nx * offset, b.y + ny * offset}, ink);
        p = w95_plot_vertex((s_w95_point){a.x + nx * offset, a.y + ny * offset}, ink);
        v[2] = q;
        v[3] = p;
        v += 4;
    }
}

/*========================================================================*/

static void w95_screen_segment_from(s_w95 *ctx, s_w95_point a, s_w95_point b, s_w95_color color, float thickness, int pattern, s_w95_point origin){
    bool continued = (pattern == W95_PATTERN_DASH || pattern == W95_PATTERN_DOT) && (origin.x != a.x || origin.y != a.y);
    double width = fmin(256, fmax(0.5, thickness));
    double margin = ctx->plot_style.antialias ? fmax(width, width / 2 + 0.5) : width;

    if(!(color & 255u) || !w95_plot_clip_segment(&a, &b, ctx->clip, margin)){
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
    double period = dash + width * 2, at = 0;

    if(continued){
        //<----- pieces of a depth-split line share the dash origin of its viewport-clipped shaft.
        s_w95_point tip = b;

        if(w95_plot_clip_segment(&origin, &tip, ctx->clip, margin)){
            at = -fmod(hypot(a.x - origin.x, a.y - origin.y), period);
        }
    }

    for(; at < length; at += period){
        double start = fmax(0, at), end = fmin(length, at + dash);

        if(end > start){
            w95_stroke_piece(ctx, (s_w95_point){a.x + start * dx, a.y + start * dy}, (s_w95_point){a.x + end * dx, a.y + end * dy}, -dy, dx, width / 2, color);
        }
    }
}

/*========================================================================*/

static void w95_screen_segment(s_w95 *ctx, s_w95_point a, s_w95_point b, s_w95_color color, float thickness, int pattern){
    w95_screen_segment_from(ctx, a, b, color, thickness, pattern, a);
}

/*========================================================================*/

static double w95_dial_value(s_w95 *ctx, const char *label, double value, double minimum, double maximum, double step, s_w95_dial_options options, bool integer){
    s_w95_rect frame = w95_place(ctx, 70, 64 + (options.show_value ? W95_FONT_LINE : 0));
    s_w95_action a = w95_interact(ctx, w95_id(ctx, label), frame, true);
    int body_h = w95_max(0, frame.h - (options.show_value ? W95_FONT_LINE : 0));
    int radius = w95_max(1, w95_min(frame.w, body_h) / 2 - 5);
    s_w95_point center = {frame.x + frame.w * 0.5, frame.y + body_h * 0.5};
    const double arc = 2.356194490192345;
    double next = isfinite(value) ? fmin(maximum, fmax(minimum, value)) : minimum;

    if(!a.disabled){
        int wheel = a.hovered ? ctx->input.wheel_y : 0;
        int direction = a.focused ? ctx->input.key[W95_KEY_RIGHT] + ctx->input.key[W95_KEY_UP] - ctx->input.key[W95_KEY_LEFT] - ctx->input.key[W95_KEY_DOWN] : 0;

        if(wheel){
            ctx->input.wheel_y = 0;
        }

        if(a.pressed || a.held || a.released){
            double angle = atan2(ctx->input.mx - center.x, center.y - ctx->input.my);
            double fraction = fmin(1.0, fmax(0.0, (angle + arc) / (2 * arc)));
            next = fraction == 1 ? maximum : minimum + round(fraction * (maximum - minimum) / step) * step;
        }else if(a.focused && (ctx->input.key[W95_KEY_HOME] || ctx->input.key[W95_KEY_END])){
            next = ctx->input.key[W95_KEY_HOME] ? minimum : maximum;
        }else if(wheel || direction){
            next += (wheel + (double)direction) * step;
        }

        next = fmin(maximum, fmax(minimum, next));
    }

    if(w95_push_clip(ctx, frame)){
        s_w95_point prior = {center.x, center.y - radius};
        int ticks = w95_clamp(options.ticks, 0, 64);

        for(int i = 1; i <= 32; ++i){
            double angle = i * 6.283185307179586 / 32;
            s_w95_point point = {center.x + radius * sin(angle), center.y - radius * cos(angle)};
            w95_triangle(ctx, (int)center.x, (int)center.y, (int)prior.x, (int)prior.y, (int)point.x, (int)point.y, ctx->style.face);
            w95_screen_segment(ctx, prior, point, i >= 13 && i <= 28 ? ctx->style.light : ctx->style.shadow, 2, 0);
            prior = point;
        }

        for(int i = 0; i < ticks; ++i){
            double angle = -arc + 2 * arc * i / w95_max(ticks - 1, 1);
            s_w95_point tip = {center.x + (radius + 4.0) * sin(angle), center.y - (radius + 4.0) * cos(angle)};
            w95_fill(ctx, (s_w95_rect){(int)tip.x, (int)tip.y, 2, 2}, ctx->style.shadow);
        }

        double angle = -arc + (next - minimum) / (maximum - minimum) * 2 * arc;
        s_w95_point tip = {center.x + radius * 0.8 * sin(angle), center.y - radius * 0.8 * cos(angle)};
        w95_screen_segment(ctx, center, tip, a.disabled ? ctx->style.disabled : ctx->style.text, 2, 0);

        if(options.show_value){
            char caption[48];
            snprintf(caption, sizeof(caption), integer ? "%.0f" : "%.6g", next);
            w95_widget_caption(ctx, (s_w95_rect){frame.x, frame.y + body_h, frame.w, W95_FONT_LINE}, caption, W95_CENTER, a.disabled);
        }

        if(a.focused){
            w95_focus_ring(ctx, frame);
        }

        w95_pop_clip(ctx);
    }

    return a.disabled ? value : next;
}

/*========================================================================*/

bool w95_dial_int(s_w95 *ctx, const char *label, int *value, int minimum, int maximum, int step, s_w95_dial_options options){
    if(!ctx || !value || minimum >= maximum || step <= 0){
        return false;
    }

    int old = *value;
    *value = (int)w95_dial_value(ctx, label, old, minimum, maximum, step, options, true);

    return old != *value;
}

/*========================================================================*/

bool w95_dial_float(s_w95 *ctx, const char *label, float *value, float minimum, float maximum, float step, s_w95_dial_options options){
    if(!ctx || !value || !isfinite(minimum) || !isfinite(maximum) || !isfinite(step) || minimum >= maximum || step <= 0){
        return false;
    }

    float old = *value;
    *value = (float)w95_dial_value(ctx, label, old, minimum, maximum, step, options, false);

    return !ctx->disabled && old != *value;
}

/*========================================================================*/

size_t w95_shortcut_format(s_w95_shortcut shortcut, char *buffer, size_t capacity){
    static const char *const names[] = {"Tab", "Enter", "Space", "Esc", "Left", "Right", "Up", "Down", "Home", "End", "Page Up", "Page Down", "Backspace", "Delete", "Alt"};
    const char *name = "None";
    char single[8];

    if(shortcut.assigned){
        int key = shortcut.key;

        if(key >= 0 && key <= W95_KEY_ALT){
            name = names[key];
        }else if(key >= W95_KEY_A && key <= W95_KEY_Z){
            single[0] = (char)('A' + key - W95_KEY_A);
            single[1] = 0;
            name = single;
        }else if(key >= W95_KEY_0 && key <= W95_KEY_9){
            single[0] = (char)('0' + key - W95_KEY_0);
            single[1] = 0;
            name = single;
        }else if(key >= W95_KEY_INSERT && key <= W95_KEY_GRAVE_ACCENT){
            static const char *const punctuation[] = {"Insert", "-", "=", "[", "]", ";", "'", ",", ".", "/", "\\", "`"};
            name = punctuation[key - W95_KEY_INSERT];
        }else if(key == W95_KEY_F1 || key == W95_KEY_F2 || (key >= W95_KEY_F3 && key <= W95_KEY_F12)){
            int function = key == W95_KEY_F1 ? 1 : key == W95_KEY_F2 ? 2 : 3 + key - W95_KEY_F3;
            snprintf(single, sizeof(single), "F%d", function);
            name = single;
        }
    }

    int bytes = snprintf(buffer, buffer ? capacity : 0, "%s%s%s%s", shortcut.assigned && shortcut.ctrl ? "Ctrl+" : "", shortcut.assigned && shortcut.alt ? "Alt+" : "", shortcut.assigned && shortcut.shift ? "Shift+" : "", name);

    return bytes > 0 ? (size_t)bytes : 0u;
}

/*========================================================================*/

bool w95_shortcut_editor(s_w95 *ctx, const char *label, s_w95_shortcut *shortcut, w95_shortcut_conflict_fn conflict, void *user){
    if(!ctx || !shortcut){
        return false;
    }

    s_w95_id id = w95_id(ctx, label);
    int *capture = w95_state(ctx, id, sizeof(*capture));
    s_w95_rect r = w95_place(ctx, 0, ctx->style.control_h);
    s_w95_action action = w95_interact(ctx, id, r, true);

    if(!capture){
        return false;
    }

    bool changed = false;

    if(!action.focused){
        *capture = 0;
    }else if(*capture){
        for(int key = 0; key < W95_KEY_COUNT; ++key){
            if(!ctx->input.key[key] || key == W95_KEY_ALT){
                continue;
            }

            bool clear = (key == W95_KEY_BACKSPACE || key == W95_KEY_DELETE) && !ctx->input.ctrl && !ctx->input.alt && !ctx->input.shift;
            s_w95_shortcut next = {.assigned = !clear, .key = (e_w95_key)key, .ctrl = ctx->input.ctrl, .alt = ctx->input.alt, .shift = ctx->input.shift};
            ctx->input.key[key] = false;
            ctx->input.text[0] = 0;

            if(key == W95_KEY_ESCAPE && !next.ctrl && !next.shift && !next.alt){
                *capture = 0;
            }else if(!clear && conflict && conflict(next, user)){
                *capture = 2;
            }else{
                changed = shortcut->assigned != next.assigned || (next.assigned && (shortcut->key != next.key || shortcut->ctrl != next.ctrl || shortcut->alt != next.alt || shortcut->shift != next.shift));
                *shortcut = next;
                *capture = 0;
            }

            break;
        }
    }else if(action.clicked){
        *capture = 1;
    }

    if(*capture){
        ctx->tab_input_owner = id;
        ctx->capture_ctrl_tab = true;
    }

    char caption[64];
    w95_shortcut_format(*shortcut, caption, sizeof(caption));
    const char *text = *capture == 2 ? "Already assigned. Press another shortcut" : *capture ? "Press shortcut..." : caption;
    w95_fill(ctx, r, action.disabled ? ctx->style.face : ctx->style.field);
    w95_bevel(ctx, r, true);
    w95_widget_caption(ctx, w95_inset(r, 4), text, W95_LEFT, action.disabled);

    if(action.focused){
        w95_focus_ring(ctx, w95_inset(r, 2));
    }

    return changed;
}

/*========================================================================*/

bool w95_toolbox(s_w95 *ctx, const char *label, s_w95_section *sections, int count, bool accordion, w95_section_fn content, void *user){
    if(!ctx || count < 0 || (count && !sections) || !w95_push_id(ctx, label)){
        return false;
    }

    bool changed = false, expanded = false;

    for(int i = 0; i < count; ++i){
        s_w95_section *section = &sections[i];
        const char *name = section->label ? section->label : "";

        if(accordion && expanded && section->expanded){
            section->expanded = false;
            changed = true;
        }

        s_w95_rect r = w95_place(ctx, 0, ctx->style.control_h);
        s_w95_action a = w95_interact(ctx, w95_id(ctx, name), r, true);

        if(a.clicked){
            section->expanded = !section->expanded;
            changed = true;

            if(accordion && section->expanded){
                for(int j = 0; j < count; ++j){
                    if(i != j){
                        sections[j].expanded = false;
                    }
                }
            }
        }

        expanded |= section->expanded;
        w95_fill(ctx, r, ctx->style.face);
        w95_bevel(ctx, r, a.held);
        s_w95_rect title = w95_inset(r, 3);
        int width = w95_min(ctx->style.icon_size, title.w);
        w95_arrow(ctx, (s_w95_rect){title.x, title.y, width, title.h}, !section->expanded, section->expanded, a.disabled ? ctx->style.disabled : ctx->style.text);
        title.x += width;
        title.w -= width;
        w95_widget_image(ctx, title, section->image, name, w95_visible(name), W95_LEFT, ctx->style.text, a.disabled);

        if(a.focused){
            w95_focus_ring(ctx, w95_inset(r, 2));
        }

        if(section->expanded && content){
            s_w95_rect body = w95_place(ctx, 0, w95_max(1, section->height));

            if(w95_begin_container(ctx, name, body, ctx->style.padding)){
                content(ctx, i, user);
                w95_end_container(ctx);
            }
        }
    }

    w95_pop_id(ctx);

    return changed;
}

/*========================================================================*/

bool w95_hyperlink(s_w95 *ctx, const char *label, bool *visited, w95_link_fn activate, void *user){
    if(!ctx || !label){
        return false;
    }

    size_t bytes = w95_visible(label);
    int width = w95_text_width_n(ctx, label, bytes);
    s_w95_rect r = w95_place(ctx, width + 4, W95_FONT_LINE + 4);
    s_w95_action a = w95_interact(ctx, w95_id(ctx, label), r, true);
    s_w95_color ink = a.hovered ? ctx->style.title : visited && *visited ? W95_COLOR_INDIGO : ctx->style.selection;
    w95_widget_run(ctx, w95_inset(r, 2), label, bytes, W95_LEFT, ink, a.disabled);
    w95_fill(ctx, w95_intersection(r, (s_w95_rect){r.x + 2, r.y + (r.h + W95_FONT_LINE) / 2 - 1, width, 1}), a.disabled ? ctx->style.disabled : ink);

    if(a.hovered){
        w95_set_cursor(ctx, W95_CURSOR_HAND);
    }

    if(a.focused){
        w95_focus_ring(ctx, r);
    }

    if(a.clicked){
        if(visited){
            *visited = true;
        }

        if(activate){
            activate(user);
        }
    }

    return a.clicked;
}

/*========================================================================*/

void w95_activity(s_w95 *ctx, int width, int height, double steps_per_second){
    if(!ctx){
        return;
    }

    s_w95_rect r = w95_place(ctx, width, height > 0 ? height : ctx->style.control_h - 4);
    w95_fill(ctx, r, ctx->style.face);
    w95_bevel(ctx, r, true);
    r = w95_inset(r, 3);
    int chunk = w95_max(3, r.h * 2 / 3), stride = chunk + 2;
    int count = r.w / stride + 1;
    double phase = steps_per_second * ctx->input.time;
    int first = isfinite(phase) && phase > 0 ? (int)fmod(phase, count + 3.0) - 2 : 0;

    for(int i = 0; i < 3; ++i){
        int cell = first + i;

        if(cell >= 0 && cell < count){
            int x = cell * stride;
            w95_fill(ctx, (s_w95_rect){r.x + x, r.y, w95_min(chunk, r.w - x), r.h}, ctx->disabled ? ctx->style.disabled : ctx->style.selection);
        }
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
    w95_release(ctx, p->hist_bins, p->hist_cap * sizeof(*p->hist_bins));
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
    p->hist_used = 0;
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

static void w95_plot_vertical_text(s_w95 *ctx, int x, int y, const char *text, s_w95_color color){
    size_t n = strlen(text);
    int width = 0;

    for(size_t i = 0; i < n; ){
        uint32_t cp;
        i += w95_decode(text + i, n - i, &cp);

        if(cp == '\n'){
            x = w95_coord((int64_t)x + W95_FONT_LINE);
            width = 0;
            continue;
        }

        if(cp == '\r'){
            continue;
        }

        if(cp == '\t'){
            width = w95_next_tab_stop(width);
            continue;
        }

        int index = w95_font_index(cp);
        const s_w95_glyph *glyph = &w95_glyphs[index];

        if(glyph->width){
            s_w95_rect cell = w95_font_cell(index);
            int left = w95_coord((int64_t)x + glyph->top);
            int top = w95_coord((int64_t)y - width - glyph->left - cell.w);
            float u0 = (float)cell.x / W95_FONT_WIDTH, u1 = (float)(cell.x + cell.w) / W95_FONT_WIDTH;
            float v0 = (float)cell.y / W95_FONT_HEIGHT, v1 = (float)(cell.y + cell.h) / W95_FONT_HEIGHT;
            size_t before = ctx->vertex_count;
            w95_picture(ctx, (s_w95_rect){left, top, cell.h, cell.w}, W95_FONT_TEXTURE, u0, v0, u1, v1, color);

            if(ctx->vertex_count > before){
                //<----- rotate the atlas coordinates to match the vertical glyph bounds.
                s_w95_vertex *v = ctx->vertices + before;
                v[0].u = u1;
                v[1].v = v1;
                v[2].u = u0;
                v[3].v = v0;
            }
        }

        width = w95_coord((int64_t)width + glyph->advance);
    }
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
            int width = w95_text_width(ctx, s->label);
            int x = title_pos + (dir - 1) * (W95_FONT_LINE / 2);
            int y = w95_coord((int64_t)r.y + r.h / 2 + width / 2);
            w95_plot_vertical_text(ctx, x, y, s->label, style->axis);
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
    e_w95_stack_base baseline;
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
    size_t baseline_offset;
    size_t crossing_offset;
    bool baseline_ready;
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

    uint8_t *crossings = stack->crossing_offset ? arena + stack->crossing_offset : NULL;

    if(stack->next > g->group || stack->fit != fit){
        memset(rows, 0, stack->rows * sizeof(*rows));
        if(crossings){
            memset(crossings, 0, stack->rows);
        }

        stack->next = 0;
        stack->fit = fit;
    }

    for(; stack->next < g->group; ++stack->next){
        if(views[stack->next]->hidden){
            continue;
        }

        s_w95_values values = g->groups[stack->next].y;
        double previous = 0;

        for(size_t i = 0; i < values.count; ++i){
            double value = w95_value_at(values, i);

            if(crossings){
                crossings[i] |= (previous > 0 && value < 0) || (previous < 0 && value > 0);
                previous = isfinite(value) ? value : 0;
            }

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

static void w95_data_area_slice(s_w95 *ctx, const s_w95_series *series, s_w95_point a, s_w95_point b, double base_a, double base_b, bool fit){
    s_w95_point lower_a = {a.x, base_a}, lower_b = {b.x, base_b};

    if(fit){
        w95_plot_fit_point(ctx, a);
        w95_plot_fit_point(ctx, b);
        w95_plot_fit_point(ctx, lower_a);
        w95_plot_fit_point(ctx, lower_b);
        return;
    }

    w95_data_limit_log(ctx, &a, &lower_a);
    w95_data_limit_log(ctx, &b, &lower_b);

    if(w95_plot_valid_point(ctx, a) && w95_plot_valid_point(ctx, b)){
        w95_data_band(ctx, a, b, lower_a.y, lower_b.y, series->fill);
        w95_data_stroke(ctx, series, a, b);
    }
}

typedef struct{
    double t;
    long double slope_change;
    bool own;
} s_w95_area_crossing;

/*========================================================================*/

static int w95_data_area_order(const void *left, const void *right){
    const s_w95_area_crossing *a = left, *b = right;

    return (a->t > b->t) - (a->t < b->t);
}

/*========================================================================*/

//<----- each lower layer changes the two stack slopes where its linear segment crosses zero.
static void w95_data_signed_area(s_w95 *ctx, const s_w95_series *s, const s_w95_group_item *g, const s_w95_stack *stack, size_t i, s_w95_area_crossing *cuts, s_w95_point a, s_w95_point b, const s_w95_stack_row *sums, const double *offset, bool fit){
    s_w95_series_view **views = (void *)(ctx->plot.arena + stack->view_offset);
    long double positive = sums[i - 1].positive, negative = sums[i - 1].negative;
    long double up = sums[i].positive - positive, down = sums[i].negative - negative;
    size_t count = 0;

    for(size_t j = 0; j <= g->group; ++j){
        if(views[j]->hidden){
            continue;
        }

        double v0 = j == g->group ? a.y : w95_value_at(g->groups[j].y, i - 1);
        double v1 = j == g->group ? b.y : w95_value_at(g->groups[j].y, i);

        if(!isfinite(v0) || !isfinite(v1) || !((v0 < 0 && v1 > 0) || (v0 > 0 && v1 < 0))){
            continue;
        }

        double t = fabs(v0) > fabs(v1) ? 1 / (1 + fabs(v1 / v0)) : fabs(v0 / v1) / (1 + fabs(v0 / v1));
        long double slope = j == g->group ? 0 : fabsl((long double)v1 - v0);
        cuts[count++] = (s_w95_area_crossing){t, slope, j == g->group};
        up -= (1 - t) * slope;
        down += (1 - t) * slope;
    }

    qsort(cuts, count, sizeof(*cuts), w95_data_area_order);
    double previous_t = 0, previous_v = a.y, previous_x = a.x;
    double shift_a = offset ? offset[i - 1] : 0, shift_b = offset ? offset[i] : 0;
    bool below = a.y < 0 || (a.y == 0 && b.y < 0);

    for(size_t j = 0; j <= count; ++j){
        double t = j == count ? 1 : cuts[j].t, dt = t - previous_t;
        double x = w95_data_lerp(a.x, b.x, t);
        double value = j < count && cuts[j].own ? 0 : w95_data_lerp(a.y, b.y, t);
        double start = (double)(below ? negative : positive) + w95_data_lerp(shift_a, shift_b, previous_t);
        positive += up * dt;
        negative += down * dt;
        double end = (double)(below ? negative : positive) + w95_data_lerp(shift_a, shift_b, t);

        if(dt > 0){
            w95_data_area_slice(ctx, s, w95_data_point(previous_x, start + previous_v), w95_data_point(x, end + value), start, end, fit);
        }

        if(j < count){
            up += cuts[j].slope_change;
            down -= cuts[j].slope_change;

            if(cuts[j].own){
                below = b.y < 0;
            }
        }

        previous_x = x;
        previous_t = t;
        previous_v = value;
    }
}

/*========================================================================*/

static void w95_data_stack_area(s_w95 *ctx, const s_w95_series *s, const void *payload, bool fit){
    const s_w95_group_item *g = payload;
    s_w95_stack_row *sums = w95_data_stack(ctx, g, fit);
    s_w95_stack *stack = (void *)(ctx->plot.arena + g->stack);
    double *offset = g->baseline == W95_STACK_ZERO ? NULL : (void *)(ctx->plot.arena + stack->baseline_offset);

    if(offset && !stack->baseline_ready){
        s_w95_series_view **views = (void *)(ctx->plot.arena + stack->view_offset);
        size_t active = 0, order = 0;
        memset(offset, 0, stack->rows * sizeof(*offset));

        for(size_t j = 0; j < g->count; ++j){
            active += !views[j]->hidden;
        }

        for(size_t j = 0; j < g->count; ++j){
            if(views[j]->hidden){
                continue;
            }

            double weight = g->baseline == W95_STACK_CENTER ? 0.5 : 1 - ((double)order + 0.5) / (double)active;
            ++order;

            for(size_t i = 0; i < stack->rows; ++i){
                double v = w95_value_at(g->groups[j].y, i);

                if(isfinite(v)){
                    offset[i] -= weight * v;
                }
            }
        }

        stack->baseline_ready = true;
    }

    const uint8_t *crossings = ctx->plot.arena + stack->crossing_offset;
    s_w95_area_crossing *cuts = NULL;
    s_w95_point previous = {NAN, NAN};

    for(size_t i = 0; i < stack->rows; ++i){
        s_w95_point p = w95_xy_at(g->groups[g->group], i);
        double shift = offset ? offset[i] : 0;
        double base = (p.y < 0 ? sums[i].negative : sums[i].positive) + shift;
        s_w95_point top = {p.x, base + p.y}, bottom = {p.x, base};
        ++ctx->plot.metrics.processed;

        if(!isfinite(p.x) || !isfinite(p.y) || !isfinite(top.y) || !isfinite(base)){
            previous.x = NAN;
            continue;
        }

        size_t before = ctx->vertex_count;

        if(isfinite(previous.x)){
            bool changes_sign = (previous.y > 0 && p.y < 0) || (previous.y < 0 && p.y > 0);

            if(changes_sign || crossings[i]){
                if(!cuts){
                    if(g->group >= SIZE_MAX / sizeof(*cuts)){
                        return;
                    }

                    cuts = w95_plot_scratch(ctx, (g->group + 1) * sizeof(*cuts));

                    if(!cuts){
                        return;
                    }
                }

                w95_data_signed_area(ctx, s, g, stack, i, cuts, previous, p, sums, offset, fit);
            }else if(!fit || previous.y == 0 || p.y == 0){
                bool below = previous.y < 0 || p.y < 0;
                double left = (below ? sums[i - 1].negative : sums[i - 1].positive) + (offset ? offset[i - 1] : 0);
                double right = (below ? sums[i].negative : sums[i].positive) + shift;
                w95_data_area_slice(ctx, s, w95_data_point(previous.x, left + previous.y), w95_data_point(p.x, right + p.y), left, right, fit);
            }
        }

        if(fit){
            w95_plot_fit_point(ctx, bottom);
            w95_plot_fit_point(ctx, top);
        }else if(ctx->vertex_count > before || w95_data_visible(ctx, top, bottom)){
            ++ctx->plot.metrics.visible;
            w95_plot_nearest(ctx, top);
        }

        previous = p;
    }
}

/*========================================================================*/

static bool w95_data_register_groups(s_w95 *ctx, const s_w95_series *series, const s_w95_xy *groups, size_t count, double width, bool stacked, bool horizontal, bool area, e_w95_stack_base baseline){
    if(!ctx || !ctx->plot.active || ctx->plot.replay || !series || !groups || !isfinite(width) || width <= 0){
        return false;
    }

    size_t used = ctx->plot.used, first = ctx->plot.count;
    size_t work = 0, views = 0;

    if(stacked){
        size_t rows = 0;

        for(size_t i = 0; i < count; ++i){
            if(area && groups[i].y.count != groups[0].y.count){
                return false;
            }

            if(groups[i].y.count > rows){
                rows = groups[i].y.count;
            }
        }

        work = w95_data_slots(ctx, 1, sizeof(s_w95_stack));
        views = w95_data_slots(ctx, count, sizeof(s_w95_series_view *));
        size_t values = w95_data_slots(ctx, rows, sizeof(s_w95_stack_row));

        size_t offsets = baseline == W95_STACK_ZERO ? 0 : w95_data_slots(ctx, rows, sizeof(double));

        size_t crossings = area ? w95_data_slots(ctx, rows, sizeof(uint8_t)) : 0;

        if(work == SIZE_MAX || views == SIZE_MAX || values == SIZE_MAX || offsets == SIZE_MAX || crossings == SIZE_MAX){
            ctx->plot.used = used;
            return false;
        }

        s_w95_stack *stack = (void *)(ctx->plot.arena + work);
        *stack = (s_w95_stack){.next = SIZE_MAX, .rows = rows, .view_offset = views, .row_offset = values, .baseline_offset = offsets, .crossing_offset = crossings};
    }

    for(size_t i = 0; i < count; ++i){
        s_w95_group_item item = {groups, i, count, work, width, stacked, horizontal, baseline};

        if(!w95_plot_register(ctx, series[i], area ? w95_data_stack_area : w95_data_group, &item, sizeof(item))){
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

bool w95_plot_bar_groups(s_w95 *ctx, const s_w95_series *series, const s_w95_xy *groups, size_t count, double width, bool stacked, bool horizontal){
    return w95_data_register_groups(ctx, series, groups, count, width, stacked, horizontal, false, W95_STACK_ZERO);
}

/*========================================================================*/

bool w95_plot_stackplot(s_w95 *ctx, const s_w95_series *series, const s_w95_xy *layers, size_t count, e_w95_stack_base baseline){
    return (unsigned)baseline <= W95_STACK_WIGGLE && w95_data_register_groups(ctx, series, layers, count, 1, true, false, true, baseline);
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
                w95_plot_vertical_text(ctx, (int)x0, (int)y0, item->text, s->color);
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

//<----- include cells touching the viewport edge, using the same interpolation as painting.
static size_t w95_grid_bound(double first, double last, size_t count, double value, bool end){
    if(value < first){
        return 0;
    }
    if(value > last){
        return count;
    }

    size_t lo = 0, hi = count;

    while(lo < hi){
        size_t mid = lo + (hi - lo) / 2;
        size_t edge = end ? mid : mid + 1;
        double position = w95_data_lerp(first, last, (double)edge / (double)count);

        if(end ? position <= value : position < value){
            lo = mid + 1;
        }else{
            hi = mid;
        }
    }

    return lo;
}

/*========================================================================*/

static void w95_data_grid(s_w95 *ctx, const s_w95_series *s, const void *payload, bool fit){
    const s_w95_grid_item *g = payload;
    s_w95_point a = g->low, b = g->high;

    if(fit){
        w95_plot_fit_point(ctx, a);
        w95_plot_fit_point(ctx, b);
        return;
    }

    s_w95_range xr = w95_plot_range(ctx, false, s->x_axis), yr = w95_plot_range(ctx, true, s->y_axis);

    size_t first_col = w95_grid_bound(a.x, b.x, g->cols, xr.min, false);
    size_t end_col = w95_grid_bound(a.x, b.x, g->cols, xr.max, true);
    size_t first_row = w95_grid_bound(-b.y, -a.y, g->rows, -yr.max, false);
    size_t end_row = w95_grid_bound(-b.y, -a.y, g->rows, -yr.min, true);

    if(first_col == end_col || first_row == end_row){
        return;
    }

    s_w95_range scale = g->colors;

    if(!(scale.max > scale.min)){
        size_t count = g->rows * g->cols;
        scale = (s_w95_range){INFINITY, -INFINITY};

        for(size_t i = 0; i < count; ++i){
            double value = w95_value_at(g->cells, i);

            if(isfinite(value)){
                scale.min = fmin(scale.min, value);
                scale.max = fmax(scale.max, value);
            }
        }

        ctx->plot.metrics.processed += count;
    }

    for(size_t row = first_row; row < end_row; ++row){
        double top = w95_data_lerp(b.y, a.y, (double)row / (double)g->rows);
        double bottom = w95_data_lerp(b.y, a.y, (double)(row + 1) / (double)g->rows);

        for(size_t col = first_col; col < end_col; ++col){
            double left = w95_data_lerp(a.x, b.x, (double)col / (double)g->cols);
            double right = w95_data_lerp(a.x, b.x, (double)(col + 1) / (double)g->cols);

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
    bool prepared;
    size_t count;
    size_t offset;
} s_w95_hist_item;

/*========================================================================*/

static double w95_hist_x(const void *ptr, size_t i){
    return w95_data_x(*(const s_w95_xy *)ptr, i);
}

/*========================================================================*/

static bool w95_hist_setup(s_w95 *ctx, s_w95_values v, s_w95_range *range, int *bins){
    bool automatic = !(range->min < range->max && isfinite(range->min) && isfinite(range->max));

    if(automatic || *bins <= 0){
        s_w95_summary summary = w95_summarize(v);
        ctx->plot.metrics.processed += v.count;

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

static double w95_hist_accumulate(s_w95 *ctx, const s_w95_hist_item *h, s_w95_values xs, double *bins){
    memset(bins, 0, h->count * sizeof(*bins));
    size_t included = 0, below = 0;
    bool use_outliers = (h->flags & W95_HIST_INCLUDE_OUTLIERS) != 0;

    for(size_t i = 0; i < xs.count; ++i){
        double x = w95_value_at(xs, i);
        double y = h->two ? w95_value_at(h->data.y, i) : 0;
        ++ctx->plot.metrics.processed;

        if(!isfinite(x) || !isfinite(y)){
            continue;
        }

        int ix = w95_hist_bin(x, h->x, h->xbins);
        int iy = h->two ? w95_hist_bin(y, h->y, h->ybins) : 0;

        if(ix >= 0 && iy >= 0){
            size_t row = (size_t)(h->ybins - 1 - iy);
            ++bins[row * (size_t)h->xbins + (size_t)ix];
            ++included;
        }else if(use_outliers){
            ++included;
            below += x < h->x.min;
        }
    }

    long double size = ((long double)h->x.max - h->x.min) / h->xbins;

    if(h->two){
        size *= ((long double)h->y.max - h->y.min) / h->ybins;
    }

    bool cumulative = !h->two && (h->flags & W95_HIST_CUMULATIVE);
    double running = (double)below;
    double peak = 0;

    for(size_t i = 0; i < h->count; ++i){
        if(cumulative){
            running += bins[i];
            bins[i] = running;
        }

        if((h->flags & W95_HIST_DENSITY) && included){
            bins[i] = (double)((long double)bins[i] / (long double)included / (cumulative ? 1.0L : size));
        }

        peak = fmax(peak, bins[i]);
    }

    return peak;
}

/*========================================================================*/

static void w95_hist_bars(s_w95 *ctx, const s_w95_series *series, const double *heights, size_t count, s_w95_range domain, const double *edges, bool horizontal){
    double left = edges ? edges[0] : domain.min;

    for(size_t i = 0; i < count; ++i){
        double right = edges ? edges[i + 1] : w95_data_lerp(domain.min, domain.max, (double)(i + 1) / (double)count);
        s_w95_point a = w95_data_orient(left, 0, horizontal);
        s_w95_point b = w95_data_orient(right, heights[i], horizontal);

        if(isfinite(heights[i]) && w95_data_visible(ctx, a, b)){
            w95_data_box(ctx, series, a, b, false, series->fill);
            w95_plot_nearest(ctx, w95_data_orient(w95_data_lerp(left, right, .5), heights[i], horizontal));
            ++ctx->plot.metrics.visible;
        }

        left = right;
    }
}

/*========================================================================*/

static void w95_data_histogram(s_w95 *ctx, const s_w95_series *s, const void *payload, bool fit){
    //<----- the registered payload belongs to this plot and retains automatic domains between passes.
    s_w95_hist_item *h = (s_w95_hist_item *)payload;
    s_w95_values xs = h->two ? (s_w95_values){.data = &h->data, .count = h->data.y.count, .get = w95_hist_x} : h->data.y;
    s_w95_plot_engine *p = &ctx->plot;

    if(!h->prepared){
        h->prepared = true;

        if(w95_hist_setup(ctx, xs, &h->x, &h->xbins) && (!h->two || w95_hist_setup(ctx, h->data.y, &h->y, &h->ybins)) && (size_t)h->xbins <= SIZE_MAX / sizeof(double) / (size_t)h->ybins){
            h->count = (size_t)h->xbins * (size_t)h->ybins;
        }
    }

    if(!h->count){
        return;
    }
    if(h->two && fit){
        w95_plot_fit_point(ctx, w95_data_point(h->x.min, h->y.min));
        w95_plot_fit_point(ctx, w95_data_point(h->x.max, h->y.max));
        return;
    }

    double *bins;
    double peak = 0;
    bool horizontal = (h->flags & W95_HIST_HORIZONTAL) != 0;

    if(fit){
        //<----- preserve fitted one-dimensional bins while other submitted items use plot scratch.
        if(h->count > SIZE_MAX - p->hist_used){
            ctx->error = "histogram bin capacity exceeded";
            return;
        }

        size_t end = p->hist_used + h->count;
        p->hist_bins = w95_grow(ctx, p->hist_bins, end, &p->hist_cap, sizeof(*bins));

        if(end > p->hist_cap){
            return;
        }

        h->offset = p->hist_used;
        p->hist_used = end;
        peak = w95_hist_accumulate(ctx, h, xs, p->hist_bins + h->offset);
        w95_plot_fit_point(ctx, w95_data_orient(h->x.min, 0, horizontal));
        w95_plot_fit_point(ctx, w95_data_orient(h->x.max, peak, horizontal));
        return;
    }

    if(h->offset != SIZE_MAX){
        bins = p->hist_bins + h->offset;
    }else{
        bins = w95_plot_scratch(ctx, h->count * sizeof(*bins));

        if(!bins){
            return;
        }

        peak = w95_hist_accumulate(ctx, h, xs, bins);
    }

    if(h->two){
        s_w95_grid_item grid = {w95_values(bins, h->count), (size_t)h->ybins, (size_t)h->xbins, {h->x.min, h->y.min}, {h->x.max, h->y.max}, {0, peak > 0 ? peak : 1}, false, {0}};
        w95_data_grid(ctx, s, &grid, false);
    }else{
        w95_hist_bars(ctx, s, bins, h->count, h->x, NULL, horizontal);
    }
}

/*========================================================================*/

bool w95_plot_histogram(s_w95 *ctx, s_w95_series series, s_w95_values values, int bins, s_w95_range domain, unsigned flags){
    s_w95_hist_item h = {.data.y = values, .xbins = bins, .ybins = 1, .x = domain, .flags = flags, .offset = SIZE_MAX};

    return w95_plot_register(ctx, series, w95_data_histogram, &h, sizeof(h));
}

/*========================================================================*/

bool w95_plot_histogram2d(s_w95 *ctx, s_w95_series series, s_w95_xy data, int xbins, int ybins, s_w95_range x, s_w95_range y, unsigned flags){
    s_w95_hist_item h = {.data = data, .xbins = xbins, .ybins = ybins, .x = x, .y = y, .flags = flags, .two = true, .offset = SIZE_MAX};

    return w95_plot_register(ctx, series, w95_data_histogram, &h, sizeof(h));
}

typedef struct{
    s_w95_point p;
    double z;
} s_w95_field_vertex;

typedef enum{
    W95_FIELD_CONTOUR,
    W95_FIELD_BANDS,
    W95_FIELD_FACES,
    W95_FIELD_EDGES
} e_w95_field_mode;

typedef struct{
    s_w95_field_grid grid;
    s_w95_tri_mesh mesh;
    s_w95_values values;
    s_w95_values levels;
    s_w95_range colors;
    e_w95_field_mode mode;
    bool per_vertex;
    bool outlines;
} s_w95_field_item;

/*========================================================================*/

static bool w95_field_view(s_w95_values v, size_t needed){
    return (v.data || v.get) && v.count >= needed && (!v.capacity || v.count <= v.capacity);
}

/*========================================================================*/

static bool w95_field_xy(s_w95_xy xy){
    return xy.y.count && w95_field_view(xy.y, xy.y.count) && (!(xy.x.data || xy.x.get || xy.x.count) || w95_field_view(xy.x, xy.y.count));
}

/*========================================================================*/

static bool w95_field_grid_valid(s_w95_field_grid g){
    if(g.cols < 2 || g.rows < 2 || g.rows > SIZE_MAX / g.cols){
        return false;
    }

    if(g.curvilinear){
        return w95_field_view(g.x, g.cols * g.rows) && w95_field_view(g.y, g.cols * g.rows);
    }

    return (!(g.x.data || g.x.get || g.x.count) || w95_field_view(g.x, g.cols)) && (!(g.y.data || g.y.get || g.y.count) || w95_field_view(g.y, g.rows));
}

/*========================================================================*/

static double w95_field_axis(s_w95_values axis, size_t i){
    return axis.count ? w95_value_at(axis, i) : (double)i;
}

/*========================================================================*/

static s_w95_point w95_field_node(s_w95_field_grid g, size_t i){
    if(g.curvilinear){
        return (s_w95_point){w95_value_at(g.x, i), w95_value_at(g.y, i)};
    }

    return (s_w95_point){w95_field_axis(g.x, i % g.cols), w95_field_axis(g.y, i / g.cols)};
}

/*========================================================================*/

static s_w95_field_vertex w95_field_mix(s_w95_field_vertex a, s_w95_field_vertex b, double t){
    return (s_w95_field_vertex){{w95_data_lerp(a.p.x, b.p.x, t), w95_data_lerp(a.p.y, b.p.y, t)}, w95_data_lerp(a.z, b.z, t)};
}

/*========================================================================*/

static s_w95_field_vertex w95_field_cut(s_w95_field_vertex a, s_w95_field_vertex b, double level){
    if(a.z > b.z){
        s_w95_field_vertex swap = a;
        a = b;
        b = swap;
    }

    s_w95_field_vertex p = w95_field_mix(a, b, w95_axis_fraction((s_w95_range){a.z, b.z}, level));
    p.z = level;

    return p;
}

/*========================================================================*/

static size_t w95_field_lower(s_w95_values levels, double z){
    size_t a = 0, b = levels.count;

    while(a < b){
        size_t mid = a + (b - a) / 2;

        if(w95_value_at(levels, mid) < z){
            a = mid + 1;
        }else{
            b = mid;
        }
    }

    return a;
}

/*========================================================================*/

static s_w95_color w95_field_color(s_w95 *ctx, const s_w95_series *series, double t){
    s_w95_color ink = w95_plot_color(ctx, fmin(1.0, fmax(0.0, t)));
    double opacity = series->opacity > 0 ? fmin(1.0, series->opacity) : 1.0;

    return (ink & ~255u) | (uint32_t)((ink & 255u) * opacity);
}

/*========================================================================*/

static int w95_field_clip(const s_w95_field_vertex *src, int count, double level, bool lower, s_w95_field_vertex *dst){
    int n = 0;
    s_w95_field_vertex a = src[count - 1];

    for(int i = 0; i < count; ++i){
        s_w95_field_vertex b = src[i];
        bool in_a = lower ? a.z >= level : a.z <= level;
        bool in_b = lower ? b.z >= level : b.z <= level;

        if(in_a != in_b && a.z != level && b.z != level){
            dst[n++] = w95_field_cut(a, b, level);
        }

        if(in_b){
            dst[n++] = b;
        }

        a = b;
    }

    return n;
}

/*========================================================================*/

static void w95_field_contour_tri(s_w95 *ctx, const s_w95_series *s, const s_w95_field_item *item, s_w95_field_vertex a, s_w95_field_vertex b, s_w95_field_vertex c){
    s_w95_field_vertex tri[] = {a, b, c};
    double low = fmin(a.z, fmin(b.z, c.z)), high = fmax(a.z, fmax(b.z, c.z));
    s_w95_values levels = item->levels;
    size_t start = w95_field_lower(levels, low);

    if(item->mode == W95_FIELD_BANDS && start){
        --start;
    }

    for(size_t i = start; i < levels.count; ++i){
        double level = w95_value_at(levels, i);

        if(level > high){
            break;
        }

        if(item->mode == W95_FIELD_BANDS){
            if(i == levels.count - 1){
                break;
            }

            double top = w95_value_at(levels, i + 1);

            if(top < low || (top == low && i + 2 < levels.count)){
                continue;
            }

            s_w95_field_vertex first[5], polygon[6];
            int n = w95_field_clip(tri, 3, level, true, first);
            n = n >= 3 ? w95_field_clip(first, n, top, false, polygon) : 0;
            double t = levels.count == 2 ? .5 : (double)i / (double)(levels.count - 2);
            s_w95_color ink = w95_field_color(ctx, s, t);

            for(int j = 2; j < n; ++j){
                w95_plot_triangle(ctx, polygon[0].p, polygon[j - 1].p, polygon[j].p, ink);
            }
        }else{
            s_w95_point cross[2];
            int n = 0;

            for(int j = 0; j < 3; ++j){
                s_w95_field_vertex p = tri[j], q = tri[(j + 1) % 3];

                if((p.z < level) != (q.z < level)){
                    cross[n++] = w95_field_cut(p, q, level).p;
                }
            }

            if(n == 2 && (cross[0].x != cross[1].x || cross[0].y != cross[1].y)){
                w95_data_stroke(ctx, s, cross[0], cross[1]);
            }
        }
    }
}

/*========================================================================*/

static void w95_field_contour_quad(s_w95 *ctx, const s_w95_series *s, const s_w95_field_item *item, const s_w95_field_vertex *p){
    double scale = fmax(fmax(fabs(p[0].z), fabs(p[1].z)), fmax(fabs(p[2].z), fabs(p[3].z)));

    if(scale > 0){
        double a = p[0].z / scale, b = p[1].z / scale, c = p[2].z / scale, d = p[3].z / scale;
        double mixed = (a - b) + (c - d);

        if(mixed != 0){
            double x = (a - d) / mixed, y = (a - b) / mixed;

            if(x > 0 && x < 1 && y > 0 && y < 1){
                //<----- the bilinear saddle separates the two possible connections in an alternating cell.
                s_w95_field_vertex saddle = w95_field_mix(w95_field_mix(p[0], p[1], x), w95_field_mix(p[3], p[2], x), y);

                for(int k = 0; k < 4; ++k){
                    w95_field_contour_tri(ctx, s, item, p[k], p[(k + 1) % 4], saddle);
                }

                return;
            }
        }
    }

    w95_field_contour_tri(ctx, s, item, p[0], p[1], p[2]);
    w95_field_contour_tri(ctx, s, item, p[0], p[2], p[3]);
}

/*========================================================================*/

static void w95_field_faces(s_w95 *ctx, const s_w95_series *s, const void *payload, bool fit){
    const s_w95_field_item *item = payload;
    s_w95_field_grid grid = item->grid;
    bool indexed = item->mesh.indices != NULL;
    size_t count = indexed ? item->mesh.triangles : (grid.rows - 1) * (grid.cols - 1);
    int n = indexed ? 3 : 4;
    s_w95_range colors = item->colors;

    if(!fit && item->mode == W95_FIELD_FACES && !(isfinite(colors.min) && isfinite(colors.max) && colors.min < colors.max)){
        size_t values = item->per_vertex ? item->mesh.vertices.y.count : count;
        colors = (s_w95_range){DBL_MAX, -DBL_MAX};
        ctx->plot.metrics.processed += values;

        for(size_t i = 0; i < values; ++i){
            double v = w95_value_at(item->values, i);

            if(isfinite(v)){
                colors.min = fmin(colors.min, v);
                colors.max = fmax(colors.max, v);
            }
        }
    }

    for(size_t i = 0; i < count; ++i){
        size_t indices[4] = {0};

        if(indexed){
            for(int k = 0; k < n; ++k){
                indices[k] = item->mesh.indices[3 * i + (size_t)k];
            }
        }else{
            size_t base = i + i / (grid.cols - 1);
            indices[0] = base;
            indices[1] = base + 1;
            indices[2] = base + grid.cols + 1;
            indices[3] = base + grid.cols;
        }

        s_w95_field_vertex p[4];
        bool valid = true;
        s_w95_point low = {DBL_MAX, DBL_MAX}, high = {-DBL_MAX, -DBL_MAX};
        double face = item->mode == W95_FIELD_FACES && !item->per_vertex ? w95_value_at(item->values, i) : 0;
        ++ctx->plot.metrics.processed;

        for(int k = 0; k < n; ++k){
            size_t v = indices[k];

            if(indexed && v >= item->mesh.vertices.y.count){
                valid = false;
                break;
            }

            p[k].p = indexed ? w95_xy_at(item->mesh.vertices, v) : w95_field_node(grid, v);
            p[k].z = item->per_vertex ? w95_value_at(item->values, v) : face;

            if(!isfinite(p[k].p.x) || !isfinite(p[k].p.y) || !isfinite(p[k].z)){
                valid = false;
                break;
            }

            low.x = fmin(low.x, p[k].p.x);
            low.y = fmin(low.y, p[k].p.y);
            high.x = fmax(high.x, p[k].p.x);
            high.y = fmax(high.y, p[k].p.y);
        }

        if(!valid || low.x == high.x || low.y == high.y){
            continue;
        }

        //<----- normalize each coordinate span to keep the determinant bounded at extreme input scales.
        s_w95_range xr = {low.x, high.x}, yr = {low.y, high.y};
        double area = 0;

        for(int k = 0; k < n; ++k){
            s_w95_point a = p[k].p, b = p[(k + 1) % n].p;
            area += w95_axis_fraction(xr, a.x) * w95_axis_fraction(yr, b.y) - w95_axis_fraction(xr, b.x) * w95_axis_fraction(yr, a.y);
        }

        if(area == 0){
            continue;
        }

        if(fit){
            for(int k = 0; k < n; ++k){
                w95_plot_fit_point(ctx, p[k].p);
            }

            continue;
        }

        if(!w95_data_visible(ctx, low, high)){
            continue;
        }

        size_t before = ctx->vertex_count;

        if(item->mode == W95_FIELD_CONTOUR || item->mode == W95_FIELD_BANDS){
            if(indexed){
                w95_field_contour_tri(ctx, s, item, p[0], p[1], p[2]);
            }else{
                w95_field_contour_quad(ctx, s, item, p);
            }
        }else{
            if(item->mode == W95_FIELD_FACES){
                if(item->per_vertex){
                    face = w95_data_lerp(w95_data_lerp(p[0].z, p[1].z, .5), p[2].z, 1.0 / 3.0);
                }

                double t = colors.max > colors.min ? w95_axis_fraction(colors, face) : .5;
                s_w95_color ink = w95_field_color(ctx, s, t);
                w95_plot_triangle(ctx, p[0].p, p[1].p, p[2].p, ink);

                if(n == 4){
                    w95_plot_triangle(ctx, p[0].p, p[2].p, p[3].p, ink);
                }
            }

            if(item->outlines){
                for(int k = 0; k < n; ++k){
                    w95_data_stroke(ctx, s, p[k].p, p[(k + 1) % n].p);
                }
            }
        }

        if(ctx->vertex_count > before){
            ++ctx->plot.metrics.visible;

            for(int k = 0; k < n; ++k){
                w95_plot_nearest(ctx, p[k].p);
            }
        }
    }
}

/*========================================================================*/

static bool w95_field_register(s_w95 *ctx, s_w95_series series, s_w95_field_item item, bool indexed){
    size_t vertices, faces;

    if(indexed){
        if(!item.mesh.indices || !item.mesh.triangles || item.mesh.triangles > SIZE_MAX / (3 * sizeof(*item.mesh.indices)) || !w95_field_xy(item.mesh.vertices)){
            return false;
        }

        vertices = item.mesh.vertices.y.count;
        faces = item.mesh.triangles;
    }else{
        if(!w95_field_grid_valid(item.grid)){
            return false;
        }

        vertices = item.grid.rows * item.grid.cols;
        faces = (item.grid.rows - 1) * (item.grid.cols - 1);
    }

    if(item.mode != W95_FIELD_EDGES){
        size_t needed = item.per_vertex ? vertices : faces;

        if(!w95_field_view(item.values, needed)){
            return false;
        }
    }

    if(item.mode == W95_FIELD_CONTOUR || item.mode == W95_FIELD_BANDS){
        if(!w95_field_view(item.levels, item.mode == W95_FIELD_BANDS ? 2 : 1)){
            return false;
        }

        double previous = -INFINITY;

        for(size_t i = 0; i < item.levels.count; ++i){
            double level = w95_value_at(item.levels, i);

            if(!isfinite(level) || level <= previous){
                return false;
            }

            previous = level;
        }
    }

    return w95_plot_register(ctx, series, w95_field_faces, &item, sizeof(item));
}

/*========================================================================*/

bool w95_plot_contour(s_w95 *ctx, s_w95_series series, s_w95_field_grid grid, s_w95_values nodes, s_w95_values levels, bool filled){
    return w95_field_register(ctx, series, (s_w95_field_item){.grid = grid, .values = nodes, .levels = levels, .mode = filled ? W95_FIELD_BANDS : W95_FIELD_CONTOUR, .per_vertex = true}, false);
}

/*========================================================================*/

bool w95_plot_tricontour(s_w95 *ctx, s_w95_series series, s_w95_tri_mesh mesh, s_w95_values nodes, s_w95_values levels, bool filled){
    return w95_field_register(ctx, series, (s_w95_field_item){.mesh = mesh, .values = nodes, .levels = levels, .mode = filled ? W95_FIELD_BANDS : W95_FIELD_CONTOUR, .per_vertex = true}, true);
}

/*========================================================================*/

bool w95_plot_quadmesh(s_w95 *ctx, s_w95_series series, s_w95_field_grid grid, s_w95_values cells, s_w95_range colors, bool outlines){
    return w95_field_register(ctx, series, (s_w95_field_item){.grid = grid, .values = cells, .colors = colors, .mode = W95_FIELD_FACES, .outlines = outlines}, false);
}

/*========================================================================*/

bool w95_plot_triplot(s_w95 *ctx, s_w95_series series, s_w95_tri_mesh mesh){
    return w95_field_register(ctx, series, (s_w95_field_item){.mesh = mesh, .mode = W95_FIELD_EDGES, .outlines = true}, true);
}

/*========================================================================*/

bool w95_plot_tripcolor(s_w95 *ctx, s_w95_series series, s_w95_tri_mesh mesh, s_w95_values values, bool per_vertex, s_w95_range colors, bool outlines){
    return w95_field_register(ctx, series, (s_w95_field_item){.mesh = mesh, .values = values, .colors = colors, .mode = W95_FIELD_FACES, .per_vertex = per_vertex, .outlines = outlines}, true);
}

typedef struct{
    s_w95_xy origins;
    s_w95_values u;
    s_w95_values v;
    double scale;
    bool barbs;
} s_w95_vector_item;

/*========================================================================*/

static void w95_field_screen_stroke(s_w95 *ctx, const s_w95_series *s, s_w95_point a, s_w95_point b){
    w95_screen_segment(ctx, a, b, s->color, s->thickness, s->pattern);
}

/*========================================================================*/

static void w95_field_arrow(s_w95 *ctx, const s_w95_series *s, s_w95_point a, s_w95_point b){
    s_w95_point start, end;

    if(!w95_plot_pixels(ctx, a, &start.x, &start.y) || !w95_plot_pixels(ctx, b, &end.x, &end.y)){
        return;
    }

    double dx = end.x - start.x, dy = end.y - start.y;
    double length = hypot(dx, dy);

    if(!isfinite(length) || length == 0){
        return;
    }

    double head = fmin(length * .45, fmax(4, s->marker_size * 1.6));
    dx *= head / length;
    dy *= head / length;
    w95_field_screen_stroke(ctx, s, start, end);
    w95_field_screen_stroke(ctx, s, end, (s_w95_point){end.x - dx + .45 * dy, end.y - dy - .45 * dx});
    w95_field_screen_stroke(ctx, s, end, (s_w95_point){end.x - dx - .45 * dy, end.y - dy + .45 * dx});
}

/*========================================================================*/

static void w95_field_barb(s_w95 *ctx, const s_w95_series *s, s_w95_point p, double u, double v, double staff){
    s_w95_point origin;

    if(!w95_plot_pixels(ctx, p, &origin.x, &origin.y)){
        return;
    }

    double speed = hypot(u, v);
    int fives = (int)floor(fmin(500.0, speed) / 5 + .5);
    int flags = fives / 10, feathers = (fives % 10) / 2, half = fives % 2;

    if(!fives){
        double r = fmax(2.0, .13 * staff);
        s_w95_point last = {origin.x + r, origin.y};

        for(int i = 1; i <= 12; ++i){
            double angle = (6.283185307179586 / 12) * i;
            s_w95_point next = {origin.x + r * cos(angle), origin.y + r * sin(angle)};
            w95_field_screen_stroke(ctx, s, last, next);
            last = next;
        }

        return;
    }

    double mag = fmax(fabs(u), fabs(v));
    double dx = -u / mag, dy = v / mag;
    double norm = hypot(dx, dy);
    dx /= norm;
    dy /= norm;

    if(ctx->plot.axes[s->x_axis].spec.flags & W95_AXIS_INVERT){
        dx = -dx;
    }

    if(ctx->plot.axes[s->y_axis + 3].spec.flags & W95_AXIS_INVERT){
        dy = -dy;
    }

    s_w95_point end = {origin.x + dx * staff, origin.y + dy * staff};
    w95_field_screen_stroke(ctx, s, origin, end);
    double spacing = staff / fmax(7.0, 2 * flags + feathers + half + 1.0);
    double back = !flags && !feathers ? spacing : 0;

    for(int k = 0; k < flags + feathers + half; ++k){
        s_w95_point a = {end.x - dx * back, end.y - dy * back};
        bool flag = k < flags;
        double feather = (!flag && k >= flags + feathers ? .17 : .34) * staff;
        s_w95_point tip = {a.x - dy * feather + .4 * dx * feather, a.y + dx * feather + .4 * dy * feather};
        back += (flag ? 2 : 1) * spacing;

        if(flag){
            s_w95_point b = {end.x - dx * back, end.y - dy * back};
            s_w95_point pa, pb, pt;

            if(w95_plot_coords(ctx, a.x, a.y, &pa) && w95_plot_coords(ctx, b.x, b.y, &pb) && w95_plot_coords(ctx, tip.x, tip.y, &pt)){
                w95_plot_triangle(ctx, pa, pb, pt, s->color);
            }
        }else{
            w95_field_screen_stroke(ctx, s, a, tip);
        }
    }
}

/*========================================================================*/

static void w95_field_vectors(s_w95 *ctx, const s_w95_series *s, const void *payload, bool fit){
    const s_w95_vector_item *item = payload;

    for(size_t i = 0; i < item->origins.y.count; ++i){
        s_w95_point p = w95_xy_at(item->origins, i);
        double u = w95_value_at(item->u, i), v = w95_value_at(item->v, i);
        ++ctx->plot.metrics.processed;

        if(!isfinite(p.x) || !isfinite(p.y) || !isfinite(u) || !isfinite(v)){
            continue;
        }

        s_w95_point q = item->barbs ? p : (s_w95_point){fma(u, item->scale, p.x), fma(v, item->scale, p.y)};

        if(!isfinite(q.x) || !isfinite(q.y)){
            continue;
        }

        if(fit){
            w95_plot_fit_point(ctx, p);
            w95_plot_fit_point(ctx, q);
            continue;
        }

        size_t before = ctx->vertex_count;

        if(item->barbs){
            w95_field_barb(ctx, s, p, u, v, item->scale);
        }else if(w95_data_visible(ctx, p, q)){
            w95_field_arrow(ctx, s, p, q);
        }

        if(ctx->vertex_count > before){
            ++ctx->plot.metrics.visible;
            w95_plot_nearest(ctx, p);

            if(!item->barbs){
                w95_plot_nearest(ctx, q);
            }
        }
    }
}

/*========================================================================*/

static bool w95_field_vector_register(s_w95 *ctx, s_w95_series series, s_w95_vector_item item){
    if(!w95_field_xy(item.origins) || !w95_field_view(item.u, item.origins.y.count) || !w95_field_view(item.v, item.origins.y.count) || !isfinite(item.scale) || item.scale <= 0){
        return false;
    }

    return w95_plot_register(ctx, series, w95_field_vectors, &item, sizeof(item));
}

/*========================================================================*/

bool w95_plot_quiver(s_w95 *ctx, s_w95_series series, s_w95_xy origins, s_w95_values u, s_w95_values v, double scale){
    return w95_field_vector_register(ctx, series, (s_w95_vector_item){origins, u, v, scale, false});
}

/*========================================================================*/

bool w95_plot_barbs(s_w95 *ctx, s_w95_series series, s_w95_xy origins, s_w95_values u, s_w95_values v, double staff_pixels){
    if(staff_pixels > 512){
        return false;
    }

    return w95_field_vector_register(ctx, series, (s_w95_vector_item){origins, u, v, staff_pixels, true});
}

typedef struct{
    s_w95_field_grid grid;
    s_w95_values u;
    s_w95_values v;
    s_w95_xy seeds;
    double step;
    size_t max_steps;
    bool bidirectional;
} s_w95_stream_item;

/*========================================================================*/

static bool w95_field_axis_increasing(s_w95_values axis, size_t count){
    if(!axis.count){
        return true;
    }

    double previous = -INFINITY;

    for(size_t i = 0; i < count; ++i){
        double value = w95_value_at(axis, i);

        if(!isfinite(value) || value <= previous){
            return false;
        }

        previous = value;
    }

    return true;
}

/*========================================================================*/

static bool w95_field_interval(s_w95_values axis, size_t count, double value, size_t *index, double *fraction){
    if(!isfinite(value) || value < w95_field_axis(axis, 0) || value > w95_field_axis(axis, count - 1)){
        return false;
    }

    size_t a = 0, b = count - 1;

    while(b - a > 1){
        size_t mid = a + (b - a) / 2;

        if(w95_field_axis(axis, mid) <= value){
            a = mid;
        }else{
            b = mid;
        }
    }

    *index = a;
    *fraction = w95_axis_fraction((s_w95_range){w95_field_axis(axis, a), w95_field_axis(axis, b)}, value);

    return true;
}

/*========================================================================*/

static bool w95_field_sample(const s_w95_stream_item *item, s_w95_point p, s_w95_point *direction, size_t *col, size_t *row){
    s_w95_field_grid g = item->grid;
    double x, y;

    if(!w95_field_interval(g.x, g.cols, p.x, col, &x) || !w95_field_interval(g.y, g.rows, p.y, row, &y)){
        return false;
    }

    size_t base = *row * g.cols + *col;
    size_t indices[] = {base, base + 1, base + g.cols, base + g.cols + 1};
    double u[4], v[4];

    for(int i = 0; i < 4; ++i){
        u[i] = w95_value_at(item->u, indices[i]);
        v[i] = w95_value_at(item->v, indices[i]);

        if(!isfinite(u[i]) || !isfinite(v[i])){
            return false;
        }
    }

    double dx = w95_data_lerp(w95_data_lerp(u[0], u[1], x), w95_data_lerp(u[2], u[3], x), y);
    double dy = w95_data_lerp(w95_data_lerp(v[0], v[1], x), w95_data_lerp(v[2], v[3], x), y);
    double scale = fmax(fabs(dx), fabs(dy));

    if(!(scale > 0) || !isfinite(scale)){
        return false;
    }

    dx /= scale;
    dy /= scale;
    double norm = hypot(dx, dy);
    *direction = (s_w95_point){dx / norm, dy / norm};

    return true;
}

/*========================================================================*/

//<----- limit the step to the next grid line, advancing into the adjacent cell at an exact boundary.
static double w95_field_step_limit(s_w95_values axis, size_t index, double point, double delta, double limit){
    if(delta == 0){
        return limit;
    }

    if(delta > 0){
        ++index;
    }else if(index && point == w95_field_axis(axis, index)){
        --index;
    }

    double edge = w95_field_axis(axis, index);
    double distance = (edge - point) / delta;

    return fmax(0.0, fmin(limit, distance));
}

/*========================================================================*/

static double w95_field_step_size(s_w95_field_grid g, size_t col, size_t row, s_w95_point p, s_w95_point d, double sign, double limit){
    double h = w95_field_step_limit(g.x, col, p.x, sign * d.x, limit);

    return w95_field_step_limit(g.y, row, p.y, sign * d.y, h);
}

/*========================================================================*/

static void w95_field_trace(s_w95 *ctx, const s_w95_series *s, const s_w95_stream_item *item, s_w95_point p, double sign){
    for(size_t i = 0; i < item->max_steps; ++i){
        s_w95_point start, middle, finish;
        size_t col, row, mid_col, mid_row;
        ++ctx->plot.metrics.processed;

        if(!w95_field_sample(item, p, &start, &col, &row)){
            break;
        }

        double h = w95_field_step_size(item->grid, col, row, p, start, sign, item->step);
        s_w95_point mid = {fma(.5 * h * sign, start.x, p.x), fma(.5 * h * sign, start.y, p.y)};

        if(!(h > 0) || !w95_field_sample(item, mid, &middle, &mid_col, &mid_row)){
            break;
        }

        h = w95_field_step_size(item->grid, col, row, p, middle, sign, h);
        s_w95_point q = {fma(h * sign, middle.x, p.x), fma(h * sign, middle.y, p.y)};

        if((p.x == q.x && p.y == q.y) || !w95_field_sample(item, q, &finish, &mid_col, &mid_row)){
            break;
        }

        if(w95_data_visible(ctx, p, q)){
            size_t before = ctx->vertex_count;
            w95_data_stroke(ctx, s, p, q);

            if(ctx->vertex_count > before){
                ++ctx->plot.metrics.visible;
                w95_plot_nearest(ctx, q);
            }
        }

        p = q;
    }
}

/*========================================================================*/

static void w95_field_streams(s_w95 *ctx, const s_w95_series *s, const void *payload, bool fit){
    const s_w95_stream_item *item = payload;
    s_w95_field_grid g = item->grid;

    if(fit){
        w95_plot_fit_point(ctx, w95_field_node(g, 0));
        w95_plot_fit_point(ctx, w95_field_node(g, g.rows * g.cols - 1));
        return;
    }

    for(size_t i = 0; i < item->seeds.y.count; ++i){
        s_w95_point seed = w95_xy_at(item->seeds, i);
        w95_field_trace(ctx, s, item, seed, 1);

        if(item->bidirectional){
            w95_field_trace(ctx, s, item, seed, -1);
        }
    }
}

/*========================================================================*/

bool w95_plot_streamlines(s_w95 *ctx, s_w95_series series, s_w95_field_grid grid, s_w95_values u, s_w95_values v, s_w95_xy seeds, double step, size_t max_steps, bool bidirectional){
    if(!w95_field_grid_valid(grid) || grid.curvilinear || !w95_field_xy(seeds) || !isfinite(step) || step <= 0 || !max_steps){
        return false;
    }

    size_t nodes = grid.rows * grid.cols;

    if(!w95_field_view(u, nodes) || !w95_field_view(v, nodes) || !w95_field_axis_increasing(grid.x, grid.cols) || !w95_field_axis_increasing(grid.y, grid.rows)){
        return false;
    }

    s_w95_stream_item item = {grid, u, v, seeds, step, max_steps > 4096 ? 4096 : max_steps, bidirectional};

    return w95_plot_register(ctx, series, w95_field_streams, &item, sizeof(item));
}

typedef struct{
    s_w95_point3 target;
    double ca;
    double sa;
    double ce;
    double se;
} s_w95_spatial_basis;

typedef struct{
    s_w95_camera3 camera;
    size_t layer_offset;
    size_t count;
    size_t edge_offset;
    bool columns;
} s_w95_spatial_scene;

typedef enum{
    W95_SPATIAL_DOT,
    W95_SPATIAL_EDGE,
    W95_SPATIAL_VECTOR,
    W95_SPATIAL_TRIANGLE
} e_w95_spatial_primitive;

typedef struct{
    s_w95_point3 p[3];
    double depth;
    uint64_t sequence;
    size_t next;
    size_t pending;
    size_t pivot;
    int plane;
    s_w95_color color;
    e_w95_spatial_primitive kind;
} s_w95_spatial_primitive;

typedef struct{
    s_w95 *ctx;
    const s_w95_series *series;
    s_w95_spatial_basis basis;
    uint64_t *edges;
    s_w95_spatial_primitive *items;
    size_t count;
    int plane;
    bool columns;
    bool fit;
    bool failed;
} s_w95_spatial_draw;

/*========================================================================*/

static bool w95_spatial_finite(s_w95_point3 p){
    return isfinite(p.x) && isfinite(p.y) && isfinite(p.z);
}

/*========================================================================*/

static s_w95_spatial_basis w95_spatial_basis(s_w95_camera3 camera){
    return (s_w95_spatial_basis){camera.target, cos(camera.azimuth), sin(camera.azimuth), cos(camera.elevation), sin(camera.elevation)};
}

/*========================================================================*/

static bool w95_spatial_project(const s_w95_spatial_basis *b, s_w95_point3 p, s_w95_point *xy, double *depth){
    double x = p.x - b->target.x, y = p.y - b->target.y, z = p.z - b->target.z;
    double ground = b->sa * x - b->ca * y;
    s_w95_point plane = {b->ca * x + b->sa * y, b->ce * z - b->se * ground};
    double depth_value = b->ce * ground + b->se * z;

    if(!isfinite(plane.x) || !isfinite(plane.y) || !isfinite(depth_value)){
        return false;
    }

    *xy = plane;

    if(depth){
        *depth = depth_value;
    }

    return true;
}

/*========================================================================*/

bool w95_project3(s_w95_camera3 camera, s_w95_point3 point, s_w95_point *projected, double *depth){
    if(!projected || !isfinite(camera.azimuth) || !isfinite(camera.elevation)){
        return false;
    }

    s_w95_spatial_basis basis = w95_spatial_basis(camera);

    return w95_spatial_project(&basis, point, projected, depth);
}

/*========================================================================*/

static int w95_spatial_order(const void *left, const void *right){
    const s_w95_spatial_primitive *a = left, *b = right;

    if(a->depth != b->depth){
        return a->depth < b->depth ? -1 : 1;
    }

    return (a->sequence > b->sequence) - (a->sequence < b->sequence);
}

/*========================================================================*/

static int w95_spatial_vertices(e_w95_spatial_primitive kind){
    return kind == W95_SPATIAL_TRIANGLE ? 3 : kind == W95_SPATIAL_DOT ? 1 : 2;
}

/*========================================================================*/

static bool w95_spatial_append(s_w95_spatial_draw *draw, s_w95_spatial_primitive item){
    if(draw->count >= SIZE_MAX / sizeof(item)){
        draw->ctx->error = "spatial geometry capacity exceeded";
        draw->failed = true;
        return false;
    }

    draw->items = w95_plot_scratch(draw->ctx, (draw->count + 1u) * sizeof(item));

    if(!draw->items){
        draw->failed = true;
        return false;
    }

    draw->items[draw->count++] = item;

    return true;
}

/*========================================================================*/

static void w95_spatial_emit(s_w95_spatial_draw *draw, e_w95_spatial_primitive kind, const s_w95_point3 *v, s_w95_color color){
    int n = w95_spatial_vertices(kind);
    s_w95_spatial_primitive item = {.kind = kind, .color = color, .sequence = draw->count, .plane = draw->plane};
    s_w95_point xy[3];

    if(draw->failed){
        return;
    }

    for(int k = 0; k < n; ++k){
        double depth;

        if(!w95_spatial_project(&draw->basis, v[k], &xy[k], &depth)){
            return;
        }

        item.depth += depth / n;
        item.p[k] = draw->columns ? v[k] : (s_w95_point3){xy[k].x, xy[k].y, depth};
    }

    if(draw->fit){
        for(int k = 0; k < n; ++k){
            w95_plot_fit_point(draw->ctx, xy[k]);
        }

        return;
    }

    if(kind == W95_SPATIAL_VECTOR || kind == W95_SPATIAL_EDGE){
        item.p[2] = v[0];
    }

    w95_spatial_append(draw, item);
}

/*========================================================================*/

static void w95_spatial_arrowhead(s_w95 *ctx, const s_w95_series *s, s_w95_point a, s_w95_point b, s_w95_color ink){
    if(!w95_plot_pixels(ctx, a, &a.x, &a.y) || !w95_plot_pixels(ctx, b, &b.x, &b.y)){
        return;
    }

    double dx = b.x - a.x, dy = b.y - a.y;
    double length = hypot(dx, dy);

    if(!isfinite(length) || length < 1.0){
        return;
    }

    double head = fmin(length * 0.6, fmax(5.0, s->marker_size * 1.75));
    dx = dx / length * head;
    dy = dy / length * head;

    for(int side = -1; side <= 1; side += 2){
        s_w95_point tip = {b.x - dx + side * 0.4 * dy, b.y - dy - side * 0.4 * dx};
        w95_screen_segment(ctx, b, tip, ink, s->thickness, W95_PATTERN_SOLID);
    }
}

/*========================================================================*/

static void w95_spatial_paint_item(s_w95_spatial_draw *draw, const s_w95_spatial_primitive *item){
    s_w95 *ctx = draw->ctx;
    const s_w95_series *s = draw->series;
    s_w95_point p[3];
    int n = w95_spatial_vertices(item->kind);

    for(int k = 0; k < n; ++k){
        if(draw->columns){
            if(!w95_spatial_project(&draw->basis, item->p[k], &p[k], NULL)){
                return;
            }
        }else{
            p[k] = (s_w95_point){item->p[k].x, item->p[k].y};
        }
    }

    size_t before = ctx->vertex_count;

    switch(item->kind){
        case W95_SPATIAL_DOT:
            w95_plot_marker(ctx, p[0], item->color, s->marker_size, s->marker ? s->marker : W95_MARKER_CIRCLE);
            break;
        case W95_SPATIAL_EDGE:
        case W95_SPATIAL_VECTOR:{
            s_w95_point tail = p[0];

            if(draw->columns){
                w95_spatial_project(&draw->basis, item->p[2], &tail, NULL);
            }

            s_w95_point a = p[0], b = p[1], origin = tail;
            bool continued = (s->pattern == W95_PATTERN_DASH || s->pattern == W95_PATTERN_DOT) && (tail.x != a.x || tail.y != a.y);

            if(continued && w95_plot_pixels(ctx, a, &a.x, &a.y) && w95_plot_pixels(ctx, b, &b.x, &b.y) && w95_plot_pixels(ctx, origin, &origin.x, &origin.y)){
                w95_screen_segment_from(ctx, a, b, item->color, s->thickness, s->pattern, origin);
            }else{
                w95_plot_segment(ctx, p[0], p[1], item->color, s->thickness, s->pattern);
            }

            if(item->kind == W95_SPATIAL_VECTOR){
                w95_spatial_arrowhead(ctx, s, tail, p[1], item->color);
            }

            break;
        }
        case W95_SPATIAL_TRIANGLE:
            w95_plot_triangle(ctx, p[0], p[1], p[2], item->color);
            break;
    }

    if(ctx->vertex_count > before){
        ++ctx->plot.metrics.visible;

        for(int k = 0; k < n; ++k){
            w95_plot_nearest(ctx, p[k]);
        }
    }
}

/*========================================================================*/

static double w95_spatial_component(s_w95_point3 p, int axis){
    return axis == 1 ? p.x : axis == 2 ? p.y : p.z;
}

/*========================================================================*/

static s_w95_point3 w95_spatial_plane_cut(s_w95_point3 a, s_w95_point3 b, int axis, double plane){
    double t = w95_axis_fraction((s_w95_range){w95_spatial_component(a, axis), w95_spatial_component(b, axis)}, plane);
    s_w95_point3 p = {w95_data_lerp(a.x, b.x, t), w95_data_lerp(a.y, b.y, t), w95_data_lerp(a.z, b.z, t)};

    if(axis == 1){
        p.x = plane;
    }else if(axis == 2){
        p.y = plane;
    }else{
        p.z = plane;
    }

    return p;
}

/*========================================================================*/

//<----- a value of two identifies a primitive that straddles the partition.
static int w95_spatial_side(const s_w95_spatial_primitive *item, int axis, double plane, int sign[3]){
    int n = w95_spatial_vertices(item->kind);
    bool low = false, high = false;

    for(int k = 0; k < n; ++k){
        double v = w95_spatial_component(item->p[k], axis);
        sign[k] = (v > plane) - (v < plane);
        low |= sign[k] < 0;
        high |= sign[k] > 0;
    }

    return low && high ? 2 : (int)high - (int)low;
}

/*========================================================================*/

static int w95_spatial_partition(const s_w95_spatial_primitive *item, int axis, double plane, const int sign[3], s_w95_spatial_primitive pieces[3], int side[3]){
    if(item->kind != W95_SPATIAL_TRIANGLE){
        pieces[0] = *item;
        s_w95_point3 cut = w95_spatial_plane_cut(item->p[0], item->p[1], axis, plane);
        pieces[1] = *item;
        pieces[0].p[1] = pieces[1].p[0] = cut;
        pieces[0].kind = W95_SPATIAL_EDGE;
        side[0] = sign[0];
        side[1] = sign[1];
        return 2;
    }

    s_w95_point3 poly[2][4];
    int count[2] = {0, 0};

    for(int k = 0; k < 3; ++k){
        int next = (k + 1) % 3;

        if(sign[k] <= 0){
            poly[0][count[0]++] = item->p[k];
        }

        if(sign[k] >= 0){
            poly[1][count[1]++] = item->p[k];
        }

        if(sign[k] * sign[next] < 0){
            s_w95_point3 cut = w95_spatial_plane_cut(item->p[k], item->p[next], axis, plane);
            poly[0][count[0]++] = cut;
            poly[1][count[1]++] = cut;
        }
    }

    int used = 0;

    for(int j = 0; j < 2; ++j){
        for(int k = 1; k + 1 < count[j]; ++k){
            pieces[used] = *item;
            pieces[used].p[0] = poly[j][0];
            pieces[used].p[1] = poly[j][k];
            pieces[used].p[2] = poly[j][k + 1];
            side[used++] = j ? 1 : -1;
        }
    }

    return used;
}

/*========================================================================*/

//<----- vertical partitions isolate column footprints before heights can subdivide neighboring sides.
//<----- use indices for both the lists and the traversal stack, keeping them valid across scratch growth.
static void w95_spatial_paint_columns(s_w95_spatial_draw *draw){
    size_t original = draw->count;
    size_t limit = original <= SIZE_MAX / 8 ? original * 8 : SIZE_MAX;
    size_t work = original <= SIZE_MAX / 128 ? original * 128 : SIZE_MAX;
    const double facing[] = {draw->basis.sa * draw->basis.ce, -draw->basis.ca * draw->basis.ce, draw->basis.se};
    size_t pivot = SIZE_MAX;
    uint64_t rank = UINT64_MAX;

    for(size_t i = 0; i < original; ++i){
        s_w95_spatial_primitive *item = &draw->items[i];
        item->next = i + 1 < original ? i + 1 : SIZE_MAX;

        if(item->plane){
            uint64_t value = (w95_mix(item->sequence + 1u) >> 1) | ((uint64_t)(item->plane == 3) << 63);
            item->sequence = value;

            if(value < rank || pivot == SIZE_MAX){
                pivot = i;
                rank = value;
            }
        }
    }

    size_t pending = 0;
    draw->items[0].pending = SIZE_MAX;
    draw->items[0].pivot = pivot;

    while(pending != SIZE_MAX && !draw->failed){
        size_t head = pending;
        pivot = draw->items[head].pivot;
        pending = draw->items[head].pending;

        if(!work || pivot == SIZE_MAX){
            for(size_t i = head; i != SIZE_MAX; i = draw->items[i].next){
                w95_spatial_paint_item(draw, &draw->items[i]);
            }

            continue;
        }

        int axis = draw->items[pivot].plane;
        double plane = w95_spatial_component(draw->items[pivot].p[0], axis);
        size_t first[3] = {SIZE_MAX, SIZE_MAX, SIZE_MAX}, last[3] = {0, 0, 0}, best[3] = {SIZE_MAX, SIZE_MAX, SIZE_MAX};

        for(size_t i = head; i != SIZE_MAX;){
            s_w95_spatial_primitive parts[3];
            size_t next = draw->items[i].next;
            int side[3], sign[3];
            side[0] = w95_spatial_side(&draw->items[i], axis, plane, sign);
            int count = 1;

            if(side[0] == 2){
                if(limit - draw->count >= 2){
                    count = w95_spatial_partition(&draw->items[i], axis, plane, sign, parts, side);
                    draw->items[i] = parts[0];
                }else{
                    side[0] = sign[0];
                }
            }

            for(int j = 0; j < count; ++j){
                size_t index = j ? draw->count : i;
                int bin = 1 + (facing[axis - 1] > 0.0 ? side[j] : -side[j]);

                if(j && !w95_spatial_append(draw, parts[j])){
                    return;
                }

                s_w95_spatial_primitive *item = &draw->items[index];
                item->next = SIZE_MAX;

                if(first[bin] == SIZE_MAX){
                    first[bin] = index;
                }else{
                    draw->items[last[bin]].next = index;
                }

                last[bin] = index;

                if(!side[j]){
                    item->plane = 0;
                }else if(item->plane && (best[bin] == SIZE_MAX || item->sequence < draw->items[best[bin]].sequence)){
                    best[bin] = index;
                }
            }

            work -= work > 0;
            i = next;
        }

        for(int j = 2; j >= 0; --j){
            if(first[j] != SIZE_MAX){
                draw->items[first[j]].pending = pending;
                draw->items[first[j]].pivot = best[j];
                pending = first[j];
            }
        }
    }
}

/*========================================================================*/

static void w95_spatial_paint(s_w95_spatial_draw *draw){
    if(draw->count > 1){
        qsort(draw->items, draw->count, sizeof(*draw->items), w95_spatial_order);

        if(draw->columns){
            w95_spatial_paint_columns(draw);
            return;
        }
    }

    for(size_t i = 0; i < draw->count; ++i){
        w95_spatial_paint_item(draw, &draw->items[i]);
    }
}

/*========================================================================*/

static s_w95_color w95_spatial_opacity(s_w95_color color, float opacity){
    double alpha = opacity > 0.0f ? fmin(1.0, opacity) : 1.0;

    return (color & ~255u) | (uint32_t)((color & 255u) * alpha);
}

/*========================================================================*/

static s_w95_color w95_spatial_color(s_w95_spatial_draw *draw, const s_w95_spatial_layer *layer, size_t index, double z, bool filled){
    if(layer->colors || layer->color){
        return w95_spatial_opacity(layer->colors ? layer->colors[index] : layer->color, draw->series->opacity);
    }
    if(layer->color_range.max > layer->color_range.min){
        double t = w95_axis_fraction(layer->color_range, z);
        return w95_spatial_opacity(w95_plot_color(draw->ctx, t), draw->series->opacity);
    }

    return filled ? draw->series->fill : draw->series->color;
}

/*========================================================================*/

static s_w95_color w95_spatial_shade(s_w95_color c, unsigned light){
    return W95_RGBA(((c >> 24) * light) / 100u, (((c >> 16) & 255u) * light) / 100u, (((c >> 8) & 255u) * light) / 100u, c & 255u);
}

/*========================================================================*/

static void w95_spatial_box(s_w95_spatial_draw *draw, const s_w95_spatial_layer *layer, size_t i){
    s_w95_point3 p = layer->points[i], d = layer->size;
    double lo = layer->kind == W95_3D_BARS ? fmin(layer->baseline, p.z) : p.z - d.z * 0.5;
    double hi = layer->kind == W95_3D_BARS ? fmax(layer->baseline, p.z) : p.z + d.z * 0.5;
    s_w95_point3 corners[8];

    if(!w95_spatial_finite(p)){
        return;
    }

    for(int k = 0; k < 8; ++k){
        corners[k] = (s_w95_point3){p.x + ((k & 1) ? 0.5 : -0.5) * d.x, p.y + ((k & 2) ? 0.5 : -0.5) * d.y, (k & 4) ? hi : lo};
    }

    //<----- the orthographic view vector selects the three outward-facing sides of an opaque box.
    const double facing[] = {draw->basis.sa * draw->basis.ce, -draw->basis.ca * draw->basis.ce, draw->basis.se};
    const int first[] = {2, 1, 1}, second[] = {4, 4, 2};
    const unsigned light[] = {85, 68, 100};
    s_w95_color color = w95_spatial_color(draw, layer, i, p.z, true);

    for(int axis = 0; axis < 3; ++axis){
        if(fabs(facing[axis]) <= 1e-14){
            continue;
        }

        int a = facing[axis] > 0 ? 1 << axis : 0;
        int b = a | first[axis], c = b | second[axis], e = a | second[axis];
        s_w95_color ink = w95_spatial_shade(color, light[axis]);
        draw->plane = layer->kind == W95_3D_BARS ? axis + 1 : 0;
        w95_spatial_emit(draw, W95_SPATIAL_TRIANGLE, (s_w95_point3[]){corners[a], corners[b], corners[c]}, ink);
        w95_spatial_emit(draw, W95_SPATIAL_TRIANGLE, (s_w95_point3[]){corners[a], corners[c], corners[e]}, ink);
    }

    draw->plane = 0;
}

/*========================================================================*/

static s_w95_point3 w95_spatial_cut(s_w95_point3 a, s_w95_point3 b, double z){
    double t = w95_axis_fraction((s_w95_range){a.z, b.z}, z);

    return (s_w95_point3){w95_data_lerp(a.x, b.x, t), w95_data_lerp(a.y, b.y, t), z};
}

/*========================================================================*/

static int w95_spatial_slice(const s_w95_point3 *source, int count, double z, bool above, s_w95_point3 *dest){
    int n = 0;
    s_w95_point3 a = source[count - 1];
    bool inside = above ? a.z >= z : a.z < z;

    for(int i = 0; i < count; ++i){
        s_w95_point3 b = source[i];
        bool next = above ? b.z >= z : b.z < z;

        if(inside != next){
            dest[n++] = w95_spatial_cut(a, b, z);
        }

        if(next){
            dest[n++] = b;
        }

        a = b;
        inside = next;
    }

    return n;
}

/*========================================================================*/

static size_t w95_spatial_first_level(const double *levels, size_t count, double z){
    size_t lo = 0, hi = count;

    while(lo < hi){
        size_t mid = lo + (hi - lo) / 2;

        if(levels[mid] < z){
            lo = mid + 1;
        }else{
            hi = mid;
        }
    }

    return lo;
}

/*========================================================================*/

static void w95_spatial_triangle(s_w95_spatial_draw *draw, const s_w95_spatial_layer *layer, size_t index, const s_w95_point3 *tri){
    if(!w95_spatial_finite(tri[0]) || !w95_spatial_finite(tri[1]) || !w95_spatial_finite(tri[2])){
        return;
    }
    if(layer->kind == W95_3D_SURFACE){
        double z = tri[0].z / 3.0 + tri[1].z / 3.0 + tri[2].z / 3.0;
        w95_spatial_emit(draw, W95_SPATIAL_TRIANGLE, tri, w95_spatial_color(draw, layer, index, z, true));
        return;
    }

    double lo = fmin(tri[0].z, fmin(tri[1].z, tri[2].z));
    double hi = fmax(tri[0].z, fmax(tri[1].z, tri[2].z));
    size_t count = layer->level_count;
    size_t start = w95_spatial_first_level(layer->levels, count, lo);

    if(layer->kind == W95_3D_CONTOUR){
        for(size_t k = start; k < count && layer->levels[k] <= hi; ++k){
            double z = layer->levels[k];
            s_w95_point3 edge[2];
            int hits = 0;

            for(int j = 0; j < 3; ++j){
                s_w95_point3 a = tri[j], b = tri[(j + 1) % 3];

                if((a.z < z) != (b.z < z)){
                    edge[hits++] = w95_spatial_cut(a, b, z);
                }
            }

            if(hits == 2){
                w95_spatial_emit(draw, W95_SPATIAL_EDGE, edge, w95_spatial_color(draw, layer, index, z, false));
            }
        }

        return;
    }

    //<----- clip each triangle against the two z planes of every intersected band, including end bands.
    for(size_t k = start; k <= count && (!k || layer->levels[k - 1] <= hi); ++k){
        s_w95_point3 first[6], second[6];
        int n = 3;
        const s_w95_point3 *poly = tri;

        if(k){
            n = w95_spatial_slice(poly, n, layer->levels[k - 1], true, first);
            poly = first;
        }

        if(n && k < count){
            n = w95_spatial_slice(poly, n, layer->levels[k], false, second);
            poly = second;
        }

        s_w95_color color = w95_spatial_opacity(w95_plot_color(draw->ctx, (double)k / count), draw->series->opacity);

        for(int j = 1; j + 1 < n; ++j){
            w95_spatial_emit(draw, W95_SPATIAL_TRIANGLE, (s_w95_point3[]){poly[0], poly[j], poly[j + 1]}, color);
        }
    }
}

/*========================================================================*/

static int w95_spatial_edge_order(const void *left, const void *right){
    uint64_t a = *(const uint64_t *)left, b = *(const uint64_t *)right;

    return (a > b) - (a < b);
}

/*========================================================================*/

static void w95_spatial_indexed(s_w95_spatial_draw *draw, const s_w95_spatial_layer *layer){
    const s_w95_point3 *p = layer->points;
    bool wire = layer->kind == W95_3D_WIREFRAME;
    size_t edges = 0;

    for(size_t i = 0; i < layer->triangles && !draw->failed; ++i){
        const uint32_t *idx = layer->indices + 3 * i;

        if(!draw->fit){
            ++draw->ctx->plot.metrics.processed;
        }

        if(idx[0] >= layer->count || idx[1] >= layer->count || idx[2] >= layer->count){
            continue;
        }
        if(idx[0] == idx[1] || idx[0] == idx[2] || idx[1] == idx[2]){
            continue;
        }
        if(!w95_spatial_finite(p[idx[0]]) || !w95_spatial_finite(p[idx[1]]) || !w95_spatial_finite(p[idx[2]])){
            continue;
        }

        if(!wire){
            w95_spatial_triangle(draw, layer, idx[0], (s_w95_point3[]){p[idx[0]], p[idx[1]], p[idx[2]]});
            continue;
        }

        for(int j = 0; j < 3; ++j){
            uint32_t a = idx[j], b = idx[(j + 1) % 3];

            if(draw->fit){
                w95_spatial_emit(draw, W95_SPATIAL_DOT, &p[a], 0);
            }else{
                uint32_t lo = a < b ? a : b, hi = a < b ? b : a;
                draw->edges[edges++] = ((uint64_t)lo << 32) | hi;
            }
        }
    }

    if(!edges){
        return;
    }

    //<----- both incident faces contribute the same key even when their winding differs.
    qsort(draw->edges, edges, sizeof(*draw->edges), w95_spatial_edge_order);

    for(size_t i = 0; i < edges && !draw->failed; ++i){
        uint64_t edge = draw->edges[i];

        if(i && edge == draw->edges[i - 1]){
            continue;
        }

        uint32_t a = (uint32_t)(edge >> 32), b = (uint32_t)edge;
        double z = 0.5 * p[a].z + 0.5 * p[b].z;
        w95_spatial_emit(draw, W95_SPATIAL_EDGE, (s_w95_point3[]){p[a], p[b]}, w95_spatial_color(draw, layer, a, z, false));
    }
}

/*========================================================================*/

static void w95_spatial_layer_draw(s_w95_spatial_draw *draw, const s_w95_spatial_layer *layer){
    const s_w95_point3 *p = layer->points;

    if(layer->indices){
        w95_spatial_indexed(draw, layer);
        return;
    }

    for(size_t i = 0; i < layer->count && !draw->failed; ++i){
        if(!draw->fit){
            ++draw->ctx->plot.metrics.processed;
        }

        switch(layer->kind){
            case W95_3D_LINE:
                if(i){
                    w95_spatial_emit(draw, W95_SPATIAL_EDGE, &p[i - 1], w95_spatial_color(draw, layer, i, p[i].z, false));
                }

                break;
            case W95_3D_SCATTER:
                w95_spatial_emit(draw, W95_SPATIAL_DOT, &p[i], w95_spatial_color(draw, layer, i, p[i].z, false));
                break;
            case W95_3D_BARS:
            case W95_3D_VOXELS:
                w95_spatial_box(draw, layer, i);
                break;
            case W95_3D_STEMS:
            case W95_3D_ARROWS: {
                s_w95_point3 a = p[i], b = p[i];
                bool vector = layer->kind == W95_3D_ARROWS;

                if(vector){
                    b.x += layer->vectors[i].x;
                    b.y += layer->vectors[i].y;
                    b.z += layer->vectors[i].z;
                }else{
                    a.z = layer->baseline;
                }

                s_w95_color ink = w95_spatial_color(draw, layer, i, p[i].z, false);
                w95_spatial_emit(draw, vector ? W95_SPATIAL_VECTOR : W95_SPATIAL_EDGE, (s_w95_point3[]){a, b}, ink);

                if(!vector && draw->series->marker){
                    w95_spatial_emit(draw, W95_SPATIAL_DOT, &b, ink);
                }

                break;
            }
            case W95_3D_WIREFRAME:
                if(i % layer->cols){
                    w95_spatial_emit(draw, W95_SPATIAL_EDGE, &p[i - 1], w95_spatial_color(draw, layer, i, p[i].z, false));
                }

                if(i >= layer->cols){
                    w95_spatial_emit(draw, W95_SPATIAL_EDGE, (s_w95_point3[]){p[i - layer->cols], p[i]}, w95_spatial_color(draw, layer, i, p[i].z, false));
                }

                break;
            case W95_3D_SURFACE:
            case W95_3D_CONTOUR:
            case W95_3D_BANDS:
                if(i >= layer->cols && i % layer->cols){
                    size_t nw = i - layer->cols - 1;
                    w95_spatial_triangle(draw, layer, nw, (s_w95_point3[]){p[nw], p[nw + 1], p[i]});
                    w95_spatial_triangle(draw, layer, nw, (s_w95_point3[]){p[nw], p[i], p[i - 1]});
                }

                break;
        }
    }
}

/*========================================================================*/

static void w95_spatial_item(s_w95 *ctx, const s_w95_series *series, const void *payload, bool fit){
    const s_w95_spatial_scene *scene = payload;
    s_w95_spatial_draw draw = {.ctx = ctx, .series = series, .basis = w95_spatial_basis(scene->camera),
        .edges = (void *)(ctx->plot.arena + scene->edge_offset), .columns = scene->columns, .fit = fit};

    const s_w95_spatial_layer *layers = (const void *)(ctx->plot.arena + scene->layer_offset);

    for(size_t i = 0; i < scene->count && !draw.failed; ++i){
        w95_spatial_layer_draw(&draw, &layers[i]);
    }

    if(!fit && !draw.failed){
        w95_spatial_paint(&draw);
    }
}

/*========================================================================*/

bool w95_plot_spatial(s_w95 *ctx, s_w95_series series, s_w95_camera3 camera, const s_w95_spatial_layer *layers, size_t count){
    if(!ctx || !ctx->plot.active || ctx->plot.replay || !layers || !count || count > SIZE_MAX / sizeof(*layers) || !isfinite(camera.azimuth) || !isfinite(camera.elevation) || !w95_spatial_finite(camera.target)){
        return false;
    }

    size_t wire_faces = 0;
    bool columns = false;

    for(size_t i = 0; i < count; ++i){
        const s_w95_spatial_layer *l = &layers[i];
        bool grid = l->kind >= W95_3D_WIREFRAME && l->kind <= W95_3D_BANDS;
        bool contours = l->kind == W95_3D_CONTOUR || l->kind == W95_3D_BANDS;
        bool boxes = l->kind == W95_3D_BARS || l->kind == W95_3D_VOXELS;
        columns |= l->kind == W95_3D_BARS && l->count > 0;

        if((unsigned)l->kind > W95_3D_VOXELS || l->count > SIZE_MAX / sizeof(*l->points) || (l->count && !l->points)){
            return false;
        }
        if(l->kind == W95_3D_ARROWS && l->count && !l->vectors){
            return false;
        }
        if((l->kind == W95_3D_BARS || l->kind == W95_3D_STEMS) && !isfinite(l->baseline)){
            return false;
        }
        if(boxes && (!(l->size.x > 0.0) || !(l->size.y > 0.0) || !isfinite(l->size.x) || !isfinite(l->size.y))){
            return false;
        }
        if(l->kind == W95_3D_VOXELS && (!(l->size.z > 0.0) || !isfinite(l->size.z))){
            return false;
        }
        if(l->indices || l->triangles){
            if(!grid || !l->indices || !l->triangles || l->count < 3 || l->triangles > SIZE_MAX / (3 * sizeof(*l->indices))){
                return false;
            }

            if(l->kind == W95_3D_WIREFRAME && l->triangles > wire_faces){
                wire_faces = l->triangles;
            }
        }else if(grid && (l->rows < 2 || l->cols < 2 || l->rows > SIZE_MAX / l->cols || l->rows * l->cols != l->count)){
            return false;
        }
        if(contours && (!l->levels || !l->level_count || l->level_count > SIZE_MAX / sizeof(*l->levels))){
            return false;
        }

        if(contours){
            for(size_t k = 0; k < l->level_count; ++k){
                if(!isfinite(l->levels[k]) || (k && l->levels[k] <= l->levels[k - 1])){
                    return false;
                }
            }
        }
    }

    size_t used = ctx->plot.used;
    s_w95_spatial_scene scene = {.camera = camera, .count = count, .columns = columns, .layer_offset = w95_data_slots(ctx, count, sizeof(*layers))};

    if(scene.layer_offset == SIZE_MAX){
        return false;
    }

    memcpy(ctx->plot.arena + scene.layer_offset, layers, count * sizeof(*layers));

    if(wire_faces){
        scene.edge_offset = w95_data_slots(ctx, wire_faces, 3 * sizeof(uint64_t));
    }

    if(scene.edge_offset == SIZE_MAX || !w95_plot_register(ctx, series, w95_spatial_item, &scene, sizeof(scene))){
        ctx->plot.used = used;
        return false;
    }

    return true;
}

typedef struct{
    size_t count;
    double peak;
    s_w95_range range;
    bool ready;
} s_w95_analysis_cache;

/*========================================================================*/

//<----- offsets survive arena growth between submission and replay. cache transformed values across fit and draw.
static size_t w95_analysis_reserve(s_w95 *ctx, s_w95_series series, size_t count){
    if(!ctx || !ctx->plot.active || ctx->plot.replay || !series.label || count > (SIZE_MAX - sizeof(s_w95_analysis_cache)) / sizeof(double)){
        return SIZE_MAX;
    }

    size_t offset = w95_data_slots(ctx, 1, sizeof(s_w95_analysis_cache) + count * sizeof(double));

    if(offset != SIZE_MAX){
        memset(ctx->plot.arena + offset, 0, sizeof(s_w95_analysis_cache));
    }

    return offset;
}

/*========================================================================*/

static bool w95_analysis_values(s_w95_values values){
    return values.count && (values.data || values.get) && (!values.capacity || values.count <= values.capacity) && (values.get || (unsigned)values.type <= W95_U64);
}

/*========================================================================*/

static int w95_analysis_compare(const void *left, const void *right){
    double a = *(const double *)left, b = *(const double *)right;

    return (a > b) - (a < b);
}

/*========================================================================*/

static void w95_analysis_line(s_w95 *ctx, const s_w95_series *series, const double *x, const double *y, size_t n, double start, double step, bool stairs, bool fit){
    s_w95_xy_item item = {.kind = stairs ? W95_STAIRS : W95_LINE, .data = w95_xy(x, y, n), .opt.flags = W95_DATA_SORTED};
    item.data.x_start = start;
    item.data.x_step = step;
    w95_data_path(ctx, series, &item, fit);
}

typedef struct{
    s_w95_values samples;
    size_t cache;
    bool complementary;
} s_w95_ecdf_item;

/*========================================================================*/

static void w95_analysis_ecdf(s_w95 *ctx, const s_w95_series *series, const void *payload, bool fit){
    const s_w95_ecdf_item *item = payload;
    s_w95_analysis_cache *cache = (void *)(ctx->plot.arena + item->cache);
    double *x = (void *)(cache + 1), *y = x + item->samples.count + 1;

    if(!cache->ready){
        cache->ready = true;
        size_t used = 0;
        ctx->plot.metrics.processed += item->samples.count;

        for(size_t i = 0; i < item->samples.count; ++i){
            double value = w95_value_at(item->samples, i);

            if(isfinite(value)){
                x[++used] = value;
            }
        }

        if(used){
            qsort(x + 1, used, sizeof(*x), w95_analysis_compare);
            x[0] = x[1];
            y[0] = item->complementary ? 1 : 0;
            cache->count = 1;

            for(size_t i = 1; i <= used; ++i){
                if(i == used || x[i] != x[i + 1]){
                    double fraction = (double)i / (double)used;
                    x[cache->count] = x[i];
                    y[cache->count++] = item->complementary ? 1 - fraction : fraction;
                }
            }
        }
    }

    w95_analysis_line(ctx, series, x, y, cache->count, 0, 1, true, fit);
}

/*========================================================================*/

bool w95_plot_ecdf(s_w95 *ctx, s_w95_series series, s_w95_values samples, bool complementary){
    if(!w95_analysis_values(samples) || samples.count >= SIZE_MAX / 2){
        return false;
    }

    s_w95_ecdf_item item = {samples, w95_analysis_reserve(ctx, series, 2 * (samples.count + 1)), complementary};

    return item.cache != SIZE_MAX && w95_plot_register(ctx, series, w95_analysis_ecdf, &item, sizeof(item));
}

typedef struct{
    s_w95_values values;
    s_w95_values weights;
    const double *edges;
    size_t bins;
    size_t cache;
    unsigned flags;
} s_w95_edge_hist_item;

/*========================================================================*/

static void w95_analysis_histogram(s_w95 *ctx, const s_w95_series *series, const void *payload, bool fit){
    const s_w95_edge_hist_item *item = payload;
    s_w95_analysis_cache *cache = (void *)(ctx->plot.arena + item->cache);
    double *heights = (void *)(cache + 1);
    bool horizontal = (item->flags & W95_HIST_HORIZONTAL) != 0;

    if(!cache->ready){
        cache->ready = true;
        long double total = 0, below = 0;
        long double *mass = w95_plot_scratch(ctx, item->bins * sizeof(*mass));

        if(!mass){
            return;
        }

        memset(mass, 0, item->bins * sizeof(*mass));
        ctx->plot.metrics.processed += item->values.count;

        for(size_t i = 0; i < item->values.count; ++i){
            double value = w95_value_at(item->values, i);
            double weight = item->weights.count ? w95_value_at(item->weights, i) : 1;

            if(!isfinite(value) || !isfinite(weight) || weight == 0){
                continue;
            }

            if(value < item->edges[0] || value > item->edges[item->bins]){
                if(item->flags & W95_HIST_INCLUDE_OUTLIERS){
                    total += weight;
                    below += value < item->edges[0] ? weight : 0;
                }

                continue;
            }

            size_t lo = 0, hi = item->bins;

            while(hi - lo > 1){
                size_t mid = lo + (hi - lo) / 2;

                if(value < item->edges[mid]){
                    hi = mid;
                }else{
                    lo = mid;
                }
            }

            mass[lo] += weight;
            total += weight;
        }

        bool cumulative = (item->flags & W95_HIST_CUMULATIVE) != 0;

        for(size_t i = 0; i < item->bins; ++i){
            long double value = mass[i];

            if(cumulative){
                below += value;
                value = below;
            }

            if(item->flags & W95_HIST_DENSITY){
                value = total != 0 ? value / total / (cumulative ? 1 : (long double)item->edges[i + 1] - item->edges[i]) : NAN;
            }

            heights[i] = (double)value;
            cache->range.min = fmin(cache->range.min, heights[i]);
            cache->range.max = fmax(cache->range.max, heights[i]);
        }

        cache->count = item->bins;
    }

    if(!cache->count){
        return;
    }

    if(fit){
        w95_plot_fit_point(ctx, w95_data_orient(item->edges[0], cache->range.min, horizontal));
        w95_plot_fit_point(ctx, w95_data_orient(item->edges[item->bins], cache->range.max, horizontal));
        return;
    }

    w95_hist_bars(ctx, series, heights, item->bins, (s_w95_range){0}, item->edges, horizontal);
}

/*========================================================================*/

bool w95_plot_histogram_edges(s_w95 *ctx, s_w95_series series, s_w95_values values, s_w95_values weights, const double *edges, size_t edge_count, unsigned flags){
    if(!edges || edge_count < 2 || edge_count - 1 > SIZE_MAX / sizeof(long double) || !isfinite(edges[0]) || !w95_analysis_values(values) || (weights.count && (weights.count != values.count || !w95_analysis_values(weights)))){
        return false;
    }

    for(size_t i = 1; i < edge_count; ++i){
        if(!isfinite(edges[i]) || edges[i] <= edges[i - 1]){
            return false;
        }
    }

    s_w95_edge_hist_item item = {values, weights, edges, edge_count - 1, w95_analysis_reserve(ctx, series, edge_count - 1), flags};

    return item.cache != SIZE_MAX && w95_plot_register(ctx, series, w95_analysis_histogram, &item, sizeof(item));
}

typedef struct{
    s_w95_values samples;
    double position;
    double half_width;
    double bandwidth;
    size_t points;
    size_t cache;
    bool horizontal;
} s_w95_violin_item;

/*========================================================================*/

static void w95_analysis_violin(s_w95 *ctx, const s_w95_series *series, const void *payload, bool fit){
    const s_w95_violin_item *item = payload;
    s_w95_analysis_cache *cache = (void *)(ctx->plot.arena + item->cache);
    double *density = (void *)(cache + 1);

    if(!cache->ready){
        cache->ready = true;
        s_w95_summary summary = w95_summarize(item->samples);
        ctx->plot.metrics.processed += item->samples.count;
        double bw = item->bandwidth;

        if(!summary.count){
            return;
        }

        if(bw == 0){
            bw = 1.06 * summary.deviation * pow((double)summary.count, -0.2);

            if(!(bw > 0) || !isfinite(bw)){
                bw = .05 * fmax(1, fabs(summary.mean));
            }
        }

        cache->range = (s_w95_range){summary.min - 3 * bw, summary.max + 3 * bw};
        double spacing = (cache->range.max - cache->range.min) / (double)(item->points - 1);

        if(!(spacing > 0) || !isfinite(spacing)){
            return;
        }

        memset(density, 0, item->points * sizeof(*density));

        //<----- at nine standard deviations the omitted gaussian tail is below double precision at its peak.
        for(size_t i = 0; i < item->samples.count; ++i){
            double value = w95_value_at(item->samples, i);

            if(!isfinite(value)){
                continue;
            }

            double center = (value - cache->range.min) / spacing;
            double radius = 9 * (bw / spacing);
            size_t first = (size_t)fmax(0, ceil(center - radius));
            size_t last = (size_t)fmin((double)(item->points - 1), floor(center + radius));

            for(size_t j = first; j <= last; ++j){
                double z = ((double)j - center) * spacing / bw;
                density[j] += exp(-.5 * z * z);
            }
        }

        ctx->plot.metrics.processed += item->samples.count;

        for(size_t i = 0; i < item->points; ++i){
            cache->peak = fmax(cache->peak, density[i]);
        }
    }

    if(!(cache->peak > 0)){
        return;
    }

    s_w95_point left = {0}, right = {0};

    for(size_t i = 0; i < item->points; ++i){
        double value = w95_data_lerp(cache->range.min, cache->range.max, (double)i / (double)(item->points - 1));
        double width = item->half_width * (density[i] / cache->peak);
        s_w95_point a = w95_data_orient(item->position - width, value, item->horizontal);
        s_w95_point b = w95_data_orient(item->position + width, value, item->horizontal);

        if(fit){
            w95_plot_fit_point(ctx, a);
            w95_plot_fit_point(ctx, b);
        }else{
            if(i){
                w95_plot_triangle(ctx, left, right, a, series->fill);
                w95_plot_triangle(ctx, a, right, b, series->fill);
                w95_data_stroke(ctx, series, left, a);
                w95_data_stroke(ctx, series, right, b);
            }

            if(!i || i == item->points - 1){
                w95_data_stroke(ctx, series, a, b);
            }

            if(w95_data_visible(ctx, a, b)){
                ++ctx->plot.metrics.visible;
                w95_plot_nearest(ctx, a);
                w95_plot_nearest(ctx, b);
            }
        }

        left = a;
        right = b;
    }
}

/*========================================================================*/

bool w95_plot_violin(s_w95 *ctx, s_w95_series series, s_w95_values samples, double position, double half_width, double bandwidth, size_t points, bool horizontal){
    if(!w95_analysis_values(samples) || !isfinite(position) || !(half_width > 0) || !isfinite(half_width) || bandwidth < 0 || !isfinite(bandwidth) || points == 1){
        return false;
    }

    points = points ? points : 96;
    s_w95_violin_item item = {samples, position, half_width, bandwidth, points, w95_analysis_reserve(ctx, series, points), horizontal};

    return item.cache != SIZE_MAX && w95_plot_register(ctx, series, w95_analysis_violin, &item, sizeof(item));
}

typedef struct{
    s_w95_xy data;
    s_w95_range x;
    s_w95_range y;
    int columns;
    int rows;
    size_t cache;
} s_w95_hex_item;

/*========================================================================*/

static void w95_analysis_hexbin(s_w95 *ctx, const s_w95_series *series, const void *payload, bool fit){
    (void)series;
    const s_w95_hex_item *item = payload;
    size_t stride = (size_t)item->columns + 1;
    s_w95_analysis_cache *cache = (void *)(ctx->plot.arena + item->cache);
    double *counts = (void *)(cache + 1);

    if(fit){
        w95_plot_fit_point(ctx, w95_data_point(item->x.min, item->y.min));
        w95_plot_fit_point(ctx, w95_data_point(item->x.max, item->y.max));
        return;
    }

    if(!cache->ready){
        cache->ready = true;
        ctx->plot.metrics.processed += item->data.y.count;
        memset(counts, 0, stride * ((size_t)item->rows + 1) * sizeof(*counts));

        for(size_t i = 0; i < item->data.y.count; ++i){
            s_w95_point p = w95_xy_at(item->data, i);

            if(!isfinite(p.x) || !isfinite(p.y) || p.x < item->x.min || p.x > item->x.max || p.y < item->y.min || p.y > item->y.max){
                continue;
            }

            double u = w95_axis_fraction(item->x, p.x) * item->columns;
            double v = w95_axis_fraction(item->y, p.y) * item->rows;
            int lower = (int)floor(v), upper = w95_min(lower + 1, item->rows);
            double best = HUGE_VAL;
            size_t cell = 0;

            for(int row = lower; row <= upper; ++row){
                double shift = .5 * (row & 1);
                int col = w95_clamp((int)floor(u - shift + .5), 0, item->columns - (row & 1));
                double dx = u - col - shift, dy = v - row;
                double distance = dx * dx + .75 * dy * dy;

                if(distance < best){
                    best = distance;
                    cell = (size_t)row * stride + (size_t)col;
                }
            }

            counts[cell] += 1;
            cache->peak = fmax(cache->peak, counts[cell]);
        }
    }

    static const double dx[] = {0, .5, .5, 0, -.5, -.5};
    static const double dy[] = {-2./3, -1./3, 1./3, 2./3, 1./3, -1./3};

    for(int row = 0; row <= item->rows; ++row){
        for(int col = 0; col <= item->columns - (row & 1); ++col){
            double count = counts[(size_t)row * stride + (size_t)col];

            if(count == 0){
                continue;
            }

            double u = col + .5 * (row & 1);
            s_w95_point p[6];

            for(int j = 0; j < 6; ++j){
                double x = fmax(0, fmin(1, (u + dx[j]) / item->columns));
                double y = fmax(0, fmin(1, (row + dy[j]) / item->rows));
                p[j] = w95_data_point(w95_data_lerp(item->x.min, item->x.max, x), w95_data_lerp(item->y.min, item->y.max, y));
            }

            if(!w95_data_visible(ctx, w95_data_point(p[4].x, p[0].y), w95_data_point(p[1].x, p[3].y))){
                continue;
            }

            s_w95_color color = w95_plot_color(ctx, count / cache->peak);

            for(int j = 1; j < 5; ++j){
                w95_plot_triangle(ctx, p[0], p[j], p[j + 1], color);
            }

            ++ctx->plot.metrics.visible;
            w95_plot_nearest(ctx, w95_data_point(w95_data_lerp(item->x.min, item->x.max, u / item->columns), w95_data_lerp(item->y.min, item->y.max, (double)row / item->rows)));
        }
    }
}

/*========================================================================*/

bool w95_plot_hexbin(s_w95 *ctx, s_w95_series series, s_w95_xy data, int columns, int rows, s_w95_range x, s_w95_range y){
    if(!w95_analysis_values(data.y) || ((data.x.data || data.x.get) && (!w95_analysis_values(data.x) || data.x.count != data.y.count)) || columns < 1 || rows < 1 || rows >= INT_MAX || columns >= INT_MAX || !isfinite(x.min) || !isfinite(x.max) || !isfinite(y.min) || !isfinite(y.max) || !(x.max > x.min) || !(y.max > y.min)){
        return false;
    }

    size_t stride = (size_t)columns + 1;

    if((size_t)rows + 1 > SIZE_MAX / stride){
        return false;
    }

    s_w95_hex_item item = {data, x, y, columns, rows, w95_analysis_reserve(ctx, series, stride * ((size_t)rows + 1))};

    return item.cache != SIZE_MAX && w95_plot_register(ctx, series, w95_analysis_hexbin, &item, sizeof(item));
}

typedef struct{
    double re;
    double im;
} s_w95_fft_value;

/*========================================================================*/

//<----- iterative radix-two transform. the inverse divides by length.
static void w95_analysis_fft(s_w95_fft_value *v, size_t length, bool inverse){
    for(size_t i = 1, j = 0; i < length; ++i){
        size_t bit = length >> 1;

        while(j & bit){
            j ^= bit;
            bit >>= 1;
        }

        j ^= bit;

        if(i < j){
            s_w95_fft_value tmp = v[i];
            v[i] = v[j];
            v[j] = tmp;
        }
    }

    for(size_t span = 2; span <= length; span *= 2){
        double angle = (inverse ? 2 : -2) * 3.14159265358979323846 / (double)span;
        s_w95_fft_value root = {cos(angle), sin(angle)};

        for(size_t i = 0; i < length; i += span){
            s_w95_fft_value w = {1, 0};

            for(size_t j = 0; j < span / 2; ++j){
                s_w95_fft_value a = v[i + j], b = v[i + j + span / 2];
                double re = w.re * b.re - w.im * b.im, im = w.re * b.im + w.im * b.re;
                v[i + j] = (s_w95_fft_value){a.re + re, a.im + im};
                v[i + j + span / 2] = (s_w95_fft_value){a.re - re, a.im - im};
                w = (s_w95_fft_value){w.re * root.re - w.im * root.im, w.re * root.im + w.im * root.re};
            }
        }
    }

    if(inverse){
        for(size_t i = 0; i < length; ++i){
            v[i].re /= (double)length;
            v[i].im /= (double)length;
        }
    }
}

typedef struct{
    s_w95_values signal;
    s_w95_values reference;
    s_w95_spectrum_options options;
    e_w95_spectrum kind;
    size_t frames;
    size_t cache;
} s_w95_spectrum_item;

typedef struct{
    double xx;
    double yy;
    double re;
    double im;
} s_w95_spectral_power;

/*========================================================================*/

static bool w95_analysis_window(s_w95_values input, size_t start, size_t length, bool remove_mean, const double *weights, s_w95_fft_value *fft, int *exponent){
    double peak = 0;

    for(size_t i = 0; i < length; ++i){
        double value = w95_value_at(input, start + i);

        if(!isfinite(value)){
            return false;
        }

        fft[i] = (s_w95_fft_value){value, 0};
        peak = fmax(peak, fabs(value));
    }

    *exponent = DBL_MIN_EXP - DBL_MANT_DIG;

    if(peak > 0){
        frexp(peak, exponent);
    }

    long double sum = 0;

    for(size_t i = 0; i < length; ++i){
        fft[i].re = scalbn(fft[i].re, -*exponent);
        sum += fft[i].re;
    }

    double mean = remove_mean ? (double)(sum / length) : 0;

    for(size_t i = 0; i < length; ++i){
        fft[i].re = (fft[i].re - mean) * weights[i];
    }

    w95_analysis_fft(fft, length, false);

    return true;
}

/*========================================================================*/

static void w95_analysis_spectrum_compute(s_w95 *ctx, const s_w95_spectrum_item *item, s_w95_analysis_cache *cache){
    const s_w95_spectrum_options *o = &item->options;
    size_t bins = o->length / 2 + 1;
    bool paired = item->kind == W95_SPECTRUM_CSD || item->kind == W95_SPECTRUM_COHERENCE;
    size_t bytes = o->length * (sizeof(s_w95_fft_value) * (paired ? 2u : 1u) + sizeof(double)) + bins * sizeof(s_w95_spectral_power);
    s_w95_fft_value *x = w95_plot_scratch(ctx, bytes);

    if(!x){
        return;
    }

    s_w95_fft_value *y = x + o->length;
    double *window = (void *)(paired ? y + o->length : y);
    s_w95_spectral_power *power = (void *)(window + o->length);
    double *out = (void *)(cache + 1);
    double sum = 0, energy = 0;
    memset(power, 0, bins * sizeof(*power));

    for(size_t i = 0; i < o->length; ++i){
        window[i] = o->rectangular ? 1 : .5 - .5 * cos(6.28318530717958647693 * (double)i / (double)o->length);
        sum += window[i];
        energy += window[i] * window[i];
    }

    size_t valid = 0;
    int x_scale = DBL_MIN_EXP - DBL_MANT_DIG, y_scale = x_scale, rate_exponent = 0;
    double rate_mantissa = frexp(o->sample_rate, &rate_exponent);

    for(size_t frame = 0; frame < item->frames; ++frame){
        size_t start = frame * o->hop;
        ctx->plot.metrics.processed += o->length;
        int ex = x_scale, ey = y_scale;
        bool usable = w95_analysis_window(item->signal, start, o->length, o->remove_mean, window, x, &ex);

        if(usable && paired){
            ctx->plot.metrics.processed += o->length;
            usable = w95_analysis_window(item->reference, start, o->length, o->remove_mean, window, y, &ey);
        }

        if(!usable){
            if(item->kind == W95_SPECTROGRAM){
                for(size_t k = 0; k < bins; ++k){
                    out[frame * bins + k] = NAN;
                }
            }

            continue;
        }

        //<----- keep the welch sums in common power-of-two units for each channel before forming products.
        if(item->kind >= W95_SPECTRUM_PSD && item->kind != W95_SPECTROGRAM && (ex > x_scale || ey > y_scale)){
            int next_x = w95_max(x_scale, ex), next_y = w95_max(y_scale, ey);

            if(valid){
                for(size_t k = 0; k < bins; ++k){
                    power[k].xx = scalbn(power[k].xx, 2 * (x_scale - next_x));
                    power[k].yy = scalbn(power[k].yy, 2 * (y_scale - next_y));
                    power[k].re = scalbn(power[k].re, x_scale - next_x + y_scale - next_y);
                    power[k].im = scalbn(power[k].im, x_scale - next_x + y_scale - next_y);
                }
            }

            x_scale = next_x;
            y_scale = next_y;
        }

        ++valid;
        double previous = 0, correction = 0;

        for(size_t k = 0; k < bins; ++k){
            double sides = k == 0 || k + 1 == bins ? 1 : 2;

            if(item->kind == W95_SPECTRUM_MAGNITUDE){
                out[k] = scalbn(sides * hypot(x[k].re, x[k].im) / sum, ex);
            }else if(item->kind == W95_SPECTRUM_ANGLE || item->kind == W95_SPECTRUM_PHASE){
                double phase = atan2(x[k].im, x[k].re);

                if(item->kind == W95_SPECTRUM_PHASE && k){
                    double delta = phase - previous;

                    if(delta > 3.14159265358979323846){
                        correction -= 6.28318530717958647693;
                    }else if(delta < -3.14159265358979323846){
                        correction += 6.28318530717958647693;
                    }
                }

                out[k] = phase + correction;
                previous = phase;
            }else if(item->kind == W95_SPECTROGRAM){
                double xx = x[k].re * x[k].re + x[k].im * x[k].im;
                double psd = scalbn(sides * xx / (rate_mantissa * energy), 2 * ex - rate_exponent);
                out[frame * bins + bins - 1 - k] = psd;
                cache->peak = fmax(cache->peak, psd);
            }else{
                double xr = scalbn(x[k].re, ex - x_scale), xi = scalbn(x[k].im, ex - x_scale);
                power[k].xx += xr * xr + xi * xi;

                if(paired){
                    double yr = scalbn(y[k].re, ey - y_scale), yi = scalbn(y[k].im, ey - y_scale);
                    power[k].yy += yr * yr + yi * yi;
                    power[k].re += xr * yr + xi * yi;
                    power[k].im += xr * yi - xi * yr;
                }
            }
        }
    }

    if(!valid){
        return;
    }

    cache->count = bins;

    if(item->kind < W95_SPECTRUM_PSD || item->kind == W95_SPECTROGRAM){
        return;
    }

    for(size_t k = 0; k < bins; ++k){
        double sides = k == 0 || k + 1 == bins ? 1 : 2;
        double scale = sides / ((double)valid * rate_mantissa * energy);
        double re = power[k].re, im = power[k].im;

        if(item->kind == W95_SPECTRUM_PSD){
            out[k] = scalbn(power[k].xx * scale, 2 * x_scale - rate_exponent);
        }else if(item->kind == W95_SPECTRUM_CSD){
            double component = o->component == W95_CSD_REAL ? re : o->component == W95_CSD_IMAGINARY ? im : hypot(re, im);
            out[k] = scalbn(component * scale, x_scale + y_scale - rate_exponent);
        }else{
            double denominator = sqrt(power[k].xx) * sqrt(power[k].yy);

            if(denominator > 0){
                double ratio = fmin(1, hypot(re, im) / denominator);
                out[k] = ratio * ratio;
            }else{
                out[k] = NAN;
            }
        }
    }
}

/*========================================================================*/

static void w95_analysis_spectrum(s_w95 *ctx, const s_w95_series *series, const void *payload, bool fit){
    const s_w95_spectrum_item *item = payload;
    s_w95_analysis_cache *cache = (void *)(ctx->plot.arena + item->cache);

    if(!cache->ready){
        cache->ready = true;
        w95_analysis_spectrum_compute(ctx, item, cache);
    }

    if(!cache->count){
        return;
    }

    double *out = (void *)(cache + 1);
    const s_w95_spectrum_options *o = &item->options;
    double df = o->sample_rate / (double)o->length;

    if(item->kind == W95_SPECTROGRAM){
        double dt = (double)o->hop / o->sample_rate;
        double first = .5 * (double)o->length / o->sample_rate - .5 * dt;
        s_w95_grid_item grid = {.cells = w95_values(out, item->frames * cache->count), .rows = cache->count, .cols = item->frames, .low = {first, -.5 * df}, .high = {first + (double)item->frames * dt, (.5 * o->sample_rate) + .5 * df}, .colors = {0, cache->peak > 0 ? cache->peak : 1}, .column_major = true};
        w95_data_grid(ctx, series, &grid, fit);
    }else{
        w95_analysis_line(ctx, series, NULL, out, cache->count, 0, df, false, fit);
    }
}

/*========================================================================*/

bool w95_plot_spectrum(s_w95 *ctx, s_w95_series series, e_w95_spectrum kind, s_w95_values signal, s_w95_values reference, s_w95_spectrum_options options){
    if((unsigned)kind > W95_SPECTROGRAM || !w95_analysis_values(signal) || signal.count < 2 || options.sample_rate < 0 || !isfinite(options.sample_rate) || (unsigned)options.component > W95_CSD_IMAGINARY){
        return false;
    }

    bool paired = kind == W95_SPECTRUM_CSD || kind == W95_SPECTRUM_COHERENCE;

    if(paired && (reference.count != signal.count || !w95_analysis_values(reference))){
        return false;
    }

    if(!options.length){
        options.length = 2;

        while(options.length < 256 && options.length <= signal.count / 2){
            options.length *= 2;
        }
    }

    if(options.length < 2 || options.length > signal.count || (options.length & (options.length - 1)) || options.length > SIZE_MAX / (2 * sizeof(s_w95_fft_value) + sizeof(double) + sizeof(s_w95_spectral_power))){
        return false;
    }

    options.sample_rate = options.sample_rate ? options.sample_rate : 1;
    options.hop = options.hop ? options.hop : options.length / 2;
    size_t frames = kind < W95_SPECTRUM_PSD ? 1 : 1 + (signal.count - options.length) / options.hop;
    size_t bins = options.length / 2 + 1;

    if(options.hop > options.length || !(options.sample_rate / (double)options.length > 0) || (kind == W95_SPECTROGRAM && (frames > SIZE_MAX / bins || !isfinite((double)signal.count / options.sample_rate)))){
        return false;
    }

    s_w95_spectrum_item item = {signal, reference, options, kind, frames, w95_analysis_reserve(ctx, series, kind == W95_SPECTROGRAM ? frames * bins : bins)};

    return item.cache != SIZE_MAX && w95_plot_register(ctx, series, w95_analysis_spectrum, &item, sizeof(item));
}

typedef struct{
    s_w95_values signal;
    s_w95_values reference;
    size_t left;
    size_t right;
    size_t length;
    size_t cache;
    bool normalized;
} s_w95_correlation_item;

/*========================================================================*/

static bool w95_analysis_corr_fft(s_w95_values input, s_w95_fft_value *v, size_t length, bool normalized, int *exponent){
    double peak = 0;
    memset(v, 0, length * sizeof(*v));

    for(size_t i = 0; i < input.count; ++i){
        double value = w95_value_at(input, i);

        if(!isfinite(value)){
            return false;
        }

        peak = fmax(peak, fabs(value));
        v[i].re = value;
    }

    if(!peak && normalized){
        return false;
    }

    frexp(peak, exponent);
    double energy = 0;

    for(size_t i = 0; i < input.count; ++i){
        v[i].re = scalbn(v[i].re, -*exponent);
        energy += v[i].re * v[i].re;
    }

    if(normalized){
        *exponent = 0;
        double norm = sqrt(energy);

        for(size_t i = 0; i < input.count; ++i){
            v[i].re /= norm;
        }
    }

    w95_analysis_fft(v, length, false);

    return true;
}

/*========================================================================*/

static void w95_analysis_correlation(s_w95 *ctx, const s_w95_series *series, const void *payload, bool fit){
    const s_w95_correlation_item *item = payload;
    s_w95_analysis_cache *cache = (void *)(ctx->plot.arena + item->cache);
    double *out = (void *)(cache + 1);

    if(!cache->ready){
        cache->ready = true;
        bool paired = item->reference.count != 0;
        size_t length = item->length;
        s_w95_fft_value *x = w95_plot_scratch(ctx, length * sizeof(*x) * (paired ? 2u : 1u));
        ctx->plot.metrics.processed += item->signal.count + item->reference.count;

        int ex = 0, ey = 0;

        if(!x || !w95_analysis_corr_fft(item->signal, x, length, item->normalized, &ex)){
            return;
        }

        s_w95_fft_value *y = paired ? x + length : x;
        ey = ex;

        if(paired && !w95_analysis_corr_fft(item->reference, y, length, item->normalized, &ey)){
            return;
        }

        for(size_t i = 0; i < length; ++i){
            double re = x[i].re * y[i].re + x[i].im * y[i].im;
            double im = x[i].im * y[i].re - x[i].re * y[i].im;
            x[i] = (s_w95_fft_value){re, im};
        }

        w95_analysis_fft(x, length, true);
        cache->count = item->left + item->right + 1;

        for(size_t i = 0; i < cache->count; ++i){
            size_t index = i < item->left ? length - (item->left - i) : i - item->left;
            out[i] = scalbn(x[index].re, ex + ey);
        }
    }

    w95_analysis_line(ctx, series, NULL, out, cache->count, -(double)item->left, 1, false, fit);
}

/*========================================================================*/

bool w95_plot_correlation(s_w95 *ctx, s_w95_series series, s_w95_values signal, s_w95_values reference, size_t max_lag, bool normalized){
    size_t other = reference.count ? reference.count : signal.count;

    if(!w95_analysis_values(signal) || (reference.count && !w95_analysis_values(reference)) || signal.count - 1 > SIZE_MAX - other){
        return false;
    }

    size_t required = signal.count - 1 + other;
    size_t length = 1;

    while(length < required){
        if(length > SIZE_MAX / 2){
            return false;
        }

        length *= 2;
    }

    if(length > SIZE_MAX / (sizeof(s_w95_fft_value) * (reference.count ? 2u : 1u))){
        return false;
    }

    size_t left = other - 1, right = signal.count - 1;

    if(max_lag){
        left = left > max_lag ? max_lag : left;
        right = right > max_lag ? max_lag : right;
    }

    s_w95_correlation_item item = {signal, reference, left, right, length, w95_analysis_reserve(ctx, series, left + right + 1), normalized};

    return item.cache != SIZE_MAX && w95_plot_register(ctx, series, w95_analysis_correlation, &item, sizeof(item));
}

typedef struct{
    s_w95_xy data;
    double lane;
    double height;
    bool vertical;
    bool bars;
} s_w95_raster_item;

/*========================================================================*/

static void w95_data_raster(s_w95 *ctx, const s_w95_series *s, const void *payload, bool fit){
    const s_w95_raster_item *r = payload;

    for(size_t i = 0; i < r->data.y.count; ++i){
        double start = r->bars ? w95_data_x(r->data, i) : w95_value_at(r->data.y, i);
        double width = r->bars ? w95_value_at(r->data.y, i) : 0;
        s_w95_point a = w95_data_orient(start, r->lane - r->height / 2, r->vertical);
        s_w95_point b = w95_data_orient(start + width, r->lane + r->height / 2, r->vertical);
        ++ctx->plot.metrics.processed;

        if(!isfinite(start) || !isfinite(start + width) || width < 0){
            continue;
        }

        if(fit){
            w95_plot_fit_point(ctx, a);
            w95_plot_fit_point(ctx, b);
        }else if(w95_data_visible(ctx, a, b)){
            if(r->bars){
                w95_data_box(ctx, s, a, b, false, s->fill);
            }else{
                w95_data_stroke(ctx, s, a, b);
            }

            ++ctx->plot.metrics.visible;
            w95_plot_nearest(ctx, w95_data_orient(start + width / 2, r->lane, r->vertical));
        }
    }
}

/*========================================================================*/

bool w95_plot_events(s_w95 *ctx, s_w95_series series, s_w95_values positions, double lane, double height, bool vertical_lane){
    s_w95_raster_item item = {.data.y = positions, .lane = lane, .height = height, .vertical = vertical_lane};

    return ctx && isfinite(lane) && isfinite(height) && height > 0 && w95_plot_register(ctx, series, w95_data_raster, &item, sizeof(item));
}

/*========================================================================*/

bool w95_plot_broken_bars(s_w95 *ctx, s_w95_series series, s_w95_xy intervals, double lane, double height, bool vertical_lane){
    s_w95_raster_item item = {intervals, lane, height, vertical_lane, true};

    return ctx && isfinite(lane) && isfinite(height) && height > 0 && w95_plot_register(ctx, series, w95_data_raster, &item, sizeof(item));
}

typedef struct{
    s_w95_point center;
    double xx;
    double yx;
    double yy;
    bool filled;
} s_w95_ellipse_item;

/*========================================================================*/

static void w95_data_ellipse(s_w95 *ctx, const s_w95_series *s, const void *payload, bool fit){
    const s_w95_ellipse_item *e = payload;
    double extent_y = hypot(e->yx, e->yy);
    s_w95_point a = {e->center.x - e->xx, e->center.y - extent_y};
    s_w95_point b = {e->center.x + e->xx, e->center.y + extent_y};
    ++ctx->plot.metrics.processed;

    if(fit){
        w95_plot_fit_point(ctx, a);
        w95_plot_fit_point(ctx, b);
        return;
    }
    if(!w95_data_visible(ctx, a, b)){
        return;
    }

    ++ctx->plot.metrics.visible;
    w95_plot_nearest(ctx, e->center);
    s_w95_point previous = {e->center.x + e->xx, e->center.y + e->yx};

    for(int i = 1; i <= 96; ++i){
        double angle = 6.283185307179586 * i / 96;
        s_w95_point p = {e->center.x + e->xx * cos(angle), e->center.y + e->yx * cos(angle) + e->yy * sin(angle)};

        if(e->filled){
            w95_plot_triangle(ctx, e->center, previous, p, s->fill);
        }

        w95_data_stroke(ctx, s, previous, p);
        previous = p;
    }
}

/*========================================================================*/

bool w95_plot_confidence_ellipse(s_w95 *ctx, s_w95_series series, s_w95_xy samples, double probability, bool filled){
    if(!ctx || !ctx->plot.active || ctx->plot.replay || !(probability > 0 && probability < 1)){
        return false;
    }

    double max_x = 0, max_y = 0;

    for(size_t i = 0; i < samples.y.count; ++i){
        s_w95_point p = w95_xy_at(samples, i);

        if(isfinite(p.x) && isfinite(p.y)){
            max_x = fmax(max_x, fabs(p.x));
            max_y = fmax(max_y, fabs(p.y));
        }
    }

    //<----- independent binary scales keep squares representable even when long double is 64-bit.
    int exponent_x, exponent_y;
    frexp(max_x, &exponent_x);
    frexp(max_y, &exponent_y);
    size_t count = 0;
    long double x = 0, y = 0, xx = 0, xy = 0, yy = 0;

    for(size_t i = 0; i < samples.y.count; ++i){
        s_w95_point p = w95_xy_at(samples, i);

        if(isfinite(p.x) && isfinite(p.y)){
            p.x = scalbn(p.x, -exponent_x);
            p.y = scalbn(p.y, -exponent_y);
            long double dx = p.x - x, dy = p.y - y;
            ++count;
            x += dx / count;
            y += dy / count;
            xx += dx * (p.x - x);
            xy += dx * (p.y - y);
            yy += dy * (p.y - y);
        }
    }

    if(count < 2){
        return false;
    }

    long double scale = sqrtl(-2 * log1pl(-probability) / (count - 1));
    long double rx = sqrtl(fmaxl(0, xx)), shear = rx > 0 ? xy / rx : 0;
    s_w95_ellipse_item e = {
        .center = {(double)scalbnl(x, exponent_x), (double)scalbnl(y, exponent_y)},
        .xx = (double)scalbnl(scale * rx, exponent_x),
        .yx = (double)scalbnl(scale * shear, exponent_y),
        .yy = (double)scalbnl(scale * sqrtl(fmaxl(0, yy - shear * shear)), exponent_y),
        .filled = filled
    };

    return isfinite(e.xx) && isfinite(e.yx) && isfinite(e.yy) && w95_plot_register(ctx, series, w95_data_ellipse, &e, sizeof(e));
}

typedef struct{
    s_w95_xy data;
    double width;
    double inner;
} s_w95_polar_bars;

/*========================================================================*/

static void w95_data_polar_bars(s_w95 *ctx, const s_w95_series *s, const void *payload, bool fit){
    const s_w95_polar_bars *bars = payload;
    const double quadrant = 1.5707963267948966;

    for(size_t i = 0; i < bars->data.y.count; ++i){
        s_w95_point p = w95_xy_at(bars->data, i);
        double outer = bars->inner + p.y;
        ++ctx->plot.metrics.processed;

        if(!isfinite(p.x) || !isfinite(outer) || p.y <= 0){
            continue;
        }

        double center = remainder(p.x, 4 * quadrant);
        double from = center - bars->width / 2, to = center + bars->width / 2;
        s_w95_point low = {DBL_MAX, DBL_MAX}, high = {-DBL_MAX, -DBL_MAX};
        int first = (int)ceil(from / quadrant), last = (int)floor(to / quadrant);

        for(int j = first - 2; j <= last; ++j){
            double angle = j == first - 2 ? from : j == first - 1 ? to : j * quadrant;
            double x = cos(angle), y = sin(angle);
            low.x = fmin(low.x, fmin(x * bars->inner, x * outer));
            low.y = fmin(low.y, fmin(y * bars->inner, y * outer));
            high.x = fmax(high.x, fmax(x * bars->inner, x * outer));
            high.y = fmax(high.y, fmax(y * bars->inner, y * outer));
        }

        if(fit){
            w95_plot_fit_point(ctx, low);
            w95_plot_fit_point(ctx, high);
        }else if(w95_data_visible(ctx, low, high)){
            w95_data_sector(ctx, (s_w95_point){0}, bars->inner, outer, from, to, s->fill);
            w95_plot_nearest(ctx, w95_data_point(outer * cos(center), outer * sin(center)));
            ++ctx->plot.metrics.visible;
        }
    }
}

/*========================================================================*/

bool w95_plot_polar_bars(s_w95 *ctx, s_w95_series series, s_w95_xy data, double angular_width, double inner_radius){
    s_w95_polar_bars item = {data, angular_width, inner_radius};

    return ctx && angular_width > 0 && angular_width <= 6.283185307179586 && isfinite(inner_radius) && inner_radius >= 0 && w95_plot_register(ctx, series, w95_data_polar_bars, &item, sizeof(item));
}

/*========================================================================*/

bool w95_plot_nested_donut(s_w95 *ctx, const s_w95_ring *rings, size_t count, s_w95_point center, double inner_radius, double outer_radius, double start_radians){
    if(!ctx || !ctx->plot.active || ctx->plot.replay || !rings || !count || !isfinite(center.x) || !isfinite(center.y)){
        return false;
    }

    size_t first = ctx->plot.count, used = ctx->plot.used;

    for(size_t i = 0; i < count; ++i){
        double inner = w95_data_lerp(inner_radius, outer_radius, (double)i / count);
        double outer = w95_data_lerp(inner_radius, outer_radius, (double)(i + 1) / count);

        if(!w95_plot_pie_ex(ctx, rings[i].slices, rings[i].values, center, outer, inner, start_radians, W95_PIE_BORDER, (s_w95_value_labels){0})){
            ctx->plot.count = first;
            ctx->plot.used = used;
            return false;
        }
    }

    return true;
}

typedef struct{
    size_t index;
    s_w95_point center;
    double radius;
} s_w95_packed_disc;

/*========================================================================*/

static int w95_data_disc_index(const void *left, const void *right){
    const s_w95_packed_disc *a = left, *b = right;

    return a->index < b->index ? -1 : a->index > b->index;
}

/*========================================================================*/

static int w95_data_disc_order(const void *left, const void *right){
    const s_w95_packed_disc *a = left, *b = right;

    if(a->radius != b->radius){
        return a->radius > b->radius ? -1 : 1;
    }

    return w95_data_disc_index(left, right);
}

/*========================================================================*/

static void w95_data_packed_disc(s_w95 *ctx, const s_w95_series *s, const void *payload, bool fit){
    const s_w95_packed_disc *d = payload;
    s_w95_point a = {d->center.x - d->radius, d->center.y - d->radius};
    s_w95_point b = {d->center.x + d->radius, d->center.y + d->radius};
    ++ctx->plot.metrics.processed;

    if(fit){
        w95_plot_fit_point(ctx, a);
        w95_plot_fit_point(ctx, b);
    }else if(w95_data_visible(ctx, a, b)){
        w95_data_sector(ctx, d->center, 0, d->radius, 0, 6.283185307179586, s->fill);
        w95_plot_nearest(ctx, d->center);
        ++ctx->plot.metrics.visible;
    }
}

/*========================================================================*/

bool w95_plot_packed_bubbles(s_w95 *ctx, const s_w95_series *series, s_w95_values areas, double gap){
    if(!ctx || !ctx->plot.active || ctx->plot.replay || !series || !isfinite(gap) || gap < 0 || !areas.count || areas.count > SIZE_MAX / sizeof(s_w95_packed_disc)){
        return false;
    }

    s_w95_packed_disc *discs = w95_plot_scratch(ctx, areas.count * sizeof(*discs));

    if(!discs){
        return false;
    }

    size_t count = 0;
    double width = 0;

    for(size_t i = 0; i < areas.count; ++i){
        double area = w95_value_at(areas, i);

        if(isfinite(area) && area > 0){
            double r = sqrt(area) * 0.5641895835477563;
            discs[count++] = (s_w95_packed_disc){.index = i, .radius = r};
            width = hypot(width, 2 * r + gap);
        }
    }

    if(!isfinite(width)){
        return false;
    }

    qsort(discs, count, sizeof(*discs), w95_data_disc_order);
    size_t first = ctx->plot.count, used = ctx->plot.used, row = 0, prior = 0;
    double y = 0, older_top = -DBL_MAX, previous_top = 0, previous_width = 0;
    bool staggered = false;

    while(row < count){
        double used_width = 0, radius = discs[row].radius;
        size_t end = row;

        while(end < count){
            double add = 2 * discs[end].radius + (end == row ? 0 : gap);

            if(end > row && used_width + add / 2 > width){
                break;
            }

            used_width += add;
            ++end;
        }

        //<----- sweep the preceding row for tangencies; older rows lie below older_top.
        staggered = row && !staggered && fabs(used_width - previous_width) < radius;
        double x = -used_width / 2 + (staggered ? radius / 2 : 0);
        double next_y = row ? fmax(y, older_top + radius + gap) : 0;
        size_t neighbor = prior;

        for(size_t i = row; i < end; ++i){
            discs[i].center.x = x + discs[i].radius;
            x += 2 * discs[i].radius + gap;

            while(neighbor < row && discs[neighbor].center.x + discs[neighbor].radius + gap <= discs[i].center.x - discs[i].radius){
                ++neighbor;
            }

            for(size_t j = neighbor; j < row; ++j){
                double separation = discs[i].radius + discs[j].radius + gap;
                double dx = discs[j].center.x - discs[i].center.x;

                if(dx >= separation){
                    break;
                }

                double fraction = dx / separation;
                double dy = separation * sqrt(fmax(0, (1 - fraction) * (1 + fraction)));
                next_y = fmax(next_y, y + dy);
            }
        }

        for(size_t i = row; i < end; ++i){
            discs[i].center.y = next_y;
        }

        if(row){
            older_top = fmax(older_top, previous_top);
        }

        previous_width = used_width;
        previous_top = next_y + radius;
        prior = row;
        row = end;
        y = next_y;
    }

    if(!isfinite(previous_top)){
        return false;
    }

    double middle = count ? (previous_top - discs[0].radius) / 2 : 0;
    qsort(discs, count, sizeof(*discs), w95_data_disc_index);

    for(size_t i = 0; i < count; ++i){
        discs[i].center.y -= middle;

        if(!w95_plot_register(ctx, series[discs[i].index], w95_data_packed_disc, &discs[i], sizeof(discs[i]))){
            ctx->plot.count = first;
            ctx->plot.used = used;
            return false;
        }
    }

    return true;
}

typedef struct{
    size_t incoming;
    size_t first_link;
    size_t column;
    long double input;
    long double output;
    double x;
    double y;
    double height;
} s_w95_flow_node;

typedef struct{
    size_t next;
    double from;
    double to;
    double height;
} s_w95_flow_link;

typedef struct{
    size_t queue;
    size_t count;
    long double total;
    double cursor;
} s_w95_flow_column;

typedef struct{
    const s_w95_sankey_node *nodes;
    const s_w95_sankey_link *links;
    size_t node_count;
    size_t link_count;
    size_t node_offset;
    size_t link_offset;
    double width;
} s_w95_flow_layout;

/*========================================================================*/

//<----- use longest paths for columns and one flow scale across the entire diagram.
static bool w95_data_flow_layout(s_w95 *ctx, s_w95_flow_layout *layout){
    size_t count = layout->node_count;
    s_w95_flow_column *col = w95_plot_scratch(ctx, count * sizeof(*col));

    if(!col){
        return false;
    }

    s_w95_flow_node *node = (void *)(ctx->plot.arena + layout->node_offset);
    s_w95_flow_link *link = (void *)(ctx->plot.arena + layout->link_offset);
    memset(col, 0, count * sizeof(*col));
    memset(node, 0, count * sizeof(*node));

    for(size_t i = 0; i < count; ++i){
        node[i].first_link = SIZE_MAX;
    }

    for(size_t i = 0; i < layout->link_count; ++i){
        s_w95_sankey_link edge = layout->links[i];

        if(edge.source >= count || edge.target >= count || !isfinite(edge.value) || edge.value <= 0){
            return false;
        }

        link[i].next = node[edge.source].first_link;
        node[edge.source].first_link = i;
        ++node[edge.target].incoming;
        node[edge.source].output += edge.value;
        node[edge.target].input += edge.value;
    }

    size_t queued = 0, last = 0;

    for(size_t i = 0; i < count; ++i){
        if(!node[i].incoming){
            col[queued++].queue = i;
        }
    }

    for(size_t i = 0; i < queued; ++i){
        s_w95_flow_node *src = &node[col[i].queue];

        for(size_t j = src->first_link; j != SIZE_MAX; j = link[j].next){
            s_w95_flow_node *dst = &node[layout->links[j].target];

            if(dst->column <= src->column){
                dst->column = src->column + 1;
            }

            if(last < dst->column){
                last = dst->column;
            }

            if(--dst->incoming == 0){
                col[queued++].queue = layout->links[j].target;
            }
        }
    }

    if(queued != count || !last){
        return false;
    }

    long double max_flow = 0;

    for(size_t i = 0; i < count; ++i){
        max_flow = fmaxl(max_flow, fmaxl(node[i].input, node[i].output));
    }

    if(!isfinite(max_flow) || max_flow <= 0){
        return false;
    }

    size_t busiest = 1;

    for(size_t i = 0; i < count; ++i){
        s_w95_flow_column *c = &col[node[i].column];
        node[i].height = (double)(fmaxl(node[i].input, node[i].output) / max_flow);

        if(!node[i].height && !node[i].input && !node[i].output){
            node[i].height = 0.05;
        }

        c->total += node[i].height;
        ++c->count;

        if(c->count > busiest){
            busiest = c->count;
        }
    }

    double gap = busiest > 1 ? 0.18 / (double)(busiest - 1) : 0;
    double scale = DBL_MAX;

    for(size_t i = 0; i <= last; ++i){
        if(col[i].total > 0){
            scale = fmin(scale, (1 - gap * (col[i].count - 1)) / (double)col[i].total);
        }
    }

    for(size_t i = 0; i <= last; ++i){
        col[i].cursor = (1 - (double)col[i].total * scale - (col[i].count - 1) * gap) / 2;
    }

    layout->width = 0.18 / (last + 1);

    for(size_t i = 0; i < count; ++i){
        s_w95_flow_node *n = &node[i];
        n->x = (double)n->column / last * (1 - layout->width);
        n->y = col[n->column].cursor;
        n->height *= scale;
        col[n->column].cursor += n->height + gap;
        n->input = n->output = n->y;
    }

    for(size_t i = 0; i < layout->link_count; ++i){
        s_w95_sankey_link edge = layout->links[i];
        link[i].height = (double)(edge.value / max_flow * scale);
        link[i].from = (double)node[edge.source].output;
        link[i].to = (double)node[edge.target].input;
        node[edge.source].output += link[i].height;
        node[edge.target].input += link[i].height;
    }

    return true;
}

/*========================================================================*/

static void w95_data_flow(s_w95 *ctx, const s_w95_series *s, const void *payload, bool fit){
    const s_w95_flow_layout *layout = payload;

    if(fit){
        w95_plot_fit_point(ctx, (s_w95_point){0, 0});
        w95_plot_fit_point(ctx, (s_w95_point){1, 1});
        return;
    }

    const s_w95_flow_node *nodes = (const void *)(ctx->plot.arena + layout->node_offset);
    const s_w95_flow_link *links = (const void *)(ctx->plot.arena + layout->link_offset);

    for(size_t i = 0; i < layout->link_count; ++i){
        s_w95_sankey_link edge = layout->links[i];
        const s_w95_flow_link *link = &links[i];
        double x0 = nodes[edge.source].x + layout->width, x1 = nodes[edge.target].x;
        s_w95_color color = layout->nodes[edge.source].color;
        color = color ? color : w95_plot_palette(ctx, edge.source);
        color = (color & ~255u) | ((color & 255u) * (s->fill & 255u) / 510u);
        s_w95_point top = {x0, link->from + link->height};
        ++ctx->plot.metrics.processed;

        if(!w95_data_visible(ctx, w95_data_point(x0, fmin(link->from, link->to)), w95_data_point(x1, fmax(link->from, link->to) + link->height))){
            continue;
        }

        for(int j = 1; j <= 24; ++j){
            double t = (double)j / 24;
            double y = w95_data_lerp(link->from, link->to, t * t * (3 - 2 * t));
            s_w95_point next = {w95_data_lerp(x0, x1, t), y + link->height};
            w95_data_band(ctx, top, next, top.y - link->height, y, color);
            top = next;
        }

        ++ctx->plot.metrics.visible;
    }

    for(size_t i = 0; i < layout->node_count; ++i){
        const s_w95_flow_node *n = &nodes[i];
        s_w95_point a = {n->x, n->y}, b = {n->x + layout->width, n->y + n->height};
        ++ctx->plot.metrics.processed;

        if(!w95_data_visible(ctx, a, b)){
            continue;
        }

        s_w95_color color = layout->nodes[i].color;
        color = color ? color : w95_plot_palette(ctx, i);
        w95_plot_rectangle(ctx, a, b, (color & ~255u) | ((color & 255u) * (s->fill & 255u) / 255u));
        w95_plot_nearest(ctx, w95_data_point(n->x + layout->width / 2, n->y + n->height / 2));
        ++ctx->plot.metrics.visible;
        const char *label = layout->nodes[i].label;
        double px, py;
        bool left = n->x > 0.5;
        s_w95_point anchor = {left ? a.x : b.x, n->y + n->height / 2};

        if(label && w95_plot_pixels(ctx, anchor, &px, &py)){
            s_w95_rect area = w95_plot_area(ctx);
            px += left ? -w95_text_width(ctx, label) - 3 : 3;

            if(px >= area.x && px < area.x + area.w && py >= area.y && py < area.y + area.h){
                w95_text(ctx, (int)px, (int)py - W95_FONT_LINE / 2, label, ctx->style.text);
            }
        }
    }
}

/*========================================================================*/

bool w95_plot_sankey(s_w95 *ctx, s_w95_series series, const s_w95_sankey_node *nodes, size_t node_count, const s_w95_sankey_link *links, size_t link_count){
    if(!ctx || !ctx->plot.active || ctx->plot.replay || !nodes || !node_count || !links || !link_count || node_count > SIZE_MAX / sizeof(s_w95_flow_column)){
        return false;
    }

    size_t used = ctx->plot.used;
    s_w95_flow_layout layout = {.nodes = nodes, .links = links, .node_count = node_count, .link_count = link_count};
    layout.node_offset = w95_data_slots(ctx, node_count, sizeof(s_w95_flow_node));
    layout.link_offset = w95_data_slots(ctx, link_count, sizeof(s_w95_flow_link));

    if(layout.node_offset == SIZE_MAX || layout.link_offset == SIZE_MAX || !w95_data_flow_layout(ctx, &layout) || !w95_plot_register(ctx, series, w95_data_flow, &layout, sizeof(layout))){
        ctx->plot.used = used;
        return false;
    }

    return true;
}

/*========================================================================*/

static double w95_data_longitude(double lon, double center){
    double relative = fmod(lon - center, 360);

    if(!isfinite(relative)){
        relative = fmod(fmod(lon, 360) - fmod(center, 360), 360);
    }

    return relative > 180 ? relative - 360 : relative < -180 ? relative + 360 : relative;
}

/*========================================================================*/

//<----- geographic longitude is already relative to the central meridian, preserving both map edges.
static bool w95_data_project(s_w95_projection p, s_w95_point in, s_w95_point *out){
    const double rad = 0.017453292519943295, half_pi = 1.5707963267948966;

    if(!isfinite(in.x) || !isfinite(in.y)){
        return false;
    }
    if(p.kind == W95_PROJ_CUSTOM){
        return p.forward && p.forward(in, out, p.user) && isfinite(out->x) && isfinite(out->y);
    }
    if(p.kind == W95_PROJ_SKEW_LOG_P){
        double reference = p.reference_pressure ? p.reference_pressure : 1000;

        if(in.y <= 0 || !isfinite(reference) || reference <= 0){
            return false;
        }

        out->y = log(reference) - log(in.y);
        out->x = in.x + p.skew * out->y;
        return isfinite(out->x);
    }
    if(fabs(in.y) > 90){
        return false;
    }

    double lon = in.x * rad, lat = in.y * rad, c = cos(lat), v = sin(lat);

    switch(p.kind){
        case W95_PROJ_EQUIRECTANGULAR:
            *out = w95_data_point(lon, lat);
            break;
        case W95_PROJ_AITOFF:{
            double a = acos(fmin(1, fmax(-1, c * cos(lon / 2))));
            double scale = a > 1e-8 ? a / sin(a) : 1;
            *out = w95_data_point(2 * scale * c * sin(lon / 2), scale * v);
            break;
        }
        case W95_PROJ_HAMMER:{
            double scale = sqrt(2 / (1 + c * cos(lon / 2)));
            *out = w95_data_point(2 * scale * c * sin(lon / 2), scale * v);
            break;
        }
        case W95_PROJ_MOLLWEIDE:{
            double theta = lat;

            if(fabs(in.y) < 90){
                double target = 2 * half_pi * v;

                for(int i = 0; i < 32; ++i){
                    double cosine = cos(theta);
                    double step = (2 * theta + sin(2 * theta) - target) / (4 * cosine * cosine);
                    theta = fmin(half_pi, fmax(-half_pi, theta - step));

                    if(fabs(step) < 1e-12){
                        break;
                    }
                }
            }

            *out = w95_data_point(sqrt(2.0) / half_pi * lon * cos(theta), sqrt(2.0) * sin(theta));
            break;
        }
        case W95_PROJ_LAMBERT_AZIMUTHAL:{
            if(!isfinite(p.central_latitude) || fabs(p.central_latitude) > 90){
                return false;
            }

            double origin = p.central_latitude * rad;
            double dot = sin(origin) * v + cos(origin) * c * cos(lon);
            double east = c * sin(lon), north = cos(origin) * v - sin(origin) * c * cos(lon);
            double norm = hypot(east, north);

            if(dot < 0 && norm < 4 * DBL_EPSILON){
                return false;
            }

            double factor = dot < 0 ? sqrt(2 * (1 - dot)) / norm : sqrt(2 / (1 + dot));
            *out = w95_data_point(factor * east, factor * north);
            break;
        }
        case W95_PROJ_MERCATOR:
            if(fabs(in.y) == 90){
                return false;
            }

            *out = w95_data_point(lon, asinh(tan(lat)));
            break;
        default:
            return false;
    }

    return isfinite(out->x) && isfinite(out->y);
}

/*========================================================================*/

bool w95_project_point(s_w95_projection projection, s_w95_point source, s_w95_point *projected){
    if(!projected){
        return false;
    }
    if((unsigned)projection.kind <= W95_PROJ_MERCATOR){
        source.x = w95_data_longitude(source.x, projection.central_longitude);
    }

    return w95_data_project(projection, source, projected);
}

typedef struct{
    s_w95_projection projection;
    s_w95_xy data;
    s_w95_graticule grid;
    bool scatter;
    bool graticule;
} s_w95_projected_item;

/*========================================================================*/

static void w95_data_project_piece(s_w95 *ctx, const s_w95_series *s, s_w95_projection proj, s_w95_point a, s_w95_point b, int steps, bool fit){
    s_w95_point previous = {0};
    bool connected = false;

    for(int i = 0; i <= steps; ++i){
        double f = (double)i / steps;
        s_w95_point p, src = {w95_data_lerp(a.x, b.x, f), w95_data_lerp(a.y, b.y, f)};
        ++ctx->plot.metrics.processed;

        if(!w95_data_project(proj, src, &p)){
            connected = false;
            continue;
        }

        if(fit){
            w95_plot_fit_point(ctx, p);
        }else if(connected && w95_data_visible(ctx, previous, p)){
            //<----- the single antipode of an azimuthal map opens into its circular boundary.
            if(proj.kind != W95_PROJ_LAMBERT_AZIMUTHAL || hypot(p.x - previous.x, p.y - previous.y) < 1){
                w95_data_stroke(ctx, s, previous, p);
                ++ctx->plot.metrics.visible;
            }
        }

        previous = p;
        connected = true;
    }
}

/*========================================================================*/

static void w95_data_project_line(s_w95 *ctx, const s_w95_series *s, s_w95_projection proj, s_w95_point a, s_w95_point b, bool subdivide, bool fit){
    if(!isfinite(a.x) || !isfinite(a.y) || !isfinite(b.x) || !isfinite(b.y)){
        return;
    }
    if((unsigned)proj.kind > W95_PROJ_MERCATOR){
        w95_data_project_piece(ctx, s, proj, a, b, subdivide ? 8 : 1, fit);
        return;
    }
    if(fabs(a.y) > 90 || fabs(b.y) > 90){
        return;
    }

    a.x = w95_data_longitude(a.x, proj.central_longitude);
    b.x = w95_data_longitude(b.x, proj.central_longitude);

    if(!isfinite(a.x) || !isfinite(b.x)){
        return;
    }

    double dx = b.x - a.x, short_dx = remainder(dx, 360);
    int steps = subdivide ? (int)fmax(1, ceil(fmax(fabs(short_dx), fabs(b.y - a.y)) / 4)) : 1;

    if(fabs(dx) > 180 && short_dx != 0){
        double edge = dx < 0 ? 180 : -180;
        double y = w95_data_lerp(a.y, b.y, (edge - a.x) / short_dx);
        w95_data_project_piece(ctx, s, proj, a, w95_data_point(edge, y), steps, fit);
        a = w95_data_point(-edge, y);
    }else if(fabs(dx) > 180){
        a.x = b.x;
    }

    w95_data_project_piece(ctx, s, proj, a, b, steps, fit);
}

/*========================================================================*/

static void w95_data_graticule(s_w95 *ctx, const s_w95_series *s, const s_w95_projected_item *item, bool fit){
    const s_w95_graticule *g = &item->grid;

    for(int dir = 0; dir < 2; ++dir){
        s_w95_range ticks = dir ? g->y : g->x, domain = dir ? g->x : g->y;
        double step = dir ? g->y_step : g->x_step;
        size_t count = 1 + (size_t)floor((ticks.max - ticks.min) / step + 1e-12);

        for(size_t k = 0; k < count; ++k){
            double v = ticks.min + step * k;
            s_w95_point last = w95_data_orient(v, domain.min, dir != 0);

            for(int j = 1; j <= 64; ++j){
                s_w95_point p = w95_data_orient(v, w95_data_lerp(domain.min, domain.max, j / 64.0), dir != 0);
                w95_data_project_line(ctx, s, item->projection, last, p, false, fit);
                last = p;
            }

            if(!fit && g->labels){
                double f = dir ? 0.02 : item->projection.kind <= W95_PROJ_MERCATOR ? 0.5 : 1;
                s_w95_point anchor = w95_data_orient(v, w95_data_lerp(domain.min, domain.max, f), dir != 0);
                s_w95_point p;
                double x, y;
                s_w95_rect area = w95_plot_area(ctx);

                if(w95_project_point(item->projection, anchor, &p) && w95_plot_pixels(ctx, p, &x, &y) && x >= area.x && x < area.x + area.w && y >= area.y && y < area.y + area.h){
                    char text[32];
                    snprintf(text, sizeof(text), "%.5g", v);
                    w95_text(ctx, (int)x + 2, (int)y - W95_FONT_LINE, text, ctx->style.text);
                }
            }
        }
    }
}

/*========================================================================*/

static void w95_data_projected(s_w95 *ctx, const s_w95_series *s, const void *payload, bool fit){
    const s_w95_projected_item *item = payload;

    if(item->graticule){
        w95_data_graticule(ctx, s, item, fit);
        return;
    }

    s_w95_point last = {NAN, NAN};

    for(size_t i = 0; i < item->data.y.count; ++i){
        s_w95_point src = w95_xy_at(item->data, i), p;
        ++ctx->plot.metrics.processed;

        if(!w95_project_point(item->projection, src, &p)){
            last.x = NAN;
            continue;
        }

        if(!item->scatter && isfinite(last.x)){
            w95_data_project_line(ctx, s, item->projection, last, src, true, fit);
        }

        if(fit){
            w95_plot_fit_point(ctx, p);
        }else if(w95_data_visible(ctx, p, p)){
            w95_plot_nearest(ctx, p);

            if(item->scatter || s->marker){
                w95_plot_marker(ctx, p, s->color, s->marker_size, s->marker ? s->marker : W95_MARKER_CIRCLE);
            }

            ++ctx->plot.metrics.visible;
        }

        last = src;
    }
}

/*========================================================================*/

static bool w95_data_projection_valid(s_w95_projection p){
    if(p.kind == W95_PROJ_CUSTOM){
        return p.forward != NULL;
    }
    if(p.kind == W95_PROJ_SKEW_LOG_P){
        return isfinite(p.skew) && isfinite(p.reference_pressure) && p.reference_pressure >= 0;
    }

    return (unsigned)p.kind <= W95_PROJ_MERCATOR && isfinite(p.central_longitude) && (p.kind != W95_PROJ_LAMBERT_AZIMUTHAL || (isfinite(p.central_latitude) && fabs(p.central_latitude) <= 90));
}

/*========================================================================*/

bool w95_plot_projected(s_w95 *ctx, s_w95_series series, s_w95_projection projection, s_w95_xy data, bool scatter){
    s_w95_projected_item item = {.projection = projection, .data = data, .scatter = scatter};

    return ctx && w95_data_projection_valid(projection) && w95_plot_register(ctx, series, w95_data_projected, &item, sizeof(item));
}

/*========================================================================*/

bool w95_plot_graticule(s_w95 *ctx, s_w95_series series, s_w95_projection projection, s_w95_graticule grid){
    s_w95_projected_item item = {.projection = projection, .grid = grid, .graticule = true};

    if(!ctx || !w95_data_projection_valid(projection) || !isfinite(grid.x_step) || !isfinite(grid.y_step) || grid.x_step <= 0 || grid.y_step <= 0){
        return false;
    }

    double nx = (grid.x.max - grid.x.min) / grid.x_step, ny = (grid.y.max - grid.y.min) / grid.y_step;

    return nx > 0 && nx <= 1023 && ny > 0 && ny <= 1023 && w95_plot_register(ctx, series, w95_data_projected, &item, sizeof(item));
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

//<----- opengl renderer with a shared draw path for desktop opengl and webgl 2.
#if defined(W95_OPENGL) || defined(W95_GLFW_OPENGL)
#include <limits.h>
#include <string.h>

#ifdef __EMSCRIPTEN__
#include <GLES3/gl3.h>
#endif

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
    W95_GL_UNPACK_FLIP_Y_WEBGL = 0x9240,
    W95_GL_UNPACK_PREMULTIPLY_ALPHA_WEBGL = 0x9241,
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
    X(unsigned char, IsEnabled, (unsigned cap)) \
    X(void, Enable, (unsigned cap)) \
    X(void, Disable, (unsigned cap)) \
    X(void, ActiveTexture, (unsigned unit)) \
    X(void, BindSampler, (unsigned unit, unsigned sampler)) \
    X(void, GenTextures, (int count, unsigned *textures)) \
    X(void, DeleteTextures, (int count, const unsigned *textures)) \
    X(void, BindTexture, (unsigned target, unsigned texture)) \
    X(void, TexParameteri, (unsigned target, unsigned name, int value)) \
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
    X(void, DrawElements, (unsigned mode, int count, unsigned type, const void *indices))

#define W95_GL_DESKTOP_FUNCTIONS(X) \
    X(void, GetIntegeri_v, (unsigned name, unsigned index, int *value)) \
    X(void, GetBooleani_v, (unsigned name, unsigned index, unsigned char *value)) \
    X(const unsigned char *, GetStringi, (unsigned name, unsigned index)) \
    X(unsigned char, IsEnabledi, (unsigned cap, unsigned index)) \
    X(void, Enablei, (unsigned cap, unsigned index)) \
    X(void, Disablei, (unsigned cap, unsigned index)) \
    X(void, ColorMaski, (unsigned index, unsigned char r, unsigned char g, unsigned char b, unsigned char a)) \
    X(void, PolygonMode, (unsigned face, unsigned mode)) \
    X(void, TexParameteriv, (unsigned target, unsigned name, const int *values)) \
    X(void, TexImage2D, (unsigned target, int level, int internal, int width, int height, int border, unsigned format, unsigned type, const void *data)) \
    X(void, GetTexLevelParameteriv, (unsigned target, int level, unsigned name, int *value))

#define W95_GL_TYPE(result, name, args) typedef result (W95_GL_CALL *w95_gl_fn_##name) args;
W95_GL_FUNCTIONS(W95_GL_TYPE)
W95_GL_DESKTOP_FUNCTIONS(W95_GL_TYPE)
#undef W95_GL_TYPE

typedef void (W95_GL_CALL *w95_gl_blend_eq_i)(unsigned, unsigned, unsigned);

typedef void (W95_GL_CALL *w95_gl_blend_fn_i)(unsigned, unsigned, unsigned, unsigned, unsigned);

struct s_w95_gl{
#define W95_GL_FIELD(result, name, args) w95_gl_fn_##name name;
    W95_GL_FUNCTIONS(W95_GL_FIELD)
    W95_GL_DESKTOP_FUNCTIONS(W95_GL_FIELD)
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
#ifdef __EMSCRIPTEN__
    int font_mask;
#endif
    int clips;
};

/*========================================================================*/

static bool w95_gl_load_functions(s_w95_gl *gl, w95_gl_loader load){
#ifdef __EMSCRIPTEN__
    (void)load;
#define W95_GL_BIND(result, name, args) gl->name = gl##name;
    W95_GL_FUNCTIONS(W95_GL_BIND)
#undef W95_GL_BIND
    int major = 0;
    gl->GetIntegerv(W95_GL_MAJOR_VERSION, &major);

    return major >= 3;
#else
#define W95_GL_LOAD(result, name, args) gl->name = (w95_gl_fn_##name)load("gl" #name); if(!gl->name){ return false; }
    W95_GL_FUNCTIONS(W95_GL_LOAD)
    W95_GL_DESKTOP_FUNCTIONS(W95_GL_LOAD)
#undef W95_GL_LOAD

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
#endif
}
#undef W95_GL_FUNCTIONS
#undef W95_GL_DESKTOP_FUNCTIONS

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
#ifdef __EMSCRIPTEN__
#define W95_GL_SHADER_VERSION "#version 300 es\nprecision highp float;\n"
#else
#define W95_GL_SHADER_VERSION "#version 330 core\n"
#endif
    static const char vertex[] =
        W95_GL_SHADER_VERSION
        "layout(location=0) in vec2 pos; layout(location=1) in vec2 uv; layout(location=2) in vec4 color;\n"
        "uniform vec2 scale; out vec2 texcoord; out vec4 ink;\n"
        "void main(){ gl_Position=vec4(pos*scale+vec2(-1,1),0,1); texcoord=uv; ink=color; }";
    static const char fragment[] =
        W95_GL_SHADER_VERSION
        "in vec2 texcoord; in vec4 ink; uniform sampler2D img; layout(location=0) out vec4 pixel;\n"
#ifdef __EMSCRIPTEN__
        "uniform bool font_mask;\n"
        "void main(){ vec4 texel=texture(img,texcoord); pixel=(font_mask?vec4(1,1,1,texel.r):texel)*ink; }";
#else
        "void main(){ pixel=texture(img,texcoord)*ink; }";
#endif
#undef W95_GL_SHADER_VERSION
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
    static const unsigned unpack[] = {
        W95_GL_UNPACK_ALIGNMENT, W95_GL_UNPACK_ROW_LENGTH, W95_GL_UNPACK_SKIP_PIXELS, W95_GL_UNPACK_SKIP_ROWS,
#ifdef __EMSCRIPTEN__
        W95_GL_UNPACK_FLIP_Y_WEBGL, W95_GL_UNPACK_PREMULTIPLY_ALPHA_WEBGL,
#endif
    };
    int saved[sizeof(unpack) / sizeof(unpack[0])], binding, unpack_buffer, max_size;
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

    unsigned format = alpha ? W95_GL_RED : W95_GL_RGBA;
    unsigned internal = alpha ? W95_GL_R8 : W95_GL_RGBA8;
#ifdef __EMSCRIPTEN__
    //<----- webgl exposes immutable storage status in place of level dimension queries.
    int uploaded = 0;
    glTexStorage2D(GL_TEXTURE_2D, 1, internal, width, height);
    glGetTexParameteriv(GL_TEXTURE_2D, GL_TEXTURE_IMMUTABLE_FORMAT, &uploaded);

    if(uploaded){
        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, width, height, format, GL_UNSIGNED_BYTE, pixels);
    }
#else
    if(alpha){
        const int swizzle[] = {W95_GL_ONE, W95_GL_ONE, W95_GL_ONE, W95_GL_RED};
        gl->TexParameteriv(W95_GL_TEXTURE_2D, W95_GL_TEXTURE_SWIZZLE_RGBA, swizzle);
    }

    int actual_width = 0;
    gl->TexImage2D(W95_GL_TEXTURE_2D, 0, (int)internal, width, height, 0, format, W95_GL_UNSIGNED_BYTE, pixels);
    gl->GetTexLevelParameteriv(W95_GL_TEXTURE_2D, 0, W95_GL_TEXTURE_WIDTH, &actual_width);
    bool uploaded = actual_width == width;
#endif
    gl->BindTexture(W95_GL_TEXTURE_2D, (unsigned)binding);
    gl->BindBuffer(W95_GL_PIXEL_UNPACK_BUFFER, (unsigned)unpack_buffer);

    for(size_t i = 0; i < sizeof(unpack) / sizeof(unpack[0]); ++i){
        gl->PixelStorei(unpack[i], saved[i]);
    }

    if(!uploaded){
        gl->ctx->error = "texture upload failed";
        gl->DeleteTextures(1, &name);
        return 0;
    }

    return name;
}

/*========================================================================*/

s_w95_gl *w95_gl_create(s_w95 *ctx, w95_gl_loader load){
    if(!ctx){
        return NULL;
    }
#ifndef __EMSCRIPTEN__
    if(!load){
        return NULL;
    }
#endif

    s_w95_gl *gl = w95_allocate(ctx, sizeof(*gl));

    if(!gl){
        return NULL;
    }

    memset(gl, 0, sizeof(*gl));
    gl->ctx = ctx;

    if(!w95_gl_load_functions(gl, load)){
#ifdef __EMSCRIPTEN__
        ctx->error = "WebGL 2 is required";
#else
        ctx->error = "desktop OpenGL 3.3 is required";
#endif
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
#ifdef __EMSCRIPTEN__
    gl->font_mask = gl->GetUniformLocation(gl->program, "font_mask");
#endif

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
    W95_GL_DEPTH_TEST, W95_GL_CULL_FACE, W95_GL_STENCIL_TEST, W95_GL_RASTERIZER_DISCARD,
#ifndef __EMSCRIPTEN__
    W95_GL_PRIMITIVE_RESTART, W95_GL_FRAMEBUFFER_SRGB, W95_GL_COLOR_LOGIC_OP, W95_GL_SAMPLE_MASK,
#endif
    W95_GL_SAMPLE_ALPHA_TO_COVERAGE, W95_GL_SAMPLE_COVERAGE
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
#ifdef __EMSCRIPTEN__
    gl->GetIntegerv(W95_GL_SAMPLER_BINDING, &saved->sampler);
#else
    gl->GetIntegeri_v(W95_GL_SAMPLER_BINDING, 0, &saved->sampler);
    gl->GetIntegerv(W95_GL_POLYGON_MODE, saved->polygon);
    gl->PolygonMode(W95_GL_FRONT_AND_BACK, W95_GL_FILL);
#endif
    gl->BindSampler(0, 0);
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

#ifdef __EMSCRIPTEN__
    saved->blend_enabled = gl->IsEnabled(W95_GL_BLEND) != 0;
    gl->Enable(W95_GL_BLEND);
    glGetBooleanv(GL_COLOR_WRITEMASK, saved->colors);
    glColorMask(1, 1, 1, 1);
#else
    saved->blend_enabled = gl->IsEnabledi(W95_GL_BLEND, 0) != 0;
    gl->Enablei(W95_GL_BLEND, 0);
    gl->GetBooleani_v(W95_GL_COLOR_WRITEMASK, 0, saved->colors);
    gl->ColorMaski(0, 1, 1, 1, 1);
#endif
    w95_gl_blend(gl, W95_GL_FUNC_ADD, W95_GL_FUNC_ADD, W95_GL_SRC_ALPHA, W95_GL_ONE_MINUS_SRC_ALPHA, W95_GL_ONE, W95_GL_ONE_MINUS_SRC_ALPHA);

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

#ifdef __EMSCRIPTEN__
    if(!saved->blend_enabled){
        gl->Disable(W95_GL_BLEND);
    }

    glColorMask(saved->colors[0], saved->colors[1], saved->colors[2], saved->colors[3]);
#else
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
#endif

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
#ifdef __EMSCRIPTEN__
            glUniform1i(gl->font_mask, texture == gl->font);
#endif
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
#ifdef __EMSCRIPTEN__
#include <emscripten/em_js.h>

/*========================================================================*/

//<----- the built-in glfw port does not update GLFW_FOCUSED or implement cursor shapes.
EM_JS(int, w95_glfw_canvas_focused, (void), {
    return document.hasFocus() && document.activeElement === Module['canvas'];
})

/*========================================================================*/

EM_JS(void, w95_glfw_canvas_cursor, (int cursor), {
    Module['canvas'].style.cursor = ['default', 'text', 'pointer', 'ew-resize', 'ns-resize', 'nwse-resize', 'nesw-resize'][cursor];
})
#endif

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

    if(key >= GLFW_KEY_0 && key <= GLFW_KEY_9){
        return W95_KEY_0 + key - GLFW_KEY_0;
    }

    if(key >= GLFW_KEY_F3 && key <= GLFW_KEY_F12){
        return W95_KEY_F3 + key - GLFW_KEY_F3;
    }

    switch(key){
        case GLFW_KEY_F1: return W95_KEY_F1;
        case GLFW_KEY_INSERT: return W95_KEY_INSERT;
        case GLFW_KEY_MINUS: return W95_KEY_MINUS;
        case GLFW_KEY_EQUAL: return W95_KEY_EQUAL;
        case GLFW_KEY_LEFT_BRACKET: return W95_KEY_LEFT_BRACKET;
        case GLFW_KEY_RIGHT_BRACKET: return W95_KEY_RIGHT_BRACKET;
        case GLFW_KEY_SEMICOLON: return W95_KEY_SEMICOLON;
        case GLFW_KEY_APOSTROPHE: return W95_KEY_APOSTROPHE;
        case GLFW_KEY_COMMA: return W95_KEY_COMMA;
        case GLFW_KEY_PERIOD: return W95_KEY_PERIOD;
        case GLFW_KEY_SLASH: return W95_KEY_SLASH;
        case GLFW_KEY_BACKSLASH: return W95_KEY_BACKSLASH;
        case GLFW_KEY_GRAVE_ACCENT: return W95_KEY_GRAVE_ACCENT;
        case GLFW_KEY_F2: return W95_KEY_F2;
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
#ifdef __EMSCRIPTEN__
        w95_glfw_canvas_cursor(cursor);
#else
        glfwSetCursor(b->window, b->cursors[cursor]);
#endif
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

#ifdef __EMSCRIPTEN__
    bool focused = w95_glfw_canvas_focused();
#else
    bool focused = glfwGetWindowAttrib(b->window, GLFW_FOCUSED) != 0;
#endif

    if(!focused){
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
#ifdef __EMSCRIPTEN__
        b->renderer = w95_gl_create(ctx, NULL);
#else
        b->renderer = w95_gl_create(ctx, glfwGetProcAddress);
#endif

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
