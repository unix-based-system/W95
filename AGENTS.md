## C coding style

- Use four spaces for new indentation. Do not convert existing tabbed regions
  as part of an unrelated change.
- The dominant brace style is compact, on the same line: `if(condition){`,
  `for(int i = 0; i < count; ++i){`, `}else{`, `}else if(condition){`, and
  `static bool helper(void){`. Use braces for new control-flow bodies.
- Put spaces around binary/assignment operators and after commas. Keep unary
  operators tight: `!ptr`, `&value`, `++i`, `*ptr`. Follow nearby alignment in
  tables and designated initializers.
- Within functions, use blank lines to clearly separate logical blocks of all
  kinds: `if`/`else` chains, `for`, `while`, `do`/`while`, `switch`, and standalone
  scoped blocks, as well as local declaration groups and the final return.
  Keep connected parts of one construct together (`else` with its `if`, and
  the trailing `while` with its `do` block). Within a `switch`, keep consecutive
  `case`/`default` sections connected: do not insert blank lines between the end
  of one case body (including its `break` or `return`) and the next label.
  Keep shared `case` labels together as well. Blank lines may still separate
  logical blocks within an individual case body.
  Put a blank line between a declaration group and the following control-flow
  block. Consecutive simple `if` guards at the beginning of a function may stay
  connected without blank lines between them, including guards that return
  different values or expressions. Separate the guard group from the main
  function body with a blank line. Short nested declaration/use sequences may
  also stay together; do not insert a blank line mechanically between every
  statement.
- Function headers must always be on one line, regardless of length. Keep the
  return type, function name, full parameter list, and opening `{` together
  on that line. Function declarations/prototypes must also stay on one line.
  Do not wrap function headers or prototypes to meet a column limit.
- Write struct and enum definitions across multiple lines, including short
  typedefs. Attach the opening brace with no intervening space, as in
  `typedef struct{`, `typedef enum{`, or `struct tag{`. Indent each member or
  enumerator by four spaces and give it its own line. Write members of the
  same type as separate declarations. Align the closing `}` with the
  opening line and keep the typedef name and semicolon on the closing line.
- Separate each struct or enum definition and each function-pointer
  typedef from neighboring declarations with one blank line. Keep
  function-pointer typedefs and function prototypes on one line. Group
  consecutive related prototypes without blank lines. Keep `//<-----`
  comments directly above the declaration they describe. Put any separating
  blank line above the comment block.
- Avoid excessive line wrapping. Keep readable conditions and calls on one
  line, including compound `if` conditions. Wrap only when
  it materially improves readability, not merely to meet a fixed column limit.
  Apply these preferences to new or edited code without unrelated reformatting.
- Use `snake_case` for functions, locals, and most members. Preserve subsystem
  prefixes such as `utl_`, `zlib_`, `pok_`, `submap_`, `maps_`, `map_`, `snd_`,
  `gfx_`, `player_`, `widget_`, `render_`, `battle_`, and `glob_`.
- Struct typedefs generally use `s_` (`s_player`, `s_tile`); enum typedefs often
  use `e_`. Macros and enum values use uppercase names; globals generally use
  `GLOB_`. Keep established exceptions such as `render_THUNDER_SHOCK`,
  `widget_HP_bar`, and uppercase tile/input members (`BNK`, `IDX`, `UP`).
- Prefer pointer declarations like `const s_tile *restrict tile` and
  `uint8_t *dst`. Use `const` for read-only data. Add `restrict` only when callers
  satisfy its non-aliasing contract, not as a cosmetic annotation.
- Use fixed-width integers for byte data and serialized fields, `size_t` for
  sizes, and `bool` for flags. Match signedness and established sentinels;
  `-1` and `GLOB_NONE` are not interchangeable. Follow existing `0u` and `1.0f`
  suffix conventions where the type matters.
- Prefer `static` for new file-local helpers, `(void)` for functions without
  parameters, and `static inline` for small helpers where appropriate. Preserve
  existing linkage unless the task requires changing it.
- Use zero initialization, compound literals, and designated initializers as
  nearby code does. Reuse existing constants (`TXT_BUF*`, `MAX_*`, `COUNT_OF`)
  and utility functions instead of duplicating limits or logic.
- Put `/*========================================================================*/` on its own line before every
  function definition, including `void` functions, with exactly one empty line
  on each side. Place it above any comments that introduce the function. An
  existing labeled subsystem separator can serve both purposes. Apply this
  rule to definitions in C source and headers. Prototypes do not require a
  separator.
- Preserve required attribution/license notices verbatim. Apart from these
  notices and separators, comments must use `//<-----`; do not use plain `//`
  or `/* ... */` comments.
  For multiline explanations, start every line with `//<-----` rather than
  using a block comment or an unmarked continuation line.
  Write all comment prose in lowercase. Preserve the exact case of referenced
  code identifiers, literals, filenames, and case-sensitive format names.
  Explain non-obvious intent, formats, and invariants.

Representative formatting:

```c
static uint8_t map_tile_anim_frame(const s_tile *restrict tile){
    if(!tile || tile->FRM == 0u){
        return 0u;
    }

    const uint32_t ticks_per_frame = (uint32_t)tile->SPD + 1u;
    const uint32_t frame_count = (uint32_t)tile->FRM + 1u;

    return (uint8_t)((GLOB_MAP_ANIM_TICK / ticks_per_frame) % frame_count);
}
```

Representative declarations

```c
typedef enum{
    W95_LOG_DEBUG = 1u,
    W95_LOG_INFO = 2u,
    W95_LOG_WARNING = 4u,
    W95_LOG_ERROR = 8u,
    W95_LOG_ALL = 15u
} e_w95_log_level;

typedef struct{
    e_w95_log_level level;
    const char *text;
} s_w95_log_entry;

typedef s_w95_log_entry (*w95_log_fn)(int index, void *user);

typedef struct{
    const char *label;
    int width;
    bool *open;
} s_w95_tab;

//<----- call end after a successful begin.
bool w95_tabs_begin(s_w95 *ctx, const char *label, const s_w95_tab *tabs, int count, int *selected, int height);
void w95_tabs_end(s_w95 *ctx);
```

## Table widgets

- Keep the callback table usable with externally managed data and without a spreadsheet allocation. Share table painting primitives and existing input, text editor, clipboard and scrolling infrastructure when changing either view.
- Keep the spreadsheet model and UI in `w95.h`. Check permissions and validation on every user editing path. Programmatic setters operate independently of view permissions. Test model mutations and frame-by-frame interaction through the public header.

## Extended widgets

- Keep editable combo, text completion and search suggestions on the shared matcher and popup list. Return source indices through filtering and display reordering.
- Keep the standalone calendar and popup date picker on the same calendar grid. The host supplies the date used for today's highlight.
- Use the existing MDI manager for floating panels and keep restorable docking and splitter positions in application-owned state.
- Keep backend font uploads sized from `W95_FONT_WIDTH` and `W95_FONT_HEIGHT`. The UI and code editor share the embedded atlas.

## Themes and skins

- Keep widget behavior, focus, layout and hit testing independent of appearance. Resolve semantic colors, dimensions and type roles through the context. Keep built-in theme IDs in preset definitions and application selection code.
- Use shared frame, box, focus, content, clipping and measurement helpers. Submit each ID once and reuse it for measurement, interaction and paint. Keep the default painter available when an optional skin declines to draw.
- Define editable style fields in the typed property table with units, valid ranges and inherited defaults. Keep callbacks, pointers, font handles and application data out of theme files. Store measurements in logical units and apply device scaling once.
- Preserve explicit data colors, scalar mappings, camera and view state across theme changes. Pair each successful style push with a pop in the same scope. Document new role fallbacks and the parts a skin owns.
- Test new appearance options and interaction through the public header. Cover the default Classic drawing, keyboard behavior, nested overrides, clipping and other themes using `make test-styles` and the relevant gallery smoke tests.

## Performance and rendering

- Compare the same benchmark source, input, compiler settings and rendering
  options against both headers. Separate fresh CPU renders, cache hits, backend
  submission and presentation. Check output and warm allocations alongside time.
- Bound work in screen space before narrowing coordinates to integers. Include
  stroke and marker extent in conservative rejection. Preserve the general
  clipping path for intersecting planes, depth ties and picking.
- Keep scientific inputs, measurements and exports independent of display
  reduction. Reuse projections only while the data, transform and camera are
  valid. Respect revision zero for mutable sources and exercise invalidation.
- Keep timing in the host and instrumentation behind `W95_DIAGNOSTICS`. Run
  `make bench-zoom` for scene changes and the relevant UI, plot, image or
  engineering benchmarks for shared paths. Test extreme coordinates, nested
  clips and all affected presentation paths through the public header.
