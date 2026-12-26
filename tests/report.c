#define W95_IMPLEMENTATION
#define W95_PDF
#define W95_SVG
#include "../w95.h"
#include <assert.h>

/*========================================================================*/

static bool compose(s_w95 *page, int index, s_w95_rect body, void *user){
    int *calls = user;
    ++*calls;
    const char *table[] = {"Sensor", "Mean", "Plate", "35", "Motor", "28"};
    const char *title = index == 0 ? "Station 7" : "Control chart";
    assert(w95_report_text(page, (s_w95_rect){body.x, body.y, body.w, 42}, title, 22, w95_style(page)->text));
    assert(w95_report_text(page, (s_w95_rect){body.x, body.y + 42, body.w, 68}, "Stable readings & reference values. <Units> (C)", 0, w95_style(page)->text));
    assert(w95_report_table(page, (s_w95_rect){body.x, body.y + 110, body.w, 96}, table, 3, 2));

    if(index){
        static const double values[] = {23, 55, 33, 40};
        assert(w95_report_region_begin(page, "Chart", (s_w95_rect){body.x, body.y + 210, body.w, 180}));

        if(w95_plot_begin(page, "Readings", 0)){
            w95_plot_series(page, W95_LINE, (s_w95_series){.label = "Temp"}, w95_xy(NULL, values, 4), (s_w95_plot_options){0});
            w95_plot_end(page);
        }

        w95_end_container(page);
    }else{
        static const uint8_t sample[] = {255, 0, 0, 255, 0, 0, 255, 255};
        assert(w95_surface_present(page, 4, (s_w95_rect){body.x, body.y + 210, 2, 1}, sample, false));
    }

    return true;
}

/*========================================================================*/

static void contains(const char *path, const char *needle){
    FILE *file = fopen(path, "rb");
    assert(file && !fseek(file, 0, SEEK_END));
    long count = ftell(file);
    assert(count > 0 && count < 10485760);
    rewind(file);
    char *bytes = malloc((size_t)count + 1u);
    assert(bytes && fread(bytes, 1, (size_t)count, file) == (size_t)count);
    bytes[count] = 0;
    assert(strstr(bytes, needle));
    free(bytes);
    fclose(file);
}

/*========================================================================*/

int main(int argc, char **argv){
    assert(argc >= 3);
    int calls = 0;
    s_w95 *ctx = w95_create(NULL);
    s_w95 *page = w95_create(NULL);
    s_w95_software *paper = w95_software_create(page);
    s_w95_software *preview = w95_software_create(ctx);
    s_w95_report r = {380, 520, 20, 2, "Inspection (A)", "Lab", compose, &calls, 1};
    assert(ctx && paper && preview);
    assert(!w95_report_page(paper, &r, -1) && !w95_report_page(paper, &r, 2));
    assert(w95_report_page(paper, &r, 0));
    assert(!w95_draw_pdf(paper, w95_draw_data(page), argv[1], false));
    assert(w95_report_pdf(paper, &r, argv[1], true));
    contains(argv[1], "/Count 2");
    contains(argv[1], "/BaseFont /Helvetica");
    contains(argv[1], " Tj ET");
    contains(argv[1], "/F /AHx");
    contains(argv[1], "%%EOF");
    assert(w95_report_page(paper, &r, 0));
    assert(w95_draw_svg(paper, w95_draw_data(page), argv[2], true));
    contains(argv[2], "<path");
    contains(argv[2], "<text");
    contains(argv[2], "&amp;");
    contains(argv[2], "data:image/png;base64,");
    s_w95_report_view v = {0};

    for(int i = 0; i < 4; ++i){
        int before = calls;
        s_w95_input input = {.mx = 10, .my = 10, .wheel_y = i == 1};

        if(i == 2){
            v.page = 1;
        }

        if(i == 3){
            ++r.revision;
        }

        w95_begin_frame(ctx, 420, 540, &input);
        assert(w95_report_viewer(ctx, "Preview", paper, &r, &v));
        w95_end_frame(ctx);
        assert(!w95_error(ctx) && w95_draw_data(ctx).vertex_count);
        assert(i == 1 ? calls == before : calls > before);
    }

    w95_software_destroy(preview);
    w95_software_destroy(paper);
    w95_destroy(page);
    w95_destroy(ctx);
    puts("report and vector exports passed");

    return 0;
}
