#ifndef DEMO_DRAWING_H
#define DEMO_DRAWING_H

typedef struct{
    s_w95 *page;
    s_w95_software *paper;
    s_w95_report_view view;
    uint64_t revision;
    int theme;
    float gain;
    bool dashed;
    char name[96];
    char status[192];
} s_demo_report;

static s_demo_report GLOB_DEMO_DRAWING;

/*========================================================================*/

static void demo_drawing_close(void){
    s_demo_report *d = &GLOB_DEMO_DRAWING;
    w95_software_destroy(d->paper);
    w95_destroy(d->page);
    *d = (s_demo_report){0};
}

/*========================================================================*/

static bool demo_drawing_compose(s_w95 *page, int index, s_w95_rect body, void *user){
    s_demo_report *d = user;
    const s_w95_style *style = w95_style(page);
    const char *heading = index ? "Calibration log" : "Response at the sensor";
    int x = body.x;
    int y = body.y;
    w95_fill(page, (s_w95_rect){x, y, body.w, 2}, style->accent);

    if(!w95_report_text(page, (s_w95_rect){x, y + 12, body.w, 38}, heading, 23, style->text)){
        return false;
    }

    char note[160];
    snprintf(note, sizeof(note), "Simulated pulse train at %.2f V peak amplitude. One sample every 10 ms.", d->gain);

    if(!w95_report_text(page, (s_w95_rect){x, y + 52, body.w, 45}, note, 0, style->text)){
        return false;
    }

    if(index){
        static const char icon[] =
            "<svg viewBox='0 0 64 48'><g fill='none' stroke='currentColor' stroke-width='3' stroke-linejoin='round'>"
            "<rect x='9' y='6' width='46' height='36'/><path d='M9 17H55 M24 6V42 M34 30l5 5 9-11'/>"
            "</g></svg>";

        if(!w95_svg_draw(page, (s_w95_rect){x + body.w - 76, y + 6, 60, 44}, icon, style->accent)){
            return false;
        }

        char measurements[6][32];
        const char *cells[14] = {"Time (ms)", "Response (V)"};

        for(int i = 0; i < 6; ++i){
            static const char *const times[] = {"0", "10", "20", "30", "40", "50"};
            snprintf(measurements[i], sizeof(measurements[i]), "%.3f", d->gain * sin(i * .32) * exp(-i * .012));
            cells[i * 2 + 2] = times[i];
            cells[i * 2 + 3] = measurements[i];
        }

        return w95_report_table(page, (s_w95_rect){x, y + 92, body.w, body.h - 105}, cells, 7, 2);
    }

    s_w95_path_part pulse[] = {
        {.verb = W95_PATH_MOVE, .end = {0, 0}},
        {.verb = W95_PATH_CUBIC, .end = {30, 0}, .first = {10, 0}, .second = {10, -48}},
        {.verb = W95_PATH_CUBIC, .end = {60, 0}, .first = {42, 52}, .second = {44, 0}}
    };
    s_w95_brush pen = {.stroke = style->accent, .width = 3, .join = W95_JOIN_ROUND, .cap = W95_CAP_ROUND, .pattern = d->dashed ? W95_PATTERN_DASH : W95_PATTERN_SOLID};

    if(!w95_path_draw(page, pulse, 3, w95_affine_translate(x + body.w - 76, y + 34), pen)){
        return false;
    }
    if(!w95_report_region_begin(page, "Trace", (s_w95_rect){x, y + 90, body.w, body.h - 98})){
        return false;
    }

    if(w95_plot_begin(page, "Channel A", 0)){
        double values[128];
        double time[128];

        for(int i = 0; i < 128; ++i){
            time[i] = i * 10;
            values[i] = d->gain * sin(i * .32) * exp(-i * .012);
        }

        w95_plot_axis(page, true, 0, (s_w95_axis){.label = "Volts"});
        w95_plot_axis(page, false, 0, (s_w95_axis){.label = "Milliseconds"});
        w95_plot_series(page, W95_LINE, (s_w95_series){.label = "Response", .color = style->accent, .thickness = 2, .pattern = pen.pattern}, w95_xy(time, values, 128), (s_w95_plot_options){0});
        w95_plot_end(page);
    }

    w95_end_container(page);

    return true;
}

#ifndef __EMSCRIPTEN__

/*========================================================================*/

static void demo_drawing_save(s_demo_report *d, const s_w95_report *report, bool pdf){
    char path[128];
    snprintf(path, sizeof(path), "%s.%s", d->name, pdf ? "pdf" : "svg");
    FILE *existing = fopen(path, "rb");

    if(existing){
        fclose(existing);
        snprintf(d->status, sizeof(d->status), "Choose a new name. %s already exists.", path);

        return;
    }

    bool ok = pdf ? w95_report_pdf(d->paper, report, path, true) :
                    w95_report_page(d->paper, report, d->view.page) && w95_draw_svg(d->paper, w95_draw_data(d->page), path, true);
    snprintf(d->status, sizeof(d->status), "%s %s", ok ? "Saved" : "Could not save", path);
}

#endif

/*========================================================================*/

static bool demo_drawing_row(s_w95 *ctx, const char *name){
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = w95_control_height(ctx), .policy = W95_SIZE_FIXED}});

    if(!w95_panel_begin(ctx, name, 0)){
        return false;
    }

    w95_layout_box(ctx, W95_LAYOUT_HBOX);

    return true;
}

/*========================================================================*/

static void demo_drawing(s_w95 *ctx){
    s_demo_report *d = &GLOB_DEMO_DRAWING;

    if(!d->page){
        *d = (s_demo_report){.page = w95_create(NULL), .theme = -1, .gain = 2, .name = "sensor-report"};
        d->paper = w95_software_create(d->page);

        if(!d->paper){
            demo_drawing_close();
            w95_label(ctx, "The preview renderer could not be created.");

            return;
        }
    }

    if(d->theme != w95_theme_current(ctx)){
        d->theme = w95_theme_current(ctx);
        s_w95_style style = *w95_style(ctx);

        for(int i = 0; i < W95_TYPE_COUNT; ++i){
            style.type[i].font = W95_FONT_EMBEDDED;
        }

        w95_style_apply(d->page, &style);
        ++d->revision;
    }

    if(demo_drawing_row(ctx, "Preview controls")){
        if(w95_button(ctx, "Previous")){
            d->view.page = 0;
        }

        if(w95_button(ctx, "Next")){
            d->view.page = 1;
        }

        if(w95_button(ctx, "Fit")){
            d->view.transform.scale = 0;
        }

        if(w95_checkbox(ctx, "Dashed", &d->dashed)){
            ++d->revision;
        }

        w95_label(ctx, "Amplitude");

        if(w95_slider(ctx, "##amplitude", &d->gain, .5f, 4)){
            ++d->revision;
        }

        w95_end_container(ctx);
    }

    s_w95_report report = {600, 390, 24, 2, "TEST STAND  /  04", "Signal laboratory", demo_drawing_compose, d, d->revision};

    if(!w95_report_viewer(ctx, "Print preview", d->paper, &report, &d->view)){
        w95_label(ctx, "Unable to compose the page.");
    }

#ifndef __EMSCRIPTEN__
    if(demo_drawing_row(ctx, "Export controls")){
        w95_label(ctx, "File name");
        w95_edit(ctx, "##report file", d->name, sizeof(d->name), false);

        if(w95_button(ctx, "Save PDF")){
            demo_drawing_save(d, &report, true);
        }

        if(w95_button(ctx, "Save page as SVG")){
            demo_drawing_save(d, &report, false);
        }

        w95_end_container(ctx);
    }
#endif

    w95_status(ctx, *d->status ? d->status : "Wheel to zoom, drag to pan. Page Up and Page Down turn the page.");
}

#endif
