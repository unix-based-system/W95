# Theme files and the style editor

A theme file stores an unscaled W95 style. It can describe every editable property or just a few changes to a built-in theme. The reader runs entirely on a caller-supplied byte buffer. Applications decide where to store the text and when to apply it.

## Try a custom theme

Choose **View → Style editor** in Desktop Explorer or launch `build/demo --styles`. On **Import / export**, paste the following INI into the text field and choose **Load INI**.

```ini
[theme]
version = 1
name = Harbor
base = Modern Dark
accent = #55C4B4

[Colors]
button = #31434F
button_hover = #3D5564
button_active = #233641
title = #203745

[Borders]
button_radius = 7
window_shadows = true

[Spacing]
frame_padding = 10, 4

[Typography]
ui_size = 15

[Plots]
series_1 = #55C4B4
series_2 = #F6B36A
plot_thickness = 2.25
```

The desktop takes the new colors and dimensions immediately. The editor uses a built-in style for its own controls so that you can still fix a low-contrast or transparent theme. **Register** adds a named copy to the current context. To keep it for another session, save or copy the text.

### Edit and preview

1. Choose a starting theme from the toolbar. **Duplicate** creates and selects a separate registered copy. The DPI selector changes the demo scale from 75% to 200% in 25-point steps. Scale stays outside the saved style.
2. On **Properties**, use the section list to find colors, geometry, borders and bevels, spacing, typography, icons, appearance, plots or visualization. Choose **All properties** to search across sections. The search matches part of a property name regardless of case.
3. Pick **Accent** to update related highlights and contrast colors together. Use individual property rows for independent overrides. The color picker edits RGBA channels. Pair controls show horizontal then vertical values. The slider and stepper for a floating-point property edit the same value.
4. Try the switches, input selector, gain slider and plot under **Live preview**. **Custom switch and slider skins** temporarily replaces two painters in the sample. Turn it off to inspect the built-in checkbox and slider. Narrow windows put the preview on its own tab.
5. Turn on **Modified only** to review differences from the selected preset. **Reset** on a row restores one property. **Reset section** restores the whole category, including rows hidden by search. **Reset all** restores the selected preset. **Undo** and **Redo** revisit up to 20 style snapshots. Dragging a slider records one edit. Selecting a different theme outside the editor starts a fresh history.

### Save, share and restore

| Control | Result |
| --- | --- |
| **Full INI** | Replace the text with every serializable property of the current style. |
| **Changes** | Write only differences from **Compare with**. Changing the comparison base leaves the edited values in place. |
| **C code** | Write a C99 function returning the resolved style. Place it after the `w95.h` include and call `custom_theme()`. |
| **Load INI** | Parse the text field. A failed parse reports a line number and leaves the current theme intact. |
| **Open INI** | In the native demo, load an INI file from the path field and put its text into the editor. |
| **Save text** | In the native demo, write the current text field to that path. Choose an export format first. If a file exists, choose **Replace** to confirm. |

For a clipboard round trip, click in the text field, press Ctrl+A and Ctrl+C, and save the text in a UTF-8 editor. To restore it, select the existing field contents, paste with Ctrl+V and choose **Load INI**. Clipboard support follows the host platform. Native paths are relative to the process working directory unless an absolute path is given. The demo accepts up to 32,767 bytes of theme text. Use a separate filename for C output, such as `harbor.h`. Native saves write directly to the chosen path. An interrupted write can leave an incomplete file. The browser build uses the text field and clipboard only.

## Version 1 format

Use UTF-8 text with LF or CRLF line endings. A UTF-8 byte order mark is optional. Blank lines and lines beginning with `;` or `#` after indentation are ignored. Spaces and tabs around section names, keys, values and the equals sign are trimmed. Use one assignment per line. Inline comments and quoted escapes have no special meaning.

Start with a single `[theme]` section. Only `version = 1` is required. Each recognized key may occur once.

| Header key | Meaning |
| --- | --- |
| `name` | Optional display name up to 63 bytes. Defaults to `Custom theme`. |
| `base` | Exact built-in name returned by `w95_theme_name`. Defaults to `Windows 95 Classic`. |
| `accent` | Optional linked accent. Applies `w95_theme_accent` before individual overrides. Requires a nonzero alpha and resolves to opaque. |

The supported bases are **Windows 95 Classic**, **Windows 95 Dark**, **Windows 2000 Classic**, **Modern Dark** and **Modern Light**. The loader takes fresh defaults from `w95_theme_defaults`, so current context metrics and temporary style overrides cannot change the result.

Each remaining section uses the group from `w95_style_property(key)->group`. The first letter may be lowercase. Property names are case-sensitive and use the exact metadata name. Unknown section/key combinations are ignored for forward compatibility. Recognized properties still have to be valid. A different file version, duplicate recognized key, malformed assignment, missing section, embedded NUL or out-of-range value rejects the file.

| Property kind | Syntax |
| --- | --- |
| Color | `#RRGGBB` or `#RRGGBBAA`. Omitted alpha means opaque. The value `#00000000` preserves the zero fallback on roles that inherit their color. |
| Integer | Signed decimal, including a render mode or alignment index when applicable. |
| Pair | Two signed decimal integers separated by a comma, such as `8, 4`. A component of `-1` inherits a default where the property permits it. |
| Boolean | `true`, `false`, `1` or `0`. |
| Float | Finite decimal with a period and optional exponent. File syntax stays the same across numeric locales. |

In `[Appearance]`, `reduce_motion = true` snaps Studio transitions to their targets and disables motion in the activity indicator. The default is false. Load the [high contrast example](themes/high-contrast.ini) to preview this alongside stronger focus indicators.

In `[Appearance]`, `check_mode` accepts 0 (Classic), 1 (Flat) or 2 (Switch). `scrollbar_mode` accepts 0 (Classic) or 1 (Slim). `title_mode` accepts 0 (Classic) or 1 (Center).

An individual `accent` in `[Colors]` changes only that color role. A linked accent in `[theme]` supplies the related roles first, so an explicit `focus` or `selection` still wins. Export writes the resolved values and preserves these individual overrides.

Iterate keys from zero through `W95_STYLE_COUNT - 1` for current names, kinds and inclusive numeric ranges. The editor and importer use the same validated `w95_style_write` API. Input is limited to 1 MiB, section names to 63 bytes and physical lines to 255 bytes excluding LF. The loader never follows paths or interprets executable text.

## Use the public API

```c
s_w95_theme_file theme = {.base = W95_THEME_MODERN_LIGHT, .name = "Survey"};
char text[32768];
char error[128];

if(w95_theme_defaults(theme.base, &theme.style)){
    w95_theme_accent(&theme.style, 0x167964ffu);
    theme.style.frame_padding = (s_w95_pair){8, 4};
    size_t bytes = w95_theme_export(ctx, &theme, W95_THEME_DELTA, text, sizeof(text));

    if(bytes && bytes < sizeof(text)){
        s_w95_theme_file loaded;

        if(w95_theme_import(ctx, text, bytes, &loaded, error, sizeof(error))){
            int id = w95_theme_add(ctx, loaded.name, "Survey tools", &loaded.style);

            if(id >= 0){
                w95_theme_apply(ctx, id);
            }
        }
    }
}
```

`w95_theme_export` accepts `W95_THEME_INI`, `W95_THEME_DELTA` or `W95_THEME_C`. Pass `NULL, 0` to measure the required bytes excluding the terminator. Reserve one extra byte. A short destination returns the required length and clears its first byte when available. Invalid input returns zero. The optional error buffer passed to `w95_theme_import` is cleared on success. Pass the exact input length excluding any terminating NUL.

`w95_style_equal(a, b, key)` compares a single property by value and returns false for invalid inputs. Use it to implement a reset button or highlight changed values. `w95_style_apply` applies a style directly and retains the current preset ID. Use `w95_theme_add` and `w95_theme_apply` when you want a separate named entry.

## Scope and limits

The editor is a reusable demo panel in `demos/demo_style.h`. It depends on the demo row helper, stores state in its W95 context and expects the host to apply DPI changes. The compact preview concentrates on controls and a live plot. Open the Widget Gallery, Plot Gallery and Engineering windows alongside it to inspect more complex surfaces with the active style.

Undo and redo restore the working style and selected ID. Existing registrations and saved files remain in place. The file format supports one built-in base per document. Re-exporting drops comments and unknown keys, and C output is for embedding only.

The serialized properties include typography sizes, spacing, visualization defaults and categorical series colors. Reattach application font handles, callback skins and user pointers after loading. The format does not capture registry IDs, UI state, scientific data or application-owned resources. The generated C uses public property keys and values and contains no user-supplied strings.

See [the editor source](../demos/demo_style.h), [round-trip tests](../tests/theme_io.c), [editor interaction tests](../tests/style_editor.c) and [theme guide](themes.md).
