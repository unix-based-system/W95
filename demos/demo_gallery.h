//<----- native plotting examples for the desktop demo. include after w95.h and GLFW.
enum{
    GALLERY_STANDARD,
    GALLERY_STATS,
    GALLERY_SPECIAL,
    GALLERY_FINANCE,
    GALLERY_QUALITY,
    GALLERY_LIVE,
    GALLERY_INTERACT,
    GALLERY_GRID,
    GALLERY_PERF,
    GALLERY_STYLE,
    GALLERY_CHARTS,
    GALLERY_MAPS,
    GALLERY_FIELDS,
    GALLERY_SPATIAL,
    GALLERY_ANALYSIS,
    GALLERY_PAGES
};

enum{
    GALLERY_SAMPLES = 192,
    GALLERY_HISTORY = 600,
    GALLERY_DAYS = 32
};

static const size_t gallery_benchmark_sizes[] = {1000, 10000, 100000, 1000000};

enum{
    GALLERY_ZOOM = sizeof(gallery_benchmark_sizes) / sizeof(gallery_benchmark_sizes[0])
};

typedef struct{
    double day;
    double open;
    double high;
    double low;
    double close;
    double volume;
} s_gallery_quote;

enum{
    GALLERY_TRIANGULATED = 10,
    GALLERY_SURVEY,
    GALLERY_IMAGE_PLANES,
    GALLERY_SOLIDS,
    GALLERY_LINKED,
    GALLERY_CLOUD,
    GALLERY_ELEVATION,
    GALLERY_AXES
};

#ifndef W95_NO_SCENE3
typedef struct{
    bool initialized;
    bool wire;
    bool edges;
    bool transparent;
    bool section;
    bool lighting;
    int group;
    int mesh_mode;
    int orientation;
    int palette;
    float cut;
    s_w95_view3 view;
    s_w95_scene3 scenes[2];
    s_w95_hit3 previous;
    s_w95_hit3 current;
} s_gallery_camera;

#endif

typedef struct{
#ifndef W95_NO_SCENE3
    s_w95_id scene_ids[2];
    int zoom;
    bool rotate;
    bool cache;
    bool edges;
    s_w95_point3 *cloud;
#endif
#ifndef W95_NO_IMAGES
    int export_plot;
    s_w95_rect bounds;
    char status[128];
#endif
    bool open;
    bool diagnostics;
    bool ready;
    bool pause;
    bool full;
    bool zoom_slice;
    bool invert;
    bool lock;
    bool hide_grid;
    bool alternate_bindings;
    bool stack[2];
    bool horizontal_bars;
    bool horizontal_hist;
    bool outliers;
    bool value_labels;
    bool tinted_sheet;
    bool legend_across;
    bool legend_outside;
    bool marker_border;
    int bin_rule;
    int page;
    int example[GALLERY_PAGES];
    int map;
    int pattern;
    int marker;
    int legend;
    float weight;
    float opacity;
    float marker_size;
    float control_band;
    float spec_band;
    float market_rows[2];
    float rows[2];
    float cols[2];
    double x[GALLERY_SAMPLES];
    double wave[GALLERY_SAMPLES];
    double smooth[GALLERY_SAMPLES];
    double low[GALLERY_SAMPLES];
    double high[GALLERY_SAMPLES];
    double cloud_x[GALLERY_SAMPLES];
    double cloud_y[GALLERY_SAMPLES];
    double bit[GALLERY_SAMPLES];
    double temp[GALLERY_SAMPLES];
    int16_t raster[12 * 20];
    s_gallery_quote quote[GALLERY_DAYS];
    double t[GALLERY_HISTORY];
    double stream[GALLERY_HISTORY];
    double next_time;
    double time_origin;
    size_t samples;
    size_t head;
    size_t large_count;
    float *large;
    s_w95_point probe;
    s_w95_point corner_a;
    s_w95_point corner_b;
    s_w95_point cursor_x;
    s_w95_point cursor_y;
    s_w95_layout_tree *signals;
    uint64_t signal_labels[3];
    uint64_t signal_plots[3];
    int emitted;
    double plot_ms;
    s_w95_plot_metrics metrics;
    s_w95_scroll style_scroll;
} s_demo_gallery;

static const char *const gallery_titles[GALLERY_PAGES] = {
    "Standard", "Statistical", "Specialized", "Financial", "Engineering",
    "Real-time", "Interactive", "Subplots", "Performance", "Plot style", "Layouts", "Projections", "Fields", "3D", "Analysis"
};

typedef struct{
    int count;
    const char *names[GALLERY_AXES + 1];
} s_gallery_examples;

static const s_gallery_examples gallery_examples[GALLERY_PAGES] = {
    {7, {"Mixed traces", "Grouped columns", "Horizontal bars", "Stems and error bars", "Horizontal uncertainty", "Computed envelope", "Single-series bars"}},
    {7, {"Histogram", "Cumulative distribution", "Probability density", "Joint histogram", "Heatmap", "Pie and donut", "Box and whisker"}},
    {6, {"Logic analyzer", "Texture and text", "Polar response", "Radar comparison", "Sparklines", "Polygons and bubbles"}},
    {1, {"Price and traded volume"}},
    {2, {"Control limits", "Pareto analysis"}},
    {1, {"Scrolling acquisition"}},
    {6, {"Editable measurement", "Logarithmic", "Symmetric logarithmic", "Custom transform", "Secondary axes", "Custom ticks"}},
    {1, {"Linked channels"}},
#ifdef W95_NO_SCENE3
    {GALLERY_ZOOM, {"1,000 samples", "10,000 samples", "100,000 samples", "1,000,000 samples"}},
#else
    {GALLERY_ZOOM + 1, {"1,000 samples", "10,000 samples", "100,000 samples", "1,000,000 samples", "3D zoom stress test"}},
#endif
    {1, {"Trace appearance"}},
    {9, {"Stacked areas", "Streamgraph", "Event raster", "Broken horizontal bars", "Confidence ellipse", "Polar bars", "Nested donut", "Packed bubbles", "Sankey flows"}},
    {8, {"Equirectangular", "Aitoff", "Hammer", "Mollweide", "Lambert azimuthal", "Mercator", "Skew-T / log-P", "Curvilinear grid"}},
    {12, {"Contour lines", "Filled contour bands", "Triangular contours", "Triangular contour bands", "Variable-width quadmesh", "Curvilinear quadmesh", "Triangular mesh outlines", "Triangular mesh colors", "Quiver", "Wind barbs", "Streamlines", "Scalar color scales"}},
#ifdef W95_NO_SCENE3
    {11, {"XYZ trajectory", "Point cloud", "3D columns", "3D stems", "Vector field", "Wireframe mesh", "Surface mesh", "Contour lines", "Filled contour bands", "Voxels", "Triangulated terrain"}},
#else
    {GALLERY_AXES + 1, {"XYZ trajectory", "Point cloud", "3D columns", "3D stems", "Vector field", "Wireframe mesh", "Surface mesh", "Contour lines", "Filled contour bands", "Voxels", "Triangulated terrain",
          "Surface survey", "Image and section planes", "Solid geometry", "Linked cameras", "100,000 samples", "Elevation study", "Axes and interaction"}},
#endif
    {13, {"Violin density", "Hexagonal binning", "Empirical distribution", "Weighted histogram", "Spectrogram", "Magnitude spectrum", "Angle spectrum", "Unwrapped phase spectrum", "Power spectral density", "Cross spectral density", "Magnitude-squared coherence", "Autocorrelation", "Cross-correlation"}}
};

/*========================================================================*/

static double gallery_noise(uint32_t *state){
    *state = *state * UINT32_C(1664525) + UINT32_C(1013904223);

    return (double)(*state >> 8) / 16777216.0;
}

/*========================================================================*/

static void gallery_init(s_demo_gallery *g){
    uint32_t seed = 8309u;
    double previous = 109.5;

    for(int i = 0; i < GALLERY_SAMPLES; ++i){
        double t = i / 24.0;
        double a = fmax(1e-8, gallery_noise(&seed)), b = gallery_noise(&seed);
        double radius = sqrt(-2.0 * log(a));
        g->x[i] = t;
        g->smooth[i] = 20.0 + 3.6 * sin(t) + 1.2 * cos(2.5 * t);
        g->wave[i] = g->smooth[i] + 0.9 * (gallery_noise(&seed) - 0.5);
        g->low[i] = g->smooth[i] - 1.1;
        g->high[i] = g->smooth[i] + 1.1;
        g->cloud_x[i] = radius * cos(6.283185307179586 * b);
        g->cloud_y[i] = 0.4 * g->cloud_x[i] + radius * sin(6.283185307179586 * b);
        g->bit[i] = ((i / 12) ^ (i / 37)) & 1;
        g->temp[i] = 23.0 + 0.9 * g->cloud_y[i] + 0.12 * sin(t);
    }

    for(int r = 0; r < 12; ++r){
        for(int c = 0; c < 20; ++c){
            double dx = (c - 9.0) / 6.0, dy = (r - 5.0) / 4.0;
            g->raster[20 * r + c] = (int16_t)(22.0 + 70.0 * exp(-dx * dx - dy * dy) + 4.0 * cos(c * 0.7));
        }
    }

    for(int i = 0; i < GALLERY_DAYS; ++i){
        s_gallery_quote *q = &g->quote[i];
        q->day = 1735689600.0 + i * 86400.0;
        q->open = previous;
        q->close = previous + 1.1 * cos(i * 0.43) + 2.3 * (gallery_noise(&seed) - 0.41);
        q->high = fmax(q->open, q->close) + 0.2 + 1.4 * gallery_noise(&seed);
        q->low = fmin(q->open, q->close) - 0.2 - 1.4 * gallery_noise(&seed);
        q->volume = floor(300 + 2800 * gallery_noise(&seed));
        previous = q->close;
    }

    g->market_rows[0] = 2.0f;
    g->market_rows[1] = 1.0f;
    g->rows[0] = g->rows[1] = g->cols[0] = g->cols[1] = 1.0f;
    g->weight = 2.0f;
    g->stack[1] = true;
    g->control_band = 2.5f;
    g->spec_band = 3.5f;
    g->opacity = 0.25f;
    g->marker_size = 3.0f;
    g->probe = (s_w95_point){3.0, 21.0};
    g->corner_a = (s_w95_point){4.1, 15.6};
    g->corner_b = (s_w95_point){6.2, 18.5};
    g->cursor_x.x = 2.1;
    g->cursor_y.y = 23.6;
    g->time_origin = glfwGetTime();
    g->ready = true;
}

#ifndef __EMSCRIPTEN__

/*========================================================================*/

static bool gallery_animating(const s_demo_gallery *g){
    return g->open && ((g->page == GALLERY_LIVE && !g->pause) || g->page == GALLERY_PERF);
}
#endif

/*========================================================================*/

static bool gallery_smoke_frame(s_demo_gallery *g, GLFWwindow *window, int frame, int *scale){
    int cases = 0;
    int visit = frame / 2;

    for(int p = 0; p < GALLERY_PAGES; ++p){
        cases += gallery_examples[p].count;
    }

    if(visit >= 2 * cases){
        return false;
    }

    if(frame == 0 || frame == cases * 2){
        glfwSetWindowSize(window, frame ? 1152 : 960, frame ? 832 : 652);
        glfwPollEvents();
    }

    bool second = visit >= cases;
    *scale = second ? 2 : 1;
    g->stack[0] = second;
    g->stack[1] = !second;
    g->zoom_slice = second;
    g->horizontal_bars = g->horizontal_hist = g->outliers = g->value_labels = g->tinted_sheet = second;
    g->bin_rule = second ? 2 : 0;
    g->map = second ? 3 : W95_MAP_SEQUENTIAL;
    g->marker = second ? W95_MARKER_SQUARE : W95_MARKER_NONE;
    g->pattern = second ? W95_PATTERN_DASH : W95_PATTERN_SOLID;
    g->legend_across = g->legend_outside = g->marker_border = second;
    g->legend = second ? W95_LEGEND_BOTTOM_LEFT : W95_LEGEND_TOP_RIGHT;
    int rem = visit % cases;

    for(int p = 0; p < GALLERY_PAGES; ++p){
        if(rem < gallery_examples[p].count){
            g->page = p;
            g->example[p] = rem;
            g->full = p == GALLERY_PERF && second && rem < 2;
            break;
        }

        rem -= gallery_examples[p].count;
    }

    return true;
}

/*========================================================================*/

static bool gallery_smoke_rendered(const s_demo_gallery *g){
    int expected = 1;

    if(g->page == GALLERY_PERF && g->example[g->page] < GALLERY_ZOOM){
        size_t count = gallery_benchmark_sizes[g->example[g->page]];
        size_t visible = g->zoom_slice ? count / 100 : count;

        if(g->metrics.visible != visible || g->metrics.processed < visible || g->metrics.processed > visible + 4){
            return false;
        }
    }else if(g->page == GALLERY_FINANCE || (g->page == GALLERY_SPATIAL && g->example[g->page] == GALLERY_LINKED)){
        expected = 2;
    }else if(g->page == GALLERY_GRID){
        expected = 4;
    }else if(g->page == GALLERY_SPECIAL && g->example[g->page] == 4){
        expected = 3;
    }

    return (g->page < GALLERY_CHARTS || g->metrics.visible > 0) && g->emitted == expected && g->metrics.vertices > 0 && g->metrics.indices > 0 && g->metrics.commands > 0;
}

/*========================================================================*/

//<----- gallery helpers keep the plot examples close to their public calls.
static s_w95_series gallery_series(const char *label){
    return (s_w95_series){.label = label};
}

/*========================================================================*/

static void gallery_count(s_w95 *ctx, s_demo_gallery *g){
#ifndef W95_NO_IMAGES
    g->bounds = w95_plot_bounds(ctx);
#endif
    s_w95_plot_metrics m = w95_plot_metrics(ctx);
    g->metrics.processed += m.processed;
    g->metrics.visible += m.visible;
    g->metrics.vertices += m.vertices;
    g->metrics.indices += m.indices;
    g->metrics.commands += m.commands;
    ++g->emitted;
}

/*========================================================================*/

static void gallery_end(s_w95 *ctx, s_demo_gallery *g){
    w95_plot_end(ctx);
    gallery_count(ctx, g);
}

/*========================================================================*/

static bool gallery_begin(s_w95 *ctx, const char *title, const char *x, const char *y, unsigned flags){
    if(!w95_plot_begin(ctx, title, flags | W95_PLOT_TOOLTIPS)){
        return false;
    }

    w95_plot_axis(ctx, false, 0, (s_w95_axis){.label = x});
    w95_plot_axis(ctx, true, 0, (s_w95_axis){.label = y});

    return true;
}

static const double gallery_cat_x[] = {0, 1, 2, 3, 4};
static const char *const gallery_sites[] = {"North", "South", "East", "West", "Central"};

/*========================================================================*/

static void gallery_category(s_w95 *ctx, bool vertical, const char *const *names, size_t count){
    w95_plot_axis(ctx, vertical, 0, (s_w95_axis){.scale = W95_SCALE_CATEGORY, .ticks = gallery_cat_x, .tick_labels = names, .tick_count = count});
}

/*========================================================================*/

static double gallery_deviation(const void *user, size_t i){
    const double *temperature = user;

    if(i >= 72 && i <= 89){
        return NAN;
    }

    return fabs(temperature[i] - 20.0);
}

/*========================================================================*/

static void gallery_inspection_marker(void *user, size_t index, s_w95_series *sample){
    const double *reading = user;

    if(reading[index * 12] > 23.0){
        sample->color = 0xa02b22ffu;
        sample->marker_size = 4.5f;
    }
}

/*========================================================================*/

static void gallery_standard(s_w95 *ctx, s_demo_gallery *g, int example){
    static const double coolant[] = {12, 17, 15, 13, 18}, feed[] = {9, 15, 17, 10, 16};
    static const double error[] = {1.3, 2.1, 0.8, 1.5, 2.2};
    s_w95_xy raw = w95_xy(g->x, g->wave, GALLERY_SAMPLES);

    if(example == 1 || example == 2){
        w95_checkbox(ctx, "Stack series", &g->stack[example - 1]);
    }else if(example == 6){
        w95_checkbox(ctx, "Horizontal bars", &g->horizontal_bars);
    }

    if(example == 0 && gallery_begin(ctx, "Coolant temperature", "Time (s)", "Temperature (°C)", W95_PLOT_CROSSHAIR | W95_PLOT_COORDS)){
        s_w95_xy band = w95_xy(g->x, g->high, GALLERY_SAMPLES);
        w95_plot_series(ctx, W95_SHADED, (s_w95_series){.label = "Tolerance", .fill = 0x98b9d9ffu, .opacity = 0.48f, .order = -1}, band,
                        (s_w95_plot_options){.a = w95_values(g->low, GALLERY_SAMPLES)});
        w95_plot_series(ctx, W95_LINE, gallery_series("Sensor A"), raw, (s_w95_plot_options){.flags = W95_DATA_SORTED});

        s_w95_xy samples = w95_xy(g->x, g->smooth, GALLERY_SAMPLES / 12);
        samples.x.stride = samples.y.stride = 12 * sizeof(double);
        w95_plot_series(ctx, W95_STAIRS, gallery_series("Set point"), samples, (s_w95_plot_options){.flags = W95_DATA_PRE_STEP});
        w95_plot_series(ctx, W95_SCATTER, (s_w95_series){.label = "Samples", .marker = W95_MARKER_DIAMOND, .marker_size = 3}, samples, (s_w95_plot_options){.style_at = gallery_inspection_marker, .user = g->smooth});
        gallery_end(ctx, g);
    }else if((example == 1 || example == 2) && gallery_begin(ctx, "Pump throughput", NULL, NULL, 0)){
        bool horizontal = example == 2;
        gallery_category(ctx, horizontal, gallery_sites, 5);
        w95_plot_axis(ctx, !horizontal, 0, (s_w95_axis){.label = "Flow (L/min)"});
        s_w95_series labels[] = {gallery_series("Inlet A"), gallery_series("Inlet B")};
        s_w95_xy groups[] = {w95_xy(NULL, coolant, 5), w95_xy(NULL, feed, 5)};
        w95_plot_bar_groups(ctx, labels, groups, 2, 0.76, g->stack[example - 1], horizontal);
        gallery_end(ctx, g);
    }else if((example == 3 || example == 4) && gallery_begin(ctx, "Pump measurements", NULL, NULL, 0)){
        bool horizontal = example == 4;
        unsigned flags = horizontal ? W95_DATA_HORIZONTAL : 0u;
        static const double limit[] = {16.0}, event[] = {2.5};
        gallery_category(ctx, horizontal, gallery_sites, 5);
        w95_plot_axis(ctx, !horizontal, 0, (s_w95_axis){.label = "Flow (L/min)"});
        s_w95_xy d = w95_xy(NULL, coolant, 5);
        w95_plot_series(ctx, W95_STEMS, (s_w95_series){.label = "Meter", .marker = W95_MARKER_CIRCLE}, d, (s_w95_plot_options){.flags = flags});
        w95_plot_series(ctx, W95_ERRORS, gallery_series("Uncertainty"), d, (s_w95_plot_options){.a = w95_values(error, 5), .b = w95_values(error, 5), .flags = flags});
        w95_plot_series(ctx, W95_REFERENCE, (s_w95_series){.label = "Nominal", .pattern = W95_PATTERN_DASH}, w95_xy(NULL, limit, 1), (s_w95_plot_options){.flags = horizontal ? 0u : W95_DATA_HORIZONTAL});
        w95_plot_series(ctx, W95_REFERENCE, gallery_series("Changeover"), w95_xy(NULL, event, 1), (s_w95_plot_options){.flags = flags});
        gallery_end(ctx, g);
    }else if(example == 5 && gallery_begin(ctx, "Thermal deviation", "Time (s)", "Deviation (°C)", W95_PLOT_CROSSHAIR)){
        s_w95_xy signal = {.x = w95_values(g->x, GALLERY_SAMPLES), .y = {.data = g->wave, .count = GALLERY_SAMPLES, .get = gallery_deviation}};
        w95_plot_series(ctx, W95_SHADED, (s_w95_series){.label = "Envelope", .opacity = 0.35f}, signal, (s_w95_plot_options){.baseline = 0});
        w95_plot_series(ctx, W95_LINE, gallery_series("Sample pairs"), signal, (s_w95_plot_options){.flags = W95_DATA_SEGMENTS});
        gallery_end(ctx, g);
    }else if(example == 6 && gallery_begin(ctx, "Inlet throughput", NULL, NULL, 0)){
        gallery_category(ctx, g->horizontal_bars, gallery_sites, 5);
        w95_plot_axis(ctx, !g->horizontal_bars, 0, (s_w95_axis){.label = "Flow (L/min)"});
        w95_plot_series(ctx, W95_BARS, gallery_series("Inlet A"), w95_xy(NULL, coolant, 5), (s_w95_plot_options){.width = 0.72, .flags = g->horizontal_bars ? W95_DATA_HORIZONTAL : 0u});
        gallery_end(ctx, g);
    }
}

/*========================================================================*/

static void gallery_value_label(double value, char *text, size_t size, void *user){
    const char *suffix = user;
    snprintf(text, size, "%.0f%s", value, suffix ? suffix : "");
}

/*========================================================================*/

static void gallery_statistical(s_w95 *ctx, s_demo_gallery *g, int example){
    s_w95_values values = w95_values(g->cloud_x, GALLERY_SAMPLES);
    static const char *const bins[] = {"Rice bins", "Sturges bins", "Square-root bins", "Scott bins"};
    static const int rules[] = {W95_BINS_RICE, W95_BINS_STURGES, W95_BINS_SQRT, W95_BINS_SCOTT};

    if(example < 3){
        if(demo_row_begin(ctx, "histogram options")){
            w95_combo(ctx, "##binning", bins, 4, &g->bin_rule);

            w95_checkbox(ctx, "Horizontal", &g->horizontal_hist);

            w95_checkbox(ctx, "Include outliers", &g->outliers);
            w95_end_container(ctx);
        }

    }else if(example == 4){
        w95_checkbox(ctx, "Label cells", &g->value_labels);
    }

    if(example < 3 && gallery_begin(ctx, "Calibration residuals", NULL, NULL, 0)){
        unsigned flags = example == 1 ? W95_HIST_CUMULATIVE : example == 2 ? W95_HIST_DENSITY : 0;
        flags |= g->horizontal_hist ? W95_HIST_HORIZONTAL : 0u;
        flags |= g->outliers ? W95_HIST_INCLUDE_OUTLIERS : 0u;
        w95_plot_axis(ctx, g->horizontal_hist, 0, (s_w95_axis){.label = "Deviation (mV)"});
        w95_plot_axis(ctx, !g->horizontal_hist, 0, (s_w95_axis){.label = example == 2 ? "Density" : "Samples"});
        w95_plot_histogram(ctx, gallery_series("Channel A"), values, rules[g->bin_rule], (s_w95_range){-3, 3}, flags);
        gallery_end(ctx, g);
    }else if(example == 3 && gallery_begin(ctx, "Sensor correlation", "Channel A (mV)", "Channel B (mV)", W95_PLOT_NO_LEGEND)){
        w95_plot_histogram2d(ctx, gallery_series("Samples"), w95_xy(g->cloud_x, g->cloud_y, GALLERY_SAMPLES), 18, 14, (s_w95_range){-3, 3}, (s_w95_range){-3, 3}, 0);
        gallery_end(ctx, g);
    }else if(example == 4 && gallery_begin(ctx, "Surface temperature", "Width (cm)", "Height (cm)", W95_PLOT_NO_LEGEND)){
        s_w95_values cells = {.data = g->raster, .count = 240, .type = W95_I16};
        static const s_w95_color paper[] = {0xfffce8ffu, 0xeecf72ffu, 0xe38860ffu};
        s_w95_colormap saved = w95_plot_style(ctx)->colormap;
        s_w95_value_labels labels = {0};

        if(g->value_labels){
            w95_plot_style(ctx)->colormap = (s_w95_colormap){paper, 3, false};
            labels.format = gallery_value_label;
        }

        w95_plot_heatmap_ex(ctx, gallery_series("Thermocouples"), cells, 12, 20, (s_w95_point){0, 0}, (s_w95_point){20, 12}, (s_w95_range){20, 96}, false, labels);
        gallery_end(ctx, g);
        w95_color_scale(ctx, "Temperature (°C)", 20, 96);
        w95_plot_style(ctx)->colormap = saved;
    }else if(example == 5 && gallery_begin(ctx, "Production by shift", NULL, NULL, W95_PLOT_EQUAL)){
        static const double production[] = {48, 35, 17}, forecast[] = {42, 34, 24};
        static const s_w95_series actual[] = {
            {.label = "Day", .color = 0x274e88ffu}, {.label = "Evening", .color = 0x007070ffu}, {.label = "Night", .color = 0x993e25ffu}
        };
        static const s_w95_series plan[] = {
            {.label = "Day##plan", .color = 0x274e88ffu, .flags = W95_SERIES_NO_LEGEND},
            {.label = "Evening##plan", .color = 0x007070ffu, .flags = W95_SERIES_NO_LEGEND},
            {.label = "Night##plan", .color = 0x993e25ffu, .flags = W95_SERIES_NO_LEGEND}
        };
        s_w95_value_labels labels = {.format = gallery_value_label, .user = "%", .color = 0xffffffffu};
        w95_plot_pie_ex(ctx, actual, w95_values(production, 3), (s_w95_point){-1.25, 0}, 1, 0, 0, W95_PIE_BORDER | W95_PIE_EXPLODE, labels);
        w95_plot_pie_ex(ctx, plan, w95_values(forecast, 3), (s_w95_point){1.25, 0}, 1, 0.53, 0, W95_PIE_BORDER, labels);
        w95_plot_annotation(ctx, "Actual", (s_w95_point){-1.25, -1.08}, w95_plot_style(ctx)->axis);
        w95_plot_annotation(ctx, "Plan", (s_w95_point){1.25, -1.08}, w95_plot_style(ctx)->axis);
        gallery_end(ctx, g);
    }else if(example == 6 && gallery_begin(ctx, "Batch distributions", NULL, "Diameter (mm)", 0)){
        static const double median[] = {25.1, 24.9, 25.6, 25.2, 24.8};
        static const double q1[] = {24.5, 24.0, 25.2, 24.8, 24.0}, q3[] = {25.9, 25.4, 26.3, 26.0, 25.5};
        static const double low[] = {24.1, 23.7, 24.9, 24.4, 23.8}, high[] = {26.2, 25.8, 26.8, 26.2, 26.1};
        gallery_category(ctx, false, gallery_sites, 5);
        w95_plot_series(ctx, W95_BOXES, (s_w95_series){.label = "Bore diameter", .color = 0x234985ffu, .fill = 0xa2bbd5ffu}, w95_xy(NULL, median, 5),
                        (s_w95_plot_options){.a = w95_values(q1, 5), .b = w95_values(q3, 5), .c = w95_values(low, 5), .d = w95_values(high, 5), .width = 0.55});
        gallery_end(ctx, g);
    }
}

//<----- an application-defined item uses the plot's scales, clipping and renderer for radial guides.
typedef struct{
    int divisions;
    bool polygonal;
    const char *const *labels;
} s_gallery_guides;

/*========================================================================*/

static void gallery_radial_guides(s_w95 *ctx, const s_w95_series *series, const void *payload, bool fit){
    const s_gallery_guides *guides = payload;

    if(fit){
        w95_plot_fit_point(ctx, (s_w95_point){-12.5, -12.5});
        w95_plot_fit_point(ctx, (s_w95_point){12.5, 12.5});
        return;
    }

    int sides = guides->polygonal ? guides->divisions : 48;

    for(int ring = 1; ring <= 5; ++ring){
        double radius = 2.0 * ring;
        s_w95_point a = {radius, 0};

        for(int side = 1; side <= sides; ++side){
            double angle = 6.283185307179586 * side / sides;
            s_w95_point b = {radius * cos(angle), radius * sin(angle)};
            w95_plot_segment(ctx, a, b, series->color, 1.0f, W95_PATTERN_SOLID);
            a = b;
        }
    }

    for(int i = 0; i < guides->divisions; ++i){
        double angle = 6.283185307179586 * i / guides->divisions;
        s_w95_point b = {cos(angle), sin(angle)};
        w95_plot_segment(ctx, (s_w95_point){0, 0}, (s_w95_point){10 * b.x, 10 * b.y}, series->color, 1.0f, W95_PATTERN_SOLID);
        double px, py;

        if(w95_plot_pixels(ctx, (s_w95_point){11.1 * b.x, 11.1 * b.y}, &px, &py) && px >= INT_MIN / 2 && px <= INT_MAX / 2 && py >= INT_MIN / 2 && py <= INT_MAX / 2){
            const char *label = guides->labels[i];
            w95_text(ctx, (int)px - w95_text_width(ctx, label) / 2, (int)py - W95_FONT_LINE / 2, label, w95_style(ctx)->text);
        }
    }
}

/*========================================================================*/

static void gallery_polar_grid(s_w95 *ctx, bool radar){
    static const char *const angles[] = {"0°", "45°", "90°", "135°", "180°", "225°", "270°", "315°"};
    static const char *const quantities[] = {"Gain", "Range", "SNR", "Power", "Drift", "Speed"};
    s_gallery_guides guides = {radar ? 6 : 8, radar, radar ? quantities : angles};
    s_w95_axis axis = {.flags = W95_AXIS_NO_GRID | W95_AXIS_NO_LABELS | W95_AXIS_NO_TICKS};
    w95_plot_axis(ctx, false, 0, axis);
    w95_plot_axis(ctx, true, 0, axis);
    w95_plot_register(ctx, (s_w95_series){.label = "##radial grid", .color = w95_plot_style(ctx)->grid, .order = -5, .flags = W95_SERIES_NO_LEGEND}, gallery_radial_guides, &guides, sizeof(guides));
}

/*========================================================================*/

static void gallery_special(s_w95 *ctx, s_demo_gallery *g, int example, s_w95_image icon){
    if(example == 0 && gallery_begin(ctx, "Logic analyzer", "Time (ms)", NULL, W95_PLOT_CROSSHAIR)){
        w95_plot_axis(ctx, true, 0, (s_w95_axis){.flags = W95_AXIS_NO_TICKS | W95_AXIS_NO_GRID | W95_AXIS_NO_LABELS});
        s_w95_xy data = w95_xy(g->x, g->bit, GALLERY_SAMPLES);
        double row = fmax(8, (w95_last_rect(ctx).h - 53) * 0.22);
        w95_plot_series(ctx, W95_DIGITAL, gallery_series("Clock"), data, (s_w95_plot_options){.width = row * 0.65, .baseline = row});
        data.y.data = g->bit + 9;
        data.y.count -= 9;
        data.x.count -= 9;
        w95_plot_series(ctx, W95_DIGITAL, gallery_series("Data"), data, (s_w95_plot_options){.width = row * 0.65, .baseline = row * 2.6});
        gallery_end(ctx, g);
    }else if(example == 1 && gallery_begin(ctx, "Registration target", "x (mm)", "y (mm)", W95_PLOT_EQUAL)){
        w95_plot_image(ctx, gallery_series("Test pattern"), (s_w95_point){1, 1}, (s_w95_point){9, 9}, icon);
        w95_plot_text_ex(ctx, gallery_series("Origin label"), (s_w95_point){1, 1}, "Origin", 3, -16, false);
        w95_plot_dummy(ctx, (s_w95_series){.label = "Fixture 02", .color = 0x808080ffu});
        gallery_end(ctx, g);
    }else if(example == 2 && gallery_begin(ctx, "Antenna response", NULL, NULL, W95_PLOT_EQUAL)){
        static const double theta[] = {0,.39,.79,1.18,1.57,1.96,2.36,2.75,3.14,3.53,3.93,4.32,4.71,5.10,5.50,5.89,6.283};
        static const double gain[] = {9,8,6,3,1,1.6,3.4,5,6,5,3.4,1.6,1,3,6,8,9};
        gallery_polar_grid(ctx, false);
        w95_plot_series(ctx, W95_POLAR, gallery_series("Gain"), w95_xy(theta, gain, 17), (s_w95_plot_options){.flags = W95_DATA_LOOP});
        gallery_end(ctx, g);
    }else if(example == 3 && gallery_begin(ctx, "Receiver comparison", NULL, NULL, W95_PLOT_EQUAL)){
        static const double a[] = {7, 8, 6, 9, 4, 7}, b[] = {8, 6, 9, 5, 8, 4};
        gallery_polar_grid(ctx, true);
        w95_plot_series(ctx, W95_RADAR, (s_w95_series){.label = "Receiver A", .opacity = 0.28f}, w95_xy(NULL, a, 6), (s_w95_plot_options){.flags = W95_DATA_FILL});
        w95_plot_series(ctx, W95_RADAR, gallery_series("Receiver B"), w95_xy(NULL, b, 6), (s_w95_plot_options){0});
        gallery_end(ctx, g);
    }else if(example == 4){
        static const char *const labels[] = {"Temperature (°C)", "Control voltage (mV)", "Chamber pressure (kPa)"};
        static const s_w95_color colors[] = {0x135d8affu, 0xa44624ffu, 0x317248ffu};
        const double *samples[] = {g->wave, g->cloud_x, g->temp};

        if(!g->signals){
            g->signals = w95_layout_create(W95_LAYOUT_VBOX);
            w95_layout_spacing(g->signals, 0, w95_style(ctx)->spacing);

            for(int i = 0; i < 3; ++i){
                g->signal_labels[i] = w95_layout_add_widget(g->signals, (s_w95_cell){0}, (s_w95_layout_hint){.y = {.preferred = W95_FONT_LINE, .policy = W95_SIZE_FIXED}});
                g->signal_plots[i] = w95_layout_add_widget(g->signals, (s_w95_cell){0}, (s_w95_layout_hint){.y = {.minimum = 12, .policy = W95_SIZE_EXPANDING}});
            }
        }

        if(w95_panel_begin(ctx, "Sensor traces", 0)){
            w95_layout_bind(ctx, g->signals);

            for(int i = 0; i < 3; ++i){
                if(w95_layout_select(ctx, g->signals, g->signal_labels[i])){
                    w95_label(ctx, labels[i]);
                }

                if(w95_layout_select(ctx, g->signals, g->signal_plots[i]) && w95_sparkline(ctx, labels[i], w95_xy(NULL, samples[i], GALLERY_SAMPLES), colors[i])){
                    gallery_count(ctx, g);
                }
            }

            w95_end_container(ctx);
        }
    }else if(example == 5 && gallery_begin(ctx, "Inspection map", "Distance (m)", "Offset (m)", W95_PLOT_EQUAL)){
        static const double px[] = {0, 8, 8, 4.5, 4.5, 0}, py[] = {0, 0, 7, 7, 4, 4};
        static const double bx[] = {1.3, 2.7, 4.5, 6.0}, by[] = {1.5, 2.4, 2.2, 4.5}, radii[] = {0.32, 0.46, 0.28, 0.69};
        w95_plot_series(ctx, W95_POLYGON, (s_w95_series){.label = "Floor plan", .opacity = 0.3f}, w95_xy(px, py, 6), (s_w95_plot_options){.flags = W95_DATA_CONCAVE | W95_DATA_FILL});
        w95_plot_series(ctx, W95_BUBBLES, gallery_series("Defects"), w95_xy(bx, by, 4), (s_w95_plot_options){.a = w95_values(radii, 4)});
        gallery_end(ctx, g);
    }
}

/*========================================================================*/

static s_w95_values gallery_field(const double *first){
    return (s_w95_values){.data = first, .count = GALLERY_DAYS, .stride = sizeof(s_gallery_quote), .type = W95_F64};
}

/*========================================================================*/

static void gallery_financial(s_w95 *ctx, s_demo_gallery *g){
    if(!w95_subplots_begin(ctx, "market", 2, 1, 3, g->market_rows, NULL, W95_SUBPLOT_LINK_X | W95_SUBPLOT_CROSSHAIR | W95_SUBPLOT_RESIZE)){
        return;
    }

    s_gallery_quote *q = g->quote;
    s_w95_xy prices = {.x = gallery_field(&q->day), .y = gallery_field(&q->open)};

    if(w95_subplot_cell(ctx, 0, 0) && gallery_begin(ctx, "Daily prices", NULL, "Price (USD)", W95_PLOT_CROSSHAIR)){
        w95_plot_axis(ctx, false, 0, (s_w95_axis){.scale = W95_SCALE_TIME});
        w95_plot_series(ctx, W95_CANDLES, (s_w95_series){.label = "OHLC", .color = 0x1e7649ffu}, prices, (s_w95_plot_options){
            .a = gallery_field(&q->high), .b = gallery_field(&q->low), .c = gallery_field(&q->close), .down_color = 0xa43e2dffu, .width = 57600.0
        });
        gallery_end(ctx, g);
    }

    if(w95_subplot_cell(ctx, 1, 0) && gallery_begin(ctx, "Volume", NULL, "Shares", W95_PLOT_NO_LEGEND | W95_PLOT_CROSSHAIR)){
        prices.y = gallery_field(&q->volume);
        w95_plot_axis(ctx, false, 0, (s_w95_axis){.scale = W95_SCALE_TIME});
        w95_plot_series(ctx, W95_VOLUME, gallery_series("Trade volume"), prices, (s_w95_plot_options){.width = 57600.0});
        gallery_end(ctx, g);
    }

    w95_subplots_end(ctx);
}

/*========================================================================*/

static void gallery_quality(s_w95 *ctx, s_demo_gallery *g, int example){
    if(example == 0){
        if(demo_row_begin(ctx, "quality limits")){
            w95_label(ctx, "Control ± °C");

            w95_input_float(ctx, "Control band", &g->control_band);

            w95_label(ctx, "Spec ± °C");

            w95_input_float(ctx, "Specification band", &g->spec_band);
            w95_end_container(ctx);
        }
    }

    if(example == 0 && gallery_begin(ctx, "Bath temperature", "Sample", "Temperature (°C)", W95_PLOT_CROSSHAIR)){
        w95_plot_control(ctx, gallery_series("Bath"), w95_xy(NULL, g->temp, GALLERY_SAMPLES), 23.0, (s_w95_range){23.0 - fabs(g->control_band), 23.0 + fabs(g->control_band)}, (s_w95_range){23.0 - fabs(g->spec_band), 23.0 + fabs(g->spec_band)});
        gallery_end(ctx, g);
    }else if(example == 1 && gallery_begin(ctx, "Defects by cause", NULL, "Count", 0)){
        static const char *const names[] = {"Surface", "Bore", "Leak", "Seal", "Other"};
        static const double counts[] = {50, 26, 14, 8, 2};
        gallery_category(ctx, false, names, 5);
        w95_plot_axis(ctx, true, 1, (s_w95_axis){.label = "Fraction", .range = {0, 1}, .flags = W95_AXIS_MANUAL | W95_AXIS_OPPOSITE | W95_AXIS_NO_GRID});
        w95_plot_pareto(ctx, gallery_series("Defects"), (s_w95_series){.label = "Cumulative", .y_axis = 1}, w95_values(counts, 5));
        gallery_end(ctx, g);
    }
}

/*========================================================================*/

static void gallery_live(s_w95 *ctx, s_demo_gallery *g){
    w95_toggle(ctx, "Pause acquisition", &g->pause);
    double now = glfwGetTime() - g->time_origin;

    if(!g->samples || (!g->pause && now - g->next_time > 12.0)){
        g->next_time = now - 11.98;
        g->samples = g->head = 0;
    }

    if(!g->pause){
        while(g->next_time <= now){
            double t = g->next_time;
            g->t[g->head] = t;
            g->stream[g->head] = 1.3 * sin(2.1 * t) + 0.5 * sin(5.2 * t) + 0.18 * sin(23.0 * t);
            g->head = (g->head + 1) % GALLERY_HISTORY;

            if(g->samples < GALLERY_HISTORY){
                ++g->samples;
            }

            g->next_time += 0.02;
        }
    }

    if(gallery_begin(ctx, "Live acquisition", "Elapsed (s)", "Voltage (V)", W95_PLOT_COORDS)){
        double end = g->next_time;
        w95_plot_axis(ctx, false, 0, (s_w95_axis){.label = "Elapsed (s)", .range = {end - 12.0, end}, .flags = W95_AXIS_MANUAL | W95_AXIS_LOCK});
        w95_plot_axis(ctx, true, 0, (s_w95_axis){.label = "Voltage (V)", .range = {-2.1, 2.1}, .flags = W95_AXIS_MANUAL});
        s_w95_xy ring = w95_xy(g->t, g->stream, g->samples);
        ring.x.offset = ring.y.offset = g->samples == GALLERY_HISTORY ? g->head : 0;
        w95_plot_series(ctx, W95_LINE, gallery_series("Analog input"), ring, (s_w95_plot_options){.flags = W95_DATA_SORTED | W95_DATA_LOD});
        gallery_end(ctx, g);
    }
}

/*========================================================================*/

static double gallery_cube(double value, void *user){
    (void)user;

    return value * value * value;
}

/*========================================================================*/

static double gallery_root(double value, void *user){
    (void)user;

    return cbrt(value);
}

/*========================================================================*/

static void gallery_percent(double value, char *out, size_t capacity, void *user){
    (void)user;
    snprintf(out, capacity, "%.0f%%", value * 100.0);
}

/*========================================================================*/

static void gallery_interactive(s_w95 *ctx, s_demo_gallery *g, int example){
    static const char *const axis_modes[] = {"Phase A", "Phase B", "Phase C", "Phase D", "Phase E"};
    if(demo_row_begin(ctx, "interactive axes")){
        w95_checkbox(ctx, "Invert X", &g->invert);

        w95_checkbox(ctx, "Lock X", &g->lock);

        w95_checkbox(ctx, "Hide grid", &g->hide_grid);

        w95_checkbox(ctx, "Ctrl+drag to zoom", &g->alternate_bindings);
        w95_end_container(ctx);
    }

    unsigned xf = (g->invert ? W95_AXIS_INVERT : 0u) | (g->lock ? W95_AXIS_LOCK : 0u) | (g->hide_grid ? W95_AXIS_NO_GRID : 0u);
    s_w95_plot_bindings *bindings = w95_plot_bindings(ctx);
    s_w95_plot_bindings saved = *bindings;

    if(g->alternate_bindings){
        bindings->select_mod = W95_PLOT_CTRL;
        bindings->x_only_mod = W95_PLOT_SHIFT;
    }

    if(gallery_begin(ctx, gallery_examples[GALLERY_INTERACT].names[example], "Time (s)", "Reading", W95_PLOT_CROSSHAIR | W95_PLOT_COORDS)){
        s_w95_axis x = {.label = "Time (s)", .flags = xf, .limits = {-40, 40}, .min_span = 0.2, .max_span = 60.0};
        s_w95_xy series = w95_xy(g->x, g->wave, GALLERY_SAMPLES);
        s_w95_axis y = {.label = "Reading", .flags = g->hide_grid ? W95_AXIS_NO_GRID : 0};

        if(example == 1){
            x.scale = W95_SCALE_LOG;
            x.limits = (s_w95_range){0.01, 100.0};
            y.flags |= W95_AXIS_SCIENTIFIC;
            y.precision = 1;
        }else if(example == 2){
            y.scale = W95_SCALE_SYMLOG;
            series.y = w95_values(g->cloud_y, GALLERY_SAMPLES);
        }else if(example == 3){
            x.scale = W95_SCALE_CUSTOM;
            x.forward = gallery_cube;
            x.inverse = gallery_root;
        }else if(example == 4){
            s_w95_xy second = w95_xy(g->x, g->cloud_y, GALLERY_SAMPLES);
            w95_plot_axis(ctx, true, 1, (s_w95_axis){.label = "Noise (mV)", .flags = W95_AXIS_OPPOSITE | W95_AXIS_NO_GRID});
            w95_plot_series(ctx, W95_LINE, (s_w95_series){.label = "Channel B", .y_axis = 1}, second, (s_w95_plot_options){0});
        }else if(example == 5){
            static const double phases[] = {0, 2, 4, 6, 8};
            x.ticks = phases;
            x.tick_labels = axis_modes;
            x.tick_count = 5;
            y.label = "Deviation";
            y.format = gallery_percent;
            series.y = w95_values(g->cloud_x, GALLERY_SAMPLES);
        }

        w95_plot_axis(ctx, false, 0, x);
        w95_plot_axis(ctx, true, 0, y);
        w95_plot_series(ctx, W95_LINE, gallery_series("Sensor A"), series, (s_w95_plot_options){.flags = W95_DATA_SORTED});

        if(example == 0){
            w95_plot_drag(ctx, "Sample point", W95_DRAG_POINT, &g->probe, NULL, w95_plot_palette(ctx, 1));
            w95_plot_drag(ctx, "Trigger time", W95_DRAG_X, &g->cursor_x, NULL, w95_plot_palette(ctx, 2));
            w95_plot_drag(ctx, "Alarm threshold", W95_DRAG_Y, &g->cursor_y, NULL, w95_plot_palette(ctx, 6));
            w95_plot_drag(ctx, "Inspection interval", W95_DRAG_RECT, &g->corner_a, &g->corner_b, w95_plot_palette(ctx, 5));
            w95_plot_annotation(ctx, "Probe", g->probe, w95_plot_style(ctx)->axis);
            w95_plot_tag(ctx, true, g->cursor_y.y, "Alarm", w95_plot_palette(ctx, 6));
        }

        gallery_end(ctx, g);
        s_w95_range shown = w95_plot_range(ctx, false, 0);
        s_w95_point a, b;
        char readout[160];

        if(w95_plot_selection(ctx, &a, &b)){
            snprintf(readout, sizeof(readout), "Selected X %.3g to %.3g, Y %.3g to %.3g.   Visible X %.3g to %.3g.", a.x, b.x, a.y, b.y, shown.min, shown.max);
        }else{
            snprintf(readout, sizeof(readout), "Visible X %.3g to %.3g.   %s+drag to select. Double-click to fit.", shown.min, shown.max, g->alternate_bindings ? "Ctrl" : "Shift");
        }

        w95_label(ctx, readout);
    }

    *bindings = saved;
}

/*========================================================================*/

static void gallery_grid(s_w95 *ctx, s_demo_gallery *g){
    static const char *const names[] = {"Inlet temperature", "Return temperature", "Cooling bath", "Set point"};
    const double *channels[] = {g->wave, g->smooth, g->temp, g->low};
    unsigned flags = W95_SUBPLOT_LINK_X | W95_SUBPLOT_LINK_Y | W95_SUBPLOT_CROSSHAIR | W95_SUBPLOT_LEGEND | W95_SUBPLOT_RESIZE;

    if(w95_subplots_begin(ctx, "telemetry", 2, 2, 6, g->rows, g->cols, flags)){
        for(int i = 0; i < 4; ++i){
            if(w95_subplot_cell(ctx, i / 2, i % 2) && gallery_begin(ctx, names[i], NULL, NULL, W95_PLOT_CROSSHAIR)){
                w95_plot_series(ctx, W95_LINE, gallery_series("Reading"), w95_xy(g->x, channels[i], GALLERY_SAMPLES), (s_w95_plot_options){.flags = W95_DATA_SORTED});
                gallery_end(ctx, g);
            }
        }

        w95_subplots_end(ctx);
    }
}

/*========================================================================*/

static bool gallery_allocate_samples(s_demo_gallery *g, size_t count){
    if(g->large_count >= count){
        return true;
    }

    float *data = realloc(g->large, count * sizeof(*data));

    if(!data){
        return false;
    }

    for(size_t i = g->large_count; i < count; ++i){
        double t = (double)i / 99.0;
        data[i] = (float)(sin(0.027 * t) * cos(0.21 * t) + 0.25 * sin(0.0021 * t) + 0.18 * sin(2.1 * t));

        if(i % 1787 == 151){
            data[i] += 1.0f;
        }
    }

    g->large = data;
    g->large_count = count;

    return true;
}

/*========================================================================*/

static void gallery_performance(s_w95 *ctx, s_demo_gallery *g, size_t count){
    if(demo_row_begin(ctx, "benchmark options")){
        w95_checkbox(ctx, "Draw every segment", &g->full);

        w95_checkbox(ctx, "Zoom to last 1%", &g->zoom_slice);
        w95_end_container(ctx);
    }

    if(!g->large || g->large_count < count){
        w95_label(ctx, "The sample buffer could not be allocated.");
        return;
    }

    if(gallery_begin(ctx, "Recorder benchmark", "Sample", "Amplitude", W95_PLOT_CROSSHAIR)){
        s_w95_xy stream = {.y = {.data = g->large, .count = count, .type = W95_F32}, .x_step = 1.0};
        unsigned flags = W95_DATA_SORTED | (g->full ? 0u : W95_DATA_LOD);
        double from = g->zoom_slice ? (double)(count - count / 100) : 0.0;
        w95_plot_axis(ctx, false, 0, (s_w95_axis){.label = "Sample", .range = {from, (double)(count - 1)}, .flags = W95_AXIS_MANUAL});
        w95_plot_axis(ctx, true, 0, (s_w95_axis){.label = "Amplitude", .range = {-1.6, 2.5}, .flags = W95_AXIS_MANUAL});
        w95_plot_series(ctx, W95_LINE, gallery_series("Recorder"), stream, (s_w95_plot_options){.flags = flags});
        gallery_end(ctx, g);
    }
}

/*========================================================================*/

static void gallery_style_controls(s_w95 *ctx, s_demo_gallery *g){
    static const char *const maps[] = {"Categorical", "Sequential", "Diverging", "Custom"};
    static const char *const patterns[] = {"Solid", "Dashed", "Dotted"};
    static const char *const marks[] = {"None", "Circle", "Square", "Diamond", "Up", "Down", "Left", "Right", "Cross", "Plus", "Asterisk", "Vertical", "Horizontal", "Auto"};
    static const char *const positions[] = {"Top right", "Top left", "Bottom right", "Bottom left", "Top", "Bottom", "Left", "Right"};
    static const s_w95_color custom[] = {0x163b5bffu, 0x237e78ffu, 0xe4d99effu, 0xb65b32ffu};
    s_w95_plot_style *style = w95_plot_style(ctx);
    s_w95_plot_style saved = *style;
    //<----- keep a usable plot below the settings even in a short high-dpi workspace.
    s_w95_rect area = w95_client_rect(ctx);
    int height = 4 * (w95_control_height(ctx) + w95_style(ctx)->spacing);
    int available = area.h / 3;
    bool scroll = height > available || area.w < 480;
    int visible = scroll && available < height ? available : height;
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = visible, .policy = W95_SIZE_FIXED}});

    if(scroll ? w95_scroll_panel_begin(ctx, "plot styling", 480, height, &g->style_scroll) : w95_panel_begin(ctx, "plot styling", 0)){
        w95_layout_grid(ctx, 4);
        w95_label(ctx, "Colormap");
        w95_label(ctx, "Line pattern");
        w95_label(ctx, "Marker");
        w95_label(ctx, "Legend");

        w95_combo(ctx, "##colormap", maps, 4, &g->map);
        w95_tooltip(ctx, "Colormap");
        w95_combo(ctx, "##pattern", patterns, 3, &g->pattern);
        w95_tooltip(ctx, "Line pattern");
        w95_combo(ctx, "##markers", marks, (int)(sizeof(marks) / sizeof(marks[0])), &g->marker);
        w95_tooltip(ctx, "Marker");
        w95_combo(ctx, "##legend", positions, (int)(sizeof(positions) / sizeof(positions[0])), &g->legend);
        w95_tooltip(ctx, "Legend position");
        w95_label(ctx, "Line thickness");
        w95_label(ctx, "Marker size");
        w95_label(ctx, "Fill opacity");

        w95_layout_spacer(ctx, (s_w95_layout_hint){0});
        w95_slider(ctx, "Thickness", &g->weight, 1.0f, 6.0f);
        w95_tooltip(ctx, "Line thickness");
        w95_slider(ctx, "Marker size", &g->marker_size, 1.0f, 7.0f);
        w95_tooltip(ctx, "Marker size");
        w95_slider(ctx, "Area opacity", &g->opacity, 0.05f, 1.0f);
        w95_tooltip(ctx, "Fill opacity");
        w95_checkbox(ctx, "Smooth lines", &style->antialias);
        w95_tooltip(ctx, "Smooth lines in all plots");

        if(scroll){
            w95_scroll_panel_end(ctx);
        }else{
            w95_end_container(ctx);
        }
    }

    saved.antialias = style->antialias;

    if(demo_row_begin(ctx, "appearance")){
        w95_checkbox(ctx, "Tinted paper", &g->tinted_sheet);
        w95_checkbox(ctx, "Outlines", &g->marker_border);
        w95_checkbox(ctx, "Horizontal", &g->legend_across);
        w95_checkbox(ctx, "Outside", &g->legend_outside);
        w95_end_container(ctx);
    }

    style->colormap = g->map == 3 ? (s_w95_colormap){custom, 4, false} : w95_colormap(g->map);
    style->palette = style->colormap;
    style->legend_position = g->legend;
    style->legend_flags = (g->legend_across ? W95_LEGEND_HORIZONTAL : 0u) | (g->legend_outside ? W95_LEGEND_OUTSIDE : 0u);

    if(g->tinted_sheet){
        style->background = 0xfff9ddffu;
        style->axis = 0x594633ffu;
        style->grid = 0xe3d7b0ffu;
        style->selection = 0x785797ffu;
        style->padding = 10;
        style->tick_length = 6;
    }

    if(gallery_begin(ctx, "Thermal response", "Time (s)", "Temperature (°C)", 0)){
        s_w95_xy band = w95_xy(g->x, g->high, GALLERY_SAMPLES);
        w95_plot_series(ctx, W95_SHADED, (s_w95_series){.label = "Tolerance", .opacity = g->opacity}, band,
                        (s_w95_plot_options){.a = w95_values(g->low, GALLERY_SAMPLES)});
        s_w95_xy readings = w95_xy(g->x, g->wave, GALLERY_SAMPLES / 3);
        readings.x.stride = readings.y.stride = 3 * sizeof(double);
        s_w95_series sensor = {.label = "Sensor", .thickness = g->weight, .pattern = g->pattern, .marker = g->marker, .marker_size = g->marker_size};

        if(g->marker_border){
            sensor.marker_fill = style->background;
            sensor.marker_outline = style->axis;
        }

        w95_plot_series(ctx, W95_LINE, sensor, readings, (s_w95_plot_options){0});
        gallery_end(ctx, g);
    }

    w95_color_scale(ctx, maps[g->map], 0.0, 1.0);
    *style = saved;
}

#include "plots/demo_plot_fields.h"
#include "plots/demo_plot_scene.h"
#include "plots/demo_plot_spatial.h"
#include "plots/demo_plot_axes.h"
#include "plots/demo_plot_analysis.h"
#include "plots/demo_plot_charts.h"

/*========================================================================*/

static void demo_gallery(s_w95 *ctx, s_demo_gallery *g, s_w95_rect workspace, s_w95_image chart, double fps, double render_ms){
    s_w95_rect initial = demo_window_initial(workspace, (s_w95_rect){workspace.x + 20, workspace.y + 14, (int)fmin(860, workspace.w - 28), (int)fmin(535, workspace.h - 20)});

    g->emitted = 0;

    if(!g->open || !w95_begin_window(ctx, GALLERY_TITLE, initial, &g->open, W95_WINDOW_DEFAULT)){
        return;
    }

    if(!g->ready){
        gallery_init(g);
    }

    s_w95_tab tabs[GALLERY_PAGES];

    for(int p = 0; p < GALLERY_PAGES; ++p){
        tabs[p] = (s_w95_tab){.label = gallery_titles[p]};
    }

    if(w95_tabs_begin(ctx, "gallery pages", tabs, GALLERY_PAGES, &g->page)){
        int page = g->page;
        const s_gallery_examples *examples = &gallery_examples[page];

        if((examples->count > 1 || w95_window_client(ctx).h >= 390) && demo_row_begin(ctx, "examples")){
            if(examples->count > 1){
                w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 240, .maximum = 240}});
                w95_combo(ctx, "##example", examples->names, examples->count, &g->example[page]);
            }

#ifndef W95_NO_IMAGES
            if(w95_button(ctx, "Save PNG")){
                g->export_plot = 1;
            }

            if(w95_button(ctx, "Save JPEG")){
                g->export_plot = 2;
            }

            w95_label(ctx, g->status);
#endif
            if(page == GALLERY_PERF){
                w95_checkbox(ctx, "Diagnostics", &g->diagnostics);
            }

            w95_end_container(ctx);
        }

        int ex = g->example[page];
        g->metrics = (s_w95_plot_metrics){0};

        if(page == GALLERY_PERF && ex < GALLERY_ZOOM){
            gallery_allocate_samples(g, gallery_benchmark_sizes[ex]);
        }

        double start = glfwGetTime();

        if(w95_push_id(ctx, examples->names[ex])){
            switch(page){
                case GALLERY_STANDARD:
                    gallery_standard(ctx, g, ex);
                    break;
                case GALLERY_STATS:
                    gallery_statistical(ctx, g, ex);
                    break;
                case GALLERY_SPECIAL:
                    gallery_special(ctx, g, ex, chart);
                    break;
                case GALLERY_FINANCE:
                    gallery_financial(ctx, g);
                    break;
                case GALLERY_QUALITY:
                    gallery_quality(ctx, g, ex);
                    break;
                case GALLERY_LIVE:
                    gallery_live(ctx, g);
                    break;
                case GALLERY_INTERACT:
                    gallery_interactive(ctx, g, ex);
                    break;
                case GALLERY_GRID:
                    gallery_grid(ctx, g);
                    break;
                case GALLERY_PERF:
#ifndef W95_NO_SCENE3
                    if(ex == GALLERY_ZOOM){
                        gallery_zoom(ctx, g);
                        break;
                    }
#endif
                    gallery_performance(ctx, g, gallery_benchmark_sizes[ex]);
                    break;
                case GALLERY_CHARTS:
                    gallery_charts(ctx, g, ex);
                    break;
                case GALLERY_MAPS:
                    gallery_maps(ctx, g, ex);
                    break;
                case GALLERY_FIELDS:
                    gallery_fields(ctx, g, ex);
                    break;
                case GALLERY_SPATIAL:
#ifndef W95_NO_SCENE3
                    if(ex == GALLERY_AXES){
                        gallery_axes(ctx, g);
                        break;
                    }

                    if(ex >= GALLERY_SURVEY){
                        gallery_scene(ctx, g, ex);
                        break;
                    }
#endif
                    gallery_spatial(ctx, g, ex);
                    break;
                case GALLERY_ANALYSIS:
                    gallery_analysis(ctx, g, ex);
                    break;
                case GALLERY_STYLE:
                    gallery_style_controls(ctx, g);
                    break;
            }

            w95_pop_id(ctx);
        }

        g->plot_ms = (glfwGetTime() - start) * 1000;
        w95_tabs_end(ctx);
    }

    if(w95_window_client(ctx).h < 270){
        w95_end_window(ctx);
        return;
    }

    char line[192];
    snprintf(line, sizeof(line), "%.1f FPS    Plot CPU %.3f ms    Render CPU %.3f ms    %zu processed    %zu visible samples or primitives",
             fps, g->plot_ms, render_ms, g->metrics.processed, g->metrics.visible);
    w95_label(ctx, line);
    snprintf(line, sizeof(line), "%zu plot vertices    %zu indices    %zu commands    %zu KiB GUI memory    %zu KiB benchmark buffer",
             g->metrics.vertices, g->metrics.indices, g->metrics.commands, w95_memory_used(ctx) / 1024, g->large_count * sizeof(float) / 1024);
    w95_label(ctx, line);
    w95_end_window(ctx);
}
