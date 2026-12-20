//<----- run make demo-resample to save three reductions of a radial frequency sweep.
#define W95_IMPLEMENTATION
#include "../w95.h"

enum{
    SIDE = 1024,
    TILE = 256,
    GAP = 4,
    ROW = TILE * 3 + GAP * 2
};

/*========================================================================*/

int main(int argc, char **argv){
    static float field[SIDE * SIDE];
    static double tile[TILE * TILE];
    static uint8_t pixels[TILE][ROW];
    static const e_w95_filter methods[] = {W95_FILTER_NEAREST, W95_FILTER_AUTO, W95_FILTER_GAUSSIAN};
    s_w95_source source = {.width = SIDE, .height = SIDE, .data = field, .format = W95_SAMPLE_F32, .revision = 1};
    s_w95_sampling view = {.width = TILE, .height = TILE, .step_x = (double)SIDE / TILE, .step_y = (double)SIDE / TILE, .sigma = 0.65};
    s_w95_resampler cache = {0};

    if(argc != 2){
        fprintf(stderr, "Usage: %s output.png\n", argv[0]);
        return 1;
    }

    for(int y = 0; y < SIDE; ++y){
        for(int x = 0; x < SIDE; ++x){
            double u = x + 0.5 - SIDE * 0.5;
            double v = y + 0.5 - SIDE * 0.5;
            double rings = 0.55 + 0.43 * cos(0.0026 * (u * u + v * v));
            field[y * SIDE + x] = (float)(rings * (fabs(u + 0.41 * v - 80) < 6 ? 0.60 : 1.0));
        }
    }

    for(int k = 0; k < 3; ++k){
        view.filter = methods[k];

        if(!w95_resample(&cache, &source, &view, tile)){
            w95_resampler_free(&cache);
            fprintf(stderr, "Could not resample the source.\n");
            return 1;
        }

        //<----- map to a display gray only after filtering the original linear samples.
        for(int y = 0; y < TILE; ++y){
            for(int x = 0; x < TILE; ++x){
                double level = fmax(0, fmin(1, tile[y * TILE + x]));
                pixels[y][k * (TILE + GAP) + x] = (uint8_t)lround(level * 255);
            }
        }
    }

    w95_resampler_free(&cache);
    s_w95_bitmap image = {
        .width = ROW, .height = TILE, .channels = 1, .depth = 8,
        .pixels = &pixels[0][0], .stride = ROW, .size = sizeof(pixels)
    };
    const char *error = NULL;

    if(!w95_image_save(argv[1], W95_IMAGE_PNG, &image, NULL, &error)){
        fprintf(stderr, "PNG save failed. %s\n", error);
        return 1;
    }

    printf("%s shows nearest, automatic area and Gaussian at 25%%.\n", argv[1]);

    return 0;
}
