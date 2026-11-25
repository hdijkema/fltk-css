# Development

`FLTK_Css::style` resolves parsed CSS rules against node metadata. CSS widgets
keep their metadata with the widget through `FLTK_Css_Widget_Info`; selector
resolution walks the actual FLTK parent chain.

`FLTK_Css::apply(widget)` applies resolved properties to ordinary native controls,
optionally recursing through groups. Native classification and property mapping
live in `fltk_css_widgets.cpp`, shared with CSS widget painting. Table and tree
implementation children are excluded from recursion. Tree item properties are
updated for both existing items and subsequently added items.

`apply(widget, "type")` overrides the selector type for one widget. Applications
can use this for their own headers or panels without adding application classes
as library dependencies. `apply_palette()` updates shared native colors and
tooltips; theme selection, file loading policy and application syntax colors
remain application responsibilities. All operations require the GUI thread.

Parser/cascade contracts run without a display. Additional native-widget
contracts are local checks enabled with `-DFLTK_CSS_NATIVE_TESTS=ON`; they need a
display. They cover ordinary inputs, text displays, trees, menus, checkboxes,
table child isolation, ancestor selectors and explicit node types. Native checks
default to OFF in hosted builds.
