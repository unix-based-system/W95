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
