# CSS wrappers around native FLTK widgets

Fl_Css_Widget<Base> derives from the existing FLTK widget and retains the host's
stylesheet by reference; it must outlive the wrapper. FLTK parents own children.
Metadata records type/id/classes and transient hover/focus/press/disabled/checked
state locally, without a global widget registry. css_style resolves through actual
ancestors. draw applies resolved properties, enters a nested Paint_Scope and calls
the native Base painter with CSS box callbacks. Native input/menu behavior remains.

handle records CSS state before delegating. Fl_Menu_Button performs a synchronous
popup which consumes release; its wrapper clears pressed after return. A tracker
guards deletion by native menu callbacks, so that path never touches a deleted
widget. Other controls retain their ordinary press/release lifetime. Native CSS
contracts exercise actual menu Space/Escape cancellation, not private state alone.
All calls are GUI-thread only; no document/storage/translation dependency exists.

# Compound CSS input support (0.1.5)

Fl_Css_Input_Choice is the existing generic wrapper specialized at compile time for
native Fl_Input_Choice. It retains native input/menu children and callbacks while
painting one CSS outer border/background/radius, since the base draw hard-codes
native boxes. Children use stable text/arrow rectangles; child focus counts as
field focus. The popup event loop has a bounded paint scope, and native child
keyboard entry retains a neutral framed fallback. Groups redraw both children
when repainting the full field, avoiding partial-damage erasure. Ownership and
stylesheet lifetime remain the existing FLTK contracts. No widget registry exists.

The arrow uses FLTK's standard arrow painter in the input's foreground. Its native
menu child retains menu-role colors/font even while closed, so keyboard and mouse
popup paths use the same menu palette without repainting a second button face.
Mouse popup paint scopes resolve the menu role separately from input focus.

Compound menu paths now call apply_menu_defaults rather than forcing a zero-inset
CSS box. Both child-direct keyboard and parent mouse paths therefore retain the
same measured internal row padding; a native custom menu box remains caller-owned.

## Native option feedback (0.3.4)

css_node maps both FL_TOGGLE_BUTTON and FL_RADIO_BUTTON nonzero values to :checked. Normal momentary buttons remain unlatched. Native event/radio exclusivity stays with FLTK; styling does not change callbacks or values.
