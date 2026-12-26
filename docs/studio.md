# Studio controls

These controls use the ordinary frame, layout, clipping and focus APIs. Define
`W95_NO_STUDIO` in every translation unit to omit the optional widgets and
models. The appearance setting `reduce_motion` remains available to the existing
`w95_activity` indicator. The host still controls frame scheduling.

## Motion and layout

Keep one zero-initialized `s_w95_transition` per independent scalar. The first
call adopts its target. A changed target starts a new transition at the value
of the previous curve at the current input time. Durations use seconds and are
latched on retargeting. Zero duration, a backwards jump past the start or
`W95_STYLE_REDUCE_MOTION` snaps to the target. Check `running` after the call
to decide whether another frame is needed. No per-frame timer or array of
animations runs behind the scenes.

```c
double t = w95_transition(ctx, &channel, expanded ? 1 : 0, .18, W95_EASE_IN_OUT);
s_w95_color ink = w95_transition_color(w95_style(ctx)->text, w95_style(ctx)->link, t);
w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = (int)(120 * t), .policy = W95_SIZE_FIXED}});
w95_label_ex(ctx, description, W95_LEFT, ink, 0, true);
```

Other easing choices are linear, quadratic in and quadratic out. Color blending
uses straight RGBA channels with 1/256 weight precision. Interpolate position,
scroll offsets, size, hover opacity and selection colors with separate channels
or one common fraction. Keep the target position separate from its display
value. Use a scoped `w95_push_int(ctx, W95_STYLE_REDUCE_MOTION, 1)` for a subtree
and pop on success. Built-in themes start with reduced motion off.

- `w95_segments` uses toggle painting and radio keyboard navigation for a
  horizontal control or a vertical navigation rail. Keep the selected integer
  at a stable address. The return value reports a selection change.
- `w95_multi_combo` presents the existing virtual checklist in a combo popup.
  Set `current` to -1 initially. Click check marks or press Space to toggle.
  Enter or Escape dismisses the list. Checks apply immediately. The return
  value reports a check or cursor change. Existing combo skins own the closed
  field and arrow. The caption reports checked and total items.
- Use `w95_responsive_grid(ctx, minimum_width, max_columns)` at the start of
  a panel to adapt the active layout to the available logical width. Each
  `w95_metric_card` consumes one cell. The value uses heading typography and
  the link ink, falling back to text. The caption can be null.
  `w95_skeleton` reserves a font line with a placeholder of fractional width.
- Supply oldest-first, caller-owned `s_w95_notice` records to
  `w95_notification_center` for a virtual list and unread badge. Changing
  selection marks the message read. Call `w95_toasts` at desktop scope for a
  click-through stack of the latest unread messages, up to the supplied limit.
  `until` uses absolute input time. Zero keeps a notice visible until read.
  The host owns retention, strings and expiry scheduling.
- Existing `w95_checkbox` supports switch painting via
  `W95_STYLE_CHECK_MODE` set to `W95_CHECK_SWITCH`. Use `w95_toolbox` for
  accordion panels or independent collapsible groups, `w95_toggle` and
  `w95_content_toggle` for selectable tags, `w95_panel_begin` for custom
  card contents, and `w95_breadcrumb_bar`, `w95_toolbar`, `w95_search_field`,
  `w95_status`, `w95_progress` and `w95_activity` for their usual roles.

## Guided forms

`w95_wizard` accepts a borrowed step array, the address of the active source
index and a user pointer. A step has a title, optional content callback and
optional validator. Set `hidden` each frame for conditional steps. Optional
steps offer Skip. A review step can use the same content callback to render
the accumulated draft. Save the index alongside that draft to pause and
restore a workflow. Hidden or invalid restored indices restart at the first
visible step. A workflow with no visible step returns `W95_WIZARD_INVALID`.

`w95_wizard_move` provides the same navigation without drawing. Request
`W95_WIZARD_NEXT` to validate and move forward. The final Next reports
`W95_WIZARD_FINISH`. A failed validator or an illegal skip reports
`W95_WIZARD_INVALID` without advancing. Back, Skip and Cancel bypass validation.
Cancel leaves the draft intact. Applications decide when to persist or
discard it and how to explain a validation failure.
