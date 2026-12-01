
/*========================================================================*/

static void gallery_analysis(s_w95 *ctx, s_demo_gallery *g, int height, int example){
    static const char *const titles[] = {
        "Calibration repeatability", "Paired sensor readings", "Calibration residuals", "Exposure-weighted residuals",
        "Frequency sweep", "Two-tone signal", "Delayed impulse angle", "Delayed impulse phase", "Sensor power",
        "Shared sensor power", "Frequency-dependent coherence", "Signal self-similarity", "Response delay"
    };
    static const char *const xlabels[] = {
        "Channel", "Channel A (mV)", "Residual (mV)", "Residual (mV)", "Time (s)", "Frequency (Hz)", "Frequency (Hz)",
        "Frequency (Hz)", "Frequency (Hz)", "Frequency (Hz)", "Frequency (Hz)", "Lag (samples)", "Response lag (samples)"
    };
    static const char *const ylabels[] = {
        "Residual (mV)", "Channel B (mV)", "Fraction at or below", "Density (1/mV)", "Frequency (Hz)", "Amplitude (V)",
        "Angle (rad)", "Unwrapped phase (rad)", "PSD (V^2/Hz)", "CSD magnitude (V^2/Hz)", "Coherence", "Correlation", "Correlation"
    };

    if(example < 0 || example >= (int)(sizeof(titles) / sizeof(titles[0]))){
        return;
    }

    if(!gallery_begin(ctx, titles[example], height, xlabels[example], ylabels[example], 0)){
        return;
    }

    s_w95_values samples = w95_values(g->cloud_x, GALLERY_SAMPLES);
    s_w95_values other = w95_values(g->cloud_y, GALLERY_SAMPLES);
    double weights[GALLERY_SAMPLES];
    enum{
        SAMPLE_COUNT = 512
    };
    double input[SAMPLE_COUNT], response[SAMPLE_COUNT];

    if(example == 0){
        w95_plot_violin(ctx, gallery_series("Channel A"), samples, 1, .42, 0, 0, false);
        w95_plot_violin(ctx, gallery_series("Channel B"), other, 2, .42, 0, 0, false);
    }else if(example == 1){
        w95_plot_hexbin(ctx, gallery_series("Paired readings"), w95_xy(g->cloud_x, g->cloud_y, GALLERY_SAMPLES), 15, 13, (s_w95_range){-3, 3}, (s_w95_range){-3, 3});
    }else if(example == 2){
        w95_plot_ecdf(ctx, gallery_series("Channel A"), samples, false);
        w95_plot_ecdf(ctx, gallery_series("Channel B"), other, false);
    }else if(example == 3){
        static const double edges[] = {-3, -1.5, -.8, -.4, 0, .4, .8, 1.5, 3};

        for(int i = 0; i < GALLERY_SAMPLES; ++i){
            weights[i] = 1 + .25 * (i % 7);
        }

        w95_plot_histogram_edges(ctx, gallery_series("Exposure"), samples, w95_values(weights, GALLERY_SAMPLES), edges, sizeof(edges) / sizeof(edges[0]), W95_HIST_DENSITY);
    }else{
        double rate = 128, tau = 6.28318530717958647693;
        uint32_t seed = 43u;

        for(int i = 0; i < SAMPLE_COUNT; ++i){
            double t = (double)i / rate;
            seed = 1664525u * seed + 1013904223u;
            double noise = (double)(seed >> 8) / 8388608.0 - 1;

            if(example == 4){
                input[i] = sin(tau * (4 * t + 5.5 * t * t));
            }else if(example == 6 || example == 7){
                input[i] = i == 7 ? 1 : 0;
            }else{
                double tones = sin(tau * 12 * t) + .4 * cos(tau * 29 * t);
                input[i] = example == 5 ? tones : .5 * tones + noise;
            }

            seed = 1664525u * seed + 1013904223u;
            response[i] = (i >= 5 ? .7 * input[i - 5] : 0) + .55 * ((double)(seed >> 8) / 8388608.0 - 1);
        }

        s_w95_values a = w95_values(input, SAMPLE_COUNT), b = w95_values(response, SAMPLE_COUNT);

        if(example >= 11){
            w95_plot_correlation(ctx, gallery_series(example == 11 ? "Input" : "Response to input"), example == 11 ? a : b, example == 11 ? (s_w95_values){0} : a, 40, true);
        }else{
            static const e_w95_spectrum kinds[] = {
                W95_SPECTROGRAM, W95_SPECTRUM_MAGNITUDE, W95_SPECTRUM_ANGLE, W95_SPECTRUM_PHASE,
                W95_SPECTRUM_PSD, W95_SPECTRUM_CSD, W95_SPECTRUM_COHERENCE
            };
            s_w95_spectrum_options options = {.sample_rate = rate, .length = example == 4 ? 64 : 128, .hop = example == 4 ? 8 : 32, .rectangular = example >= 5 && example <= 7};
            w95_plot_spectrum(ctx, gallery_series(example >= 9 ? "Input and response" : "Input"), kinds[example - 4], a, b, options);
        }
    }

    gallery_end(ctx, g);
}
