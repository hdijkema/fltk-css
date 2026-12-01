# Modules and native control ownership

- fltk_css.h/cpp parse and resolve styles, apply ordinary widget properties and palettes.
- fltk_css_widgets.h/cpp adapt native types and compose CSS-aware widget metadata/painting.
- [fltk_tristate_check_button.h](../fltk_tristate_check_button.h.design.md) is a
  standalone native checkbox extension: off/on/mixed state, commit/cancel and gray
  mixed painting. It requires only FLTK; host policy assigns mixed semantics.
- [CMakeLists](../CMakeLists.txt.design.md) owns source/installed targets and opt-in
  native checks; [installed consumer](../tests/consumer/CMakeLists.txt.design.md)
  independently qualifies the exported header/target.

FLTK parents own children. All operations run on the GUI thread; widgets have no
connection to authored documents, background storage or translation catalogs.
Hosts own themes, label/tooltip translations and domain values. See
[tri-state decision](adr/001-tristate-checkbox.md) and [API](API.md).

- [fltk_css_scheme.cpp](../fltk_css_scheme.cpp.design.md) owns opt-in process-wide
  flat standard boxes without retaining widgets or stylesheet references.

- [Widget adapter implementation](../fltk_css_widgets.cpp.design.md) covers native
  property application and compound-field appearance; the
  [wrapper header](../fltk_css_widgets.h.design.md) owns CSS state during native menus.
