# Public stylesheet and native presentation contract

FLTK_Css owns parsed rules through its private unique pointer. parse/load publish
complete valid rules or retain the prior sheet and expose diagnostics. style
returns a resolved value. apply changes native presentation through ordinary groups,
leaving table/tree implementation children alone; explicit selector application
handles one widget. No document, layout engine, storage or translation policy lives here.

apply_palette updates process-wide FLTK/tooltip colors. The static use_flat_scheme
method in 0.1.2 explicitly changes standard box painting, independently of any
stylesheet lifetime. parse/apply never implicitly activate it. Hosts use the GUI
thread and keep sheets alive while CSS-aware adapters borrow them. Native classes
retain input/callback/ownership behavior. Later Fl::scheme/reload_scheme replaces
the flat mode. Existing style/node ABI and previous signatures are unchanged.

See [API](docs/API.md), [implementation](fltk_css_scheme.cpp.design.md) and
[ADR-002](docs/adr/002-flat-native-scheme.md).

# Standard theme API

Static theme_source(name) returns a borrowed immutable light/dark/classic/office
CSS string valid until library unload, or throws invalid_argument for an unknown
name. It does not parse, mutate palette or select a global FLTK scheme. Compose
with application/user CSS, parse atomically, then apply palette/scheme explicitly.

## Native menu spacing (0.2.0)

FLTK_Css_Style adds menu_line_spacing (default 4). CSS menu-line-spacing accepts
0..32 logical pixels; standard themes specify 10. Only apply_palette applies the
global menu selector through Fl::menu_linespacing, so inspecting/styling a child
menu does not change all menus. Theme switching resets the metric explicitly.
The public style value has grown: rebuild dependent binaries for 0.2.0; this is
source-compatible but not an ABI-compatible substitution for 0.1.x.

## Native popup insets (0.3.0)

The style contract adds menu_horizontal_padding (0..24 extra logical pixels).
apply_palette copies the global menu style and registers a dedicated native popup
box with real insets. apply_menu_defaults styles late Fl_Menu_ instances from this
owned snapshot without borrowing a stylesheet. Ordinary apply and CSS compound
controls reuse it; non-default caller-owned menu boxes are preserved. Rebuild
consumers of the extended public style and new exported entry point.

## Internal menu row padding, 0.3.1

Horizontal padding now belongs to each normal menu label, not the outer popup
frame. FL_FREE_LABELTYPE measures two padding edges and draws the unchanged
native label inside them. FLTK's own row highlight and hit box therefore include
the space. The dedicated popup frame uses two-pixel insets on all sides; vertical
row spacing remains separate. Menubar titles also use the padded measurement.
Checks, shortcuts, submenu arrows, activation and keyboard navigation stay native.

Call apply_menu_defaults after populating a late menu. Native replace() supplies
copy-on-write for readonly caller arrays; a saved label string protects owned
text during replacement, and borrowed-text arrays keep their original pointers.
The current selection is restored by index. The first styling may move the item
array; do not cache item pointers before it. Reapplying does not recopy an already
styled menu. Zero padding restores normal label measurement. Custom label types,
external submenu-pointer tables and ownerless/OS popup menus are not rewritten.
Palette registration reserves FL_FREE_LABELTYPE alongside the three CSS boxtypes;
its callbacks use the owned active palette and retain no sheet/widget pointer.
GUI-thread only, last active palette wins.
