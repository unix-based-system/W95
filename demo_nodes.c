//<----- two independent wiring diagrams. the patch describes routing and does not play audio.
#define W95_IMPLEMENTATION
#define W95_GLFW_OPENGL
#include "w95.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum{
    OSCILLATOR = 1,
    SAMPLE,
    MIXER,
    CLOCK,
    MONITOR,
    RECORDER,
    FILTER,
    RACK
} e_part;

enum{
    AUDIO = 1,
    SYNC,
    FILE_DATA
};

typedef struct{
    e_part kind;
    int wave;
    int bpm;
    float gain;
    bool enabled;
    double x;
    double y;
} s_part;

typedef struct{
    s_w95_nodes *patch;
    s_w95_nodes *reference;
    s_part *clipboard;
    int copied;
    s_w95_id next_node;
    s_w95_id next_link;
    bool dark;
    int mode;
    int trace;
    char search[64];
    const char *notice;
} s_demo;

/*========================================================================*/

static void demo_content(s_w95 *ctx, s_w95_id id, bool editable, void *user){
    static const char *const waves[] = {"Sine wave", "Square wave", "Triangle wave", "Sawtooth wave"};
    s_part *part = user;
    s_part local = *part;
    (void)id;

    switch(local.kind){
        case OSCILLATOR:
            w95_combo(ctx, "##wave", waves, 4, &local.wave);
            break;
        case SAMPLE:
            w95_checkbox(ctx, "Loop sample", &local.enabled);
            break;
        case MIXER:
        case FILTER:
            w95_slider(ctx, "##gain", &local.gain, 0.0f, 1.0f);
            w95_level_meter(ctx, local.gain, 0.75f, 0.9f, NULL, false);
            break;
        case CLOCK:
            w95_stepper_int(ctx, "##bpm", &local.bpm, 30, 240, 1);
            break;
        case MONITOR:
            w95_checkbox(ctx, "Mute output", &local.enabled);
            break;
        case RECORDER:
            w95_checkbox(ctx, "Wait for clock", &local.enabled);
            break;
        default:
            break;
    }

    if(editable){
        *part = local;
    }
}

/*========================================================================*/

static bool demo_port(s_w95_nodes *editor, s_w95_id node, unsigned slot, const char *label, unsigned type, bool output){
    s_w95_port port = {
        .id = node * 4 + slot, .node = node, .label = label, .type = type, .output = output, .multiple = output,
        .color = type == AUDIO ? 0x034f9effu : type == SYNC ? 0x964813ffu : 0x007161ffu,
        .dark_color = type == AUDIO ? 0x76b8ffffu : type == SYNC ? 0xffb875ffu : 0x74e5ccffu,
        .shape = type == AUDIO ? W95_PORT_CIRCLE : type == SYNC ? W95_PORT_DIAMOND : W95_PORT_SQUARE,
        .tooltip = type == AUDIO ? "Stereo audio" : type == SYNC ? "Clock pulses" : "Audio file"
    };

    return w95_nodes_set_port(editor, port);
}

/*========================================================================*/

static bool demo_ports(s_w95_nodes *editor, s_w95_id id, e_part kind){
    switch(kind){
        case OSCILLATOR:
        case SAMPLE:
            return demo_port(editor, id, 0, "Stereo out", AUDIO, true);
        case MIXER:
            return demo_port(editor, id, 0, "Input A", AUDIO, false) && demo_port(editor, id, 1, "Input B", AUDIO, false)
                && demo_port(editor, id, 2, "Mix", AUDIO, true) && demo_port(editor, id, 3, "Aux", AUDIO, true);
        case CLOCK:
            return demo_port(editor, id, 0, "Pulse", SYNC, true);
        case MONITOR:
            return demo_port(editor, id, 0, "Input", AUDIO, false);
        case RECORDER:
            return demo_port(editor, id, 0, "Input", AUDIO, false) && demo_port(editor, id, 1, "Clock", SYNC, false);
        case FILTER:
            return demo_port(editor, id, 0, "Input", AUDIO, false) && demo_port(editor, id, 1, "Output", AUDIO, true);
        default:
            return false;
    }
}

/*========================================================================*/

static bool demo_part(s_demo *app, s_part value, s_w95_id group){
    static const s_w95_node templates[] = {
        [OSCILLATOR] = {.title = "Oscillator", .subtitle = "Tuning fork     440 Hz", .color = 0x074784ffu},
        [SAMPLE] = {.title = "Sample player", .subtitle = "Rhythm.wav     8 bars", .color = 0x074784ffu},
        [MIXER] = {.title = "Channel mixer", .subtitle = "Master level", .color = 0x53407effu, .content_height = 56},
        [CLOCK] = {.title = "Tempo", .subtitle = "Beats per minute", .color = 0x843d14ffu},
        [MONITOR] = {.title = "Studio monitors", .subtitle = "Output pair     1 + 2", .color = 0x006259ffu},
        [RECORDER] = {.title = "Recorder", .subtitle = "Mix.wav     48 kHz, 24 bit", .color = 0x006259ffu},
        [FILTER] = {.title = "Gain stage", .subtitle = "Output level", .color = 0x53407effu, .content_height = 56}
    };
    s_part *part = malloc(sizeof(*part));

    if(!part){
        return false;
    }

    *part = value;
    s_w95_node node = templates[value.kind];
    node.id = ++app->next_node;
    node.group = group;
    node.width = 205;
    node.x = value.x;
    node.y = value.y;
    node.content = demo_content;
    node.content_height = node.content_height ? node.content_height : 28;
    node.user = part;
    node.tooltip = "Double-click to fit the selection";

    if(!w95_nodes_set_node(app->patch, node) || !demo_ports(app->patch, node.id, value.kind)){
        w95_nodes_remove_node(app->patch, node.id);
        free(part);
        return false;
    }

    return true;
}

/*========================================================================*/

static bool demo_connect(s_w95_nodes *editor, s_w95_id id, s_w95_id from, s_w95_id to){
    const s_w95_port *out = w95_nodes_port(editor, from);

    if(!out || !w95_nodes_compatible(editor, from, to)){
        return false;
    }

    s_w95_link link = {
        .id = id, .from = from, .to = to, .color = out->color, .dark_color = out->dark_color, .arrow = true, .thickness = 2,
        .label = out->type == SYNC ? "Sync" : out->type == AUDIO ? "Stereo" : "WAV",
        .kind = out->type == SYNC ? W95_LINK_ORTHOGONAL : out->type == AUDIO ? W95_LINK_BEZIER : W95_LINK_STRAIGHT,
        .dashed = out->type == SYNC
    };

    return w95_nodes_set_link(editor, link);
}

/*========================================================================*/

static void demo_remove(s_w95_nodes *editor, s_w95_id id){
    const s_w95_node *node = w95_nodes_node(editor, id);
    void *part = node->user;

    if(w95_nodes_remove_node(editor, id)){
        free(part);
    }
}

/*========================================================================*/

//<----- the local clipboard holds independent devices and settings, without the patch cables.
static bool demo_copy(s_demo *app){
    s_w95_nodes *editor = app->patch;
    int n = w95_nodes_count(editor);
    s_part *parts = n ? calloc((size_t)n, sizeof(*parts)) : NULL;

    if(n && !parts){
        return false;
    }

    int count = 0;

    for(int i = 0; i < n; ++i){
        s_w95_id id = w95_nodes_at(editor, i);
        const s_w95_node_state *state = w95_nodes_state(editor, id);
        const s_part *part = w95_nodes_node(editor, id)->user;

        if(state->selected && part){
            parts[count] = *part;
            parts[count].x = state->x;
            parts[count].y = state->y;
            ++count;
        }
    }

    free(app->clipboard);
    app->clipboard = parts;
    app->copied = count;

    return count > 0;
}

/*========================================================================*/

static void demo_action(s_w95_nodes *editor, s_w95_nodes_event event, void *user){
    s_demo *app = user;
    bool ok = true;

    if(event.command == W95_NODES_CUT || event.command == W95_NODES_COPY || event.command == W95_NODES_DUPLICATE){
        if(!demo_copy(app)){
            app->notice = "Select one or more devices to copy.";
            return;
        }
    }

    switch(event.command){
        case W95_NODES_OPEN:
            w95_nodes_fit(editor, true);
            break;
        case W95_NODES_ADD:
            ok = demo_part(app, (s_part){.kind = FILTER, .gain = 0.5f, .x = event.position.x, .y = event.position.y}, 0);
            break;
        case W95_NODES_CONNECT:
            ok = demo_connect(editor, ++app->next_link, event.from, event.to);
            break;
        case W95_NODES_DELETE:
        case W95_NODES_CUT:
            for(int i = w95_nodes_link_count(editor) - 1; i >= 0; --i){
                s_w95_id id = w95_nodes_link_at(editor, i);

                if(w95_nodes_link_selected(editor, id)){
                    w95_nodes_remove_link(editor, id);
                }
            }

            for(int i = w95_nodes_count(editor) - 1; i >= 0; --i){
                s_w95_id id = w95_nodes_at(editor, i);

                if(w95_nodes_state(editor, id)->selected){
                    demo_remove(editor, id);
                }
            }

            break;
        case W95_NODES_PASTE:
        case W95_NODES_DUPLICATE:
            w95_nodes_clear_selection(editor);

            for(int i = 0; i < app->copied; ++i){
                app->clipboard[i].x += 32;
                app->clipboard[i].y += 32;

                if(!demo_part(app, app->clipboard[i], 0)){
                    ok = false;
                    break;
                }

                w95_nodes_state(editor, app->next_node)->selected = true;
            }

            break;
        case W95_NODES_UNDO:
        case W95_NODES_REDO:
            app->notice = "This sample keeps a device clipboard but no undo history.";
            return;
        default:
            break;
    }

    app->notice = ok ? NULL : "Could not apply the command.";
}

/*========================================================================*/

static bool demo_reference(s_w95 *ctx, s_w95_nodes *editor){
    static const char *const title[] = {"Source file", "Level correction", "Sample conversion", "Delivery"};
    static const char *const body[] = {"Concert.wav    48 kHz", "Peak ceiling    -1 dB", "44.1 kHz    16 bit", "Stereo.wav    32.6 MB"};
    static const e_w95_stock_icon icons[] = {W95_ICON_PAGE, W95_ICON_CHART, W95_ICON_COMPUTER, W95_ICON_DRIVE};
    s_w95_nodes_view *view = w95_nodes_view(editor);
    view->minimap = false;
    view->labels = true;
    w95_nodes_mode(editor, W95_NODES_READ_ONLY);

    for(int i = 0; i < 4; ++i){
        s_w95_id id = (s_w95_id)i + 1;
        s_w95_node node = {
            .id = id, .title = title[i], .body = body[i], .color = 0x28586affu,
            .icon = w95_stock_icon(ctx, icons[i], 16, 1), .width = 180, .x = 30 + i * 275, .y = 23
        };

        if(!w95_nodes_set_node(editor, node)){
            return false;
        }
        if(i < 3 && !demo_port(editor, id, 0, "Out", FILE_DATA, true)){
            return false;
        }
        if(i > 0 && (!demo_port(editor, id, 1, "In", FILE_DATA, false) || !demo_connect(editor, id, (id - 1) * 4, id * 4 + 1))){
            return false;
        }
    }

    return true;
}

/*========================================================================*/

static bool demo_init(s_w95 *ctx, s_demo *app){
    app->patch = w95_nodes_create(NULL);
    app->reference = w95_nodes_create(NULL);
    app->mode = W95_NODES_EDIT;
    app->next_link = 5;
    s_w95_nodes *editor = app->patch;

    if(!editor || !app->reference || !demo_reference(ctx, app->reference)){
        return false;
    }

    w95_nodes_mode(editor, W95_NODES_EDIT);
    w95_nodes_callbacks(editor, demo_action, NULL, app);
    w95_nodes_view(editor)->labels = true;
    w95_nodes_view(editor)->minimap = false;

    s_w95_node group = {
        .id = RACK, .title = "Source rack", .tooltip = "Fold both sources into a single unit",
        .flags = W95_NODE_GROUP, .color = 0x365985ffu
    };

    if(!w95_nodes_set_node(editor, group)
        || !demo_part(app, (s_part){.kind = OSCILLATOR, .x = 70, .y = 76}, RACK)
        || !demo_part(app, (s_part){.kind = SAMPLE, .x = 70, .y = 230, .enabled = true}, RACK)
        || !demo_part(app, (s_part){.kind = MIXER, .x = 438, .y = 48, .gain = 0.67f}, 0)
        || !demo_part(app, (s_part){.kind = CLOCK, .x = 438, .y = 246, .bpm = 120}, 0)
        || !demo_part(app, (s_part){.kind = MONITOR, .x = 805, .y = 76}, 0)
        || !demo_part(app, (s_part){.kind = RECORDER, .x = 805, .y = 230, .enabled = true}, 0)){
        return false;
    }

    app->next_node = RACK;

    return demo_connect(editor, 1, OSCILLATOR * 4, MIXER * 4)
        && demo_connect(editor, 2, SAMPLE * 4, MIXER * 4 + 1)
        && demo_connect(editor, 3, MIXER * 4 + 2, MONITOR * 4)
        && demo_connect(editor, 4, MIXER * 4 + 3, RECORDER * 4)
        && demo_connect(editor, 5, CLOCK * 4, RECORDER * 4 + 1);
}

/*========================================================================*/

static void demo_destroy(s_demo *app){
    for(int i = 0; i < w95_nodes_count(app->patch); ++i){
        free(w95_nodes_node(app->patch, w95_nodes_at(app->patch, i))->user);
    }

    free(app->clipboard);
    w95_nodes_destroy(app->patch);
    w95_nodes_destroy(app->reference);
}

/*========================================================================*/

static void demo_inspect(s_demo *app){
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

static void demo_width(s_w95 *ctx, int width){
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = width, .policy = W95_SIZE_FIXED}});
}

/*========================================================================*/

static void demo_toolbar(s_w95 *ctx, s_demo *app){
    static const char *const modes[] = {"Read only", "Layout only", "Edit patch"};
    static const char *const traces[] = {"No tracing", "Direct inputs", "All inputs", "Direct outputs", "All outputs", "Full chain"};
    s_w95_nodes *editor = app->patch;
    s_w95_nodes_view *view = w95_nodes_view(editor);
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = w95_style(ctx)->control_h, .policy = W95_SIZE_FIXED}});

    if(!w95_panel_begin(ctx, "Tools", 0)){
        return;
    }

    w95_layout_box(ctx, W95_LAYOUT_HBOX);
    demo_width(ctx, 110);
    w95_combo(ctx, "##mode", modes, 3, &app->mode);
    w95_nodes_mode(editor, (e_w95_nodes_mode)app->mode);
    demo_width(ctx, 126);

    if(w95_combo(ctx, "##trace", traces, 6, &app->trace)){
        w95_nodes_trace(editor, (e_w95_nodes_trace)app->trace);
    }

    if(w95_button(ctx, "Fit all")){
        w95_nodes_fit(editor, false);
    }

    if(w95_button(ctx, "100%")){
        w95_nodes_reset(editor);
    }

    w95_set_disabled(ctx, app->mode == W95_NODES_READ_ONLY);

    if(w95_button(ctx, "Arrange")){
        if(w95_nodes_layout(editor, view->vertical, 90, 40)){
            w95_nodes_fit(editor, false);
        }else{
            app->notice = "Cannot allocate space for layout.";
        }
    }

    w95_checkbox(ctx, "Vertical", &view->vertical);
    w95_checkbox(ctx, "Snap", &view->snap);
    w95_set_disabled(ctx, false);
    w95_checkbox(ctx, "Labels", &view->labels);
    w95_checkbox(ctx, "Map", &view->minimap);
    w95_checkbox(ctx, "Dark", &app->dark);
    w95_layout_spacer(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING});
    demo_width(ctx, 140);

    if(w95_edit(ctx, "##search", app->search, sizeof(app->search), false)){
        w95_nodes_search(editor, app->search);
    }

    if(w95_button(ctx, "Find next")){
        app->notice = w95_nodes_next_match(editor, false) ? NULL : "No matching device.";
    }

    w95_end_container(ctx);
}

/*========================================================================*/

static void demo_frame(s_w95 *ctx, s_demo *app){
    s_w95_style *style = w95_style(ctx);

    if(style->dark_palette != app->dark){
        w95_theme_apply(ctx, app->dark ? W95_THEME_DARK : W95_THEME_CLASSIC);
    }

    s_w95_nodes_view *reference = w95_nodes_view(app->reference);
    reference->background = app->dark ? 0x172324ffu : 0xe7eeedffu;
    reference->minor_color = app->dark ? 0x213031ffu : 0xdde6e5ffu;
    reference->major_color = app->dark ? 0x334547ffu : 0xc3d1cfffu;
    s_w95_rect area = w95_client_rect(ctx);
    w95_fill(ctx, area, style->face);
    w95_bevel(ctx, area, false);
    w95_layout_margins(w95_layout_tree_current(ctx), 5, 5, 5, 5);
    w95_label_ex(ctx, "  Signal routing   -   Studio patch", W95_LEFT, style->title_text, style->title, false);
    demo_toolbar(ctx, app);
    w95_node_editor(ctx, "Studio", app->patch);
    w95_label_ex(ctx, "  Reference   -   File delivery   (read only)", W95_LEFT, style->title_text, 0x28586affu, false);
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = 120, .policy = W95_SIZE_FIXED}});
    w95_node_editor(ctx, "Delivery", app->reference);
    char status[256];
    const char *help = "Drag the background to pan.  Wheel to zoom.  Shift-drag to select.  Right-click for commands.";
    snprintf(status, sizeof(status), "Studio   %.0f%%     |     %d links     |     %s", 100.0 * w95_nodes_view(app->patch)->zoom,
        w95_nodes_link_count(app->patch), app->notice ? app->notice : help);
    w95_status(ctx, status);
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

static bool demo_run(GLFWwindow *window, s_w95 *ctx, s_w95_glfw *backend, s_demo *app, bool smoke, const char **shots){
    bool capture = smoke || shots;

    for(unsigned frame = 0; !glfwWindowShouldClose(window); ++frame){
        glfwPollEvents();
        w95_glfw_begin(backend, 1);

        if(capture && frame == 6u){
            demo_inspect(app);
        }

        demo_frame(ctx, app);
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
    s_demo app = {.dark = dark};
    bool ok = backend && demo_init(ctx, &app);

    if(ok){
        ok = demo_run(window, ctx, backend, &app, smoke, shots[0] ? shots : NULL);
    }else{
        fprintf(stderr, "Failed to initialize the node demo.\n");
    }

    demo_destroy(&app);
    w95_glfw_destroy(backend);
    w95_destroy(ctx);
    glfwDestroyWindow(window);
    glfwTerminate();

    return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}
