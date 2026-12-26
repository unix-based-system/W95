#ifndef W95_NO_ANALYSIS

enum{
    DEMO_VOXEL_SIDE = 29,
    DEMO_VOXELS = DEMO_VOXEL_SIDE * DEMO_VOXEL_SIDE * DEMO_VOXEL_SIDE,
    DEMO_REGISTER_WIDTH = 192,
    DEMO_REGISTER_HEIGHT = 128,
    DEMO_REGISTER_COUNT = DEMO_REGISTER_WIDTH * DEMO_REGISTER_HEIGHT
};

typedef struct{
    int page;
    int process;
    float shift;
    bool spread;
    float noise;
    bool probability;
    double buffer[96 * 64];
    s_w95_history_buffer history;
    size_t sequence;
    double last;
    float frequency;
    bool trace;
    bool sparse;
    bool normalize;
    float radius;
#ifndef W95_NO_SCENE3
    int mode;
    float position;
    float threshold;
    bool clip;
    bool nearest;
    s_w95_model3 model;
    s_w95_view3 camera;
    s_w95_gizmo3 gizmo;
    s_w95_plane3 plane;
    s_w95_isosurface surface;
    float voxels[DEMO_VOXELS];
#endif
#ifndef W95_NO_RESAMPLE
    int comparison;
    float offset;
    float angle;
    float scale;
    bool dirty;
    s_w95_image_viewer viewer;
    s_w95_scientific_image registered;
    uint16_t fixed[DEMO_REGISTER_COUNT];
    uint16_t moving[DEMO_REGISTER_COUNT];
    double pixels[DEMO_REGISTER_COUNT];
#endif
} s_demo_analysis;

static s_demo_analysis GLOB_ANALYSIS;

/*========================================================================*/

static void demo_analysis_free(void){
#ifndef W95_NO_SCENE3
    w95_isosurface_free(&GLOB_ANALYSIS.surface);
#endif
#ifndef W95_NO_RESAMPLE
    w95_image_viewer_free(&GLOB_ANALYSIS.viewer);
#endif
    memset(&GLOB_ANALYSIS, 0, sizeof(GLOB_ANALYSIS));
}

/*========================================================================*/

static void demo_analysis_stream(s_demo_analysis *state){
    double row[64];
    double phase = state->sequence * .09;
    double peak = state->frequency + 9 * sin(.55 * phase);

    for(int i = 0; i < 64; ++i){
        double x = i - peak;
        double y = i - 42 - 12 * cos(phase * .33);
        row[i] = .08 * (1 + sin(phase + 2.4 * i)) + exp(-.23 * x * x) + .6 * exp(-.08 * y * y);
    }

    if(w95_history_append(&state->history, row, 64)){
        ++state->sequence;
    }
}

/*========================================================================*/

static void demo_analysis_init(s_demo_analysis *state){
    state->frequency = 22;
    state->radius = .57f;
    state->shift = .45f;
    state->noise = .35f;
    state->history = (s_w95_history_buffer){.data = state->buffer, .rows = 96, .channels = 64, .revision = 1};

    for(int i = 0; i < 96; ++i){
        demo_analysis_stream(state);
    }

#ifndef W95_NO_SCENE3
    state->camera = w95_view3_default();
    state->gizmo = w95_gizmo3_default();
    state->model = (s_w95_model3){.axes = true, .units = "mm", .grid = true,
        .scene = {.view = &state->camera, .gizmo = &state->gizmo, .fit = true, .revision = 1, .planes = &state->plane}};
    state->threshold = .45f;

    for(int i = 0; i < DEMO_VOXELS; ++i){
        double x = i % DEMO_VOXEL_SIDE - 14;
        double y = (i / DEMO_VOXEL_SIDE) % DEMO_VOXEL_SIDE - 14;
        double z = i / (DEMO_VOXEL_SIDE * DEMO_VOXEL_SIDE) - 14;
        double u = hypot(x, y) - 8;
        state->voxels[i] = (float)(.8 * exp(-.09 * (u * u + z * z)) + exp(-.06 * (x * x + y * y + (z - 4) * (z - 4))));
    }
#endif

#ifndef W95_NO_RESAMPLE
    state->offset = 0;
    state->scale = 1;
    state->dirty = true;
    state->viewer = (s_w95_image_viewer){.reference = &state->registered, .split = .5, .alpha = .5,
        .flags = W95_IMAGE_CROSSHAIR | W95_IMAGE_INSPECT | W95_IMAGE_SCALE};

    for(int i = 0; i < DEMO_REGISTER_COUNT; ++i){
        double y = i / DEMO_REGISTER_WIDTH - 64;

        for(int j = 0; j < 2; ++j){
            double x = i % DEMO_REGISTER_WIDTH - 96 - j * 8;
            double radius = hypot(x, y);
            double feature = exp(-.002 * ((x + 45) * (x + 45) + (y + 22) * (y + 22)));
            uint16_t *image = j ? state->moving : state->fixed;
            image[i] = (uint16_t)(32000 + 14000 * cos(.45 * radius) * exp(-.00028 * radius * radius) + 16500 * feature);
        }
    }
#endif
}

/*========================================================================*/

static void demo_analysis_fill(s_w95 *ctx){
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING, .y.policy = W95_SIZE_EXPANDING});
}

/*========================================================================*/

static void demo_analysis_control(s_w95 *ctx, s_demo_analysis *state){
    static const char *const charts[] = {"Individuals", "X-bar / R", "X-bar / S", "P", "NP", "C", "U"};
    double samples[160], location[40], spread[40], alarms[40];
    uint8_t signals[40];
    s_w95_spc chart;

    if(demo_row_begin(ctx, "Chart settings")){
        w95_combo(ctx, "##Process chart", charts, 7, &state->process);

        if(state->process < W95_SPC_P){
            w95_checkbox(ctx, "Dispersion", &state->spread);
        }

        w95_label(ctx, "Shift after group 25");
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING});
        w95_slider(ctx, "##Drift", &state->shift, 0, 1);
        w95_end_container(ctx);
    }

    bool attribute = state->process >= W95_SPC_P;
    size_t width = attribute || !state->process ? 1 : 4;
    size_t subgroup = attribute && state->process != W95_SPC_C ? 50 : width;
    s_w95_spc_config config = {.kind = (e_w95_spc)state->process, .subgroup = subgroup, .baseline = 25};

    for(size_t i = 0; i < 40 * width; ++i){
        double drift = i >= 25 * width ? state->shift : 0;
        double noise = .45 * sin(1.7 * i) + .22 * cos(2.3 * i);
        samples[i] = attribute ? round(5 + 6 * noise + 10 * drift) : 20 + noise + drift;
    }

    if(!w95_spc(w95_values(samples, 40 * width), config, location, spread, 40, &chart)){
        return;
    }

    bool dispersion = !attribute && state->spread;
    double *values = dispersion ? spread : location;
    s_w95_control_limits limits = dispersion ? chart.spread : chart.location;
    int count = 0;
    w95_spc_signals(w95_values(values, 40), limits, 8, 6, signals, 40);

    for(int i = 0; i < 40; ++i){
        alarms[i] = signals[i] ? values[i] : NAN;
        count += signals[i] != 0;
    }

    demo_analysis_fill(ctx);

    if(w95_plot_begin(ctx, dispersion ? "Subgroup spread" : "Production run", W95_PLOT_NEAREST | W95_PLOT_CROSSHAIR)){
        w95_plot_control(ctx, (s_w95_series){.label = "Observed", .marker = W95_MARKER_CIRCLE}, w95_xy(NULL, values, 40),
                         limits.center, limits.limits, (s_w95_range){NAN, NAN});
        w95_plot_series(ctx, W95_SCATTER, (s_w95_series){.label = "Rule signal", .marker = W95_MARKER_DIAMOND, .marker_size = 6},
                        w95_xy(NULL, alarms, 40), (s_w95_plot_options){0});
        w95_plot_end(ctx);
    }

    char status[160];
    snprintf(status, sizeof(status), "Center %.4g    Limits %.4g to %.4g    %d alerts    Rules 3 sigma, run of 8, trend of 6", limits.center, limits.limits.min, limits.limits.max, count);
    w95_status(ctx, status);
}

/*========================================================================*/

static int demo_analysis_compare(const void *a, const void *b){
    double left = *(const double *)a;
    double right = *(const double *)b;

    return (left > right) - (left < right);
}

/*========================================================================*/

static void demo_analysis_fit(s_w95 *ctx, s_demo_analysis *state){
    double values[80], x[80], y[80], endpoints[2], line[2];

    if(demo_row_begin(ctx, "Fit parameters")){
        w95_checkbox(ctx, "Normal Q-Q", &state->probability);
        w95_label(ctx, "Noise");
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING});
        w95_slider(ctx, "##Noise", &state->noise, 0, 1);
        w95_end_container(ctx);
    }

    for(int i = 0; i < 80; ++i){
        x[i] = i * .1;
        values[i] = y[i] = 2 + .4 * x[i] + state->noise * (cos(i * 1.17) + sin(i * 2.92));
    }

    qsort(values, 80, sizeof(double), demo_analysis_compare);

    if(state->probability){
        w95_qq(values, 80, NULL, 0, x, y, 80);
    }

    s_w95_regression fit;
    s_w95_xy pairs = w95_xy(x, y, 80);

    if(!w95_regression(pairs, &fit)){
        return;
    }

    endpoints[0] = x[0];
    endpoints[1] = x[79];
    line[0] = fit.intercept + fit.slope * endpoints[0];
    line[1] = fit.intercept + fit.slope * endpoints[1];
    demo_analysis_fill(ctx);

    if(w95_plot_begin(ctx, state->probability ? "Standard normal quantiles vs sample" : "Observed response", W95_PLOT_NEAREST | W95_PLOT_CROSSHAIR)){
        w95_plot_series(ctx, W95_SCATTER, (s_w95_series){.label = "Samples"}, pairs, (s_w95_plot_options){0});
        w95_plot_series(ctx, W95_LINE, (s_w95_series){.label = "Least squares", .thickness = 2}, w95_xy(endpoints, line, 2), (s_w95_plot_options){0});
        w95_plot_end(ctx);
    }

    char status[160];
    snprintf(status, sizeof(status), "Slope %.4g    Intercept %.4g    Pearson r %.4g    Median %.4g", fit.slope, fit.intercept, fit.correlation, w95_quantile(values, 80, .5));
    w95_status(ctx, status);
}

/*========================================================================*/

static void demo_analysis_waterfall(s_w95 *ctx, s_demo_analysis *state){
    if(demo_row_begin(ctx, "Stream controls")){
        w95_checkbox(ctx, "Pause", &state->history.paused);
        w95_checkbox(ctx, "Channel 22", &state->trace);
        w95_label(ctx, "Peak frequency");
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING});
        w95_slider(ctx, "##Peak", &state->frequency, 10, 52);
        w95_end_container(ctx);
    }

    double time = w95_input(ctx)->time;

#ifdef W95_DEMO_SCHEDULER
    if(!state->history.paused){
        w95_request_frame(ctx, time + .033);
    }
#endif

    if(time - state->last >= .05){
        demo_analysis_stream(state);
        state->last = time;
    }

    demo_analysis_fill(ctx);

    if(w95_plot_begin(ctx, state->trace ? "Channel 22" : "Waterfall", W95_PLOT_CROSSHAIR | W95_PLOT_COORDS | W95_PLOT_NO_LEGEND)){
        if(state->trace){
            s_w95_xy channel = {.y = w95_history_view(&state->history, 22), .x_step = .05, .x_start = -4.75};
            w95_plot_axis(ctx, false, 0, (s_w95_axis){.label = "Time (s)"});
            w95_plot_series(ctx, W95_LINE, (s_w95_series){.label = "Signal"}, channel, (s_w95_plot_options){0});
        }else{
            w95_plot_axis(ctx, false, 0, (s_w95_axis){.label = "Frequency (Hz)"});
            w95_plot_axis(ctx, true, 0, (s_w95_axis){.label = "Age (s)"});
            state->history.surface = w95_plot_id(ctx);
            w95_plot_waterfall(ctx, (s_w95_series){.label = "Rolling spectrum"}, &state->history,
                               (s_w95_point){-.5, 0}, (s_w95_point){63.5, 4.8}, (s_w95_range){0, 1.2});
        }

        w95_plot_end(ctx);
    }

    w95_status(ctx, "Synthetic spectrum    64 channels    96 samples retained    50 ms nominal sample period");
}

#ifndef W95_NO_SCENE3

/*========================================================================*/

static void demo_analysis_volume(s_w95 *ctx, s_demo_analysis *state){
    static const char *const modes[] = {"Maximum intensity", "Opacity", "Slice", "Isosurface"};
    s_w95_model3 *model = &state->model;

    if(demo_row_begin(ctx, "Volume controls")){
        if(w95_combo(ctx, "##Method", modes, 4, &state->mode)){
            model->scene.fit = true;
        }

        if(w95_button(ctx, "Fit")){
            model->scene.fit = true;
        }

        w95_checkbox(ctx, "Clip X", &state->clip);
        w95_checkbox(ctx, "Bounds", &model->boxes);
        w95_checkbox(ctx, "Dimensions", &model->dimensions);
        w95_end_container(ctx);
    }

    if(demo_row_begin(ctx, "Sampling controls")){
        w95_label(ctx, state->mode == 3 ? "Threshold" : state->mode == 2 ? "Section Z" : "Clip position");
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING});

        if(state->mode == 3){
            w95_slider(ctx, "##Threshold", &state->threshold, .1f, .9f);
        }else{
            if(w95_slider(ctx, "##Position", &state->position, -12, 12) && state->mode != 2){
                state->clip = true;
            }

            w95_checkbox(ctx, "Nearest", &state->nearest);
        }

        w95_checkbox(ctx, "Perspective", &state->camera.perspective);
        w95_end_container(ctx);
    }

    state->plane = (s_w95_plane3){{-1, 0, 0}, state->position};
    model->scene.plane_count = state->clip;
    model->show_planes = state->clip;
    s_w95_volume_layer layer = {
        .volume = {.samples = {.count = DEMO_VOXELS, .type = W95_F32, .data = state->voxels}, .nx = DEMO_VOXEL_SIDE,
                   .ny = DEMO_VOXEL_SIDE, .nz = DEMO_VOXEL_SIDE, .origin = {-14, -14, -14}, .spacing = {1, 1, 1}, .revision = 1},
        .mode = state->mode == 3 ? W95_VOLUME_MAXIMUM : (e_w95_volume_mode)state->mode,
        .scale = {.map = w95_colormap(W95_MAP_INFERNO), .range = {0, 1}},
        .step = 1, .slice = {{0, 0, 1}, -state->position}, .nearest = state->nearest
    };
    s_w95_color transfer[32];

    for(int i = 0; i < 32; ++i){
        double t = i / 31.0;
        unsigned opacity = state->mode == 1 ? (unsigned)(120 * t * t) : (unsigned)fmin(255, 1600 * t);
        transfer[i] = (w95_color_value(&layer.scale, t) & ~255u) | opacity;
    }

    layer.scale.map = (s_w95_colormap){.colors = transfer, .count = 32};
    demo_analysis_fill(ctx);

    if(state->mode == 3){
        if(!w95_isosurface(&state->surface, &layer.volume, state->threshold)){
            w95_label(ctx, "Could not extract the surface.");
            return;
        }

        if(!state->surface.reused){
            ++model->scene.revision;
        }

        s_w95_object3 object = {.series = {.label = "Isosurface"}, .data = state->surface.data,
            .normals = state->surface.normals, .light = {.5, -.6, 1}};
        w95_model_viewer(ctx, "Threshold mesh", model, &object, 1);
    }else{
        w95_volume_viewer(ctx, "Voxel density", model, &layer);
    }

    char status[160];
    snprintf(status, sizeof(status), "29 x 29 x 29    %s    Drag to orbit, Shift-drag to pan, scroll to zoom", model->scene.cache_hit ? "Cached" : "Rendered");
    w95_status(ctx, status);
}
#endif

#ifndef W95_NO_RESAMPLE

/*========================================================================*/

static void demo_analysis_alignment(s_w95 *ctx, s_demo_analysis *state){
    static const char *const modes[] = {"Overlay", "Curtain", "Signed", "Absolute", "Relative", "Pair"};
    static const e_w95_image_comparison kinds[] = {W95_IMAGE_BLEND, W95_IMAGE_SPLIT, W95_IMAGE_DIFFERENCE, W95_IMAGE_ABSOLUTE, W95_IMAGE_RELATIVE, W95_IMAGE_PAIR};
    s_w95_image_viewer *viewer = &state->viewer;

    if(demo_row_begin(ctx, "Registration settings")){
        if(w95_combo(ctx, "##Comparison", modes, 6, &state->comparison)){
            viewer->manual_range = false;
        }

        if(w95_button(ctx, "Fit landmarks")){
            s_w95_point moving[] = {{-32, -40}, {48, 40}};
            s_w95_point fixed[] = {{-40, -40}, {40, 40}};
            s_w95_image_alignment fit;

            if(w95_image_alignment_fit(fixed, moving, 2, &fit)){
                state->offset = (float)fit.translation.x;
                state->scale = (float)fit.scale;
                state->angle = (float)fit.radians;
                state->dirty = true;
            }
        }

        w95_label(ctx, "Translation X");
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING});
        state->dirty |= w95_slider(ctx, "##Offset", &state->offset, -16, 16);
        w95_end_container(ctx);
    }

    if(demo_row_begin(ctx, "Rotation settings")){
        w95_label(ctx, "Angle");
        state->dirty |= w95_slider(ctx, "##Angle", &state->angle, -.5f, .5f);
        w95_label(ctx, "Scale");
        state->dirty |= w95_slider(ctx, "##Scale", &state->scale, .5f, 1.5f);

        if(state->comparison <= 1){
            float mix = (float)(state->comparison ? viewer->split : viewer->alpha);
            w95_label(ctx, state->comparison ? "Divider" : "Opacity");

            if(w95_slider(ctx, "##Mix", &mix, 0, 1)){
                viewer->alpha = viewer->split = mix;
            }
        }

        w95_end_container(ctx);
    }

    s_w95_scientific_image fixed = {.source = {.data = state->fixed, .format = W95_SAMPLE_U16, .width = DEMO_REGISTER_WIDTH,
        .height = DEMO_REGISTER_HEIGHT, .revision = 1}, .origin = {-96, -64}, .units = "um"};

    if(state->dirty){
        s_w95_scientific_image moving = fixed;
        moving.source.data = state->moving;
        uint64_t revision = state->registered.source.revision + 1;
        s_w95_image_alignment transform = {.scale = state->scale, .translation.x = state->offset, .radians = state->angle};

        if(!w95_image_register(&fixed, &moving, transform, W95_IMAGE_SINGLE, state->pixels, DEMO_REGISTER_COUNT, &state->registered)){
            return;
        }

        state->registered.source.revision = revision;
        state->dirty = false;
    }

    viewer->comparison = kinds[state->comparison];
    viewer->scale.map = w95_colormap(viewer->comparison == W95_IMAGE_DIFFERENCE || viewer->comparison == W95_IMAGE_RELATIVE ? W95_MAP_BWR : W95_MAP_VIRIDIS);
    demo_analysis_fill(ctx);
    w95_image_viewer(ctx, "Registered images", viewer, &fixed);
    char status[160];
    snprintf(status, sizeof(status), "16-bit scan    X %.2f um    Rotation %.3f rad    Scale %.3f    Shift-drag to pan", state->offset, state->angle, state->scale);
    w95_status(ctx, status);
}
#endif

/*========================================================================*/

static bool demo_analysis_velocity(void *user, s_w95_point3 p, double time, s_w95_point3 *v){
    (void)user;
    *v = (s_w95_point3){-p.y, p.x, .1 * cos(time)};

    return true;
}

/*========================================================================*/

static void demo_analysis_level(double value, char *text, size_t size, void *user){
    (void)user;
    snprintf(text, size, "%.2f", value);
}

/*========================================================================*/

static bool demo_analysis_segment(void *user, s_w95_range band, const s_w95_point *points, size_t count){
    double *length = user;
    (void)band;
    *length += w95_path_measure(points, count, false);

    return true;
}

/*========================================================================*/

static void demo_analysis_flow(s_w95 *ctx, s_demo_analysis *state){
    if(demo_row_begin(ctx, "Field controls")){
        w95_checkbox(ctx, "Normalize", &state->normalize);
        w95_checkbox(ctx, "Sparse", &state->sparse);
        w95_label(ctx, "Seed radius");
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING});
        w95_slider(ctx, "##Radius", &state->radius, .25f, .85f);
        w95_end_container(ctx);
    }

    double x[289], y[289], u[289], v[289], speed[289];
    double tx[161], ty[161];
    double levels[] = {.15, state->radius, .95};
    s_w95_point3 path[161];
    s_w95_flow flow = {.velocity = demo_analysis_velocity, .step = .04};
    size_t count = w95_flow_trace(flow, (s_w95_point3){state->radius, 0, 0}, path, NULL, 161);

    for(size_t i = 0; i < count; ++i){
        tx[i] = path[i].x;
        ty[i] = path[i].y;
    }

    for(int i = 0; i < 289; ++i){
        x[i] = (i % 17 - 8) * .125;
        y[i] = (i / 17 - 8) * .125;
        u[i] = -y[i];
        v[i] = x[i];
        speed[i] = hypot(u[i], v[i]);
    }

    s_w95_color_scale scale = {.range = {0, 1.4}, .map = w95_colormap(W95_MAP_TURBO)};
    s_w95_contours field = {.grid = {.rows = 17, .cols = 17, .x = w95_values(x, 289), .y = w95_values(y, 289), .curvilinear = true},
        .nodes = w95_values(speed, 289), .levels = w95_values(levels, 3)};
    double length = 0;
    w95_contour_geometry(field, demo_analysis_segment, &length);
    demo_analysis_fill(ctx);

    if(w95_plot_begin(ctx, "Rotational field", W95_PLOT_CROSSHAIR | W95_PLOT_COORDS | W95_PLOT_EQUAL)){
        w95_plot_quiver_ex(ctx, (s_w95_series){.label = "Velocity", .scale = &scale}, w95_xy(x, y, 289),
                           w95_values(u, 289), w95_values(v, 289), .1, state->sparse ? 2 : 1, state->normalize);
        w95_plot_series(ctx, W95_LINE, (s_w95_series){.label = "Particle", .thickness = 2}, w95_xy(tx, ty, count), (s_w95_plot_options){0});
        w95_plot_contour_ex(ctx, (s_w95_series){.label = "Speed", .pattern = W95_PATTERN_DASH},
                            field, (s_w95_value_labels){.format = demo_analysis_level});
        w95_plot_end(ctx);
    }

    char status[160];
    snprintf(status, sizeof(status), "Projected particle trajectory    160 steps of 0.04 s    Total isoline length %.3f", length);
    w95_status(ctx, status);
}

/*========================================================================*/

static void demo_analysis(s_w95 *ctx){
    static const char *const pages[] = {"Process control", "Regression and Q-Q", "Streaming waterfall",
#ifndef W95_NO_SCENE3
        "Volume and surface",
#endif
#ifndef W95_NO_RESAMPLE
        "Image registration",
#endif
        "Flow and isolines"
    };
    s_demo_analysis *state = &GLOB_ANALYSIS;

    if(!state->history.data){
        demo_analysis_init(state);
    }

    if(demo_row_begin(ctx, "Analysis tools")){
        w95_label(ctx, "Study");
        w95_combo(ctx, "##Study", pages, (int)(sizeof(pages) / sizeof(*pages)), &state->page);
        w95_end_container(ctx);
    }

    int page = state->page;

    if(page-- == 0){
        demo_analysis_control(ctx, state);
    }else if(page-- == 0){
        demo_analysis_fit(ctx, state);
    }else if(page-- == 0){
        demo_analysis_waterfall(ctx, state);
#ifndef W95_NO_SCENE3
    }else if(page-- == 0){
        demo_analysis_volume(ctx, state);
#endif
#ifndef W95_NO_RESAMPLE
    }else if(page-- == 0){
        demo_analysis_alignment(ctx, state);
#endif
    }else{
        demo_analysis_flow(ctx, state);
    }
}
#endif
