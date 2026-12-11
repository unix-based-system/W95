# Changelog

## Unreleased

- Widget geometry now comes from hierarchical grid, horizontal box and vertical box layouts. Widget calls use intrinsic size hints, optional per-axis constraints and the active client. This is a breaking change for applications using the former positioning calls or passing widget frame dimensions. [Layout guide](docs/layout.md)

- Added an interactive WebAssembly build of Desktop Explorer, including both galleries, with a WebGL 2 renderer and automatic GitHub Pages deployment. [Live demo](https://unix-based-system.github.io/W95/) · [Local build](README.md#run-the-demo-in-a-browser)
- Bulk spreadsheet edits compact stored cells in batches. The sheet indexes formatting and visibility rules, and numeric cells can round-trip finite subnormal values.
- Long log messages stop painting at the clip edge. Wrapped labels use the same tab stops as text measurement and drawing.
- Local source edits reuse cached line layout. Zoomed heatmaps visit visible grid cells and derive automatic colors from the declared grid. Histograms reuse bin counts between fitting and drawing, and hidden statistical plots skip clearing unused result data.
- Updated tab close buttons and search clear buttons with beveled Windows 95 styling and pressed-state feedback.

- Added a multi-column project tree, a column browser, checklists and virtual lists. Tree nodes retain their IDs during sorting and filtering by expansion. Variable-height lists accept a cumulative-height callback. [Hierarchy and list API](docs/hierarchy.md)
- Added tabbed dock regions with drag previews, detachable MDI panels, and restorable layout state. Multi-pane splitters support nested layouts, size constraints, collapse and deferred resize. [Docking and splitters](docs/arrangement.md)
- Added a UTF-8 source editor with C/C++ highlighting, pluggable tokenization, folding, bookmarks, undo/redo and modeless find/replace. The shared font atlas now contains Liberation Mono and measures 256 × 512 pixels. Custom renderers should use the existing dimension macros when allocating and uploading it. [Editor API](docs/code-editor.md) · [Font license](docs/font-license.md)
- Extended editable combos to match substrings by default. Added search fields, reusable completion, bitmap combos, a standalone range calendar, standard input and progress dialogs, directory selection, dials, shortcut capture, collapsible panels, hyperlinks and activity indicators. [Controls reference](docs/extended-controls.md)
- Added seven widget-gallery families, a docked project workspace, public-header tests and a two-scale widget-gallery smoke target. [Gallery and verification](README.md)
