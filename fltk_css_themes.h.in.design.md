# Theme embedding template

CMake reads each canonical standard CSS file and configure_file emits immutable
C++ raw strings. Source changes are configure dependencies. This private generated
header is compiled only into the library; consumers use theme_source and need no
runtime file path. CSS is not duplicated as hand-maintained C++ literals.
