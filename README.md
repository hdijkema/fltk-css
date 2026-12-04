# fltk-css

<img src="docs/assets/logo.svg" width="80" height="80" alt="fltk-css logo">

[Homepage](https://hdijkema.github.io/fltk-css/) |
[API reference and usage examples](docs/API.md)

A small C++17 CSS styling library for **FLTK 1.4**. Keep FLTK's widget tree,
callbacks, text editing and keyboard handling; give the widgets a visual style
from a stylesheet.

The first release includes styled windows, groups, labels, buttons and text
inputs, plus a theme studio with editable dark and light themes.

## Build

Requires CMake 3.21+, Git and a C++17 compiler. An installed FLTK 1.4.5 or newer package is
used when available. Otherwise CMake downloads the FLTK 1.4.5 release source.
The first configure needs an internet connection.

```sh
cmake -S . -B build/dev
cmake --build build/dev --config Debug --parallel
ctest --test-dir build/dev -C Debug --output-on-failure
```

On Windows run these in a Visual Studio Developer terminal. The gallery is
`build/dev/Debug/fltk-css-gallery.exe` with Visual Studio, or
`build/dev/fltk-css-gallery` with a single-configuration generator.
The DLLs and editable `themes` folder are copied beside the executable.

On Debian/Ubuntu, for an X11 build, install the build tools and development
libraries first:

```sh
sudo apt install build-essential cmake git libx11-dev libxft-dev libxinerama-dev libxcursor-dev libxfixes-dev libxrender-dev
cmake -S . -B build/dev -DCMAKE_BUILD_TYPE=Debug -DFLTK_BACKEND_WAYLAND=OFF
```

On macOS use the Xcode command line tools and CMake. The gallery is built as an
application bundle. The source supports Windows, Linux and macOS; local runtime
verification has been performed on Windows. CI is provided for all three.

Useful options:

| Option | Default | Purpose |
| --- | --- | --- |
| `BUILD_SHARED_LIBS` | `ON` | Build a DLL/shared library; use `OFF` for static linking |
| `FLTK_CSS_FETCH_FLTK` | `ON` | Fetch FLTK when an installed package is unavailable |
| `FLTK_DIR` | — | Directory containing an installed `FLTKConfig.cmake` |
| `FLTK_CSS_BUILD_EXAMPLE` | `ON` | Build the theme studio |
| `BUILD_TESTING` | `ON` | Build the CSS contract tests |

A shared fltk-css links **`fltk::fltk-shared`** so the application and library
share FLTK's focus, font and event state. An installed FLTK must therefore have
been built with `FLTK_BUILD_SHARED_LIBS=ON`. A static build uses `fltk::fltk`.
Consumers should link only the fltk-css target; it supplies the FLTK dependency.

## Use

```cpp
#include <fltk_css_widgets.h>

int main()
{
    FLTK_Css css; // Must outlive every widget that uses it.
    if (!css.parse(R"(
        window {
            background: #161b1a;
            color: #eff5ed;
            font-family: "Inter", "Segoe UI", sans-serif;
            font-size: 14px;
        }
        button.primary {
            background: #c6ee9c;
            color: #203016;
            font-weight: bold;
            border: 1px solid #a3c581;
            border-radius: 8px;
        }
        button.primary:hover { background: #ddf8bf; }
        button.primary:focus { border: 2px solid white; }
    )")) return 1;

    Fl_Css_Window window(css, 100, 100, 400, 180, "CSS for FLTK");
    auto* button = new Fl_Css_Button(css, 100, 65, 200, 46, "Hello, FLTK");
    button->css_id("hello");
    button->css_classes({"primary"});
    window.end();
    window.show();
    return Fl::run();
}
```

Inside a source project:

```cmake
add_subdirectory(path/to/fltk-css)
target_link_libraries(my-app PRIVATE fltk-css::fltk-css)
```

Or install with `cmake --install build/dev --config Debug --prefix <prefix>`
and consume with `find_package(fltk-css 0.1 CONFIG REQUIRED)`. Installation
also installs fetched FLTK; when using an external FLTK installation, provide
its prefix as well. Deploy runtime libraries appropriate for your platform.

Use `css.load("theme.css")` for a file. Parsing is transactional: an invalid
file leaves the previous theme intact. `css.errors()` supplies a diagnostic
with the rule's starting line. After a successful reload, call `window.redraw()`.
Create widgets, load styles and resolve fonts on the FLTK UI thread.

Custom adapters can derive from `Fl_Css_Widget<Base>` and set a selector name
with `css_type("choice")`. The template preserves the base widget's handling.
Controls that paint their own shapes need a drawing adapter, as used by the
choice, check and slider widgets in Razer Mouse Lite.

## CSS subset

Selectors support `*`, widget types (`window`, `group`, `label`, `button`,
`input`), `.class`, `#id`, compound selectors, comma lists, descendants and
direct children (`>`). Classes and IDs are case sensitive. Pseudo classes:
`:hover`, `:focus`, `:active`, `:checked` (toggle buttons), `:disabled`,
`:enabled`, and `:root`. Inactive widgets suppress hover/focus/active styles.

The cascade uses `!important`, then ID/class/type specificity, then source
order. Color and font properties inherit through the widget tree, including
ordinary FLTK groups. Direct child selectors follow actual parents.

| Property | Values |
| --- | --- |
| `background-color`, `background` | A solid color |
| `color` | Label/text color; inherited |
| `font-family` | Ordered list of installed family names, quoted names, `sans-serif`, `serif`, `monospace`; inherited |
| `font-size` | 1–256 CSS pixels, or `pt` converted at 96/72; inherited |
| `font-weight` | `normal`, `bold`, or 100–900 (600 and above select bold); inherited |
| `font-style` | `normal`, `italic`; inherited |
| `border` | `<width> solid <color>` or `none` |
| `border-width` | 0–32px |
| `border-color` | A solid color |
| `border-radius` | 0–256px, clamped to the widget size |
| `selection-color` | FLTK text-selection color (library extension) |

Every property also accepts `inherit` and `initial`. Zero lengths can omit
the unit. Supported colors: `#rgb`, `#rrggbb`, integer `rgb(r, g, b)`, and the
basic named colors black, white, red, green, blue, gray/grey, silver, orange,
purple, yellow, navy, teal, lime, aqua, fuchsia, maroon and olive.

Font fallback selects the first available family **and face**. When no requested
face is available it falls back to FLTK's standard sans serif face. Fonts must
already be installed; there is no `@font-face` loader. Size values use FLTK
logical drawing units and follow the toolkit's display scaling.

This is a styling subset, not a browser: no CSS layout, padding/margins, alpha,
gradients, animations, variables, nested rules or web fonts. Unsupported syntax
and properties produce an error. Geometry and resizing remain in FLTK.
Controls have a fixed native content inset of 10px horizontally and 7px
vertically; labels have no inset. Use modest borders for text controls.
Rounded backgrounds do not clip child widgets. The library reserves the
`FL_FREE_BOXTYPE`, `FL_FREE_BOXTYPE + 1` and `FL_FREE_BOXTYPE + 2` boxtype slots.
Use the supplied wrappers to get custom borders and live states; ordinary
widgets are included in selector ancestry but retain their native painting.

## Gallery and verification

The gallery provides dark/light switching, a real text field, an enabled and
disabled button, and CSS reloading. The Create button updates its status line.
Tab navigation and text input are handled by FLTK.

For reproducible visual inspection:

```sh
fltk-css-gallery --snapshot preview
```

This renders `preview-dark.ppm` and `preview-light.ppm` using FLTK's image
surface, then exits. A working graphical session is required. The CTest suite
checks parsing, cascade, inheritance, selector ancestry, states, error recovery
and both theme files without opening a window.

Licensed under LGPL 2.0 + FLTK exception; see [LICENSE](LICENSE). FLTK retains its own license
and linking exception: see the fetched source's `COPYING` file.

## Release versions

The current library version is **0.1.1**, identified by tag `v0.1.1`.
Dependencies use named, tested releases: FLTK **1.4.5** (`release-1.4.5`),
not a development branch or a moving `latest` reference. Local source/package
paths remain available for development. Upgrade a dependency deliberately,
run the tests and publish a new library release when appropriate.

Push the matching `v<project-version>` tag after committing the release sources.
The workflow tests the platforms first and then creates a GitHub source release.
For the first release, publish fltk-css before fltk-cell, which depends on its
`v0.1.0` release. pgadmin-jr consumes those tags after publication. Release tags
must remain immutable; do not move a published tag to different sources.

## Ordinary FLTK controls

Version 0.1.1 also applies CSS properties to existing native controls:

```cpp
stylesheet.apply(window);              // Recursively style native children
stylesheet.apply(header, "header");   // Explicit type, one widget
stylesheet.apply_palette();            // Shared window/input and tooltip colors
```

The native mapping covers buttons, inputs, text editors/displays, menus, trees,
tables, tabs and scrollbars. Selectors use actual FLTK ancestry, including CSS
widget classes and IDs. `apply(window, false)` styles just that window. Trees
update existing items and defaults for new items; table/tree implementation
children retain their own rendering.

Native controls retain their native drawing and layout. Use CSS widgets for
CSS-painted borders and interactive hover/active states. Applications remain
responsible for custom cell rendering, syntax colors and application-specific
panel types. Theme selection and preference storage are also application concerns.
See [development notes](docs/DEVELOPMENT.md) for local native-widget checks.

A reusable native **three-state checkbox** is now included in
[fltk_tristate_check_button.h](fltk_tristate_check_button.h): off/on/mixed with a gray
dash, native mouse/Space/focus behavior and one callback on commit. It is independent
of CSS/application state; see [API](docs/API.md#native-three-state-checkbox),
[module map](docs/MODULES.md) and the [design](fltk_tristate_check_button.h.design.md).
Native tests are opt-in through FLTK_CSS_NATIVE_TESTS.

Version 0.1.2 adds optional FLTK_Css::use_flat_scheme() for flatter ordinary native
fields/buttons/tabs/menus/scrollbar buttons. Select it before showing windows and
apply the CSS palette. This process-wide mode keeps native interaction; CSS-aware
controls retain richer states. See [API](docs/API.md).

Version 0.1.3 styles native Fl_Input_Choice as one compound input: its internal
arrow has no second frame and shares the editable field's fill/ink. CSS-wrapped
Fl_Menu_Button clears its transient pressed state after native popup dismissal.
No input/menu callbacks or native menu placement are replaced.

Native adaptation in 0.1.4 also covers browser text and neutral inactive tab pages.
The underlying FLTK controls retain their input/ownership behavior.


Standard reusable desktop themes now ship as CSS and compiled sources: light,
dark (VS Code Dark Modern inspired), classic and office (Fluent inspired).
Use `FLTK_Css::theme_source(name)` and append application/user overlays. The
CSS-aware editable field is `Fl_Css_Input_Choice`, with one explicit field frame
and native editing/menu behavior. See [standard themes](docs/THEMES.md).

Standard themes provide roomier native menu rows through
`menu { menu-line-spacing: 10px; }`, activated by `apply_palette()`.
See [theme metrics](docs/THEMES.md). Rebuild dependent binaries for 0.2.0.

Native menu owners can use apply_menu_defaults for measured popup gutters.
Standard themes also separate active tab surfaces from readable list-selection
colors; see docs/THEMES.md. The library now reserves three boxtype slots.

## Project license

Original project code is licensed under **LGPL-2.0-only WITH FLTK-exception**, matching
FLTK's LGPL version 2 plus its exception. See [LICENSE](LICENSE) for the full
grant and [licensing scope](docs/LICENSING.md) for third-party boundaries.

fltk-css is based in part on the work of the
[FLTK project](https://www.fltk.org/).

## Persistent option feedback (0.3.4)

CSS wrappers map native radio and toggle values to `:checked`. All four standard
themes expose a visible persistent selection without application rules. Normal
momentary buttons remain unlatched; FLTK retains event/exclusive-group semantics.
