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

## Popup geometry and selection semantics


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

Native tabs use selection_color as a surface, not list-selection fill. Canonical
themes now declare a neutral tabs selection-color explicitly, preserving custom
stylesheet choices. Light selection blue is darker and dark uses a muted VS Code
blue so native fl_contrast chooses readable tree/list text; tests require 4.5:1.

## Native menubar join, 0.3.2

apply_menu_defaults changes only a native Fl_Menu_Bar's default FL_UP_BOX into
FL_FLAT_BOX. FLTK calculates its separate active title window with box_dy()+1;
the raised box adds an unnecessary two-pixel gap above the pulldown. The flat
bar keeps just FLTK's one-pixel seam. The pulldown's independent menu_box retains
its border and internal item padding. Explicit custom bar boxes are preserved.
