# Installed CSS/header consumer

A separate CMake project discovers only an installed fltk-css package and links its
exported target. It builds/runs main.cpp against installed headers/transitive FLTK,
without adding the source checkout or downloading dependencies. The parent test
setup supplies explicit fltk-css_DIR/FLTK_DIR. CTest verifies the installed header
is actually usable, not just listed by install metadata.

Require 0.1.2 for the flat-scheme export and exercise the installed archive.

Current dropdown-composition update requires 0.1.3. Source and installed
consumers retain native FLTK controls and independently verify the updated package.

The installed consumer now requires 0.1.4 and verifies real native page colors
and browser text size through the exported apply method, in addition to the
standalone tri-state header. It uses synthetic widget ownership only.

The installed consumer requires 0.1.5 and instantiates the public editable CSS
choice plus standard-theme lookup, proving the new header and library match.

The installed consumer now requires 0.2.0 and verifies menu metrics from the
installed embedded theme/header/library combination.

The installed smoke now requires 0.3.0 for the exported late-menu helper.

The installed smoke requires 0.3.1 for internal menu-row padding.

The installed smoke requires 0.3.2, including flat native menubar defaults.

## Shared standard roles (0.3.3)

Require 0.3.3 so installed consumer proof includes shared ribbon/property theme roles, not an earlier library that lacks them.
