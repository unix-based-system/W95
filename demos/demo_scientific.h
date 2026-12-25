#ifndef W95_NO_RESAMPLE
enum{
    SCIENCE_WIDTH = 384,
    SCIENCE_HEIGHT = 240,
    SCIENCE_COUNT = SCIENCE_WIDTH * SCIENCE_HEIGHT,
    SCIENCE_BINS = 32
};

typedef struct{
    bool ready;
    bool grid;
    bool rulers;
    int detail;
    bool dirty;
    int format;
    int comparison;
    int palette;
    int filter;
    int shape;
    size_t selected;
    s_w95_roi rois[2];
    s_w95_image_viewer viewer;
    uint8_t bytes[2][SCIENCE_COUNT];
    uint16_t words[2][SCIENCE_COUNT];
    float field[2][SCIENCE_COUNT];
    s_w95_roi_stats stats;
    double bins[SCIENCE_BINS];
    double centers[SCIENCE_BINS];
} s_demo_scientific;

static s_demo_scientific GLOB_SCIENTIFIC;

/*========================================================================*/

//<----- a chirped grating and a reference exposure with the same pixel calibration.
static void demo_scientific_init(s_demo_scientific *s){
    static const s_w95_image_annotation annotations[] = {
        {.kind = W95_IMAGE_ARROW, .anchor = W95_ANCHOR_PHYSICAL, .a = {2.35, .39}, .b = {2.88, .85}, .text = "Perturbation"},
        {.kind = W95_IMAGE_DISTANCE, .a = {38, 207}, .b = {138, 207}}
    };

    for(int y = 0; y < SCIENCE_HEIGHT; ++y){
        for(int x = 0; x < SCIENCE_WIDTH; ++x){
            int i = y * SCIENCE_WIDTH + x;
            double radius = hypot(x - 106, y - 116);
            double peak = exp(-.0014 * ((x - 288) * (x - 288) + (y - 85) * (y - 85)));
            double phase = .00098 * x * x + 3 * sin(.057 * y + .02 * x);
            double rings = exp(-.000085 * radius * radius) * cos(.006 * radius * radius);

            for(int j = 0; j < 2; ++j){
                double shift = j ? 0 : peak;
                double signal = .44 + .21 * cos(phase + 2.5 * shift) + .21 * rings + .29 * shift;
                s->field[j][i] = (float)signal;
                s->bytes[j][i] = (uint8_t)round(255 * signal);
                s->words[j][i] = (uint16_t)round(65535 * signal);
            }
        }
    }

    s->format = 1;
    s->ready = s->dirty = true;
    s->rois[0] = (s_w95_roi){.a = {250, 55}, .b = {326, 115}, .name = "A"};
    s->rois[1] = (s_w95_roi){.kind = W95_ROI_ELLIPSE, .a = {65, 74}, .b = {147, 156}, .name = "B", .color = 0x7affddffu};
    s->viewer = (s_w95_image_viewer){
        .rois = s->rois, .roi_count = 2, .annotations = annotations, .annotation_count = 2,
        .crosshair = {192.5, 85.5}, .marked = true, .split = .5, .alpha = .5, .scale.invalid = 0xff20bdffu
    };
}

/*========================================================================*/

static void demo_scientific_controls(s_w95 *ctx, s_demo_scientific *s, bool wide){
    static const char *const formats[] = {"8-bit", "16-bit", "Float"};
    static const char *const filters[] = {"Auto", "Nearest", "Bilinear", "Bicubic", "Lanczos 2", "Lanczos 3", "Lanczos 4", "Area", "Gaussian"};
    static const char *const maps[] = {"Viridis", "Gray", "Inferno", "Diverging"};
    static const int colors[] = {W95_MAP_VIRIDIS, W95_MAP_GRAYSCALE, W95_MAP_INFERNO, W95_MAP_BWR};
    static const char *const details[] = {"Image", "Profile", "Bins"};
    static const char *const modes[] = {"Original", "A and B", "Split", "Overlay", "A - B", "|A - B|", "A / B"};
    static const char *const shapes[] = {"Rectangle", "Ellipse", "Circle", "Line"};
    s_w95_image_viewer *v = &s->viewer;

    if(demo_row_begin(ctx, "Source settings")){
        if(w95_combo(ctx, "##Source", formats, 3, &s->format)){
            v->manual_range = false;
            s->dirty = true;
        }

        w95_combo(ctx, "##Sampling", filters, 9, &s->filter);
        w95_combo(ctx, "##Colors", maps, 4, &s->palette);

        if(w95_combo(ctx, "##Comparison", modes, 7, &s->comparison)){
            v->manual_range = false;
            s->palette = s->comparison == W95_IMAGE_DIFFERENCE ? 3 : 0;
        }

        if(wide){
            w95_checkbox(ctx, "Rulers", &s->rulers);
            w95_checkbox(ctx, "Pixel grid", &s->grid);
        }

        w95_end_container(ctx);
    }

    if(demo_row_begin(ctx, "Tools")){
        if(w95_button(ctx, "Fit")){
            v->navigation = (s_w95_image_navigation){0};
            v->manual_range = false;
        }

        if(w95_button(ctx, "100%")){
            v->navigation.fit = W95_FIT_ACTUAL;
            v->navigation.zoom = 0;
        }

        if(w95_button(ctx, "Rotate")){
            ++v->navigation.turns;
        }

        w95_combo(ctx, "##Shape", shapes, 4, &s->shape);

        if(w95_button(ctx, v->draw_roi ? "Cancel" : "Draw ROI")){
            v->draw_roi = !v->draw_roi;

            if(v->draw_roi){
                v->draw_kind = (e_w95_roi_kind)s->shape;
            }
        }

        if(wide){
            w95_label(ctx, "Shift-drag to pan. Ctrl-drag to zoom.");
        }else{
            w95_combo(ctx, "##Panel", details, 3, &s->detail);
        }

        w95_end_container(ctx);
    }

    v->flags = W95_IMAGE_EDIT_ROIS | W95_IMAGE_CROSSHAIR | W95_IMAGE_SCALE | W95_IMAGE_HIGHLIGHT | W95_IMAGE_INSPECT |
               (s->grid ? W95_IMAGE_GRID | W95_IMAGE_VALUES : 0u) | (s->rulers ? W95_IMAGE_RULERS : 0u);
    v->comparison = (e_w95_image_comparison)s->comparison;
    v->filter = (e_w95_filter)s->filter;
    v->scale.map = w95_colormap(colors[s->palette]);
}

/*========================================================================*/

static void demo_scientific_plot(s_w95 *ctx, s_demo_scientific *s, const s_w95_scientific_image *image, bool histogram){
    if(!w95_plot_begin(ctx, histogram ? "ROI histogram" : "Native row profile (mm)", W95_PLOT_CROSSHAIR | W95_PLOT_NO_LEGEND)){
        return;
    }

    s_w95_series series = {.label = "Intensity", .thickness = 1.5f};
    double x[SCIENCE_WIDTH];
    double y[SCIENCE_WIDTH];

    if(histogram){
        double width = .92 * (s->centers[1] - s->centers[0]);
        w95_plot_series(ctx, W95_BARS, series, w95_xy(s->centers, s->bins, SCIENCE_BINS), (s_w95_plot_options){.width = width});
    }else{
        double row = s->viewer.crosshair.y;
        s_w95_point a = {.5, row};
        s_w95_point b = {SCIENCE_WIDTH - .5, row};

        if(w95_image_profile(image, a, b, 1, true, SCIENCE_WIDTH, x, y)){
            w95_plot_series(ctx, W95_LINE, series, w95_xy(x, y, SCIENCE_WIDTH), (s_w95_plot_options){.flags = W95_DATA_SORTED});
        }
    }

    w95_plot_end(ctx);
}

/*========================================================================*/

static void demo_scientific(s_w95 *ctx){
    s_demo_scientific *s = &GLOB_SCIENTIFIC;

    if(!s->ready){
        demo_scientific_init(s);
    }

    bool wide = w95_client_rect(ctx).w >= 650 && w95_client_rect(ctx).h >= 320;
    s_w95_image_viewer *v = &s->viewer;
    demo_scientific_controls(ctx, s, wide);
    s_w95_scientific_image images[2] = {0};

    for(int i = 0; i < 2; ++i){
        s_w95_source source = {.width = SCIENCE_WIDTH, .height = SCIENCE_HEIGHT, .revision = 1};

        if(s->format == 0){
            source.data = s->bytes[i];
            source.format = W95_SAMPLE_U8;
        }else if(s->format == 1){
            source.data = s->words[i];
            source.format = W95_SAMPLE_U16;
        }else{
            source.data = s->field[i];
            source.format = W95_SAMPLE_F32;
        }

        images[i] = (s_w95_scientific_image){.source = source, .units = "mm", .spacing = {.01, .01}};
    }

    s_w95_layout_hint expand = {.x.policy = W95_SIZE_EXPANDING, .y.policy = W95_SIZE_EXPANDING};
    w95_layout_next_hint(ctx, expand);

    if(!w95_panel_begin(ctx, "Native inspection", 0)){
        return;
    }

    if(wide){
        w95_layout_grid(ctx, 2);
        s_w95_layout_tree *grid = w95_layout_tree_current(ctx);
        w95_layout_track(grid, false, 0, (s_w95_dimension){0}, 3);
        w95_layout_track(grid, false, 1, (s_w95_dimension){0}, 1);
        w95_layout_track(grid, true, 0, (s_w95_dimension){0}, 1);
        w95_layout_track(grid, true, 1, (s_w95_dimension){0}, 1);
    }

    bool shown = false;

    if(wide || !s->detail){
        if(wide){
            w95_layout_next_cell(ctx, (s_w95_cell){.row_span = 2});
        }

        w95_layout_next_hint(ctx, expand);
        v->reference = &images[1];
        v->annotation_count = wide && v->comparison != W95_IMAGE_PAIR ? 2 : 0;
        shown = w95_image_viewer(ctx, "Calibrated exposure", v, images);
        v->reference = NULL;
        s->dirty |= v->roi_changed || v->active != s->selected;
    }

    s->selected = v->active;

    if(s->dirty && !v->dragging){
        double max = s->format == 0 ? 255 : s->format == 1 ? 65535 : 1;
        s_w95_roi_outputs out = {.bins = s->bins, .bin_count = SCIENCE_BINS, .range = {0, max}};
        s->dirty = !w95_roi_statistics(images, &s->rois[v->active], &out, &s->stats);

        for(int i = 0; i < SCIENCE_BINS; ++i){
            s->centers[i] = (i + .5) * max / SCIENCE_BINS;
        }
    }

    for(int i = 0; i < 2; ++i){
        if(wide){
            w95_layout_next_cell(ctx, (s_w95_cell){.row = i, .column = 1});
        }else if(s->detail != i + 1){
            continue;
        }

        w95_layout_next_hint(ctx, expand);
        demo_scientific_plot(ctx, s, images, i != 0);
    }

    w95_end_container(ctx);

    if(shown && w95_colorbar(ctx, "Intensity", &v->scale, NULL)){
        v->manual_range = true;
    }

    char status[240];

    if(v->draw_roi){
        snprintf(status, sizeof(status), "Drag on the image to replace ROI %s.", s->rois[v->active].name);
    }else if(s->dirty){
        snprintf(status, sizeof(status), "Release to measure the selected ROI.");
    }else if(!wide){
        snprintf(status, sizeof(status), "ROI %s   %zu px   Mean %.5g   SD %.4g", s->rois[v->active].name, s->stats.valid, s->stats.mean, s->stats.deviation);
    }else{
        snprintf(status, sizeof(status), "Original ROI %s    %zu pixels    Mean %.6g    SD %.5g    Area %.5g mm²    Zoom %.1f%%",
                 s->rois[v->active].name, s->stats.valid, s->stats.mean, s->stats.deviation, s->stats.area, 100 * v->transform.scale);
    }

    w95_status(ctx, status);
}

/*========================================================================*/

static void demo_scientific_cleanup(void){
    w95_image_viewer_free(&GLOB_SCIENTIFIC.viewer);
}
#endif
