#define W95_SOFTWARE
#define W95_IMPLEMENTATION
#include "../w95.h"

#define W95_WIN32_IMPLEMENTATION
#define W95_WIN32_PER_MONITOR
#include "../backends/w95_win32.h"

typedef struct{
    HWND window;
    s_w95 *ctx;
    s_w95_win32 *host;
    char text[1024];
    float level;
    bool animate;
    bool smooth;
    bool large;
    bool dark;
    bool smoke;
    bool failed;
    int frames;
} s_win32_demo;

#ifndef W95_NO_APPLICATION

/*========================================================================*/

static void demo_win32_drop(void *user, const char *path){
    s_win32_demo *demo = user;

    if(path && strlen(path) < sizeof(demo->text)){
        strcpy(demo->text, path);
    }
}
#endif

/*========================================================================*/

static void demo_win32_draw(s_w95 *ctx, void *user){
    s_win32_demo *demo = user;
    const s_w95_input *input = w95_input(ctx);
    int line = w95_control_height(ctx);
    w95_layout_box(ctx, W95_LAYOUT_VBOX);
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING, .y.policy = W95_SIZE_EXPANDING});

    if(w95_panel_begin(ctx, "Controls", line / 2)){
        w95_layout_box(ctx, W95_LAYOUT_VBOX);
        w95_label(ctx, "Win32  /  GDI and software rendering");
        w95_label(ctx, "Edit text, paste from the clipboard or drop a file.");
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING});
        w95_edit(ctx, "##Text", demo->text, sizeof(demo->text), false);
        w95_slider(ctx, "Level", &demo->level, 0, 1);
        w95_progress(ctx, demo->animate ? (float)(.5 + .5 * sin(input->time * 3)) : demo->level);

#ifndef W95_NO_APPLICATION
        w95_checkbox(ctx, "Animate at 30 Hz", &demo->animate);

        if(demo->animate){
            w95_request_frame(ctx, input->time + 1.0 / 30.0);
        }
#endif

        bool options = w95_checkbox(ctx, "Antialias", &demo->smooth);
        options |= w95_checkbox(ctx, "Larger interface", &demo->large);

        if(options){
            w95_win32_options(demo->host, demo->large ? 1.25f : 1, demo->smooth);
        }

        if(w95_checkbox(ctx, "Modern dark theme", &demo->dark)){
            PostMessageW(demo->window, WM_APP, 0, 0);
        }

        if(w95_button(ctx, "Close")){
            PostMessageW(demo->window, WM_CLOSE, 0, 0);
        }

        w95_end_container(ctx);
    }

    ++demo->frames;

    if(demo->smoke){
        if(demo->frames == 1){
            PostMessageW(demo->window, WM_APP + 1, 0, 0);
        }else if(demo->frames >= 4){
            PostMessageW(demo->window, WM_CLOSE, 0, 0);
        }

#ifndef W95_NO_APPLICATION
        w95_request_frame(ctx, input->time + .025);
#else
        InvalidateRect(demo->window, NULL, FALSE);
#endif
    }
}

/*========================================================================*/

static LRESULT CALLBACK demo_win32_proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam){
    s_win32_demo *demo = (s_win32_demo *)GetWindowLongPtrW(window, GWLP_USERDATA);

    if(message == WM_NCCREATE){
        const CREATESTRUCTW *create = (const CREATESTRUCTW *)lparam;
        demo = create->lpCreateParams;
        demo->window = window;
        SetWindowLongPtrW(window, GWLP_USERDATA, (LONG_PTR)demo);
    }

    if(demo && demo->host){
        LRESULT result;

        if(w95_win32_event(demo->host, message, wparam, lparam, &result)){
            if(w95_win32_failed(demo->host)){
                demo->failed = true;
                PostMessageW(window, WM_CLOSE, 0, 0);
            }

            return result;
        }

        switch(message){
            case WM_APP:
                w95_theme_apply(demo->ctx, demo->dark ? W95_THEME_MODERN_DARK : W95_THEME_CLASSIC);
                InvalidateRect(window, NULL, FALSE);
                return 0;
            case WM_APP + 1:
                SetWindowPos(window, NULL, 0, 0, 620, 480, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
                return 0;
            case WM_DESTROY:
                w95_win32_detach(demo->host);
                demo->host = NULL;
                PostQuitMessage(demo->failed || (demo->smoke && demo->frames < 4));
                return 0;
        }
    }

    return DefWindowProcW(window, message, wparam, lparam);
}

/*========================================================================*/

int main(int argc, char **argv){
    SetProcessDpiAwareness(PROCESS_PER_MONITOR_DPI_AWARE);
    WNDCLASSW type = {.lpfnWndProc = demo_win32_proc, .hInstance = GetModuleHandleW(NULL), .lpszClassName = L"W95.GDI.Sample"};
    s_win32_demo demo = {.text = "Hello from W95", .level = .65f, .smoke = argc > 1 && !strcmp(argv[1], "--smoke")};

    if(!RegisterClassW(&type)){
        return 1;
    }

    demo.ctx = w95_create(NULL);

    if(demo.ctx){
        HWND window = CreateWindowExW(0, type.lpszClassName, L"W95 software renderer", WS_OVERLAPPEDWINDOW,
                                      CW_USEDEFAULT, CW_USEDEFAULT, 550, 460, NULL, NULL, type.hInstance, &demo);

        if(window){
            demo.host = w95_win32_attach(window, demo.ctx, demo_win32_draw, &demo);
        }
    }

    int exit_code = 1;

    if(demo.host){
#ifndef W95_NO_APPLICATION
        w95_file_drop_callback(demo.ctx, demo_win32_drop, &demo);
#endif
        ShowWindow(demo.window, SW_SHOWNORMAL);
        MSG message;
        int status;

        while((status = GetMessageW(&message, NULL, 0, 0)) > 0){
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }

        if(!status){
            exit_code = (int)message.wParam;
        }
    }

    if(demo.window && IsWindow(demo.window)){
        DestroyWindow(demo.window);
    }

    if(demo.ctx){
        w95_destroy(demo.ctx);
    }

    UnregisterClassW(type.lpszClassName, type.hInstance);

    return exit_code;
}
