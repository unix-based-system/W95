#define W95_IMPLEMENTATION
#include "../w95.h"
#include <assert.h>

#ifdef W95_SDL3

/*========================================================================*/

static void drop(void *user, const char *path){
    assert(!strcmp(path, "example.png"));
    ++*(int *)user;
}

/*========================================================================*/

static void test_sdl3(s_w95 *ctx){
    assert(SDL_Init(SDL_INIT_VIDEO));
    SDL_Window *window = SDL_CreateWindow("W95", 320, 240, SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIDDEN);
    assert(window);
    SDL_WindowID id = SDL_GetWindowID(window);
    s_w95_sdl3 *host = w95_sdl3_attach(window, ctx);
    assert(host && w95_sdl3_renderer(host));
    assert(!w95_sdl3_attach(window, ctx));
    int dropped = 0;
    w95_sdl3_drop(host, drop, &dropped);
#ifndef W95_NO_APPLICATION
    int paths = 0;
    w95_file_drop_callback(ctx, drop, &paths);
    assert(w95_services(ctx) & W95_SERVICE_FILE_DIALOG);
#endif
    w95_sdl3_event(host, &(SDL_Event){.drop = {.type = SDL_EVENT_DROP_FILE, .windowID = id, .data = "example.png"}});
    assert(dropped == 1);
    w95_sdl3_event(host, &(SDL_Event){.window = {.type = SDL_EVENT_WINDOW_FOCUS_GAINED, .windowID = id}});
    w95_sdl3_event(host, &(SDL_Event){.button = {.type = SDL_EVENT_MOUSE_BUTTON_DOWN, .windowID = id, .down = true, .button = SDL_BUTTON_LEFT, .x = 20, .y = 24}});
    w95_sdl3_event(host, &(SDL_Event){.button = {.type = SDL_EVENT_MOUSE_BUTTON_UP, .windowID = id, .button = SDL_BUTTON_LEFT, .x = 20, .y = 24}});
    w95_sdl3_event(host, &(SDL_Event){.key = {.type = SDL_EVENT_KEY_DOWN, .windowID = id, .down = true, .key = SDLK_F2}});
    w95_sdl3_event(host, &(SDL_Event){.text = {.type = SDL_EVENT_TEXT_INPUT, .windowID = id, .text = "naïve"}});
    w95_sdl3_event(host, &(SDL_Event){.wheel = {.type = SDL_EVENT_MOUSE_WHEEL, .windowID = id, .y = 2}});
    assert(w95_sdl3_begin(host, 2));
    const s_w95_input *in = w95_input(ctx);
    assert(!in->unfocused && in->key[W95_KEY_F2] && in->wheel_y == 2);
    assert(in->mx == 10 && in->my == 12 && in->pressed[0] && in->released[0] && !in->down[0]);
    assert(!strcmp(in->text, "naïve"));
    w95_button(ctx, "Measure");
    w95_set_cursor(ctx, W95_CURSOR_COUNT);
    assert(w95_cursor(ctx) == W95_CURSOR_ARROW);
    w95_end_frame(ctx);
    assert(w95_sdl3_present(host));
    assert(SDL_SetWindowSize(window, 480, 360));
    assert(SDL_SyncWindow(window));
    assert(w95_sdl3_begin(host, 1));
    in = w95_input(ctx);
    assert(!in->text[0] && !in->key[W95_KEY_F2] && in->key_down[W95_KEY_F2]);
    assert(!in->pressed[0] && !in->released[0] && !in->wheel_y);
    w95_end_frame(ctx);
    assert(w95_draw_data(ctx).width == 480);
    assert(w95_sdl3_present(host));
    w95_sdl3_event(host, &(SDL_Event){.window = {.type = SDL_EVENT_WINDOW_FOCUS_LOST, .windowID = id}});
    assert(w95_sdl3_begin(host, 0));
    assert(w95_input(ctx)->unfocused && !w95_input(ctx)->key_down[W95_KEY_F2]);
    w95_end_frame(ctx);
    s_w95_rect bounds;
    float scale;
    assert(w95_sdl3_monitor(0, &bounds, &scale) && scale > 0 && bounds.w > 0);
    assert(!w95_sdl3_monitor(INT_MAX, &bounds, &scale));
    assert(!w95_sdl3_dialog(host, SDL_FILEDIALOG_OPENFILE, NULL, NULL, NULL));
#ifndef W95_NO_APPLICATION
    assert(paths == 1 && w95_monitor(ctx, 0, &bounds, &scale));
    assert(!w95_service_request(ctx, W95_SERVICE_FILE_DIALOG, NULL, NULL, NULL, NULL));
#endif
    w95_sdl3_detach(host);
    SDL_DestroyWindow(window);
    SDL_Quit();
    puts("SDL3 passed");
}

#endif

/*========================================================================*/

int main(void){
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);

#ifdef W95_SDL3
    test_sdl3(ctx);
#endif

#ifdef W95_MINIFB
    s_w95_minifb *host = w95_minifb_open(ctx, "W95", 360, 240);
    assert(host && w95_minifb_renderer(host));

    for(int i = 0; i < 4; ++i){
        assert(w95_minifb_begin(host, (float)(i % 3)));
        w95_button(ctx, "Measure");
        w95_end_frame(ctx);
        assert(w95_minifb_present(host, true));
    }

    w95_minifb_close(host);
    puts("MiniFB passed");
#endif

    w95_destroy(ctx);

    return 0;
}
