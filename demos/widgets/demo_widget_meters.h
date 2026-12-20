typedef struct{
    float minimum;
    float maximum;
    float warning;
    float critical;
    float level;
    float peak;
    bool vertical;
    bool show_peak;
    bool disabled;
} s_demo_widget_meters;

/*========================================================================*/

static void demo_widget_meters_init(s_demo_widget_meters *state){
    *state = (s_demo_widget_meters){.minimum = -60.0f, .maximum = 0.0f, .warning = -18.0f, .critical = -6.0f, .level = -4.0f, .peak = -2.0f, .show_peak = true};
}

/*========================================================================*/

static void demo_widget_meters(s_w95 *ctx, s_demo_widget_meters *state){
    if(demo_field_begin(ctx, "Minimum (dB)")){
        w95_input_float(ctx, "##meter-min", &state->minimum);
        w95_end_container(ctx);
    }

    if(demo_field_begin(ctx, "Maximum (dB)")){
        w95_input_float(ctx, "##meter-max", &state->maximum);
        w95_end_container(ctx);
    }

    if(state->minimum >= state->maximum){
        w95_status(ctx, "Choose a maximum greater than the minimum.");
        return;
    }

    if(demo_row_begin(ctx, "meter options")){
        w95_checkbox(ctx, "Vertical", &state->vertical);

        w95_checkbox(ctx, "Peak marker", &state->show_peak);

        w95_checkbox(ctx, "Disabled", &state->disabled);
        w95_end_container(ctx);
    }

    w95_separator(ctx);
    w95_label(ctx, "Warning and critical thresholds");
    w95_set_disabled(ctx, state->disabled);
    w95_range_slider(ctx, "##thresholds", &state->warning, &state->critical, state->minimum, state->maximum);
    w95_set_disabled(ctx, false);
    char values[112];
    snprintf(values, sizeof(values), "Warning %.2f dB    Critical %.2f dB", (double)state->warning, (double)state->critical);
    w95_label(ctx, values);

    if(demo_field_begin(ctx, "Level (dB)")){
        w95_stepper_float(ctx, "##signal-level", &state->level, state->minimum, state->maximum, 1.0f);
        w95_end_container(ctx);
    }

    if(state->show_peak){
        if(demo_field_begin(ctx, "Peak (dB)")){
            w95_stepper_float(ctx, "##signal-peak", &state->peak, state->minimum, state->maximum, 1.0f);
            w95_end_container(ctx);
        }
    }

    double range = (double)state->maximum - state->minimum;
    float level = (float)(((double)state->level - state->minimum) / range);
    float warning = (float)(((double)state->warning - state->minimum) / range);
    float critical = (float)(((double)state->critical - state->minimum) / range);
    float peak = (float)(((double)state->peak - state->minimum) / range);
    w95_set_disabled(ctx, state->disabled);
    w95_level_meter(ctx, level, warning, critical, state->show_peak ? &peak : NULL, state->vertical);
    w95_set_disabled(ctx, false);
}
