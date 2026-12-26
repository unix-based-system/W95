# Software rendering

Define `W95_SOFTWARE` before including `w95.h` in the implementation and in callers. A C99 compiler and the math library suffice. No window manager, graphics driver, image codec, external font or display is required.

```c
#define W95_SOFTWARE
#define W95_IMPLEMENTATION
#include "w95.h"

static uint8_t rgba[480][640][4];

/*========================================================================*/

int main(void){
    s_w95 *ctx = w95_create(NULL);
    s_w95_software *sw = w95_software_create(ctx);

    if(!sw){
        w95_destroy(ctx);

        return 1;
    }

    s_w95_framebuffer target = {&rgba[0][0][0], 640, 480, sizeof(rgba[0]), W95_FRAME_RGBA};
    w95_begin_frame(ctx, 640, 480, NULL);
    w95_fill(ctx, w95_clip_rect(ctx), w95_style(ctx)->face);
    w95_text(ctx, 16, 16, "Headless", w95_style(ctx)->text);
    w95_end_frame(ctx);
    bool ok = w95_software_render(sw, w95_draw_data(ctx), target, NULL, false);

    if(ok){
        s_w95_bitmap image = {target.pixels, 640, 480, 4, 8, target.stride, sizeof(rgba), {0}};
        ok = w95_image_save("headless.png", W95_IMAGE_PNG, &image, NULL, NULL);
    }

    w95_software_destroy(sw);
    w95_destroy(ctx);

    return ok ? 0 : 1;
}
```

The save step uses the optional PNG encoder and file API. The bitmap borrows the array. Leave out that block for a codec-free build.

- Create one renderer per context before submitting widgets. It registers the icon atlas and dirty surface upload callback. Dynamic fonts are read directly from the context's CPU coverage pages. Draw after `w95_end_frame` and before starting another frame. Destroy the renderer before its context. Switching renderers invalidates existing texture handles and surface caches.
- `w95_software_texture(sw, width, height, rgba)` copies tightly packed top-down RGBA8 data. Zero signals failure. Pass the returned handle to the ordinary picture and image APIs. Release with `w95_software_delete_texture` after the last draw. Destruction also releases remaining textures. The context allocator covers renderer storage, scratch and texture copies.
- A framebuffer borrows four bytes per pixel in RGBA or BGRA order with an explicit positive byte stride and top-left origin. Allocate at least `stride * height` bytes. The renderer composites onto **existing straight-alpha pixels**. Clear first or submit an opaque full background. Input and output storage must be distinct. A false return reports a bad target, command, texture or allocation failure. Discard failed output, which can be partially drawn.
- Logical coordinates scale to the target dimensions. For a 2× capture pass twice the width and height, and call `w95_set_pixel_scale(ctx, 2)` before submitting dynamic text. The rasterizer samples pixel centers, applies scissor bounds and uses a top-left triangle coverage rule. Linear textures use clamped bilinear sampling. The optional final `true` enables four-sample supersampling with alpha-weighted resolve and a reusable full-frame scratch buffer (16 bytes per output pixel, rounded up to the allocator growth size). Use it for offscreen illustrations when the extra memory and CPU cost are acceptable.
- For partial repaint, supply a framebuffer-pixel rectangle instead of `NULL` for damage. Every command in that region is replayed in painter order. Restore the damaged background first. Include old and new window bounds, shadows and any changed overlays or occlusion. Repaint the full frame if the damage is uncertain. W95 does not infer dirty areas or retain the caller's framebuffer.

`make test-drawing` compares full and split-region renders for all five themes at two DPI scales, including a virtual table, plot, node editor, engineering canvas, focus and disabled controls. A 4 × 4 mean-luminance reference per fixture allows a two-level tolerance on an eight-bit scale. Full and split-region images must match byte for byte. It checks channel order, clipping, transparent shared edges, filtering, surface dirty updates, oversized geometry, invalid data and ownership. `make bench-drawing` times CPU submission of a completed draw list, excluding UI generation and presentation.

## CPU benchmark

The original header at `f02dbc3` had no general-purpose CPU renderer. As a local baseline, the first software implementation (`0c5030c`) visited 3,992,659 triangle bounding-box pixels on the 1440 × 1040 fixture and shaded 529,607. The covered triangles all had constant UVs. Restricting wide scans to conservative row spans and sampling constant UVs once per triangle yielded the following measurements on an i7-7700K with GCC 15.2, C99, `-O2 -UNDEBUG`, 25 repetitions per size, no supersampling, same Modern Light fixture and benchmark source.

| Target | Triangles | First software version | Bounded scanlines | Net additional warm bytes |
| --- | ---: | ---: | ---: | ---: |
| 640 × 480 | 1,331 | 8.629 ms | 1.979 ms | 0 |
| 1,440 × 1,040 | 1,287 | 39.500 ms | 8.369 ms | 0 |

These are single-run process CPU times per frame, excluding presentation. The ten theme and DPI framebuffers matched byte for byte before and after the change. Timing depends on CPU, workload and options.

## Desktop presentation

Each adapter below enables `W95_SOFTWARE` automatically. Keep host calls on the main thread. The adapter owns the framebuffer, renderer and its textures. A successful begin samples input, opens the GUI frame and fills the background with the current face color. Submit ordinary widgets, end the frame and present. Pass a scale of zero for automatic DPI or a pixel scale from 0.25 to 8. Both paths accumulate edges, Unicode text and wheel fractions and cancel capture after focus loss. Their renderer accessors return borrowed handles suitable for `w95_software_texture`. Neither adapter manages detached MDI windows.

### MiniFB

Define `W95_MINIFB` and link [MiniFB](https://github.com/emoon/minifb) with the dependencies of its chosen platform backend. Use a system include path for the external headers. Tested with v0.16.0 and X11 software presentation.

```c
s_w95_minifb *host = w95_minifb_open(ctx, "Measure", 640, 480);

while(w95_minifb_begin(host, 0)){
    bool quit = w95_button(ctx, "Quit");
    w95_end_frame(ctx);

    if(quit || !w95_minifb_present(host, true)){
        break;
    }
}

w95_minifb_close(host);
```

The adapter owns the resizable window and pumps events. A true second argument to present requests MiniFB frame pacing. End the loop on a false begin or present, then close the adapter before destroying the GUI context. MiniFB exposes neither a cross-platform clipboard nor standard cursor shapes. Host clipboard callbacks installed via `w95_set_platform` remain in effect. `make test-minifb MINIFB_CFLAGS="-isystem /path/to/minifb/include" MINIFB_LIBS="/path/to/libminifb.a -lXrandr -lX11 -lstdc++"` runs a short windowed smoke test for an X11/XIM build. Adjust transitive dependencies for the installed library.

### SDL3

Define `W95_SDL3` and compile with `pkg-config --cflags --libs sdl3`. The app initializes SDL video and owns the window and event loop. Attach to a regular window created with `SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY`. The adapter uses [SDL window surfaces](https://wiki.libsdl.org/SDL3/SDL_GetWindowSurface), so avoid attaching an SDL renderer or 3D context to that window. Pass each event to the adapter, handle quit and window close requests in the application, and use `SDL_WaitEventTimeout` in the host when idle.

```c
s_w95_sdl3 *host = w95_sdl3_attach(window, ctx);
bool running = host != NULL;

while(running){
    SDL_Event event;

    while(SDL_PollEvent(&event)){
        w95_sdl3_event(host, &event);

        if(event.type == SDL_EVENT_QUIT || event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED){
            running = false;
        }
    }

    if(!running || !w95_sdl3_begin(host, 0)){
        break;
    }

    w95_label(ctx, "Ready");
    w95_end_frame(ctx);
    running = w95_sdl3_present(host);
}

w95_sdl3_detach(host);
```

- The adapter enables text input, installs native clipboard callbacks, and changes system cursors where available. Use one input host and renderer per context. Finish event callbacks before detaching, then destroy the window and GUI. Detach restores the previous clipboard hooks and stops text input if it started it.
- `w95_sdl3_drop` receives a borrowed file path during event dispatch. Copy it for later use. `w95_sdl3_dialog` dispatches asynchronous open, save or folder dialogs using SDL's callback contract. A true return means the request was dispatched. The callback may run on another thread. Copy borrowed paths and marshal results to the UI thread, treating a null list as failure and a null first entry as cancellation.
- Enumerate zero-based usable display rectangles and scale factors with `w95_sdl3_monitor`. It returns false for invalid or unavailable displays. `w95_sdl3_attention` returns the result of a brief window flash request. Use SDL's `SDL_OpenURL` directly for trusted URLs. Service availability depends on the active SDL video driver.
- `make test-sdl3` exercises the SDL dummy video driver including resize, input, window focus changes, file-drop dispatch and framebuffer presentation. Real desktop dialogs and clipboard contents are outside that test.
