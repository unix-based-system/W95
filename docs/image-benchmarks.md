# Native image measurements

[Image guide](images.md) · [Benchmark](../tests/image_bench.c) · [Executable size harness](../tests/image_size.c)

On the 640 × 361 RGB photo from a lossless source, W95 encoded 7.35 megapixels/s as PNG and 83.16 megapixels/s as JPEG. The corresponding stb rates were 6.58 and 49.77. Both reference decoders were faster on this machine. W95 produced a 390,614-byte PNG versus 431,911 bytes for stb and 310,929 bytes for the original externally encoded PNG. The fixed Huffman encoder favors a small implementation and can leave compression gains on the table. Both JPEG outputs measured 39.35 dB at quality 90.

## Method

One local run on Linux x86-64, Intel Core i7-7700K, GCC 13.3.0 with `-std=c99 -O3`. Each implementation runs on one thread with its default CPU optimizations. W95 uses portable scalar code. The comparison used externally supplied stb_image 2.34 and stb_image_write 1.19. These headers are only included by the optional benchmarks when requested.

Each row uses a warm-up and `min(40, 3 + floor(1000000 / pixels))` timed iterations. Throughput uses process CPU time from `clock()`, including allocation and release, excluding image generation, disk I/O and quality checks. Both decoders consume the same W95-encoded bytes and return the input channel count. The table measures decoding those streams, including fixed or stored DEFLATE blocks. It does not measure progressive JPEG or dynamic DEFLATE throughput. Each encoder takes the same uncompressed pixels. The two local photo inputs are benchmarked as RGB after initial W95 decoding. They are excluded from the repository.

- PNG uses level 6 on each encoder's own scale. Every PNG output reproduced the input samples exactly.
- JPEG uses quality 90 and 4:2:0 for color. W95 writes a single component for grayscale. PSNR compares both encoders via the same W95 decoder against the source, excluding opaque alpha. Higher values indicate closer reconstruction. The fine noise in the detail case is difficult to represent with subsampled chroma.
- Memory is the peak sum of live requested heap bytes for one operation, including the output, scratch space, simultaneous growth buffers and the stb output sink. It excludes caller input, stack, internal allocator overhead and the tracking prefix. A successful `realloc` replaces the previous tracked size. This is distinct from whole-process resident memory.
- The synthetic data cover solid opaque RGBA, a grayscale pattern, an RGB gradient and a seeded RGB detail pattern. Throughput depends on machine, compiler, data, and system load. The numbers are observations from this run.

## Results

Encoding and decoding rates are megapixels per second. Peak sizes are KiB, rounded to one decimal place. Output sizes are bytes.

### PNG

| Input | Size | Codec | Encode | Decode | Encode peak | Decode peak | Output |
| --- | --- | --- | ---: | ---: | ---: | ---: | ---: |
| Flat RGBA | 256 × 256 | W95 | 32.38 | 442.31 | 454.4 | 512.3 | 2,245 |
| Flat RGBA | 256 × 256 | stb | 17.72 | 1585.55 | 387.7 | 514.2 | 2,830 |
| Gray | 511 × 377 | W95 | 111.09 | 513.21 | 386.7 | 376.7 | 2,926 |
| Gray | 511 × 377 | stb | 117.49 | 693.29 | 329.3 | 377.6 | 3,631 |
| Gradient RGB | 1280 × 720 | W95 | 40.19 | 172.03 | 2,940.9 | 5,400.8 | 23,774 |
| Gradient RGB | 1280 × 720 | stb | 31.72 | 249.86 | 2,877.6 | 5,408.2 | 34,016 |
| Detail RGB | 1024 × 768 | W95 | 7.98 | 91.65 | 8,640.9 | 4,608.8 | 2,360,744 |
| Detail RGB | 1024 × 768 | stb | 4.97 | 339.75 | 8,576.8 | 6,401.1 | 2,360,492 |
| Photo from PNG | 640 × 361 | W95 | 7.35 | 46.05 | 1,637.4 | 1,354.2 | 390,614 |
| Photo from PNG | 640 × 361 | stb | 6.58 | 55.78 | 2,745.0 | 1,357.9 | 431,911 |
| Photo from JPEG | 640 × 361 | W95 | 7.79 | 37.34 | 1,637.4 | 1,354.2 | 355,602 |
| Photo from JPEG | 640 × 361 | stb | 6.64 | 56.57 | 2,685.0 | 1,357.9 | 393,345 |

### JPEG

| Input | Size | Codec | Encode | Decode | Encode peak | Decode peak | Output | PSNR (dB) |
| --- | --- | --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Flat RGBA | 256 × 256 | W95 | 121.15 | 127.60 | 3.1 | 359.2 | 1,638 | 52.90 |
| Flat RGBA | 256 × 256 | stb | 146.12 | 521.51 | 2.0 | 370.9 | 1,638 | 52.90 |
| Gray | 511 × 377 | W95 | 192.12 | 252.65 | 48.1 | 386.7 | 25,370 | 45.87 |
| Gray | 511 × 377 | stb | 127.87 | 482.52 | 32.0 | 398.8 | 25,890 | 45.87 |
| Gradient RGB | 1280 × 720 | W95 | 122.15 | 95.59 | 96.1 | 4,059.2 | 38,171 | 50.82 |
| Gradient RGB | 1280 × 720 | stb | 113.80 | 218.07 | 64.0 | 4,071.9 | 38,171 | 50.82 |
| Detail RGB | 1024 × 768 | W95 | 49.04 | 32.66 | 768.1 | 3,464.7 | 378,278 | 24.06 |
| Detail RGB | 1024 × 768 | stb | 30.05 | 95.62 | 512.0 | 3,477.2 | 378,278 | 24.06 |
| Photo from PNG | 640 × 361 | W95 | 83.16 | 62.20 | 96.1 | 1,029.8 | 51,219 | 39.35 |
| Photo from PNG | 640 × 361 | stb | 49.77 | 129.05 | 64.0 | 1,041.9 | 51,219 | 39.35 |
| Photo from JPEG | 640 × 361 | W95 | 78.44 | 59.89 | 96.1 | 1,029.8 | 55,929 | 39.59 |
| Photo from JPEG | 640 × 361 | stb | 43.53 | 94.81 | 64.0 | 1,041.9 | 55,967 | 39.59 |

## Footprint

The complete `w95.h` grew from 1,063,036 to 1,162,201 bytes relative to `bb82571`, an increase of 99,165 bytes and 3,172 lines including the adapters. The two full external stb headers total 359,389 bytes and also cover other formats.

For a separate size comparison, a stripped command-line converter reads stdin and writes stdout. The linker removes unused sections. W95 image file wrappers are disabled, stb is configured for PNG and JPEG input with stdio wrappers disabled, and the control program copies bytes. GNU `size` reports the text column. The filesystem column measures the entire stripped executable.

| Converter | Text bytes | File bytes |
| --- | ---: | ---: |
| Copy only | 1,843 | 14,392 |
| W95 | 31,455 | 39,040 |
| stb | 48,189 | 55,568 |

## Reproduce

From the repository root, set `STB_DIR` to the directory containing the external reference headers. Leave off `-DW95_BENCH_STB -isystem "$STB_DIR"` for W95-only timing. File arguments are optional.

```sh
mkdir -p build
gcc -O3 -std=c99 -DW95_BENCH_STB -isystem "$STB_DIR" tests/image_bench.c -lm -o build/image_bench
build/image_bench
build/image_bench photo.png photo.jpg

for target in BASE W95 STB; do
    gcc -std=c99 -Os -ffunction-sections -fdata-sections -Wl,--gc-sections -s \
        -isystem "$STB_DIR" -DSIZE_"$target" tests/image_size.c -lm -o build/size_"$target"
done
size build/size_*
wc -c build/size_*
```

Run `make test-image-interop` for separate checks using Pillow to create inputs and read W95 output. Pillow 10.2 or newer exercises JPEG restart markers in the generated cases.
