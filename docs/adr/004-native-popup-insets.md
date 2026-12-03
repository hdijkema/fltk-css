# ADR-004: Native popup gutters and selection roles

Date: 2026-12-03. Status: implemented in 0.3.0.

## Make or Reuse Open Source

Reuse Fl_Menu_::menu_box and native boxtype insets. Unlike adding label spaces or
changing draw offsets, this coordinates native measurement, painting, width,
outer height and hit testing. The same renderer retains native check/radio,
submenu arrows and shortcut columns. No fork or new widget toolkit is needed.

Canonical menus add eight logical pixels per horizontal edge. FLTK also uses
this inset for the outer vertical gutter; row spacing remains separately set.
The palette owns the current menu style and a third boxtype; late menu owners
opt in with apply_menu_defaults. There is no borrowed stylesheet pointer or
widget registry. Explicit non-default boxes and ownerless/OS menu paths remain
native. Labels and menu paths are unmodified. Fixed menubar title padding is
unchanged. A uniformly reserved icon column is a separate native-rendering concern.

Tabs and list selections have different semantics for selection_color. Theme
rules assign neutral tab surfaces and blues which make FLTK's contrast chooser
produce readable tree/list text. Tests measure the actual foreground contrast,
real popup geometry, right-side row hits and installed SDK linkage. Matching
headers/library must be rebuilt for 0.3.0. No true CSS-off switch is implemented.

## Superseded geometry in 0.3.1

The original outer inset did not include padding in hover highlights. Retain the
shared menu helper and narrow native frame, but use a native label callback to
measure/draw padding inside rows. See [API](../API.md) for copy-on-write and label
slot contracts. Native source and installed-consumer tests qualify the correction.
