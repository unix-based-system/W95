//<----- optional Win32 adapter. include w95.h with W95_SOFTWARE first.
//<----- define W95_WIN32_IMPLEMENTATION in one c translation unit.
#ifndef W95_WIN32_INCLUDED
#define W95_WIN32_INCLUDED

#if !defined(W95_H_INCLUDED) || !defined(W95_SOFTWARE)
#error "Include w95.h with W95_SOFTWARE before w95_win32.h"
#endif

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#ifdef __cplusplus
extern "C"{
#endif

typedef struct s_w95_win32 s_w95_win32;

typedef void (*w95_win32_draw_fn)(s_w95 *ctx, void *user);

//<----- the caller owns the window and context. detach on the ui thread before destroying either.
s_w95_win32 *w95_win32_attach(HWND window, s_w95 *ctx, w95_win32_draw_fn draw, void *user);
void w95_win32_detach(s_w95_win32 *host);
s_w95_software *w95_win32_renderer(s_w95_win32 *host);
bool w95_win32_event(s_w95_win32 *host, UINT message, WPARAM wparam, LPARAM lparam, LRESULT *result);
bool w95_win32_options(s_w95_win32 *host, float zoom, bool antialias);
bool w95_win32_failed(const s_w95_win32 *host);

#ifdef __cplusplus
}
#endif
#endif

#if defined(W95_WIN32_IMPLEMENTATION) && !defined(W95_WIN32_IMPLEMENTED)
#define W95_WIN32_IMPLEMENTED

#include <limits.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <shellapi.h>
#ifdef W95_WIN32_PER_MONITOR
#include <shellscalingapi.h>
#endif

struct s_w95_win32{
    HWND window;
    s_w95 *ctx;
    s_w95_software *renderer;
    w95_win32_draw_fn draw;
    void *user;
    s_w95_input input;
    int x;
    int y;
    int wheel_x;
    int wheel_y;
    WCHAR surrogate;
    HCURSOR cursors[W95_CURSOR_COUNT];
    LARGE_INTEGER frequency;
    uint8_t *pixels;
    size_t capacity;
    char *clipboard;
    float dpi;
    float zoom;
    bool antialias;
    bool tracking;
    bool canceled;
    bool failed;
    bool painting;
};

/*========================================================================*/

static double w95_win32_time(const s_w95_win32 *host){
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);

    return (double)now.QuadPart / host->frequency.QuadPart;
}

/*========================================================================*/

static float w95_win32_dpi(HMONITOR monitor){
#ifdef W95_WIN32_PER_MONITOR
    UINT x, y;

    if(monitor && SUCCEEDED(GetDpiForMonitor(monitor, MDT_EFFECTIVE_DPI, &x, &y)) && x){
        return x / 96.0f;
    }
#else
    (void)monitor;
#endif

    HDC dc = GetDC(NULL);
    int dpi = dc ? GetDeviceCaps(dc, LOGPIXELSX) : 0;

    if(dc){
        ReleaseDC(NULL, dc);
    }

    return dpi > 0 ? dpi / 96.0f : 1.0f;
}

/*========================================================================*/

static char *w95_win32_utf8(const WCHAR *text, int length){
    int bytes = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, text, length, NULL, 0, NULL, NULL);

    if(!bytes){
        return NULL;
    }

    char *out = malloc((size_t)bytes);

    if(out && !WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, text, length, out, bytes, NULL, NULL)){
        free(out);
        return NULL;
    }

    return out;
}

/*========================================================================*/

static const char *w95_win32_clipboard(void *user){
    s_w95_win32 *host = user;

    if(!OpenClipboard(host->window)){
        return NULL;
    }

    HANDLE object = GetClipboardData(CF_UNICODETEXT);
    const WCHAR *text = object ? GlobalLock(object) : NULL;
    char *copy = NULL;

    if(text){
        size_t maximum = GlobalSize(object) / sizeof(WCHAR);
        size_t length = 0;

        while(length < maximum && length < INT_MAX && text[length]){
            ++length;
        }

        if(length < maximum && length < INT_MAX){
            copy = w95_win32_utf8(text, (int)length + 1);
        }

        GlobalUnlock(object);
    }

    CloseClipboard();
    free(host->clipboard);
    host->clipboard = copy;

    return copy;
}

/*========================================================================*/

static void w95_win32_copy(void *user, const char *text){
    s_w95_win32 *host = user;
    int length = text ? MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text, -1, NULL, 0) : 0;

    if(length <= 0){
        return;
    }

    HGLOBAL object = GlobalAlloc(GMEM_MOVEABLE, (size_t)length * sizeof(WCHAR));
    WCHAR *wide = object ? GlobalLock(object) : NULL;

    if(wide){
        bool converted = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text, -1, wide, length) != 0;
        GlobalUnlock(object);

        if(converted && OpenClipboard(host->window)){
            if(EmptyClipboard() && SetClipboardData(CF_UNICODETEXT, object)){
                object = NULL;
            }

            CloseClipboard();
        }
    }

    if(object){
        GlobalFree(object);
    }
}

#ifndef W95_NO_APPLICATION

typedef struct{
    int index;
    HMONITOR monitor;
    RECT rect;
} s_w95_win32_display;

/*========================================================================*/

static BOOL CALLBACK w95_win32_visit(HMONITOR monitor, HDC dc, LPRECT rect, LPARAM user){
    s_w95_win32_display *display = (s_w95_win32_display *)user;
    (void)dc;

    if(!display->index--){
        display->monitor = monitor;
        display->rect = *rect;
        return FALSE;
    }

    return TRUE;
}

/*========================================================================*/

static bool w95_win32_monitor(void *user, int index, s_w95_rect *bounds, float *scale){
    s_w95_win32_display display = {.index = index};
    (void)user;
    EnumDisplayMonitors(NULL, NULL, w95_win32_visit, (LPARAM)&display);

    if(!display.monitor){
        return false;
    }

    RECT r = display.rect;
    *bounds = (s_w95_rect){r.left, r.top, r.right - r.left, r.bottom - r.top};
    *scale = w95_win32_dpi(display.monitor);

    return true;
}

/*========================================================================*/

static bool w95_win32_request(void *user, unsigned service, const char *title, const char *text, w95_path_fn done, void *target){
    s_w95_win32 *host = user;
    (void)title;
    (void)text;
    (void)done;
    (void)target;

    if(service != W95_SERVICE_ATTENTION){
        return false;
    }

    FLASHWINFO flash = {sizeof(flash), host->window, FLASHW_TRAY, 3, 0};
    FlashWindowEx(&flash);

    return true;
}

/*========================================================================*/

static void w95_win32_drop(s_w95_win32 *host, HDROP files){
    UINT count = DragQueryFileW(files, UINT_MAX, NULL, 0);

    for(UINT i = 0; i < count; ++i){
        UINT n = DragQueryFileW(files, i, NULL, 0);

        if(!n || n >= INT_MAX){
            continue;
        }

        WCHAR *path = malloc(((size_t)n + 1) * sizeof(*path));

        if(path && DragQueryFileW(files, i, path, n + 1) == n){
            char *utf8 = w95_win32_utf8(path, (int)n + 1);

            if(utf8){
                w95_file_dropped(host->ctx, utf8);
                free(utf8);
            }
        }

        free(path);
    }

    DragFinish(files);
}
#endif

/*========================================================================*/

static int w95_win32_key(WPARAM key){
    if(key >= 'A' && key <= 'Z'){
        return W95_KEY_A + (int)(key - 'A');
    }
    if(key >= '0' && key <= '9'){
        return W95_KEY_0 + (int)(key - '0');
    }
    if(key >= VK_F3 && key <= VK_F12){
        return W95_KEY_F3 + (int)(key - VK_F3);
    }

    switch(key){
        case VK_TAB: return W95_KEY_TAB;
        case VK_RETURN: return W95_KEY_ENTER;
        case VK_SPACE: return W95_KEY_SPACE;
        case VK_ESCAPE: return W95_KEY_ESCAPE;
        case VK_LEFT: return W95_KEY_LEFT;
        case VK_RIGHT: return W95_KEY_RIGHT;
        case VK_UP: return W95_KEY_UP;
        case VK_DOWN: return W95_KEY_DOWN;
        case VK_HOME: return W95_KEY_HOME;
        case VK_END: return W95_KEY_END;
        case VK_PRIOR: return W95_KEY_PAGE_UP;
        case VK_NEXT: return W95_KEY_PAGE_DOWN;
        case VK_BACK: return W95_KEY_BACKSPACE;
        case VK_DELETE: return W95_KEY_DELETE;
        case VK_INSERT: return W95_KEY_INSERT;
        case VK_MENU: return W95_KEY_ALT;
        case VK_F1: return W95_KEY_F1;
        case VK_F2: return W95_KEY_F2;
        case VK_OEM_MINUS: return W95_KEY_MINUS;
        case VK_OEM_PLUS: return W95_KEY_EQUAL;
        case VK_OEM_4: return W95_KEY_LEFT_BRACKET;
        case VK_OEM_6: return W95_KEY_RIGHT_BRACKET;
        case VK_OEM_1: return W95_KEY_SEMICOLON;
        case VK_OEM_7: return W95_KEY_APOSTROPHE;
        case VK_OEM_COMMA: return W95_KEY_COMMA;
        case VK_OEM_PERIOD: return W95_KEY_PERIOD;
        case VK_OEM_2: return W95_KEY_SLASH;
        case VK_OEM_5: return W95_KEY_BACKSLASH;
        case VK_OEM_3: return W95_KEY_GRAVE_ACCENT;
        default: return -1;
    }
}

/*========================================================================*/

static void w95_win32_character(s_w95_win32 *host, WCHAR ch){
    WCHAR pair[2] = {host->surrogate, ch};
    host->surrogate = 0;

    if(ch >= 0xd800u && ch <= 0xdbffu){
        host->surrogate = ch;
        return;
    }
    if(ch < 32 || ch == 127 || ((ch >= 0xdc00u && ch <= 0xdfffu) && !pair[0])){
        return;
    }

    char *dest = host->input.text;
    size_t used = strlen(dest);
    size_t space = sizeof(host->input.text) - used - 1;
    bool low = ch >= 0xdc00u && ch <= 0xdfffu;
    char encoded[4];
    int bytes = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, low ? pair : pair + 1, low ? 2 : 1, encoded, 4, NULL, NULL);

    if(bytes > 0 && (size_t)bytes <= space){
        memcpy(dest + used, encoded, (size_t)bytes);
        dest[used + bytes] = 0;
    }
}

/*========================================================================*/

static void w95_win32_cancel(s_w95_win32 *host){
    host->input = (s_w95_input){.unfocused = host->input.unfocused};
    host->wheel_x = host->wheel_y = 0;
    host->surrogate = 0;
    host->canceled = true;

    if(GetCapture() == host->window){
        ReleaseCapture();
    }
}

/*========================================================================*/

static void w95_win32_button(s_w95_win32 *host, UINT message){
    int button = message == WM_LBUTTONDOWN || message == WM_LBUTTONUP ? W95_MOUSE_LEFT :
                 message == WM_RBUTTONDOWN || message == WM_RBUTTONUP ? W95_MOUSE_RIGHT : W95_MOUSE_MIDDLE;
    bool down = message == WM_LBUTTONDOWN || message == WM_RBUTTONDOWN || message == WM_MBUTTONDOWN;
    s_w95_input *in = &host->input;
    in->pressed[button] |= down && !in->down[button];
    in->released[button] |= !down && in->down[button];
    in->down[button] = down;

    if(down){
        SetFocus(host->window);
        SetCapture(host->window);
    }else if(!in->down[0] && !in->down[1] && !in->down[2] && GetCapture() == host->window){
        ReleaseCapture();
    }
}

/*========================================================================*/

static void w95_win32_schedule(s_w95_win32 *host){
#ifndef W95_NO_APPLICATION
    double delay = w95_frame_delay(host->ctx, w95_win32_time(host));
#else
    double delay = w95_layout_pending(host->ctx) ? 0 : -1;
#endif

    KillTimer(host->window, (UINT_PTR)host);

    if(delay == 0){
        InvalidateRect(host->window, NULL, FALSE);
    }else if(delay > 0){
        UINT milliseconds = (UINT)fmin(USER_TIMER_MAXIMUM, ceil(delay * 1000));

        if(!SetTimer(host->window, (UINT_PTR)host, milliseconds, NULL)){
            host->failed = true;
        }
    }
}

/*========================================================================*/

static void w95_win32_cursor(s_w95_win32 *host){
    e_w95_cursor cursor = w95_cursor(host->ctx);
    SetCursor(host->cursors[(unsigned)cursor < W95_CURSOR_COUNT ? cursor : W95_CURSOR_ARROW]);
}

/*========================================================================*/

static bool w95_win32_paint(s_w95_win32 *host, HDC dc, int width, int height){
    if(width <= 0 || height <= 0){
        return true;
    }
    if((size_t)width > SIZE_MAX / 4u / height){
        return false;
    }

    size_t bytes = (size_t)width * height * 4u;

    if(bytes > host->capacity){
        uint8_t *pixels = realloc(host->pixels, bytes);

        if(!pixels){
            return false;
        }

        host->pixels = pixels;
        host->capacity = bytes;
    }

    s_w95 *ctx = host->ctx;
    float scale = (float)fmax(.25, fmin(8, host->dpi * host->zoom));
    int w = (int)fmin(INT_MAX, ceil(width / (double)scale));
    int h = (int)fmin(INT_MAX, ceil(height / (double)scale));
    s_w95_input *in = &host->input;
    in->mx = (int)fmin(INT_MAX, fmax(INT_MIN, floor((double)host->x * w / width)));
    in->my = (int)fmin(INT_MAX, fmax(INT_MIN, floor((double)host->y * h / height)));
    in->time = w95_win32_time(host);
    w95_set_pixel_scale(ctx, scale);

    if(host->canceled){
        host->canceled = false;
        w95_begin_frame(ctx, w, h, &(s_w95_input){.time = in->time, .unfocused = true});

        if(!in->unfocused){
            InvalidateRect(host->window, NULL, FALSE);
        }
    }else{
        in->wheel_x = host->wheel_x / WHEEL_DELTA;
        in->wheel_y = host->wheel_y / WHEEL_DELTA;
        host->wheel_x %= WHEEL_DELTA;
        host->wheel_y %= WHEEL_DELTA;
        w95_begin_frame(ctx, w, h, in);
        memset(in->pressed, 0, sizeof(in->pressed));
        memset(in->released, 0, sizeof(in->released));
        memset(in->key, 0, sizeof(in->key));
        in->text[0] = 0;
    }

    w95_fill(ctx, (s_w95_rect){0, 0, w, h}, w95_style(ctx)->face);
    host->draw(ctx, host->user);
    w95_end_frame(ctx);

    if(host->tracking && !in->unfocused && host->x >= 0 && host->x < width && host->y >= 0 && host->y < height){
        w95_win32_cursor(host);
    }

    memset(host->pixels, 0, bytes);
    s_w95_framebuffer frame = {host->pixels, width, height, (size_t)width * 4, W95_FRAME_BGRA};

    if(w95_error(ctx) || !w95_software_render(host->renderer, w95_draw_data(ctx), frame, NULL, host->antialias)){
        return false;
    }

    BITMAPINFO bitmap = {.bmiHeader = {.biSize = sizeof(BITMAPINFOHEADER), .biWidth = width, .biHeight = -height,
        .biPlanes = 1, .biBitCount = 32, .biCompression = BI_RGB}};
    int lines = StretchDIBits(dc, 0, 0, width, height, 0, 0, width, height, host->pixels, &bitmap, DIB_RGB_COLORS, SRCCOPY);

    return lines > 0;
}

/*========================================================================*/

static void w95_win32_redraw(s_w95_win32 *host){
    PAINTSTRUCT paint;
    RECT client;
    HDC dc = BeginPaint(host->window, &paint);

    if(!dc){
        host->failed = true;
        return;
    }

    if(!host->painting && !host->failed && !IsIconic(host->window) && !IsRectEmpty(&paint.rcPaint) && GetClientRect(host->window, &client)){
        host->painting = true;
        host->failed = !w95_win32_paint(host, dc, client.right, client.bottom);
        host->painting = false;
    }

    EndPaint(host->window, &paint);

    if(!host->painting && !host->failed && !IsIconic(host->window)){
        w95_win32_schedule(host);
    }
}

/*========================================================================*/

s_w95_win32 *w95_win32_attach(HWND window, s_w95 *ctx, w95_win32_draw_fn draw, void *user){
    if(!window || !IsWindowUnicode(window) || !ctx || !draw){
        return NULL;
    }

    s_w95_win32 *host = calloc(1, sizeof(*host));

    if(!host){
        return NULL;
    }

    if(!QueryPerformanceFrequency(&host->frequency) || !(host->renderer = w95_software_create(ctx))){
        free(host);
        return NULL;
    }

    host->window = window;
    host->ctx = ctx;
    host->draw = draw;
    host->user = user;
    host->x = host->y = -1;
    host->input.unfocused = GetFocus() != window;
    host->dpi = w95_win32_dpi(MonitorFromWindow(window, MONITOR_DEFAULTTONEAREST));
    host->zoom = 1;
    static LPCTSTR const cursors[W95_CURSOR_COUNT] = {IDC_ARROW, IDC_IBEAM, IDC_HAND, IDC_SIZEWE, IDC_SIZENS, IDC_SIZENWSE, IDC_SIZENESW};

    for(int i = 0; i < W95_CURSOR_COUNT; ++i){
        host->cursors[i] = LoadCursor(NULL, cursors[i]);
    }

    w95_set_platform(ctx, (s_w95_platform){host, w95_win32_clipboard, w95_win32_copy});
#ifndef W95_NO_APPLICATION
    DragAcceptFiles(window, TRUE);
    unsigned caps = W95_SERVICE_FILE_DROP | W95_SERVICE_ATTENTION | W95_SERVICE_MONITORS;
    w95_set_services(ctx, &(s_w95_services){host, caps, w95_win32_request, w95_win32_monitor});
#endif
    InvalidateRect(window, NULL, FALSE);

    return host;
}

/*========================================================================*/

void w95_win32_detach(s_w95_win32 *host){
    if(!host){
        return;
    }

    KillTimer(host->window, (UINT_PTR)host);
    w95_set_platform(host->ctx, (s_w95_platform){0});
#ifndef W95_NO_APPLICATION
    DragAcceptFiles(host->window, FALSE);
    w95_set_services(host->ctx, NULL);
#endif
    w95_software_destroy(host->renderer);
    free(host->pixels);
    free(host->clipboard);
    free(host);
}

/*========================================================================*/

s_w95_software *w95_win32_renderer(s_w95_win32 *host){
    return host ? host->renderer : NULL;
}

/*========================================================================*/

bool w95_win32_options(s_w95_win32 *host, float zoom, bool antialias){
    if(!host || !(zoom >= .25f && zoom <= 8)){
        return false;
    }

    host->zoom = zoom;
    host->antialias = antialias;
    InvalidateRect(host->window, NULL, FALSE);

    return true;
}

/*========================================================================*/

bool w95_win32_failed(const s_w95_win32 *host){
    return !host || host->failed;
}

/*========================================================================*/

bool w95_win32_event(s_w95_win32 *host, UINT message, WPARAM wparam, LPARAM lparam, LRESULT *result){
    if(!host || !result){
        return false;
    }

    s_w95_input *in = &host->input;
    bool handled = true;
    *result = 0;

    switch(message){
        case WM_ERASEBKGND:
            *result = 1;
            return true;
        case WM_PAINT:
            w95_win32_redraw(host);
            return true;
        case WM_SETCURSOR:
            if(LOWORD(lparam) != HTCLIENT){
                return false;
            }

            w95_win32_cursor(host);
            *result = 1;
            return true;
        case WM_TIMER:
            if(wparam != (UINT_PTR)host){
                return false;
            }

            KillTimer(host->window, (UINT_PTR)host);
            break;
        case WM_SIZE:
            if(wparam == SIZE_MINIMIZED){
                KillTimer(host->window, (UINT_PTR)host);
                return true;
            }

            break;
        case WM_DPICHANGED: {
            const RECT *r = (const RECT *)lparam;
            host->dpi = LOWORD(wparam) / 96.0f;

            if(r){
                SetWindowPos(host->window, NULL, r->left, r->top, r->right - r->left, r->bottom - r->top, SWP_NOZORDER | SWP_NOACTIVATE);
            }

            break;
        }
        case WM_SETFOCUS:
            in->unfocused = false;
            break;
        case WM_KILLFOCUS:
            in->unfocused = true;
            w95_win32_cancel(host);
            break;
        case WM_CANCELMODE:
        case WM_CAPTURECHANGED:
            if(in->down[0] || in->down[1] || in->down[2]){
                w95_win32_cancel(host);
            }

            handled = false;
            break;
        case WM_MOUSELEAVE:
            host->tracking = false;
            host->x = host->y = -1;
            break;
        case WM_MOUSEMOVE:
        case WM_LBUTTONDOWN:
        case WM_LBUTTONUP:
        case WM_RBUTTONDOWN:
        case WM_RBUTTONUP:
        case WM_MBUTTONDOWN:
        case WM_MBUTTONUP:
            host->x = (short)LOWORD(lparam);
            host->y = (short)HIWORD(lparam);

            if(message != WM_MOUSEMOVE){
                w95_win32_button(host, message);
            }else if(!host->tracking){
                TRACKMOUSEEVENT track = {sizeof(track), TME_LEAVE, host->window, 0};
                host->tracking = TrackMouseEvent(&track) != 0;
            }

            break;
        case WM_MOUSEWHEEL:
        case WM_MOUSEHWHEEL: {
            POINT point = {(short)LOWORD(lparam), (short)HIWORD(lparam)};
            ScreenToClient(host->window, &point);
            host->x = point.x;
            host->y = point.y;
            int *wheel = message == WM_MOUSEWHEEL ? &host->wheel_y : &host->wheel_x;
            *wheel = (int)fmax(-32767, fmin(32767, *wheel + (short)HIWORD(wparam)));
            break;
        }
        case WM_KEYDOWN:
        case WM_KEYUP:
        case WM_SYSKEYDOWN:
        case WM_SYSKEYUP: {
            int key = w95_win32_key(wparam);
            bool down = message == WM_KEYDOWN || message == WM_SYSKEYDOWN;

            if(key >= 0){
                in->key[key] |= down;
                in->key_down[key] = down;
            }

            handled = message == WM_KEYDOWN || message == WM_KEYUP;
            break;
        }
        case WM_CHAR:
            w95_win32_character(host, (WCHAR)wparam);
            break;
#ifndef W95_NO_APPLICATION
        case WM_DROPFILES:
            w95_win32_drop(host, (HDROP)wparam);
            break;
#endif
        default:
            return false;
    }

    in->shift = GetKeyState(VK_SHIFT) < 0;
    in->ctrl = GetKeyState(VK_CONTROL) < 0;
    in->alt = GetKeyState(VK_MENU) < 0;
    InvalidateRect(host->window, NULL, FALSE);

    return handled;
}
#endif
