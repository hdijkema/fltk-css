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
