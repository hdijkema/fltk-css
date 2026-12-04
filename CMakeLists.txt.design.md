# Library, tests and installed SDK

Defines C++17 fltk-css and its exported alias/headers for static or shared builds.
Find installed FLTK first; the existing fetch option governs fallback. Consumers
use FLTK_CSS_STATIC or the library export macro, and shared mode requires shared
FLTK so focus/event/font state is not duplicated. Source/header install, targets,
config/version and license remain public package boundaries.

The tri-state checkbox is header-only and added to IDE/install header lists. Native
checks are opt-in: FLTK_CSS_NATIVE_TESTS builds ordinary native mapping plus the
three-state event contract; parser tests stay display-independent. Shared runtime
DLL staging follows the existing native test policy. The separate tests/consumer
project is configured against explicit installed prefixes, not source targets.
Normal task builds use FLTK_CSS_FETCH_FLTK=OFF and the existing installed FLTK SDK.

Version 0.1.2 compiles fltk_css_scheme.cpp and exports the optional static
use_flat_scheme entry. Existing style/node ABI and parser are unchanged.
Independent consumers require/call 0.1.2; FLTK remains the only dependency.

Current dropdown-composition update requires 0.1.3. Source and installed
consumers retain native FLTK controls and independently verify the updated package.

Version 0.1.4 corrects inactive native tabs and maps browser text properties. No
public struct/signature or dependency changes. Native tests exercise both contracts.

# Shared standard themes in 0.1.5

Four canonical themes/*.css files are configure dependencies and generate private
immutable C++ data. fltk_css_themes.cpp provides the public lookup; consumers need
only the installed header/static or shared target. CSS files also install under
share/fltk-css/themes. No Qt/resource compiler or runtime asset lookup is required.

Version 0.2.0 introduces a larger public FLTK_Css_Style value for native menu
spacing. Consumers must rebuild; the installed SDK smoke checks that the new
header, library and embedded themes agree.

Version 0.3.0 exports late-menu styling and extends the public menu metric value.
Consumers must rebuild against matching headers/library; native/source and installed
consumer tests cover the exported function and its actual inset.

Version 0.3.1 corrects internal row padding without changing public structures.
Source native tests and an installed consumer verify the shared menu helper.

Version 0.3.2 corrects the native menubar join without public API/ABI changes.

Version 0.3.3 extends shared standard CSS with ribbon/property roles. The same
canonical files feed compiled and installed themes; no API/ABI change is made.

## Native option feedback (0.3.4)

Version 0.3.4 extends persistent checked styling to native radio options; no ABI, dependencies or parser grammar changes.
