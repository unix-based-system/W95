/*========================================================================*/

static void gallery_charts(s_w95 *ctx, s_demo_gallery *g, int height, int example){
    const char *name = gallery_examples[GALLERY_CHARTS].names[example];
    unsigned flags = example >= 4 && example <= 7 ? W95_PLOT_EQUAL : 0;
    const char *x_label = example <= 1 ? "Hour" : example <= 3 ? "Time (ms)" : NULL;
    const char *y_label = example <= 1 ? "Traffic (MB/s)" : NULL;

    if(!gallery_begin(ctx, name, height, x_label, y_label, flags)){
        return;
    }

    if(example >= 5){
        s_w95_axis axis = {.flags = W95_AXIS_NO_GRID | W95_AXIS_NO_TICKS | W95_AXIS_NO_LABELS};
        w95_plot_axis(ctx, false, 0, axis);
        w95_plot_axis(ctx, true, 0, axis);
    }

    if(example <= 1){
        static const double inbound[] = {4, 6, 3, 5, 7, 9, 6, 4};
        static const double outbound[] = {3, 4, 7, 8, 6, 4, 2, 1};
        static const double cached[] = {6, 3, 2, 1, 3, 5, 6, 8};
        const s_w95_series series[] = {gallery_series("Inbound"), gallery_series("Outbound"), gallery_series("Cached")};
        const s_w95_xy layers[] = {w95_xy(NULL, inbound, 8), w95_xy(NULL, outbound, 8), w95_xy(NULL, cached, 8)};
        w95_plot_stackplot(ctx, series, layers, 3, example ? W95_STACK_WIGGLE : W95_STACK_ZERO);
        gallery_end(ctx, g);
        return;
    }

    if(example == 2){
        static const double a[] = {1, 2.8, 3, 3.2, 6, 8.6, 10};
        static const double b[] = {.4, .7, 3.6, 5, 5.2, 5.5, 7.8, 11};
        w95_plot_events(ctx, gallery_series("Receiver A"), w95_values(a, 7), 1, .7, false);
        w95_plot_events(ctx, gallery_series("Receiver B"), w95_values(b, 8), 2, .7, false);
    }else if(example == 3){
        static const double starts[] = {0, 7, 14}, lengths[] = {3, 4, 2};
        static const double other[] = {3, 12, 17}, bursts[] = {4, 2, 3};
        w95_plot_broken_bars(ctx, gallery_series("Processor"), w95_xy(starts, lengths, 3), 1, .7, false);
        w95_plot_broken_bars(ctx, gallery_series("Network"), w95_xy(other, bursts, 3), 2, .7, false);
    }else if(example == 4){
        s_w95_xy pairs = w95_xy(g->cloud_x, g->cloud_y, GALLERY_SAMPLES);
        w95_plot_confidence_ellipse(ctx, (s_w95_series){.label = "95% ellipse", .opacity = .22f}, pairs, .95, true);
        w95_plot_series(ctx, W95_SCATTER, (s_w95_series){.label = "Samples", .marker_size = 2}, pairs, (s_w95_plot_options){0});
    }else if(example == 5){
        static const double angles[] = {0, .7854, 1.5708, 2.3562, 3.1416, 3.927, 4.7124, 5.4978};
        static const double strength[] = {4, 7, 5, 3, 2, 3, 4, 6};
        w95_plot_polar_bars(ctx, gallery_series("Wind frequency"), w95_xy(angles, strength, 8), .67, .7);
    }else if(example == 6){
        static const s_w95_series inner[] = {{.label = "Hardware"}, {.label = "Software"}};
        static const s_w95_series outer[] = {{.label = "Storage"}, {.label = "Network"}, {.label = "System"}, {.label = "Apps"}};
        static const double groups[] = {60, 40}, elements[] = {35, 25, 16, 24};
        s_w95_ring rings[] = {{inner, w95_values(groups, 2)}, {outer, w95_values(elements, 4)}};
        w95_plot_nested_donut(ctx, rings, 2, (s_w95_point){0}, .3, 1, 0);
    }else if(example == 7){
        static const double weights[] = {180, 95, 78, 70, 50, 29, 15, 9};
        static const s_w95_series types[] = {{.label = "Audio"}, {.label = "Video"}, {.label = "Photos"}, {.label = "Source"}, {.label = "Archives"}, {.label = "Mail"}, {.label = "Text"}, {.label = "Other"}};
        w95_plot_packed_bubbles(ctx, types, w95_values(weights, 8), .2);
    }else{
        static const s_w95_sankey_node nodes[] = {{.label = "Grid"}, {.label = "Solar"}, {.label = "Plant"}, {.label = "Storage"}, {.label = "Offices"}, {.label = "Factory"}};
        static const s_w95_sankey_link links[] = {{0, 2, 7}, {1, 2, 2}, {1, 3, 3}, {2, 4, 3}, {2, 5, 6}, {3, 5, 3}};
        w95_plot_sankey(ctx, gallery_series("Energy"), nodes, 6, links, 6);
    }

    gallery_end(ctx, g);
}

/*========================================================================*/

static bool gallery_curved_projection(s_w95_point p, s_w95_point *out, void *user){
    (void)user;
    *out = (s_w95_point){p.x + .28 * sin(p.y), p.y + .12 * p.x * p.x};

    return true;
}

/*========================================================================*/

static void gallery_maps(s_w95 *ctx, s_demo_gallery *g, int height, int example){
    const char *name = gallery_examples[GALLERY_MAPS].names[example];
    s_w95_projection projection = {.kind = (e_w95_projection)example, .skew = 30, .forward = gallery_curved_projection};
    bool geographic = projection.kind <= W95_PROJ_MERCATOR;

    if(!gallery_begin(ctx, name, height, NULL, NULL, geographic ? W95_PLOT_EQUAL : 0)){
        return;
    }

    s_w95_axis axis = {.flags = W95_AXIS_NO_GRID | W95_AXIS_NO_TICKS | W95_AXIS_NO_LABELS};
    w95_plot_axis(ctx, false, 0, axis);
    w95_plot_axis(ctx, true, 0, axis);
    s_w95_series grid = {.label = "Coordinate grid", .flags = W95_SERIES_NO_LEGEND, .color = w95_plot_style(ctx)->grid};
    s_w95_graticule lines = {.x = {-180, 180}, .y = {-90, 90}, .x_step = 45, .y_step = 30, .labels = true};
    s_w95_xy path;
    const char *label;

    if(geographic){
        static const double lon[] = {139.69, -157.86, -122.42, -73.78, -.13, 37.62};
        static const double lat[] = {35.68, 21.31, 37.77, 40.64, 51.51, 55.75};
        path = w95_xy(lon, lat, 6);
        label = "Port of call";

        if(projection.kind == W95_PROJ_MERCATOR){
            lines.y = (s_w95_range){-75, 75};
            lines.y_step = 25;
        }else if(projection.kind == W95_PROJ_LAMBERT_AZIMUTHAL){
            projection.central_latitude = 35;
        }
    }else if(projection.kind == W95_PROJ_SKEW_LOG_P){
        static const double temperature[] = {17, 12, 6, -7, -21, -32, -43, -53};
        static const double pressure[] = {1000, 900, 800, 650, 500, 400, 300, 225};
        path = w95_xy(temperature, pressure, 8);
        label = "Sounding (°C, hPa)";
        lines = (s_w95_graticule){{-60, 30}, {200, 1000}, 15, 100, true};
    }else{
        static const double x[] = {-3, -2, -1, 0, 1, 2, 3}, y[] = {0, 1, 1.3, .5, -.8, -1.3, -.5};
        path = w95_xy(x, y, 7);
        label = "Mapped path";
        lines = (s_w95_graticule){{-3, 3}, {-2, 2}, 1, 1, true};
    }

    w95_plot_graticule(ctx, grid, projection, lines);
    w95_plot_projected(ctx, (s_w95_series){.label = label, .marker = W95_MARKER_DIAMOND, .thickness = 2}, projection, path, false);
    gallery_end(ctx, g);
}
