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

Since 0.3.1, menu-horizontal-padding (0..24px, default zero, standard themes eight)
adds space inside each native menu row. The hover highlight includes both edges;
the outer popup frame stays narrow. Menubar titles share padded measurement in
addition to FLTK's fixed native title allowance. menu-line-spacing controls row
height independently. Context menu owners call apply_menu_defaults after adding
items. Checks, shortcuts, submenus and keyboard navigation remain native. Custom
label types, external submenu-pointer tables and ownerless/OS menus are unchanged.

Canonical tabs explicitly use a neutral active surface, separating it from the
text/list selection accent. The light blue selection is #0067b8 and dark selection
#264f78. Native fl_contrast foreground results are tested at 4.5:1 or better; light
themes yield white-on-blue rather than black-on-blue. Classic is CSS plus the
base FLTK scheme, not a bypass of styling.

## Shared ribbon and property roles (0.3.3)

All four standard palettes include button.ribbon (normal, hover, checked, active),
button.bold/button.italic and window.properties compact text. Ribbon chrome belongs
to the shared theme, not a document application's CSS copy. Hosts/components emit
the semantic classes and use the standard stylesheet; CSS does not own ribbon
layout, commands or authored document fonts. Typelior now consumes Office/dark
directly. The library embeds canonical CSS and installs the same files, without
runtime asset lookup or public C++ ABI changes. Native menu spacing/padding remains
the common 10px/8px contract. Applications still own genuine domain-specific roles,
for example SQL syntax, while common widgets/ribbons stay in this library.
