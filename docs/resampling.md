# CPU image resampling

Define `W95_NO_RESAMPLE` before including `w95.h` to omit the resampler, its cache and the [scientific image viewer](scientific-image.md). This [independent switch](optional.md) leaves the image codecs and texture widgets available. Keep the resampler enabled when building the examples and numerical tests below.

The shared `s_w95_source` accepts signed `W95_SAMPLE_I16` and `W95_SAMPLE_I32` data alongside unsigned and floating-point samples. The scientific viewer uses these same filter plans for the displayed viewport. Inspection, statistics and numerical export read the original samples.

Run `make demo-resample` for a [standalone example](../demos/demo_resample.c). Open `build/resample.png` at 100% to avoid another resampling pass. All three tiles start with the same linear 1024 × 1024 float image. Only the frequency of the rings changes with radius. The diagonal dark line crosses every band.

The left tile uses nearest neighbor. The extra centers of concentric rings come from undersampling. At a 4:1 reduction, the new Nyquist limit is 0.125 cycles per source pixel. Higher frequencies can fold back into visible lower frequencies. The middle tile integrates over each pixel's area. This rectangular filter attenuates many high frequencies, but some false rings remain. The right tile uses a Gaussian with σ = 0.65 output pixels. More of the pattern disappears, including some real detail near the central rings.

## Numerical checks

Run `make test-resample` or `make test`. The [test program](../tests/resample.c) uses a separate reference that intersects every covered unit square with the viewport pixel, accumulating weighted intensities and covered areas in `long double`. It evaluates reconstruction kernels by direct two-dimensional convolution. The target here used extended precision for `long double`. On systems where that type equals `double`, the tests still use independent formulas and accumulation order.

- Twelve normalized fields cover constants, an impulse, a step, alternating lines, fractional pitch, a high-frequency sinusoid, rotated lines, crossed gratings, gradual attenuation, a local defect, periodic displacement and a thickness change.
- The area tests cover 1%, 5%, 10%, 17.3%, 25%, 33.3%, 50%, 75%, 81%, 99%, 100%, 101%, 150%, 200%, 500% and 1000%. Four phases include positive and negative fractional offsets. High magnifications use a centered crop.
- Direct area and kernel comparisons allow 2 × 10⁻¹² absolute error on normalized doubles, including an allowance for coordinate and summation roundoff. In this run the peak errors were 1.72 × 10⁻¹⁴ and 8.42 × 10⁻¹⁶ respectively. Reducing the complete 53 × 39 field to 13 × 23 preserves the mean within 2 × 10⁻¹³. Area results must remain between the source extrema within the same 2 × 10⁻¹² sample tolerance.
- Aligned samples and exactly representable test means of integer buffers must match exactly. For floats, the stored binary32 values are the input to the reference, so the 10⁻¹⁴ tolerance on the four-sample mean measures double arithmetic after conversion. No step recovers precision lost before sampling.
- Further checks cover non-square footprints, axis exchange, missing data, padded rows, clipping, callback lifetime, cache invalidation, allocation failures and recovery. After 2000 cursor-centered zoom round trips at different anchors, allowable position drift is 10⁻⁹ screen pixels.

### Measuring remaining aliasing

The test averages a unit-range cosine at 0.375 cycles per source pixel over three-pixel footprints. At this scale the tone aliases to 0.125 cycles per output pixel. The test measures RMS departure from the true DC level of 0.5 over 320 interior samples. For this aligned case, the area filter's amplitude response is |1 + 2 cos(3π/4)| / 3. Other frequencies and phases produce different residuals.

| Method | Residual RMS |
| --- | ---: |
| Nearest | 0.3535534 |
| Area | 0.04881554 |
| Gaussian, σ = 0.75 output pixels | 0.0000002148662 |

## Performance and memory

Run `make bench-resample` for a single-threaded CPU measurement. This run used GCC 13.3.0 at `-O2` on Linux x86-64, Intel Core i7-7700K. The synthetic 4300 × 4300 double source occupies 141.07 MiB. The caller supplies a 900 × 900 double output of 6.18 MiB. A reduction step of 4.77 covers 4293 source pixels per axis and allows room to pan. A step of 0.5 enlarges a 450 × 450 crop by two.

| Method | Source step | First call (ms) | Median pan (ms) | Retained cache (bytes) |
| --- | ---: | ---: | ---: | ---: |
| Nearest | 4.77 | 12.42 | 7.85 | 72,364 |
| Automatic area | 4.77 | 46.05 | 46.85 | 175,416 |
| Automatic aligned | 1 | 6.13 | 5.86 | 72,364 |
| Automatic bilinear | 0.5 | 3.49 | 3.51 | 108,396 |
| Gaussian, default σ | 4.77 | 142.32 | 142.53 | 738,816 |

The first call starts with an empty cache per method. The median covers seven subsequent pans with fractional offsets, except the aligned case which moves by whole pixels. Times use process CPU time from `clock()` and include resampling and any required allocations. They exclude data generation, color mapping, texture transfers and GUI drawing. Other hardware, mapped data and callback costs can change these times considerably.

`w95_resampler_bytes` reports retained working storage after those pans, excluding caller buffers, allocator overhead and any transient growth allocations. The test requires the cache to stay below 32 MiB for these cases. The benchmark revisits the native samples on each pan. Applications can skip resampling entirely when the source revision, filter and viewport are unchanged.

### Caching a derived scalar image

`make bench-resample-large` is optional and needs about 1.2 GiB of free memory. This case stores seven doubles per source pixel (987.47 MiB) and computes a ratio of two sums from four of them in a callback. It starts with the entire image fitted to 900 × 900, then pans over the same source at the same scale. Only the derived linear value needs caching. The input is resident in memory and this timing excludes any OS page release calls.

| Callback cache budget | First call (ms) | Median pan (ms) | Retained cache (bytes) |
| --- | ---: | ---: | ---: |
| Default | 142.56 | 141.28 | 175,560 |
| 160 MiB | 218.37 | 43.53 | 148,112,748 |

With the larger budget the first render spent an extra 75.81 ms filling the cache. Subsequent pans used 141.25 MiB of retained storage and ran about 3.25 times faster in this case. Use a stable nonzero revision for this optimization. Increment it whenever the derived scalar changes, including changes to the chosen channel or reference.
