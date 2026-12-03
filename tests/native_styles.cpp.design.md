# Native CSS integration contracts

The synthetic native window combines CSS wrappers and ordinary FLTK input/display/
menu/tree/table widgets. Assertions exercise selector ancestry, real native property
projection, internal ownership, single-widget application and shared palette.

An actual Fl_Input_Choice retains its value while receiving one outer field frame.
A CSS-wrapped native menu is opened with Space and cancelled by a timed Escape
inside FLTK's popup loop. Its pressed pseudo-state must clear on return. Timers and
event globals are restored; explicit native-window tests use no clipboard or files.
The fixture requires a display and does not qualify other platforms/accessibility.

The fixture now contains native Fl_Tabs with two actual pages and a native browser.
It asserts neutral inactive page colors before/after switching and recursive CSS
reapplication, retained active-tab fill, and projected browser text size/color.

# Compound theme interaction matrix

Each standard theme exercises CSS input/compound frame type, text/arrow layout,
child focus, disabled state and real native popup cancellation. Existing native
controls retain values/callbacks. Unstyled native input choices get a separate
popup frame; an explicit caller menu_box is preserved.

Each standard theme must activate ten pixels of native extra menu line spacing;
its existing real compound popup must still open and cancel normally.

The menu fixture compares native popup dimensions before/after real insets, then
uses a direct event on its own grabbed window to select a row from the right-side
hit region. Labels/check state remain intact. A bounded Escape watchdog prevents
failed synthetic clicks from hanging the suite. This bypasses global mouse
routing after a canceled synthetic owner press; it does not send desktop input.

Native popup tests compare dimensions with zero-padding and padded palettes,
hover a row before capturing its pixels, and require selection fill at both
internal padding edges in all four themes. Right-edge clicks must select the
correct item. Readonly caller arrays exercise copy-on-write, retained selection,
labels, shortcut/check flags, idempotent application and zero-padding restoration.

An actual menubar opens a native title and pulldown in each standard palette.
The fixture measures their screen-relative edges, requires the pulldown at the
bar's bottom with only the native one-pixel seam, and selects its first command.
A bounded Escape timer prevents a missed synthetic click from blocking the suite.
The default raised-box geometry fails the seam assertion (three pixels).
