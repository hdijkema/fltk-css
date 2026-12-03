# Native property adaptation and CSS painting

This module maps resolved CSS to existing FLTK colors, text fonts, selection and
native menu/tree/table/editor properties. native_type identifies specific native
widgets before their base classes. resolve walks actual ancestry and honors wrapper
metadata. Font metadata is cached on the GUI thread. Paint_Scope restores the prior
style during nested child drawing; CSS boxtype painters keep no widget pointer.

FLTK_Css::apply can style one widget or recurse through its owned group children;
tree/table implementation children retain native rendering. Fl_Input_Choice is an
input: its native arrow uses FL_FLAT_BOX and, after recursive child styling, shares
the editable child's fill/ink. The native outer frame, internal geometry, items,
callbacks and values are unchanged. This avoids a button frame inside a field frame.

apply_palette updates FLTK globals used by late native menus and tooltips. This is
explicit process-wide presentation state; parse/apply does not select a scheme.
All widget operations are GUI-thread only. Native contracts cover ancestry, text,
tree defaults, preserved internal widgets, compound fields and real menu cancel.

## Native tab pages and browsers (0.1.4)

FLTK paints an inactive tab using its child page selection_color. apply maps that
page color to its resolved background, while Fl_Tabs keeps its explicit active-tab
selection color. Ordinary list/input selection accents are unchanged. Browsers are
classified as browser before their group base and receive textfont/textsize/textcolor
as well as ordinary label properties. No tab/browser replacement or event policy
is added. Native tests switch tabs/reapply CSS and check actual text properties.

# Popup frame correction (0.1.5)

A native editable field's arrow can be flat without making its entire popup flat.
apply gives native compound menus a separate framed menu_box only when no explicit
menu_box exists. Styled compound widgets paint their own CSS frame. The unscoped
CSS-box fallback retains a neutral one-pixel boundary for child-direct keyboard
popup paths. Native values, callbacks and menu item ownership remain unchanged.

apply_palette also resolves the global menu selector and applies its
menu_line_spacing through the native FLTK API. This is process-wide state on the
GUI thread; the last active palette wins. Parsing and ordinary widget application
remain free of this global geometry side effect. Existing font sizes, horizontal
insets, shortcut/check/submenu placement and native hit testing are unchanged.
