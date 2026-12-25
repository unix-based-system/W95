# UI frame construction

For the latest measurements and expanded workloads, see the [rendering review](performance.md). The comparisons below cover earlier revisions.

[The C99 benchmark](../tests/ui_bench.c) feeds public input and widgets to a fresh context per case. It measures CPU time from frame setup through draw-list generation and basic error checks. The command count describes the output handed to a backend. GPU work, presentation, input polling and actual driver draw calls are outside this measurement.

## Changes and trade-offs

- A table cell using the automatic vertical layout starts with room for one widget and one track per axis. The usual doubling rule handles extra children. A cell stacking several widgets can incur extra allocations while growing. Other containers keep their previous capacities.
- The scrolling callback table retained **368,896 fewer bytes (26.2%)** across the two revisions. For comparison, the same workload with themes and the previous capacities at `10234a0` retained 1,409,544 bytes. The table still draws only visible cells and requires no sheet.
- Node, port and link strings still belong to the editor. Empty fields share a literal and a completely unlabelled item needs no string block. The test graph made **4,032 fewer setup allocations (24.6%)**, one per unlabelled link. Measured live bytes rose by 41,536. On this ABI optional dark colors cost eight bytes per port and theme support adds 512 bytes to the baseline context, while skipping empty strings saved 24,512 bytes.
- All six cases made **zero calls to the W95 allocator during the 700 timed frames** on both revisions. The table alternates between two nearby scroll positions. Scrolling continuously into new rows can create fresh cell layout caches. Allocation-free behavior here does not extend to every interaction.

## Workloads

All cases use the default classic style, the embedded font and a 1280 × 720 client except where indicated. Time advances by 1/60 s per input, independent of how fast the benchmark runs.

| Case | Work per frame |
| --- | --- |
| Table | 1,000,000 rows × 32 columns of externally supplied integers, 20 px rows, 80 px columns, fixed header, row labels, stripes and grid. Alternate ±1 vertical wheel ticks. Each visible callback formats a label. The last frame visited 544 cells. |
| Sheet | Same logical dimensions and wheel input, first 64 rows populated with 2,048 integers, one frozen row and one frozen column. |
| Grid | Sixteen panels in four columns. Each panel holds an 8 × 8 grid of labels, 1,024 labels in total. |
| Resizing grid | Same nested layout, alternating widths of 1280 and 1120 px. |
| Nodes | 64 × 64 devices spaced 200 × 120 units apart, with 8,192 ports and 4,032 Bézier links joining horizontal neighbors. Default zoom with pointer over the editor. |
| MDI | Sixteen overlapping 360 × 230 windows in four columns, each with a label, progress indicator and button. |

## Results

The comparison isolates this UI work on top of `2749c56`. It uses the header at `4014b8e`, before integrating the separate plotting work. Each pair below gives **baseline → updated**. Geometry counts on the last frame matched in each pair.

| Case | CPU µs/frame, A | CPU µs/frame, B | Live bytes | Peak bytes | Setup allocations | Commands | Vertices | Indices |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Table | 341.07 → 326.44 | 636.57 → 587.15 | 1,409,032 → 1,040,136 | 1,409,032 → 1,040,136 | 3,598 → 3,598 | 1,031 | 15,064 | 22,590 |
| Sheet | 235.70 → 247.00 | 428.05 → 419.49 | 590,952 → 591,464 | 686,184 → 686,696 | 108 → 108 | 78 | 15,336 | 22,998 |
| Grid | 253.86 → 259.94 | 493.59 → 476.99 | 767,352 → 767,864 | 841,080 → 841,592 | 316 → 316 | 1,024 | 16,384 | 24,576 |
| Resizing grid | 284.13 → 280.09 | 527.59 → 519.99 | 767,352 → 767,864 | 841,080 → 841,592 | 316 → 316 | 1,024 | 16,384 | 24,576 |
| Nodes | 598.85 → 572.70 | 1145.46 → 1089.40 | 2,751,744 → 2,793,280 | 2,903,296 → 2,944,832 | 16,423 → 12,391 | 283 | 10,128 | 13,734 |
| MDI | 53.69 → 49.96 | 93.88 → 92.64 | 288,414 → 288,926 | 323,534 → 324,046 | 173 → 173 | 64 | 7,488 | 11,232 |

A counting allocator records requested bytes for W95, including its sheet and node models. Live bytes are sampled after the last timed frame. Peak includes setup and temporarily overlapping buffers during growth. Setup calls include 16 warm-up frames. Allocator headers, stack, executable data and driver storage are excluded. The test checks that tracked bytes return to zero after each case.

Each invocation reports the median of seven 100-frame batches timed with C `clock()`. The A and B columns each give the median of three alternating runs per revision. Repeating the experiment later with the same binaries (B) produced markedly different timings. CPU frequency scaled dynamically and other processes could run concurrently. The variation between sessions exceeded any timing differences between revisions. This experiment evaluates allocation and memory changes and establishes no general speedup.

## Reproduce

The measurements used Linux Mint 22.3 x86-64, Linux 7.0.0-44-generic, an Intel Core i7-7700K (four cores, eight threads, powersave governor), 15.5 GiB RAM and GCC 13.3.0. Run from the repository root with both revisions in the local history. Adjust the logical CPU number to one allowed by your system or omit `taskset -c 3` for unpinned runs.

```sh
for rev in 2749c56 4014b8e
do
    dir=build/ui-$rev
    mkdir -p "$dir/tests"
    git show "$rev:w95.h" > "$dir/w95.h"
    git show 4014b8e:tests/ui_bench.c > "$dir/tests/ui_bench.c"
    gcc -std=c99 -O2 -Wall -Wextra -Wpedantic -Werror "$dir/tests/ui_bench.c" -lm -o "$dir/bench"
done

for run in A1 A2 A3 B1 B2 B3
do
    for rev in 2749c56 4014b8e
    do
        taskset -c 3 "build/ui-$rev/bench" > "build/ui-$rev/run-$run.csv"
    done
done
```
