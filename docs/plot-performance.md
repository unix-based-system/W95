# Plot measurements

For the latest measurements and expanded workloads, see the [rendering review](performance.md). The comparisons below cover earlier revisions.

For a compact, partially visible orthographic dataset, use `w95_plot_spatial`. For visibility queries and mixed surfaces, use [depth-tested scenes](plots3d.md). These paths do different work. In either case keep the numerical source available for analysis.

## Viewport rejection in the orthographic renderer

The old path accumulated and sorted many points and triangles that could never touch the plot. The new path skips scatter markers beyond their padded extent and triangles entirely beyond the same edge of a linear viewport. It still handles fitting before rejection, keeps crossing primitives and leaves the column sorting path intact. This is most useful when zoomed into a small part of the domain. It still reads the source. It does no point sampling or mesh simplification.

[Benchmark source](../tests/plot_bench.c) compares the original header at `2749c56` with the integrated plot work at `44871d7`. Each row is the median of three alternating runs. Each run builds five timed frames after one warm-up frame in a fresh context. CPU times use C `clock()`. Live bytes are from `w95_memory_used` after the final frame. They include retained scratch capacity and exclude the caller's data, process overhead and driver memory. Every case made zero timed W95 allocations and emitted four draw commands. Vertex and index totals matched between revisions. Equal totals alone do not prove pixel equivalence.

| Path | Input count | CPU ms before | CPU ms after | Live bytes before | Live bytes after | Vertices | Indices |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 2D line | 1,000 | 0.218 | 0.206 | 819,658 | 820,714 | 16,528 | 24,792 |
| 2D line | 10,000 | 0.310 | 0.289 | 950,730 | 951,786 | 29,136 | 43,704 |
| 2D line | 100,000 | 0.875 | 1.084 | 1,868,234 | 1,869,290 | 48,688 | 73,032 |
| 2D line | 1,000,000 | 5.805 | 5.504 | 1,868,234 | 1,869,290 | 48,960 | 73,440 |
| XYZ scatter | 1,000 | 0.127 | 0.033 | 188,618 | 59,114 | 556 | 834 |
| XYZ scatter | 10,000 | 1.169 | 0.242 | 2,158,794 | 79,082 | 864 | 1,296 |
| XYZ scatter | 100,000 | 19.674 | 2.279 | 16,924,874 | 279,786 | 3,456 | 5,184 |
| XYZ scatter | 1,000,000 | 309.804 | 23.571 | 135,168,202 | 2,000,106 | 29,440 | 44,160 |
| Indexed terrain | 1,000 | 0.321 | 0.088 | 319,690 | 62,698 | 624 | 894 |
| Indexed terrain | 10,000 | 4.014 | 0.899 | 4,276,426 | 115,946 | 1,242 | 1,512 |
| Indexed terrain | 100,000 | 58.291 | 8.803 | 33,784,010 | 492,778 | 5,562 | 5,832 |
| Grid terrain | 1,000 | 0.310 | 0.089 | 319,690 | 62,698 | 624 | 894 |
| Grid terrain | 10,000 | 4.073 | 0.855 | 4,276,426 | 115,946 | 1,242 | 1,512 |
| Grid terrain | 100,000 | 57.956 | 8.826 | 33,784,010 | 492,778 | 5,562 | 5,832 |

The 1,000,000-point scatter used 2,000,106 bytes after warm-up, down from 135,168,202. At 100,000 inputs the indexed and structured surfaces each used 492,778 bytes, down from 33,784,010. The 2D results varied in both directions. That case retained an additional 1,056 bytes and provides no evidence of a general 2D speedup.

## Workload and reproduction

Runs used Linux Mint x86-64 on an Intel Core i7-7700K with 15.5 GiB RAM and GCC 13.3.0 at `-O2`. CPU frequency and scheduling were uncontrolled. Each frame builds a complete 800 × 600 draw list in the default style with no input. This measures process CPU time per frame. GPU transfer, rendering, presentation, system CPU utilization and peak resident memory were not measured.

The 2D series uses interleaved doubles with sorted X, a sine trace and the existing per-column envelope over the full range. The 3D series uses the default orthographic camera with fixed projected axes from −1 to 1. Samples span approximately 24 units along each of X and Z, with Y equal to `sin(0.1 * index)`. Most geometry is outside the viewport. For the surfaces, the count is the allocation size. The grid side is the integer part of its square root, so a count of 100,000 produces 316 × 316 vertices and 198,450 triangles. The indexed version references the same grid through explicit 32-bit triples. The two targets were capped at 100,000 inputs per mesh. The cloud and line run through 1,000,000 samples.

```sh
for rev in 2749c56 44871d7; do
    dir=build/bench-$rev
    mkdir -p "$dir/tests"
    git show "$rev:w95.h" > "$dir/w95.h"
    cp tests/plot_bench.c "$dir/tests/"
    gcc -std=c99 -O2 -Wall -Wextra -Wpedantic -Werror "$dir/tests/plot_bench.c" -lm -o "$dir/run"
done
for pass in 1 2 3; do
    build/bench-2749c56/run
    build/bench-44871d7/run
done
```

The first column in the raw output identifies line (0), cloud (1), indexed terrain (2) or structured terrain (3). Use `make bench-plots` for the working copy and the separate scene cache test.

## Choosing an optimization

- For sorted 2D signals, binary search and first/minimum/maximum/last envelopes can preserve spikes without drawing every sample. Respect gaps and the requested data flags. For a changing 3D dataset, leave the revision at zero. The renderer reuses storage and recalculates geometry.
- For a static depth-tested view, a [nonzero revision](scene-cache.md) can skip projection and rasterization on a matching frame. The 100,000-point test averaged 26.216 ms to redraw and 0.02331 ms for a hit with a stub upload. This best case requires an unchanged camera, viewport, materials and data. A host that retains the associated texture can skip a fresh upload on a hit. Each cached view costs roughly 16 bytes per logical pixel plus key storage.
- [Generated XYZ labels](scene-cache.md#axis-layout) can be reused independently of raster revisions. The axis benchmark compares fresh formatting to reuse while drawing identical geometry.
- The interactive gallery reports plot and renderer submission times, primitive counts, draw commands and context memory. A clipped face can emit multiple pieces. The visible counter counts submitted samples or primitives, including pieces later occluded. A cache hit reuses the visible count while processing zero new geometry.
- [UI frame construction](ui-performance.md) compares callback tables, sparse sheets, nested grids, node graphs and MDI windows. [Image codecs](image-benchmarks.md) and [resampling](resampling.md) have separate workloads. Results from these experiments cannot be added to predict application frame rates.
