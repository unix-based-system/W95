#define W95_IMPLEMENTATION
#define W95_GLFW
#include "../w95.h"
#include <assert.h>
#include <stdio.h>

/*========================================================================*/

static void receive_file(void *user, const char *file){
    assert(!strcmp(file, "guide.txt"));
    ++*(int *)user;
}

/*========================================================================*/

static void focus_event(GLFWwindow *window, int focused){
    int *events = glfwGetWindowUserPointer(window);
    ++events[focused != 0];
}

/*========================================================================*/

static s_w95_action focus_frame(s_w95 *ctx, s_w95_glfw *backend, bool inactive){
    w95_glfw_begin(backend, 1);
    assert(w95_input(ctx)->unfocused == inactive);
    s_w95_action action = w95_interact(ctx, w95_id(ctx, "Target"), (s_w95_rect){0, 0, 160, 100}, true);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));

    return action;
}

/*========================================================================*/

int main(void){
    glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_NULL);
    assert(glfwInit());
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    GLFWwindow *other = glfwCreateWindow(160, 100, "Other", NULL, NULL);
    GLFWwindow *window = glfwCreateWindow(160, 100, "Host", NULL, NULL);
    assert(other && window);
    glfwFocusWindow(window);
    glfwSetCursorPos(window, 20, 20);
    int events[2] = {0};
    glfwSetWindowUserPointer(window, events);
    glfwSetWindowFocusCallback(window, focus_event);
    s_w95 *ctx = w95_create(NULL);
    s_w95_glfw *backend = w95_glfw_attach(window, ctx);
    assert(ctx && backend);
    int received = 0;
    w95_file_drop_callback(ctx, receive_file, &received);
    assert(w95_services(ctx) & W95_SERVICE_FILE_DROP);
    s_w95_rect work;
    float scale;
    assert(w95_monitor(ctx, 0, &work, &scale) && scale > 0);
    assert(!w95_monitor(ctx, -1, &work, &scale));
    GLFWdropfun drop = glfwSetDropCallback(window, NULL);
    assert(drop);
    glfwSetDropCallback(window, drop);
    drop(window, 1, (const char *[]){"guide.txt"});
    assert(received == 1);

    //<----- feed the adapter's installed callback just as the platform would.
    GLFWmousebuttonfun button = glfwSetMouseButtonCallback(window, NULL);
    assert(button);
    glfwSetMouseButtonCallback(window, button);
    button(window, GLFW_MOUSE_BUTTON_LEFT, GLFW_PRESS, 0);
    assert(focus_frame(ctx, backend, false).pressed);
    assert(w95_mouse_capture(ctx));
    glfwFocusWindow(other);
    button(window, GLFW_MOUSE_BUTTON_LEFT, GLFW_RELEASE, 0);
    s_w95_action inactive = focus_frame(ctx, backend, true);
    assert(!inactive.clicked && !inactive.released && !inactive.focused);
    assert(!w95_mouse_capture(ctx) && !w95_wants_mouse(ctx) && !w95_wants_keyboard(ctx));
    glfwFocusWindow(window);
    assert(focus_frame(ctx, backend, false).focused);

    //<----- the focus attribute alone misses both transitions between polls.
    button(window, GLFW_MOUSE_BUTTON_LEFT, GLFW_PRESS, 0);
    assert(focus_frame(ctx, backend, false).held);
    glfwFocusWindow(other);
    glfwFocusWindow(window);
    button(window, GLFW_MOUSE_BUTTON_LEFT, GLFW_RELEASE, 0);
    s_w95_action returned = focus_frame(ctx, backend, true);
    assert(!returned.clicked && !returned.released && !w95_mouse_capture(ctx));
    assert(w95_layout_pending(ctx) && focus_frame(ctx, backend, false).focused);
    assert(events[0] == 2 && events[1] == 2);

    w95_glfw_detach(backend);
    assert(!w95_services(ctx) && !glfwSetDropCallback(window, NULL));
    assert(glfwSetWindowFocusCallback(window, NULL) == focus_event);
    w95_destroy(ctx);
    glfwDestroyWindow(window);
    glfwDestroyWindow(other);
    glfwTerminate();
    puts("GLFW focus loss, rapid regain and callback restoration passed.");

    return 0;
}
