# Font costs

[The benchmark](../tests/font_bench.c) uses only public calls. It compares the header at `5989ba7` with the updated library and a build defining `W95_NO_TRUETYPE`. The two embedded cases use identical calls and input. The custom cases use the original [W95 Symbols](../demos/demo_symbols.h) fixture so no font installation, file access or network access affects the test.

## Scope

- **Startup** measures a complete `w95_create` and `w95_destroy` cycle. The custom cases also register the 3,520-byte array with `W95_FONT_BORROW` and select it at 18 px. The separate atlas measurement expands the static UI and source fonts into the same reusable 131,072-byte caller buffer on each iteration. Applications normally do this once per renderer.
- **Frame time** covers `w95_begin_frame` through `w95_end_frame` and a draw-list check. Each frame centers 24 lines of the same capital letters, digits, spaces, kerning pairs and a composite Á in a 1280 × 720 client. Each line is measured and drawn. The custom cases use 18 px throughout or alternate 14, 18 and 24 px with a push and pop per row. The default cache, 1× pixel scale and four vertical raster samples are used.
- **Cold** is the first frame in a fresh context. It includes draw-buffer growth and any demand rasterization. **Warm** uses a single context after eight untimed frames. These are CPU timings for building a draw list. They exclude driver uploads, GPU rendering, presentation and process startup.
- **Bytes** come from `w95_memory_used` after setup and after steady rendering, including retained draw buffers. The cache column is the subset reported by `w95_font_stats().bytes` for alpha pages and the glyph hash table. The measurements exclude the borrowed array, static atlas, allocator bookkeeping, GPU resources and temporary allocations already freed. A counting allocator records W95 allocation calls during the 900 warm frames.

## Results

Linux x86-64, Intel Core i7-7700K, GCC 15.2.0, logical CPU 3, powersave frequency governor. Each executable reports the median of nine batches timed with C `clock()`. Each batch has 5,000 setup/teardown pairs, 128 static atlas decodes, 16 cold frames or 100 warm frames. Each cell below gives the median of three alternating runs. Frequency changes and other processes affect timings, particularly the shortest operations.

| Configuration | Setup + teardown, µs | First frame, µs | Warm frame, µs | Ready bytes | Live bytes | Cache bytes | Cached glyphs |
|---|---:|---:|---:|---:|---:|---:|---:|
| Baseline embedded | 0.461 | 54.94 | 28.69 | 25,168 | 223,312 | 0 | 0 |
| Updated embedded | 0.472 | 53.06 | 27.01 | 25,200 | 223,344 | 0 | 0 |
| Embedded with `W95_NO_TRUETYPE` | 0.470 | 54.69 | 27.05 | 25,200 | 223,344 | 0 | 0 |
| W95 Symbols 18 px | 0.917 | 406.31 | 160.68 | 26,016 | 294,304 | 68,096 | 38 |
| W95 Symbols 14, 18 and 24 px | 0.914 | 874.25 | 162.19 | 26,016 | 303,008 | 75,776 | 114 |

Static atlas decoding took 41.15 µs on the baseline, 41.57 µs on the updated build and 41.12 µs with TrueType disabled. The default context grew by 32 bytes. All five cases produced one command and 4,128 vertices per frame and made zero W95 allocator calls during the warm frames. The custom cases cached each distinct glyph once per size, including a space with no bitmap. Both fit in a single 256 × 256 alpha page. Warm rendering still pays for Unicode lookup, pair kerning, floating-point placement and cache lookup. These numbers characterize this particular draw list and small fixture. A large CJK font, a different size distribution or more complex contours can change both load and rendering costs.

### Binary footprint

The size comparison links the entire C99 implementation object to an identical empty `main`, then strips the executable. It includes the other W95 extensions in this revision, including stock art. The demo, benchmark fixture, OpenGL/GLFW backends and optional link-time dead-code elimination are excluded.

| Build | GNU size text | Data | BSS | ELF file bytes |
|---|---:|---:|---:|---:|
| Baseline | 855,216 | 3,288 | 8 | 866,512 |
| Updated | 931,919 | 3,312 | 8 | 944,336 |
| Updated with `W95_NO_TRUETYPE` | 915,992 | 3,304 | 8 | 927,952 |

The full executable grew by 77,824 bytes (9.0%). Disabling TrueType saved 16,384 file bytes on this toolchain. ELF alignment and link options affect the exact differences.

## Reproduce

Run from the repository root with the baseline revision in local history. Use a permitted CPU number or omit `taskset` for unpinned runs. The benchmark and the library compile in separate translation units to keep the workload identical across headers.

```sh
set -eu
for mode in before after small
do
    dir=build/bench-fonts/$mode
    mkdir -p "$dir"
    flags="-std=c99 -O2 -Wall -Wextra -Wpedantic -Werror -DNDEBUG"
    if test "$mode" = before
    then
        git show 5989ba7:w95.h > "$dir/w95.h"
    else
        cp w95.h "$dir/w95.h"
    fi
    if test "$mode" = small
    then
        flags="$flags -DW95_NO_TRUETYPE"
    fi
    gcc $flags -DW95_IMPLEMENTATION -x c -c "$dir/w95.h" -o "$dir/w95.o"
    echo 'int main(void){return 0;}' | gcc $flags -s "$dir/w95.o" -x c - -lm -o "$dir/size"
    size "$dir/size"
    wc -c "$dir/size"
    gcc $flags -I"$dir" tests/font_bench.c "$dir/w95.o" -lm -o "$dir/bench"
done

for pass in 1 2 3
do
    for mode in before after small
    do
        dir=build/bench-fonts/$mode
        taskset -c 3 "$dir/bench" | tee "$dir/run-$pass.csv"
    done
done
```
