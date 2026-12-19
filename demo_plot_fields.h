typedef struct{
    int palette;
    bool ready;
    bool stepped;
    s_w95_color_scale scale;
} s_gallery_scale;

/*========================================================================*/

static void gallery_scales(s_w95 *ctx, s_demo_gallery *g){
    enum{
        COLS = 64,
        ROWS = 36
    };

    static const char *const names[] = {
        "Categorical", "Sequential", "Diverging", "Viridis", "Plasma", "Inferno", "Magma", "Cividis", "Turbo",
        "Jet", "Hot", "Cool", "Grayscale", "Blue-white-red", "Cyclic", "Qualitative", "Custom"
    };
    static const s_w95_color custom[] = {0x172542ffu, 0x227e89ffu, 0x8dd898ffu, 0xffed94ffu};
    s_gallery_scale *state = w95_state(ctx, w95_id(ctx, "color range"), sizeof(*state));

    if(!state){
        return;
    }

    s_w95_color_scale *scale = &state->scale;
    bool reset = !state->ready;

    if(!state->ready){
        state->palette = W95_MAP_VIRIDIS;
        scale->logarithmic = true;
        scale->invalid = 0xff44c7ffu;
        scale->under = 0x171627ffu;
        scale->over = 0xfffce9ffu;
        state->ready = true;
    }

    if(demo_row_begin(ctx, "color controls")){
        w95_combo(ctx, "##palette", names, W95_MAP_COUNT + 1, &state->palette);
        w95_checkbox(ctx, "Log", &scale->logarithmic);
        w95_checkbox(ctx, "Steps", &state->stepped);

        if(w95_button(ctx, "Fit range")){
            reset = true;
        }

        w95_end_container(ctx);
    }

    scale->map = state->palette == W95_MAP_COUNT ? (s_w95_colormap){custom, 4, false} : w95_colormap(state->palette);
    scale->map.discrete |= state->stepped;
    double cells[ROWS * COLS];

    for(int row = 0; row < ROWS; ++row){
        for(int col = 0; col < COLS; ++col){
            double x = 4.0 * col / (COLS - 1) - 2;
            double y = 2.0 * row / (ROWS - 1) - 1;
            double a = x + .62, b = y + .24, c = x - .75, d = y - .38;
            cells[row * COLS + col] = .08 + 14 * exp(-4 * (a * a + b * b)) + 6 * exp(-8 * (c * c + d * d));
        }
    }

    cells[3 * COLS + 2] = NAN;
    s_w95_values samples = w95_values(cells, COLS * ROWS);

    if(reset || (scale->logarithmic && scale->range.min <= 0)){
        w95_color_range(scale, samples);
    }

    w95_colorbar(ctx, "Irradiance", scale, "W/m²");
    w95_tooltip(ctx, "Click to reverse, wheel to zoom the range. Pink marks a missing reading.");

    if(gallery_begin(ctx, "Two light sources", "Position (m)", "Height (m)", W95_PLOT_NO_LEGEND | W95_PLOT_EQUAL)){
        s_w95_series series = {.label = "Irradiance", .scale = scale};
        w95_plot_heatmap(ctx, series, samples, ROWS, COLS, (s_w95_point){-2, -1}, (s_w95_point){2, 1}, scale->range, false);
        gallery_end(ctx, g);
    }
}

/*========================================================================*/

static void gallery_fields(s_w95 *ctx, s_demo_gallery *g, int example){
    static const char *const titles[] = {
        "Pressure contours", "Pressure bands", "Survey station contours", "Survey station bands",
        "Irregular sample intervals", "Curvilinear sensor grid", "Survey triangulation", "Triangulated terrain",
        "Flow velocity", "Surface wind (knots)", "Flow streamlines"
    };

    if(example == (int)(sizeof(titles) / sizeof(titles[0]))){
        gallery_scales(ctx, g);
        return;
    }
    if(example < 0 || example >= (int)(sizeof(titles) / sizeof(titles[0])) || !gallery_begin(ctx, titles[example], "East (km)", "North (km)", W95_PLOT_CROSSHAIR)){
        return;
    }

    enum{
        COLS = 9,
        ROWS = 7,
        NODES = COLS * ROWS,
        FACES = (COLS - 1) * (ROWS - 1)
    };

    double x[COLS], y[ROWS], px[NODES], py[NODES], values[NODES], cells[FACES], u[NODES], v[NODES];
    double vx[NODES], vy[NODES];
    uint32_t indices[FACES * 6];
    double levels[] = {-2, -1.35, -.9, -.45, 0, .45, .9, 1.35, 2};
    double seed_x[] = {-2.15, -2.15, -2.15, -2.15, -2.15, -2.15, -2.15};
    double seed_y[] = {-1.3, -.9, -.55, -.2, .2, .65, 1.15};

    for(int col = 0; col < COLS; ++col){
        double t = (double)col / (COLS - 1);
        x[col] = -2.2 + 4.4 * (.45 * t + .55 * t * t);
    }

    for(int row = 0; row < ROWS; ++row){
        y[row] = -1.5 + .5 * row;

        for(int col = 0; col < COLS; ++col){
            int i = row * COLS + col;
            vx[i] = x[col];
            vy[i] = y[row];
            px[i] = x[col] + .24 * sin(1.7 * y[row] + .45 * x[col]);
            py[i] = y[row] + .24 * sin(1.65 * x[col] - .45 * y[row]);
            double a = example >= 2 && example <= 3 ? px[i] : x[col];
            double b = example >= 2 && example <= 3 ? py[i] : y[row];
            values[i] = sin(1.6 * a) * cos(1.45 * b) + .46 * b;
            u[i] = 1.05 + .45 * sin(2 * y[row] + x[col]);
            v[i] = .7 * cos(1.8 * x[col] - y[row]);

            if(example == 9){
                double knots = (i % 15) * 5.0;
                double direction = .55 * y[row] + .6 * x[col];
                u[i] = knots * cos(direction);
                v[i] = knots * sin(direction);
            }

            if(row < ROWS - 1 && col < COLS - 1){
                int cell = row * (COLS - 1) + col;
                cells[cell] = sin(1.6 * .5 * (x[col] + x[col + 1])) * cos(1.45 * (y[row] + .25)) + .46 * (y[row] + .25);
                uint32_t *tri = indices + cell * 6;
                uint32_t a0 = (uint32_t)i, b0 = a0 + 1, d0 = a0 + COLS, c0 = d0 + 1;
                tri[0] = a0;
                tri[1] = b0;
                tri[2] = (row + col) % 2 ? d0 : c0;
                tri[3] = tri[2] == d0 ? b0 : a0;
                tri[4] = c0;
                tri[5] = d0;
            }
        }
    }

    s_w95_field_grid rect = {.rows = ROWS, .cols = COLS, .x = w95_values(x, COLS), .y = w95_values(y, ROWS)};
    s_w95_field_grid curved = {.rows = ROWS, .cols = COLS, .x = w95_values(px, NODES), .y = w95_values(py, NODES), .curvilinear = true};
    s_w95_tri_mesh mesh = {w95_xy(px, py, NODES), indices, FACES * 2};
    s_w95_values z = w95_values(values, NODES), cuts = w95_values(levels, sizeof(levels) / sizeof(levels[0]));
    s_w95_values us = w95_values(u, NODES), vs = w95_values(v, NODES);
    s_w95_xy origins = w95_xy(vx, vy, NODES);
    s_w95_range colors = {-1.6, 1.6};

    if(example < 2){
        w95_plot_contour(ctx, gallery_series("Pressure"), rect, z, cuts, example == 1);
    }else if(example < 4){
        w95_plot_tricontour(ctx, gallery_series("Elevation"), mesh, z, cuts, example == 3);
    }else if(example < 6){
        w95_plot_quadmesh(ctx, gallery_series("Sensor cells"), example == 4 ? rect : curved, w95_values(cells, FACES), colors, true);
    }else if(example == 6){
        w95_plot_triplot(ctx, gallery_series("Survey edges"), mesh);
    }else if(example == 7){
        w95_plot_tripcolor(ctx, gallery_series("Elevation"), mesh, z, true, colors, false);
    }else if(example == 8){
        w95_plot_quiver(ctx, gallery_series("Velocity"), origins, us, vs, .28);
    }else if(example == 9){
        w95_plot_barbs(ctx, gallery_series("Wind"), origins, us, vs, 16);
    }else{
        w95_plot_streamlines(ctx, gallery_series("Flow"), rect, us, vs, w95_xy(seed_x, seed_y, sizeof(seed_x) / sizeof(seed_x[0])), .035, 450, true);
    }

    gallery_end(ctx, g);
}
