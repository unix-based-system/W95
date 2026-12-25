# PNG and JPEG in W95

[Run the image gallery](https://unix-based-system.github.io/W95/?images) · [API reference](../API.md#native-images) · [Measurements](image-benchmarks.md) · [Gallery code](../demos/widgets/demo_widget_images.h)

For calibrated data, see [scientific image export](scientific-image.md#export-choices). Choose between native samples, a mapped viewport and a framebuffer capture with overlays. For backend-managed viewport textures, see the [surface callback](visualization.md#custom-renderer-contract).

Copy `w95.h` and compile the implementation once as C99. The codecs work without a window or GUI context. They use the existing allocator callbacks and require only the standard C and math libraries. C++ callers can include the declarations directly and link the C object.

```c
#define W95_IMPLEMENTATION
#include "w95.h"
```

To use the combined adapter in the examples below, also define `W95_GLFW_OPENGL` before including the header in both the implementation and callers. The standalone `W95_OPENGL` adapter offers equivalent texture and capture functions.

## Try a local image

Use **Open image…** in the toolbar or File menu, or **Load PNG/JPEG…** in the gallery. The native dialog starts in the working directory. Double-click a folder, use **Up** to go to its parent, or switch to **Details**. It remembers the last folder for this session and shows visible directories and PNG and JPEG files. It skips dot-prefixed entries, names longer than 255 bytes and paths longer than 4,095 bytes.

In the browser, the system file chooser passes the selected bytes to the same W95 decoder entirely on your device. Canceling or choosing a corrupt image preserves the previous preview. The selected filename appears next to the load button. **Output format** controls the preview and export independently of the input format.

W95 embeds the [desktop icon sheet](../assets/demo-icons.png) in its single header. The OpenGL renderer uploads it once and the demo shares that texture with file dialogs. The first band holds the original 32, 24 and 16 pixel images. Four more bands contain the new command icons. Use the public atlas dimensions and [stock icon API](icons.md#atlas-backends-and-origin) to select a variant. Builds without PNG decoding use the indexed artwork at the same atlas coordinates.

## Load and display an icon or photo

Both `.jpg` and `.jpeg` work. W95 recognizes the signature even when the file has no extension. Load once while the application's OpenGL context is current.

```c
/*========================================================================*/

static s_w95_image load_texture(s_w95_glfw *backend, const char *path, const char **error){
    s_w95_bitmap bitmap = {0};

    if(!w95_image_load(path, &bitmap, NULL, error)){
        return (s_w95_image){0};
    }

    s_w95_image image = w95_glfw_image(backend, &bitmap);
    w95_bitmap_free(&bitmap);

    return image;
}
```

```c
const char *error = NULL;
s_w95_image icon = load_texture(backend, "open.png", &error);

if(!icon.texture){
    fprintf(stderr, "%s\n", error ? error : w95_error(ctx));
}

s_w95_image photo = load_texture(backend, "view.jpeg", &error);

if(!photo.texture){
    fprintf(stderr, "%s\n", error ? error : w95_error(ctx));
}
```

During UI submission, place these inside a visible window or table cell.

```c
if(icon.texture && w95_image_button(ctx, "Open", icon)){
    show_photo = true;
}

if(show_photo && photo.texture){
    w95_image_label(ctx, photo, "View", W95_CENTER, 0);
}
```

The returned `s_w95_image` uses the whole texture. Reuse it for toolbar tools, icon views, file dialogs, bitmap combos, spreadsheet cell images and `w95_plot_image`. Adjust the logical width and height in a copy to display a smaller icon. For direct drawing, use `w95_picture` with the same texture and UVs. Append a final `true` to `w95_picture_filtered` to request bilinear sampling. The [shared content API](icons.md) handles image sizing and text placement. Custom renderers can request `options.channels = 4` for tightly packed RGBA8.

Once all queued drawing using the textures has finished, release them before destroying the renderer.

```c
w95_glfw_delete_texture(backend, icon.texture);
w95_glfw_delete_texture(backend, photo.texture);
```

## Inspect an embedded resource and encode to memory

`resource` is a pointer to the original encoded bytes and `length` is their exact byte count. A probe reads through the PNG header and any palette or transparency information before image data, or through the JPEG frame header. It skips pixel reconstruction. A successful probe alone cannot establish that the remaining stream is complete.

```c
s_w95_image_info info;
s_w95_bitmap bitmap = {0};
s_w95_image_buffer encoded = {0};
s_w95_image_options options = w95_image_defaults();
const char *error = NULL;
options.keep_16 = true;

if(w95_image_probe(resource, length, &info, &options, &error) &&
   w95_image_decode(resource, length, &bitmap, &options, &error) &&
   w95_image_encode(W95_IMAGE_PNG, &bitmap, &encoded, &options, &error)){
    printf("%d x %d, %d channels, %zu PNG bytes\n", info.width, info.height, bitmap.channels, encoded.size);
    //<----- consume encoded.data here, or retain the buffer until the consumer finishes.
}else{
    fprintf(stderr, "%s\n", error);
}

w95_image_buffer_free(&encoded);
w95_bitmap_free(&bitmap);
```

## Convert files in either direction

The [complete command-line example](../tests/image_tool.c) accepts an input path, an output path and a format. The format argument selects the encoder. Saving opens the output for replacement after encoding succeeds. A write failure can leave a partial file, so use a separate path for valuable originals.

```sh
make build/image-tool
build/image-tool icon.png flattened.jpg jpeg
build/image-tool photo.jpg photo.png png
```

To change JPEG settings in an application, start from the defaults.

```c
s_w95_image_options options = w95_image_defaults();
options.jpeg_quality = 95;
options.subsampling = W95_JPEG_444;
options.background = W95_RGBA(36, 48, 64, 255);
const char *error = NULL;

if(!w95_image_save("preview.jpg", W95_IMAGE_JPEG, &bitmap, &options, &error)){
    fprintf(stderr, "%s\n", error);
}
```

## Save the framebuffer as PNG

Call after rendering, before swapping buffers. Capture reads the current read framebuffer in physical pixels. For a custom multisample framebuffer, resolve it to a readable single-sample color buffer first. Check for any outstanding OpenGL errors before capture. The function calls `glGetError` once after restoring pixel-pack state and treats a pending error as failure.

```c
w95_glfw_render(backend);

if(save_screenshot){
    s_w95_bitmap frame = {0};
    const char *error = NULL;

    if(!w95_glfw_capture(backend, &frame, NULL, &error) ||
       !w95_image_save("desktop.png", W95_IMAGE_PNG, &frame, NULL, &error)){
        fprintf(stderr, "%s\n", error);
    }

    w95_bitmap_free(&frame);
    save_screenshot = false;
}

glfwSwapBuffers(window);
```

Standalone OpenGL callers pass physical dimensions to `w95_gl_capture(renderer, width, height, &frame, NULL, &error)`. Capture returns top-down RGBA8 including the framebuffer's alpha bytes. The browser demo turns encoded bytes into a download using a Blob. W95's current clipboard callbacks carry text only.

## Save an individual plot

In the [live Plot Gallery](https://unix-based-system.github.io/W95/?scene), click **Save PNG** or **Save JPEG**. The browser offers a download and the desktop demo creates `w95-plot.png` or `w95-plot.jpg` in the working directory. Move an existing file before saving again on desktop. For pages with multiple plots the buttons capture the last submitted plot. Single-example pages omit the save row in workspaces shorter than 420 logical pixels.

Call `w95_plot_bounds(ctx)` just after the target `w95_plot_end(ctx)`. This returns a copy of the full widget rectangle in logical pixels, including its title and local legend. A null context returns a zero rectangle. Read the bounds before a subsequent plot replaces them. For the inner drawing rectangle use `w95_plot_area(ctx)`. Save the rectangle by value through the frame.

After drawing the frame and before swapping, pass that rectangle to `w95_plot_encode(frame, bounds, scale, format, out, options, error)`. A capture from any backend works. This example assumes the same positive integer pixel scale on both axes.

```c
s_w95_bitmap frame = {0};
s_w95_image_buffer encoded = {0};
const char *error = NULL;

if(w95_glfw_capture(backend, &frame, NULL, &error) &&
   w95_plot_encode(&frame, bounds, scale, W95_IMAGE_PNG, &encoded, NULL, &error)){
    save_bytes(encoded.data, encoded.size);
}

w95_image_buffer_free(&encoded);
w95_bitmap_free(&frame);
```

Here `save_bytes` is an application function that consumes the bytes during the call. The [desktop and web demo](../demos/demo.c) uses the image gallery's file and download adapters.

- `frame` borrows a top-down RGBA8 bitmap with valid byte stride and size. The complete nonempty `bounds` rectangle multiplied by `scale` must fit in the frame. The scale converts units. It does no resampling.
- `format` selects `W95_IMAGE_PNG` or `W95_IMAGE_JPEG`. The encoder reads the original rows directly. Supply optional codec settings in `options` or pass null for defaults. PNG retains captured alpha. JPEG composites against the configured background.
- Success returns true and gives the caller an owned buffer in the required fresh `out` destination. Free it with `w95_image_buffer_free`. Invalid arguments, disabled codecs and encoding failures return false, clear a supplied output and provide a static diagnostic if `error` is supplied. The caller owns the source and may release it on return. `W95_NO_IMAGES` omits this encoder, while the bounds query remains available.

A crop contains exactly the pixels drawn, including any overlapping windows, menus and highlights. Use a dedicated unobscured frame for clean output. Scope a style around submission, set `W95_PLOT_NO_LEGEND` and choose the scene's `hide_axes`, `hide_text` and `hide_tooltip` flags as needed. For a transparent or higher-resolution **geometry-only** image, use [direct scene rendering](plots3d.md#direct-rendering-and-presentation) into arrays of the requested size with background zero. Wrap the RGBA array as a borrowed bitmap and pass it to `w95_image_encode`. Rendering at another aspect ratio changes the framing. See [source data and mesh export](geometry-export.md) for CSV and OBJ.

## Pixels and ownership

- `s_w95_image_info` reports `format`, `width`, `height`, file `depth` in bits per sample, `source_channels` in the file and `channels` after palette, transparency or CMYK expansion. A palette index counts as one source channel. The probe describes default decoding before any forced channel count.
- `s_w95_bitmap` holds CPU pixels. Rows start at the top left. Channels are interleaved gray, gray-alpha, RGB or RGBA in that byte or sample order. Alpha is straight. Row starts are `pixels + y * stride`. Decoded rows are tightly packed. By default sub-byte and 16-bit samples become 8-bit values. `keep_16` retains 16-bit PNG samples in native byte order.
- To encode your own pixels, initialize `pixels`, `width`, `height`, `channels`, `depth` (8 or 16), `stride` and `size`. Stride and accessible size are bytes. Row padding is allowed. The minimum accessible size is `(height - 1) * stride + width * channels * (depth / 8)`. Leave the bitmap allocator zero for borrowed pixels. Callers must supply valid, live pointers and accurate lengths.
- Use fresh output structs for each call. Free any prior result before reusing its destination. On failure, image functions clear their outputs and optionally return a static error message through `const char **error`. Success clears that error pointer. Check `w95_error(ctx)` for texture upload failures. A zero texture is invalid.
- Call `w95_bitmap_free` or `w95_image_buffer_free` on the original owned result. Both clear the struct, so calling them again on that struct is safe. Copies share the allocation. Avoid freeing two copies or calling `free` directly on the data. A successful upload is independent of the CPU bitmap.
- Independent codec calls share no mutable codec state. For custom allocation, supply both `options.allocator.alloc` and `options.allocator.free` with malloc-compatible alignment. Keep the allocator's user data alive until the last result is freed. Use a thread-safe allocator if sharing one between threads. Renderer and UI calls follow the ordinary context and thread rules.

## Options and limits

Pass `NULL` for defaults or start from `w95_image_defaults()`. An all-zero options struct has invalid limits.

| Option | Default | Effect |
| --- | --- | --- |
| `max_width`, `max_height` | 32,768 each | Each dimension must be positive and within its own limit. |
| `max_pixels` | 67,108,864 | Bounds the width times height before allocating pixel storage. |
| `max_bytes` | 256 MiB | Limits compressed input length and the sum of live codec allocations for each operation, including scratch space, allocation headers, growth and output. |
| `channels` | 0 | Choose the natural decoded format or force 1 through 4 channels. Dropping alpha during decode keeps the color samples. |
| `keep_16` | false | Preserve 16-bit PNG precision. JPEG and GPU uploads use the high byte. |
| `png_level` | 6 | 0 stores unfiltered rows. Levels 1–9 use adaptive filtering and increasing match search effort. |
| `jpeg_quality` | 90 | 1–100. Even quality 100 uses lossy coding. |
| `subsampling` | `W95_JPEG_420` | Choose `W95_JPEG_444` for full chroma, `W95_JPEG_422` for half horizontal or `W95_JPEG_420` for half horizontal and vertical resolution. |
| `background` | opaque white | JPEG composites straight alpha against this color's RGB components in sample space, ignoring the background alpha. |

The file helpers use standard binary I/O and read a seekable input into one bounded allocation, including for probes. That buffer counts toward the allocation limit. Caller-owned memory inputs are checked for length separately and remain borrowed. PNG keeps filtered scanlines during reconstruction. Progressive JPEG needs coefficient storage. These temporary allocations can make the memory limit apply before the pixel limit. Capture always returns four channels. GPU uploads use the renderer's allocator and default dimension limits, and must fit the device's texture limit.

## Format support

| Format | Read | Write |
| --- | --- | --- |
| PNG | Grayscale 1/2/4/8/16, indexed 1/2/4/8, RGB, gray-alpha and RGBA 8/16. Palette and color-key transparency, Adam7, all five filters, consecutive IDAT chunks, stored, fixed and dynamic DEFLATE, CRC-32 and Adler-32 checks. | Non-interlaced gray, gray-alpha, RGB or RGBA at 8 or 16 bits. LZ77 with fixed Huffman coding and stored-block fallback. Exact sample preservation at matching depth and channels. |
| JPEG | 8-bit Huffman DCT sequential and progressive scans, grayscale, RGB, YCbCr, conventional and Adobe CMYK, Adobe YCCK, restart markers and byte stuffing. Common 4:4:4, 4:2:2 and 4:2:0 sampling. | Baseline JFIF, grayscale or YCbCr. Gray-alpha on a colored background produces a color JPEG. |

APNG yields its default static image. PNG writers expand indexed and sub-byte images. Ancillary metadata and JPEG application segments such as EXIF are skipped. The codecs do not rotate pixels from EXIF, perform ICC or gamma correction, or copy metadata to the output. CMYK conversion uses sample arithmetic and can differ from a color-managed workflow. Uncommon sampling ratios use nearest samples. Unsupported JPEG processes include arithmetic coding, lossless, hierarchical, deferred-height and 12-bit images. Progressive JPEG writing and animation playback are outside the supported formats.

## Removing features

Define these before inclusion, consistently across translation units.

| Macro | Effect |
| --- | --- |
| `W95_NO_IMAGES` | Remove codecs, CPU bitmap helpers, texture adapters and capture. Existing texture-backed widgets and raw RGBA upload remain available. |
| `W95_NO_PNG_DECODE`, `W95_NO_JPEG_DECODE` | Omit the corresponding decoder and its probe. |
| `W95_NO_PNG_ENCODE`, `W95_NO_JPEG_ENCODE` | Omit the corresponding encoder. |
| `W95_NO_IMAGE_FILES` | Remove image file functions while retaining the memory API. |

The shared entry points report a disabled codec explicitly. For example, a memory-only PNG viewer can define `W95_NO_IMAGE_FILES`, `W95_NO_PNG_ENCODE`, `W95_NO_JPEG_DECODE` and `W95_NO_JPEG_ENCODE`.

## Standards and licensing

The implementation in `w95.h` is original C under the project's [MIT license](../LICENSE). The format references are the [PNG specification](https://www.w3.org/TR/png-3/), [zlib framing](https://www.rfc-editor.org/rfc/rfc1950.html), [DEFLATE](https://www.rfc-editor.org/rfc/rfc1951.html) and [ITU-T T.81](https://www.w3.org/Graphics/JPEG/itu-t81.pdf), including the example JPEG tables in Annex K. External reference codecs are optional development tools and are distributed separately under their own licenses. Applications remain responsible for the rights to the images they distribute.
