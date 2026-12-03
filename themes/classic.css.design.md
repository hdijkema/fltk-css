# Standard classic theme

Canonical reusable widget CSS. Its generated C++ representation is derived by
CMake; installed CSS and compiled source contain identical theme text. Normal,
focus and disabled states retain explicit field borders; standard theme tests
measure field/text contrast. Application-specific SQL/icons/document colors belong
in application overlays. See ../docs/THEMES.md for roles, references and usage.

Menus specify 10px of additional native line spacing. apply_palette activates
this global metric without changing fonts or horizontal FLTK geometry.

Native popup owners add eight pixels per horizontal edge through measured box
insets; native tabs explicitly use a neutral active surface. Selection text
contrast is checked through FLTK's actual foreground chooser.
