#include <GLFW/glfw3.h>
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void measured_swap(GLFWwindow *window);

#define glfwSwapBuffers measured_swap
#define W95_IMPLEMENTATION
#define W95_GLFW_OPENGL
#include "../w95.h"
#undef glfwSwapBuffers

#include "../demos/demo_symbols.h"

typedef struct{
    int live;
    int allocated;
    int swaps;
    double build;
    double submit;
    double present;
} s_measurements;

typedef struct{
    s_w95 *ctx;
    GLFWwindow *main;
    s_w95_glfw *backend;
    s_w95_texture texture;
    s_w95_font font;
    float scale;
    bool open[3];
    char text[3][32];
    s_w95_id fields[3];
    s_w95_rect image[3];
    s_w95_rect editor[3];
    int frame;
    bool animate;
} s_test;

static const char *const titles[] = {"Monitor##a", "Monitor##b", "Host"};
static s_measurements GLOB_STATS;
static int GLOB_GLFW_ERRORS;
static bool GLOB_EXPECT_ERROR;

/*========================================================================*/

static void measured_swap(GLFWwindow *window){
    double start = glfwGetTime();
    glfwSwapBuffers(window);
    GLOB_STATS.present += glfwGetTime() - start;
    ++GLOB_STATS.swaps;
}

/*========================================================================*/

static void *test_allocate(void *user, size_t size){
    (void)user;
    void *result = malloc(size);
    assert(result);
    ++GLOB_STATS.live;
    ++GLOB_STATS.allocated;

    return result;
}

/*========================================================================*/

static void test_free(void *user, void *memory){
    (void)user;

    if(memory){
        --GLOB_STATS.live;
        free(memory);
    }
}

/*========================================================================*/

static void test_error(int code, const char *description){
    if(!GLOB_EXPECT_ERROR){
        fprintf(stderr, "GLFW %x %s\n", code, description);
    }

    ++GLOB_GLFW_ERRORS;
}

/*========================================================================*/

static void test_frame(s_test *test){
    s_w95 *ctx = test->ctx;
    glfwPollEvents();
    double start = glfwGetTime();
    w95_glfw_begin_scaled(test->backend, test->scale);

    for(int i = 0; i < 3; ++i){
        s_w95_rect r = {20 + 68 * i, 20 + 50 * i, 338, 187};

        if(w95_begin_window(ctx, titles[i], r, &test->open[i], W95_WINDOW_DEFAULT)){
            s_w95_rect area = w95_client_rect(ctx);
            w95_edit(ctx, "Input", test->text[i], sizeof(test->text[i]), false);
            s_w95_id id = w95_last_widget_id(ctx);
            assert(id && (!test->fields[i] || test->fields[i] == id));
            test->fields[i] = id;
            test->editor[i] = w95_last_rect(ctx);
            test->image[i] = (s_w95_rect){area.x + 12, area.y + 44, 18, 18};
            w95_picture(ctx, test->image[i], test->texture, 0, 0, 1, 1, UINT32_MAX);
            assert(w95_font_push(ctx, test->font, test->scale > 1 ? 18 : 15));
            w95_text(ctx, area.x + 40, area.y + 44, "O", W95_RGBA(12, 87, 66, 255));
            w95_font_pop(ctx);
            int x = test->animate ? test->frame % 64 : 0;

            for(int j = 0; j < 256; ++j){
                w95_fill(ctx, (s_w95_rect){area.x + x + j, area.y + 115 - (j % 30), 1, 10}, W95_RGBA(80, 48, 144, 255));
            }

            w95_end_window(ctx);
        }
    }

    ++test->frame;
    w95_end_frame(ctx);
    double built = glfwGetTime();
    double presented = GLOB_STATS.present;
    w95_glfw_render(test->backend);
    GLOB_STATS.build += built - start;
    GLOB_STATS.submit += glfwGetTime() - built - (GLOB_STATS.present - presented);
    measured_swap(test->main);

    if(w95_error(ctx)){
        fprintf(stderr, "Frame %d failed with %s\n", test->frame, w95_error(ctx));
    }

    assert(!w95_error(ctx));
    assert(!glfwWindowShouldClose(test->main));
    assert(glfwGetCurrentContext() == test->main && glGetError() == GL_NO_ERROR);
}

/*========================================================================*/

static void settle(s_test *test){
    for(int i = 0; i < 8; ++i){
        glfwWaitEventsTimeout(0.005);
        test_frame(test);
    }
}

/*========================================================================*/

static void benchmark(s_test *test, const char *label){
    for(int pass = 0; pass < 2; ++pass){
        test->animate = pass != 0;
        settle(test);
        GLOB_STATS = (s_measurements){.live = GLOB_STATS.live};
        const int count = 100;

        for(int i = 0; i < count; ++i){
            test_frame(test);
        }

        printf("%s %s, %d frames, UI %.3f ms, GL submission %.3f ms, swaps %.3f ms (%d), %d warm allocations\n", label,
            test->animate ? "moving" : "stationary", count, 1000 * GLOB_STATS.build / count, 1000 * GLOB_STATS.submit / count,
            1000 * GLOB_STATS.present / count, GLOB_STATS.swaps, GLOB_STATS.allocated);
    }

    test->animate = false;
}

#ifndef W95_BENCH_SINGLE

/*========================================================================*/

static void check_capture(s_test *test, int i){
    const s_w95_presentation *surface = w95_window_presentation(test->ctx, titles[i]);
    assert(surface && surface->framebuffer_width > 0 && surface->framebuffer_height > 0);
    s_w95_bitmap capture = {0};
    const char *error = NULL;
    assert(w95_glfw_capture_window(test->backend, titles[i], &capture, NULL, &error));
    assert(!error && capture.width == surface->framebuffer_width && capture.height == surface->framebuffer_height);
    int x = (int)((test->image[i].x + 8) * surface->scale);
    int y = (int)((test->image[i].y + 8) * surface->scale);
    assert(x > 0 && y > 0 && x < capture.width && y < capture.height);
    const uint8_t *pixel = capture.pixels + y * capture.stride + 4 * x;
    assert(pixel[0] == 47 && pixel[1] == 82 && pixel[2] == 115);
    bool glyph = false;
    int x0 = (int)((test->image[i].x + 28) * surface->scale);
    int y0 = (int)(test->image[i].y * surface->scale);

    for(int row = y0; row < capture.height && row < y0 + 30 * surface->scale; ++row){
        for(int col = x0; col < capture.width && col < x0 + 28 * surface->scale; ++col){
            pixel = capture.pixels + row * capture.stride + 4 * col;
            glyph |= pixel[0] == 12 && pixel[1] == 87 && pixel[2] == 66;
        }
    }

    assert(glyph);
    w95_bitmap_free(&capture);
    assert(glfwGetCurrentContext() == test->main);
}

/*========================================================================*/

//<----- use the installed glfw text callback while switching native focus with the window manager.
static void check_focus(s_test *test){
    for(int i = 0; i < 3; ++i){
        GLFWwindow *window = i == 2 ? test->main : w95_glfw_window(test->backend, titles[i]);
        glfwFocusWindow(window);
        settle(test);
        assert(glfwGetWindowAttrib(window, GLFW_FOCUSED));
        assert(w95_set_widget_focus(test->ctx, test->fields[i]));
        test_frame(test);

        for(int j = 0; j < 3; ++j){
            GLFWwindow *target = j == 2 ? test->main : w95_glfw_window(test->backend, titles[j]);
            GLFWcharfun text = glfwSetCharCallback(target, NULL);
            assert(text);
            glfwSetCharCallback(target, text);
            text(target, 'a' + j);
        }

        test_frame(test);
        assert(w95_focused_widget(test->ctx) == test->fields[i]);
        assert(test->text[i][0] == 'a' + i && !test->text[i][1]);
    }

    for(int i = 0; i < 3; ++i){
        assert(test->text[i][0] == 'a' + i && !test->text[i][1]);
    }

    GLFWwindow *a = w95_glfw_window(test->backend, titles[0]);
    glfwFocusWindow(a);
    settle(test);
    float scale = w95_window_presentation(test->ctx, titles[0])->placement.scale;
    glfwSetCursorPos(a, (test->editor[0].x + 8) * scale, (test->editor[0].y + 6) * scale);
    GLFWmousebuttonfun button = glfwSetMouseButtonCallback(a, NULL);
    assert(button);
    glfwSetMouseButtonCallback(a, button);
    button(a, GLFW_MOUSE_BUTTON_LEFT, GLFW_PRESS, 0);
    test_frame(test);
    assert(w95_mouse_capture(test->ctx));
    glfwFocusWindow(test->main);
    settle(test);
    button(a, GLFW_MOUSE_BUTTON_LEFT, GLFW_RELEASE, 0);
    test_frame(test);
    assert(!w95_mouse_capture(test->ctx));
}

/*========================================================================*/

static void check_windows(s_test *test, bool bench){
    s_w95 *ctx = test->ctx;
    unsigned required = W95_BACKEND_EXTERNAL_WINDOWS | W95_BACKEND_SHARED_GRAPHICS | W95_BACKEND_DPI | W95_BACKEND_MONITORS | W95_BACKEND_DECORATIONS;
    assert((w95_backend_capabilities(ctx) & required) == required);
    bool positioned = (w95_backend_capabilities(ctx) & W95_BACKEND_POSITION) != 0;
    w95_enable_detaching(ctx, true);
    assert(w95_window_set_detachable(ctx, titles[0], true));
    assert(w95_window_set_detachable(ctx, titles[1], true));

    //<----- force glfw to reject a child context. the logical window must remain live.
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 99);
    assert(w95_window_detach(ctx, titles[0]));
    GLOB_EXPECT_ERROR = true;
    test_frame(test);
    GLOB_EXPECT_ERROR = false;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    assert(GLOB_GLFW_ERRORS && test->open[0] && !w95_window_is_detached(ctx, titles[0]));
    GLOB_GLFW_ERRORS = 0;

    assert(w95_window_set_external_position(ctx, titles[0], -100000, 100000) == positioned);
    assert(w95_window_set_external_size(ctx, titles[0], 350, 220));
    assert(w95_window_detach(ctx, titles[0]));
    assert(w95_window_detach(ctx, titles[1]));
    settle(test);
    GLFWwindow *a = w95_glfw_window(test->backend, titles[0]);
    GLFWwindow *b = w95_glfw_window(test->backend, titles[1]);
    assert(a && b && a != b && a != test->main && b != test->main);
    assert(glfwGetWindowAttrib(a, GLFW_RESIZABLE) && glfwGetWindowAttrib(a, GLFW_DECORATED));
    const s_w95_presentation *surface = w95_window_presentation(ctx, titles[0]);
    assert(!strcmp(surface->title, "Monitor"));
    assert(surface->placement.positioned == positioned);
    printf("Detached %dx%d logical, %dx%d framebuffer, scale %.2f, desktop positioning %s\n",
        surface->width, surface->height, surface->framebuffer_width, surface->framebuffer_height, surface->scale, positioned ? "yes" : "no");

    if(positioned){
        assert(surface->placement.monitor);
        assert(surface->placement.bounds.y < 100000 && surface->placement.bounds.x > -100000);
        check_focus(test);
    }

    check_capture(test, 0);
    check_capture(test, 1);

    if(bench){
        benchmark(test, "two detached");
    }

    test->scale = 1.5f;
    assert(w95_theme_apply(ctx, W95_THEME_DARK));
    assert(w95_window_set_external_size(ctx, titles[0], 440, 290));
    settle(test);
    assert(surface->scale > 1.0f);
    check_capture(test, 0);
    check_capture(test, 1);
    test->scale = 0;
    assert(w95_theme_apply(ctx, W95_THEME_CLASSIC));
    settle(test);
    glfwMaximizeWindow(a);
    settle(test);

    if(glfwGetWindowAttrib(a, GLFW_MAXIMIZED)){
        assert(surface->placement.maximized);
        check_capture(test, 0);
        puts("Native maximize reported.");
    }

    glfwRestoreWindow(a);
    settle(test);
    glfwIconifyWindow(b);
    settle(test);

    if(glfwGetWindowAttrib(b, GLFW_ICONIFIED)){
        assert(w95_window_presentation(ctx, titles[1])->minimized);
        assert(!w95_window_draw_data(ctx, titles[1]).command_count);
        puts("Native minimize reported.");
    }

    w95_window_recover(ctx, titles[1]);
    settle(test);
    check_capture(test, 1);
    s_w95_window_workspace saved;
    assert(w95_window_save(ctx, titles[0], &saved) && saved.detached);
    glfwSetWindowShouldClose(a, GLFW_TRUE);
    settle(test);
    assert(test->open[0] && !w95_window_is_detached(ctx, titles[0]));
    assert(w95_window_is_detached(ctx, titles[1]));
    assert(w95_window_set_external_close(ctx, titles[1], W95_EXTERNAL_CLOSE, NULL, NULL));
    glfwSetWindowShouldClose(b, GLFW_TRUE);
    settle(test);
    assert(!test->open[1] && !w95_window_is_detached(ctx, titles[1]));

    for(int i = 0; i < 4; ++i){
        assert(w95_window_restore(ctx, titles[0], &saved));
        settle(test);
        check_capture(test, 0);
        w95_window_attach_all(ctx);
        settle(test);
        assert(!w95_glfw_window(test->backend, titles[0]));
    }

    //<----- leave a live child to check teardown when the main window closes.
    assert(w95_window_detach(ctx, titles[0]));
    settle(test);
    assert(w95_window_is_detached(ctx, titles[0]));
}
#endif

/*========================================================================*/

int main(int argc, char **argv){
    bool bench = argc > 1 && !strcmp(argv[1], "--bench");
    glfwSetErrorCallback(test_error);
    assert(glfwInit());
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
    s_test test = {.open = {true, true, true}};
    test.main = glfwCreateWindow(640, 480, "W95 presentation test", NULL, NULL);
    assert(test.main);
    glfwMakeContextCurrent(test.main);
    glfwSwapInterval(0);
    printf("%s, %s\n", glfwGetVersionString(), glGetString(GL_RENDERER));
    test.ctx = w95_create(&(s_w95_allocator){NULL, test_allocate, test_free});
    assert(test.ctx);
    test.backend = w95_glfw_create(test.main, test.ctx);
    assert(test.backend);
    test.texture = w95_glfw_texture(test.backend, 1, 1, (const uint8_t[]){47, 82, 115, 255});
    test.font = w95_font_load_memory(test.ctx, demo_symbols, sizeof(demo_symbols), NULL, 0, W95_FONT_BORROW);
    assert(test.texture && test.font);
    settle(&test);

    if(bench){
        benchmark(&test, "all attached");
    }

#ifndef W95_BENCH_SINGLE
    check_windows(&test, bench);
#endif

    glfwSetWindowShouldClose(test.main, GLFW_TRUE);
    w95_glfw_delete_texture(test.backend, test.texture);
    w95_glfw_destroy(test.backend);
    assert(glfwGetCurrentContext() == test.main && glGetError() == GL_NO_ERROR);
    w95_destroy(test.ctx);
    assert(!GLOB_STATS.live && !GLOB_GLFW_ERRORS);
    glfwDestroyWindow(test.main);
    glfwTerminate();
    puts("GLFW presentation checks passed.");

    return 0;
}
