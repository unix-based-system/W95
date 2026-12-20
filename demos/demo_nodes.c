//<----- two independent wiring diagrams. the patch describes routing and does not play audio.
#define W95_IMPLEMENTATION
#define W95_GLFW_OPENGL
#include "../w95.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "demo_nodes.h"

/*========================================================================*/

static void demo_inspect(s_demo_nodes *app){
    app->mode = W95_NODES_LAYOUT_ONLY;
    app->trace = W95_NODES_UPSTREAM;
    w95_nodes_state(app->patch, RACK)->collapsed = true;
    w95_nodes_state(app->patch, MONITOR)->selected = true;
    w95_nodes_view(app->patch)->minimap = true;
    w95_nodes_view(app->patch)->snap = true;
    w95_nodes_trace(app->patch, W95_NODES_UPSTREAM);
    w95_nodes_view(app->patch)->labels = false;
    w95_nodes_state(app->reference, 2)->collapsed = true;
    w95_nodes_layout(app->patch, false, 78, 20);
    w95_nodes_view(app->patch)->pan_x = 20;
}

/*========================================================================*/

static void demo_frame(s_w95 *ctx, s_demo_nodes *app, bool *dark){
    s_w95_style *style = w95_style(ctx);

    if(style->dark_palette != *dark){
        w95_theme_apply(ctx, *dark ? W95_THEME_DARK : W95_THEME_CLASSIC);
    }

    s_w95_rect area = w95_client_rect(ctx);
    w95_fill(ctx, area, style->face);
    w95_bevel(ctx, area, false);
    w95_layout_margins(w95_layout_tree_current(ctx), 5, 5, 5, 5);
    w95_label_ex(ctx, "  Signal routing   -   Studio patch", W95_LEFT, style->title_text, style->title, false);
    demo_nodes_toolbar(ctx, app, dark);
    w95_node_editor(ctx, "Studio", app->patch);
    w95_label_ex(ctx, "  Reference   -   File delivery   (read only)", W95_LEFT, style->title_text, 0x28586affu, false);
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = 120, .policy = W95_SIZE_FIXED}});
    demo_nodes_delivery(ctx, app);
    demo_nodes_status(ctx, app);
}

/*========================================================================*/

static bool demo_capture(s_w95_glfw *backend, const char *path){
    s_w95_bitmap image = {0};
    const char *error = NULL;
    bool ok = w95_glfw_capture(backend, &image, NULL, &error) && w95_image_save(path, W95_IMAGE_PNG, &image, NULL, &error);
    w95_bitmap_free(&image);

    if(!ok){
        fprintf(stderr, "Cannot save %s. %s\n", path, error ? error : "Capture failed");
    }

    return ok;
}

/*========================================================================*/

static bool demo_run(GLFWwindow *window, s_w95 *ctx, s_w95_glfw *backend, s_demo_nodes *app, bool dark, bool smoke, const char **shots){
    bool capture = smoke || shots;

    for(unsigned frame = 0; !glfwWindowShouldClose(window); ++frame){
        glfwPollEvents();
        w95_glfw_begin(backend, 1);

        if(capture && frame == 6u){
            demo_inspect(app);
        }

        demo_frame(ctx, app, &dark);
        w95_end_frame(ctx);
        w95_glfw_render(backend);

        if(w95_error(ctx) || (capture && (glGetError() != GL_NO_ERROR || !w95_draw_data(ctx).command_count))){
            fprintf(stderr, "Frame failed. %s\n", w95_error(ctx) ? w95_error(ctx) : "OpenGL error");
            return false;
        }

        if(shots && (frame == 5u || frame == 11u) && !demo_capture(backend, shots[frame / 6u])){
            return false;
        }

        glfwSwapBuffers(window);

        if(capture && frame == 11u){
            return true;
        }
    }

    return !capture;
}

/*========================================================================*/

int main(int argc, char **argv){
    bool dark = argc > 1 && !strcmp(argv[1], "--dark");
    int first = dark ? 2 : 1;
    bool smoke = argc == first + 1 && !strcmp(argv[first], "--smoke");
    const char *shots[2] = {NULL, NULL};

    if(argc == first + 3 && !strcmp(argv[first], "--capture")){
        shots[0] = argv[first + 1];
        shots[1] = argv[first + 2];
    }else if(!smoke && argc != first){
        fprintf(stderr, "Usage: %s [--dark] [--smoke | --capture editor.png trace.png]\n", argv[0]);
        return EXIT_FAILURE;
    }

    if(!glfwInit()){
        fprintf(stderr, "Could not initialize GLFW.\n");
        return EXIT_FAILURE;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_VISIBLE, smoke || shots[0] ? GLFW_FALSE : GLFW_TRUE);
    GLFWwindow *window = glfwCreateWindow(1080, 604, "Signal routing - W95 Node Editor", NULL, NULL);

    if(!window){
        glfwTerminate();
        return EXIT_FAILURE;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(smoke || shots[0] ? 0 : 1);
    glfwSetWindowSizeLimits(window, 760, 480, GLFW_DONT_CARE, GLFW_DONT_CARE);
    s_w95 *ctx = w95_create(NULL);
    s_w95_glfw *backend = w95_glfw_create(window, ctx);
    s_demo_nodes app = {0};
    bool ok = backend && demo_nodes_init(ctx, &app, false);

    if(ok){
        ok = demo_run(window, ctx, backend, &app, dark, smoke, shots[0] ? shots : NULL);
    }else{
        fprintf(stderr, "Failed to initialize the node demo.\n");
    }

    demo_nodes_destroy(&app);
    w95_glfw_destroy(backend);
    w95_destroy(ctx);
    glfwDestroyWindow(window);
    glfwTerminate();

    return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}
