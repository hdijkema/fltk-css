# Standard desktop themes

The library ships `light`, `dark`, `classic`, and `office` in [themes](../themes).
These are generic widget themes; examples/themes are independent gallery demos.
The canonical CSS generates private C++ raw strings during CMake configuration
and also installs under `share/fltk-css/themes`. Applications need no loose files
for defaults; runtime-editable CSS remains available through load/parse.

```cpp
FLTK_Css css;
css.parse(std::string(FLTK_Css::theme_source("office")) + application_css);
FLTK_Css::use_flat_scheme();
css.apply_palette("window", "input");
Fl_Css_Input name(css, 20, 40, 260, 32);
Fl_Css_Input_Choice category(css, 20, 110, 260, 32);
category.add("General|Reports");
```

The stylesheet outlives its widgets. Native ownership/callbacks stay in FLTK.
Use CSS-aware wrappers for CSS borders/radii/focus; applying colors/fonts to a
plain native widget does not replace its virtual draw implementation. The editable
choice paints one CSS frame instead of the native compound's hard-coded bevel.
Its arrow owns no nested frame; its popup retains a separate boundary. Native
child-direct keyboard popup drawing retains a neutral boundary if a parent paint
scope is unavailable. The flat native scheme is explicit process-wide policy.

Roles are shared: window/group/panel, label, button, input, menu, tree/browser,
editor/display/table/cell, header and scrollbar. label.description and label.warning
provide helper/status emphasis. Inputs have explicit normal/focus/disabled rules.
Text and field-border contrast checks supplement real native interaction captures;
no full accessibility or platform-equivalence certification is implied.

Dark takes its neutral surfaces/accent from the official
[VS Code Dark Modern source](https://github.com/microsoft/vscode/blob/main/extensions/theme-defaults/themes/dark_modern.json).
It deliberately strengthens field boundaries for this desktop renderer. Office is
inspired by the official [Fluent color tokens](https://fluent2.microsoft.design/color-tokens)
and [light aliases](https://github.com/microsoft/fluentui/blob/master/packages/tokens/src/alias/lightColor.ts).
These are adaptations, not Microsoft theme packages or replicas of complete apps.

Application overlays supply SQL syntax, document canvas, cell statuses and icons.
They should not copy the whole base theme. Append user CSS last; a failed parse
leaves the previous stylesheet intact. Source edits require rebuilding embedded
defaults; loading an external edited CSS file requires no rebuild.

## Menu spacing

All four themes use `menu { menu-line-spacing: 10px; }`: ten additional logical
pixels per row, compared with FLTK's default four. `apply_palette()` activates it
for native dropdown/context menus, including menus created later. Override the
global menu rule in user CSS (0..32px); missing/initial uses four. This is a FLTK
extension, not general CSS layout padding. The setting is process-wide.

Horizontal menu margins remain native: FLTK fixes menubar title padding at 16px
total and calculates popup text/check/arrow/shortcut margins internally. No fake
label spaces or border inflation change drawing independently of hit testing.
Version 0.2.0 grows the public style value; rebuild dependent binaries.
