# ADR-003: Native menu line spacing

Date: 2026-12-03. Status: implemented in 0.2.0.

## Make or Reuse Open Source

Reuse FLTK 1.4's Fl::menu_linespacing instead of replacing its menu renderer.
Expose a validated menu-line-spacing CSS extension (0..32px), store it in the
resolved style, and apply the global menu selector with apply_palette. Canonical
light/dark/classic/office themes choose ten extra pixels per row. The original
four-pixel default remains available for absent/initial declarations.

This policy is process-wide on the GUI thread. Individual widget drawing must
not change it: otherwise the most recently drawn menu would affect all windows.
Fonts, native selection/keyboard behavior, checks, shortcuts and submenu placement
remain FLTK responsibilities. Horizontal margins are hard-coded in native menu
measurement/drawing and cannot be changed through this API. A future horizontal
extension must coordinate measurement, painting and hit testing together.

No dependency/fork is added. The public style value grows, so 0.2.0 requires
rebuilding consumers rather than swapping binaries built against 0.1.x. Windows
source suites pass 3/3 and the installed SDK consumer passes 1/1; existing native
popups still open/cancel. No other-platform or touch-input qualification is claimed.
