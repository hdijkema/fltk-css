# Standard classic theme

Canonical reusable widget CSS. Its generated C++ representation is derived by
CMake; installed CSS and compiled source contain identical theme text. Normal,
focus and disabled states retain explicit field borders; standard theme tests
measure field/text contrast. Application-specific SQL/icons/document colors belong
in application overlays. See ../docs/THEMES.md for roles, references and usage.

Menus specify 10px of additional native line spacing. apply_palette activates
this global metric independently of horizontal row padding.

Native popup owners add eight pixels inside each row edge through measured
normal-label padding (0.3.1); the hover includes that space and the outer frame
stays narrow. Native tabs explicitly use a neutral active surface. Selection text
contrast is checked through FLTK's actual foreground chooser.

## Shared ribbon/property roles, 0.3.3

This standard theme also owns button.ribbon normal/hover/checked/active colors,
13px ribbon text, button.bold/button.italic semantics and compact 13px
window.properties descendants. These reusable roles travel with compiled and
installed themes; applications must not copy them into local overlays. Generic
menus, boundaries and selection keep their existing theme contracts. CSS node
classes must be supplied by the consuming widget/host; CSS adds no FLTK layout
or input behavior. Typelior consumes the theme directly without local CSS.

## Native option feedback (0.3.4)

Shared button:checked styling now includes native radio/toggle options outside ribbons, retaining the existing ribbon-specific selector and colors. This exposes persistent selection in native property dialogs without application CSS.
