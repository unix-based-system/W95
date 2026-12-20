#ifndef W95_NO_SCENE3

typedef struct{
    bool initialized;
    int sample;
    int group;
    int axis;
    int spacing[3];
    char low[3][32];
    char high[3][32];
} s_gallery_axes;

enum{
    GALLERY_AXIS_VIEW,
    GALLERY_AXIS_SAMPLE,
    GALLERY_AXIS_PLANES,
    GALLERY_AXIS_ROTATION,
    GALLERY_AXIS_VISIBILITY,
    GALLERY_AXIS_TICKS,
    GALLERY_AXIS_LIMITS,
    GALLERY_AXIS_FORMAT,
    GALLERY_AXIS_SCALE,
    GALLERY_AXIS_GROUPS
};

static const s_w95_range gallery_axis_ranges[][3] = {
    {{0, 100}, {0, 100}, {0, 100}},
    {{-10, 10}, {-10, 10}, {-10, 10}},
    {{0, 0.001}, {0, 0.001}, {0, 0.001}},
    {{0, 1000}, {0, 100}, {0, 0.01}},
    {{-1000, 1000}, {0, 10}, {-0.5, 0.5}},
    {{1, 1000}, {1, 100}, {1, 10}}
};

/*========================================================================*/

static void gallery_axis_mask(s_w95 *ctx, const char *label, unsigned *mask, unsigned bit, bool inverted){
    bool checked = ((*mask & bit) != 0) != inverted;

    if(w95_checkbox(ctx, label, &checked)){
        *mask ^= bit;
    }
}

/*========================================================================*/

static void gallery_axis_label(s_w95 *ctx, const char *label){
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = w95_text_width(ctx, label) + 4, .policy = W95_SIZE_FIXED}});
    w95_label(ctx, label);
}

/*========================================================================*/

static void gallery_axis_slider(s_w95 *ctx, const char *label, double *value){
    float number = (float)*value;
    char text[48];
    snprintf(text, sizeof(text), "%s %.2fx", label, *value);
    gallery_axis_label(ctx, text);

    if(w95_slider(ctx, label, &number, 0.25f, 3.0f)){
        *value = number;
    }
}

/*========================================================================*/

static void gallery_axis_auto(s_gallery_axes *controls, s_gallery_camera *camera, int i){
    s_w95_axis *axis = &camera->view.axes[i];
    axis->flags &= ~W95_AXIS_MANUAL;
    axis->limits = axis->range = gallery_axis_ranges[controls->sample][i];
    snprintf(controls->low[i], sizeof(controls->low[i]), "%.15g", axis->range.min);
    snprintf(controls->high[i], sizeof(controls->high[i]), "%.15g", axis->range.max);
    camera->scenes[0].fit = true;
}

/*========================================================================*/

static void gallery_axis_sample(s_gallery_axes *controls, s_gallery_camera *camera){
    s_w95_view3 *view = &camera->view;
    controls->initialized = true;
    view->equal = controls->sample < 3;
    camera->scenes[0].selected = (s_w95_hit3){0};

    for(int i = 0; i < 3; ++i){
        gallery_axis_auto(controls, camera, i);
        view->axes[i].scale = controls->sample == 5 ? W95_SCALE_LOG : W95_SCALE_LINEAR;
        view->aspect[i] = 1.0;
        controls->spacing[i] = 0;
    }
}

/*========================================================================*/

static void gallery_axis_data(s_w95 *ctx, s_gallery_axes *controls, s_gallery_camera *camera){
    static const char *const samples[] = {
        "0 to 100 on all axes",
        "-10 to 10 on all axes",
        "0 to 0.001 on all axes",
        "0 to 1000 / 0 to 100 / 0 to 0.01",
        "-1000 to 1000 / 0 to 10 / -0.5 to 0.5",
        "Log scales from 1 to 1000 / 100 / 10"
    };

    if(w95_combo(ctx, "##Sample ranges", samples, sizeof(samples) / sizeof(samples[0]), &controls->sample)){
        gallery_axis_sample(controls, camera);
    }

    w95_tooltip(ctx, "X, Y and Z data ranges. Unequal ranges start with independent scales.");
}

/*========================================================================*/

static void gallery_axis_limits(s_w95 *ctx, s_gallery_axes *controls, s_gallery_camera *camera){
    int i = controls->axis;
    s_w95_axis *axis = &camera->view.axes[i];
    bool automatic = !(axis->flags & W95_AXIS_MANUAL);

    if(w95_checkbox(ctx, "Auto", &automatic)){
        if(automatic){
            gallery_axis_auto(controls, camera, i);
        }else{
            axis->flags |= W95_AXIS_MANUAL;
        }
    }

    w95_set_disabled(ctx, automatic);
    gallery_axis_label(ctx, "Min");
    w95_edit(ctx, "##Lower limit", controls->low[i], sizeof(controls->low[i]), false);
    gallery_axis_label(ctx, "Max");
    w95_edit(ctx, "##Upper limit", controls->high[i], sizeof(controls->high[i]), false);
    char *end_lo, *end_hi;
    double lo = strtod(controls->low[i], &end_lo);
    double hi = strtod(controls->high[i], &end_hi);
    bool valid = end_lo != controls->low[i] && !*end_lo && end_hi != controls->high[i] && !*end_hi &&
                 isfinite(lo) && isfinite(hi) && lo < hi && (axis->scale != W95_SCALE_LOG || lo > 0);
    w95_set_disabled(ctx, automatic || !valid);

    if(w95_button(ctx, "Set")){
        axis->range = (s_w95_range){lo, hi};
        axis->limits = (s_w95_range){0};
    }

    w95_set_disabled(ctx, false);
}

/*========================================================================*/

static void gallery_axis_editor(s_w95 *ctx, s_gallery_axes *controls, s_gallery_camera *camera, int group, bool compact){
    static const char *const names[] = {"X", "Y", "Z"};
    static const char *const steps[] = {"Auto spacing", "2 intervals", "4 intervals", "5 intervals", "10 intervals"};
    static const char *const formats[] = {"General", "Decimal", "Scientific", "Engineering"};
    static const unsigned flags[] = {0u, W95_AXIS_DECIMAL, W95_AXIS_SCIENTIFIC, W95_AXIS_ENGINEERING};
    s_w95_view3 *view = &camera->view;
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 44, .maximum = 44}});
    w95_combo(ctx, "##Axis", names, 3, &controls->axis);
    int i = controls->axis;
    s_w95_axis *axis = &view->axes[i];
    unsigned bit = 1u << i;

    if(!w95_push_id(ctx, names[i])){
        return;
    }

    switch(group){
        case GALLERY_AXIS_VISIBILITY:
            gallery_axis_mask(ctx, "Axis", &view->hidden_axes, bit, true);
            gallery_axis_mask(ctx, "Labels", &axis->flags, W95_AXIS_NO_LABELS, true);
            gallery_axis_mask(ctx, "Major", &view->hidden_major_ticks, bit, true);
            gallery_axis_mask(ctx, "Minor", &view->hidden_minor_ticks, bit, true);
            gallery_axis_mask(ctx, "Grid", &axis->flags, W95_AXIS_NO_GRID, true);
            break;
        case GALLERY_AXIS_TICKS:
            w95_combo(ctx, "##Spacing", steps, sizeof(steps) / sizeof(steps[0]), &controls->spacing[i]);
            w95_set_disabled(ctx, controls->spacing[i] != 0);
            gallery_axis_slider(ctx, compact ? "Ticks" : "Density", &view->tick_density[i]);
            w95_set_disabled(ctx, false);
            break;
        case GALLERY_AXIS_LIMITS:
            gallery_axis_limits(ctx, controls, camera);
            break;
        case GALLERY_AXIS_FORMAT:{
            int mode = 0;

            for(int j = 1; j < 4; ++j){
                if(axis->flags & flags[j]){
                    mode = j;
                }
            }

            if(w95_combo(ctx, "##Format", formats, 4, &mode)){
                axis->flags &= ~(W95_AXIS_DECIMAL | W95_AXIS_SCIENTIFIC | W95_AXIS_ENGINEERING);
                axis->flags |= flags[mode];
            }

            gallery_axis_label(ctx, "Precision");
            w95_stepper_int(ctx, "##Precision", &axis->precision, 0, 17, 1);
            break;
        }
        case GALLERY_AXIS_SCALE:
            gallery_axis_mask(ctx, "Reverse", &axis->flags, W95_AXIS_INVERT, false);
            gallery_axis_slider(ctx, "Aspect", &view->aspect[i]);
            break;
    }

    w95_pop_id(ctx);
}

/*========================================================================*/

static void gallery_axis_controls(s_w95 *ctx, s_gallery_axes *controls, s_gallery_camera *camera){
    static const char *const groups[] = {"Camera", "Ranges", "Planes", "Rotation", "Visibility", "Ticks", "Limits", "Format", "Scale"};
    bool compact = gallery_camera_compact(ctx);
    s_w95_view3 *view = &camera->view;

    if(compact && !demo_row_begin(ctx, "compact axes")){
        return;
    }

    if(compact){
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 85, .maximum = 85}});
        w95_combo(ctx, "##Options", groups, GALLERY_AXIS_GROUPS, &controls->group);
    }

    if(compact ? controls->group == GALLERY_AXIS_VIEW : demo_row_begin(ctx, "camera")){
        if(!compact){
            w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 160, .maximum = 160}});
        }

        gallery_preset(ctx, camera);
        gallery_camera_modes(ctx, camera, compact);
        gallery_camera_buttons(ctx, camera);

        if(!compact){
            gallery_axis_slider(ctx, "Rotation", &view->rotate_sensitivity);
            w95_end_container(ctx);
        }
    }

    if(compact && controls->group == GALLERY_AXIS_ROTATION){
        gallery_axis_slider(ctx, "Rotation", &view->rotate_sensitivity);
    }

    bool dataset_row = !compact && demo_row_begin(ctx, "dataset");

    if(dataset_row || (compact && controls->group == GALLERY_AXIS_SAMPLE)){
        if(!compact){
            gallery_axis_label(ctx, "Data ranges");
        }

        gallery_axis_data(ctx, controls, camera);
    }

    if(dataset_row || (compact && controls->group == GALLERY_AXIS_PLANES)){
        gallery_axis_mask(ctx, "XY", &view->planes, 4u, false);
        gallery_axis_mask(ctx, "XZ", &view->planes, 2u, false);
        gallery_axis_mask(ctx, "YZ", &view->planes, 1u, false);
        w95_checkbox(ctx, "Box", &view->box);
        bool minor = view->minor_grid != 0;

        if(w95_checkbox(ctx, "Minor grid", &minor)){
            view->minor_grid = minor ? 7u : 0u;
        }

        if(!compact){
            w95_end_container(ctx);
        }
    }

    if(compact ? controls->group >= GALLERY_AXIS_VISIBILITY : demo_row_begin(ctx, "options")){
        int group = controls->group;

        if(!compact){
            w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 134, .maximum = 134}});
            group = group < GALLERY_AXIS_VISIBILITY ? 0 : group - GALLERY_AXIS_VISIBILITY;

            if(w95_combo(ctx, "##Options", groups + GALLERY_AXIS_VISIBILITY, GALLERY_AXIS_GROUPS - GALLERY_AXIS_VISIBILITY, &group)){
                controls->group = group + GALLERY_AXIS_VISIBILITY;
            }

            group += GALLERY_AXIS_VISIBILITY;
        }

        gallery_axis_editor(ctx, controls, camera, group, compact);

        if(!compact){
            w95_end_container(ctx);
        }
    }

    if(compact){
        w95_end_container(ctx);
    }
}

/*========================================================================*/

static void gallery_axes(s_w95 *ctx, s_demo_gallery *g){
    enum{
        SIDE = 33,
        COUNT = SIDE * SIDE
    };

    s_gallery_camera *state = gallery_camera(ctx, GALLERY_AXES);
    s_gallery_axes *controls = w95_state(ctx, w95_id(ctx, "axes"), sizeof(*controls));

    if(!state || !controls){
        return;
    }

    if(!controls->initialized){
        gallery_axis_sample(controls, state);
    }

    gallery_axis_controls(ctx, controls, state);

    for(int i = 0; i < 3; ++i){
        static const int divisions[] = {0, 2, 4, 5, 10};
        const s_w95_axis *axis = &state->view.axes[i];
        int intervals = divisions[controls->spacing[i]];
        double span = axis->scale == W95_SCALE_LOG ? log10(axis->range.max) - log10(axis->range.min) : axis->range.max - axis->range.min;
        state->view.tick_step[i] = intervals ? span / intervals : 0.0;
    }

    state->scenes[0].clip_box = true;
    const s_w95_range *ranges = gallery_axis_ranges[controls->sample];
    s_w95_point3 points[COUNT];

    for(int row = 0; row < SIDE; ++row){
        for(int col = 0; col < SIDE; ++col){
            double x = (double)col / (SIDE - 1);
            double y = (double)row / (SIDE - 1);
            double z = 0.5 + 0.5 * sin(6.283185307179586 * x) * cos(6.283185307179586 * y);

            if(controls->sample == 5){
                points[row * SIDE + col] = (s_w95_point3){pow(1000, x), pow(100, y), pow(10, z)};
            }else{
                points[row * SIDE + col] = (s_w95_point3){
                    ranges[0].min + x * (ranges[0].max - ranges[0].min),
                    ranges[1].min + y * (ranges[1].max - ranges[1].min),
                    ranges[2].min + z * (ranges[2].max - ranges[2].min)
                };
            }
        }
    }

    s_w95_color_scale scale = {.range = ranges[2], .map = w95_colormap(W95_MAP_TURBO), .logarithmic = controls->sample == 5};
    s_w95_object3 object = {
        .series = {.label = "Height", .scale = &scale},
        .data = {.kind = W95_3D_SURFACE, .points = points, .count = COUNT, .cols = SIDE, .rows = SIDE}
    };
    gallery_draw_scene(ctx, g, state, GALLERY_AXES, "Axes and interaction", &object, 1);
}

#endif
