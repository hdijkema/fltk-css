# Compiled standard theme source

FLTK_Css::theme_source returns immutable library-owned CSS for light, dark,
classic and office. Unknown names throw without modifying a stylesheet. The
canonical themes/*.css are embedded by CMake into a private generated header.
Applications append their own overlay and user CSS before parse, then choose
palette/native scheme policy explicitly. This getter performs no IO/global changes.
Standalone CSS is installed under share/fltk-css/themes for runtime editing.
