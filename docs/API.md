# fltk-css API and examples

[README](../README.md) · [Source](https://github.com/hdijkema/fltk-css)

The library resolves a small CSS subset onto FLTK widgets. Native controls keep
their native drawing and interaction; CSS widget adapters add CSS-painted
borders and interactive states. Geometry and resizing remain FLTK operations.
Public CSS types use the global namespace.

## How the API works

Construct one `FLTK_Css` stylesheet before the widgets that use it. Load CSS
with `parse()` or `load()`, then choose how the appearance reaches your widgets:

| Class | Construction, use and behavior |
| --- | --- |
| `FLTK_Css` | Default-construct the stylesheet. `parse()` reads text, `load()` reads a file, and `errors()` reports a failure. A failed load retains the previous stylesheet. `style()` returns a resolved value for custom drawing. |
| `Fl_Css_Widget<Base>` | Construct with a borrowed stylesheet and ordinary widget geometry. `css_id()`, `css_type()` and `css_classes()` supply selector metadata. `css_style()` resolves the current appearance; drawing and event handling retain the base widget's behavior. |
| `Fl_Css_Window`, `Fl_Css_Button`, `Fl_Css_Group`, `Fl_Css_Box`, `Fl_Css_Input` | Ready-made `Fl_Css_Widget` aliases. Create them like the corresponding FLTK widgets, supplying the stylesheet first. FLTK groups own their children as usual. |
| `FLTK_Css_Widget_Info` | Metadata interface for CSS-aware widgets. `css_node()` supplies selector identity and interaction state. |

For existing native controls, call `css.apply(window)` after loading a theme.
CSS-painted adapters resolve their appearance during drawing; call
`window.redraw()` after a successful reload. Keep all operations on the GUI
thread and destroy the widgets before their stylesheet.

## Complete example: a styled window and button

Save as `main.cpp`; see [Headers and linking](#headers-and-linking) for CMake
integration. The stylesheet is constructed before the window, so it is destroyed
after the window and its children.

```cpp
#include <fltk_css_widgets.h>
#include <iostream>

int main()
{
    FLTK_Css css;
    if (!css.parse(R"(
        window {
            background: #102c49;
            color: #eff5ed;
            font-family: "Segoe UI", sans-serif;
            font-size: 14px;
        }
        button.primary {
            background: #32e4d4;
            color: #102c49;
            border: 1px solid #007d73;
            border-radius: 6px;
            font-weight: bold;
        }
        button.primary:hover { background: #a8fff4; }
    )")) {
        for (const auto& error : css.errors()) std::cerr << error << '\n';
        return 1;
    }

    Fl_Css_Window window(css, 100, 100, 440, 200, "CSS example");
    auto* button = new Fl_Css_Button(css, 120, 75, 200, 46, "Hello, FLTK");
    button->css_id("hello");
    button->css_classes({"primary"});
    window.end();
    window.show();
    return Fl::run();
}
```

## Class API

### FLTK_Css

Use the stylesheet, its widgets and font resolution on the GUI thread. Keep the
stylesheet alive longer than every widget that references it.

| Public declaration | Preconditions and result |
| --- | --- |
| `FLTK_Css()`; `~FLTK_Css()` | Create/destroy the stylesheet and owned parsed data. Copy construction and copy assignment are deleted. |
| `bool parse(const std::string& css)` | Parse CSS text transactionally. Return `false` on invalid input and retain the previous stylesheet. |
| `bool load(const std::string& filename)` | Read/parse a stylesheet file with the same transactional behavior. |
| `const std::vector<std::string>& errors() const` | Borrow diagnostic strings for the last parse/load. Copy them before a subsequent operation if needed. |
| `FLTK_Css_Style style(const FLTK_Css_Node& node, const FLTK_Css_Style* parent_style = nullptr) const` | Return the computed style. The optional parent style supplies inherited values; `node.parent` supplies selector ancestry. |
| `void apply(Fl_Widget& widget, bool recursive = true) const` | Resolve actual widget ancestry and apply native properties. Recurse through groups by default; table/tree implementation children keep native rendering. |
| `void apply(Fl_Widget& widget, const char* type) const` | Apply one explicit selector type to one widget, without recursively styling its children. |
| `void apply_palette(const char* window_type = "window", const char* field_type = "input") const` | Update shared FLTK palette and tooltip colors using those selector types, affecting native menus/dialogs created later. |

`apply(widget, false)` styles only that widget. Native mapping covers buttons,
inputs, text editors/displays, menus, trees, tables, tabs and scrollbars.
Applications still own custom cell rendering, syntax colors and custom panel
painting. Call `apply` again when native widget properties need an updated theme.

### Widget adapters

Declared in [fltk_css_widgets.h](../fltk_css_widgets.h).

`FLTK_Css_Widget_Info` is the metadata interface with
`virtual ~FLTK_Css_Widget_Info() = default` and
`virtual FLTK_Css_Node css_node() const = 0`.

`template<class Base> class Fl_Css_Widget` derives from `Base` and that metadata
interface. `Base` must provide a compatible FLTK geometry/label constructor and
the ordinary widget drawing/event operations.

| Declaration | Contract |
| --- | --- |
| `Fl_Css_Widget(FLTK_Css& stylesheet, int x, int y, int w, int h, const char* label = nullptr)` | Borrow the stylesheet and construct the base widget. FLTK owns child widgets normally. |
| `void css_id(std::string id)` | Set selector ID and request redraw. |
| `void css_type(std::string type)` | Override the selector type and request redraw. |
| `void css_classes(std::vector<std::string> classes)` | Replace selector classes and request redraw. |
| `FLTK_Css_Node css_node() const override` | Return metadata and current hover/focus/pressed/disabled/toggle states. Ancestry resolution uses the widget tree. |
| `FLTK_Css_Style css_style() const` | Resolve the style through the widget's actual ancestry. |
| `int handle(int event) override` | Update CSS interaction state and delegate native handling to `Base`. |
| `void draw() override` (protected) | Resolve/apply the style, establish the paint scope and invoke native base drawing. |

Public aliases provide these ready-made adapters:

| Alias | Base and default selector |
| --- | --- |
| `Fl_Css_Button` | `Fl_Button`, `button` |
| `Fl_Css_Box` | `Fl_Box`, `label` |
| `Fl_Css_Group` | `Fl_Group`, `group` |
| `Fl_Css_Input` | `Fl_Input`, `input` |
| `Fl_Css_Window` | `Fl_Double_Window`, `window` |

Other compatible subclasses can use `Fl_Css_Widget<Base>` and an explicit
`css_type`. Controls that paint their own shapes can need a dedicated drawing
adapter. `fltk_css_detail` is implementation support, not an application API.
The `FLTK_CSS_EXPORT` declaration macro in `fltk-css_global.h` controls symbol
visibility for static/shared builds; it has no runtime API.

## Apply CSS to existing native controls

With an existing stylesheet and window:

```cpp
css.apply_palette();
css.apply(window);
window.redraw();
```

For a file reload, check `css.load("theme.css")` before reapplying native
properties and redrawing. A failed load leaves the old theme usable; show
`css.errors()` to the user. CSS wrappers resolve their styles when drawn.

## Supported selectors and cascade

Selectors support `*`, types, `.class`, `#id`, compound selectors, comma lists,
descendants and direct children (`>`). IDs/classes are case-sensitive.
Pseudo-classes are `:hover`, `:focus`, `:active`, `:checked`, `:disabled`,
`:enabled` and `:root`. Inactive widgets suppress hover/focus/active styling.

The cascade uses `!important`, then ID/class/type specificity, then source
order. Color and font properties inherit through real FLTK ancestry, including
ordinary groups. Native widgets participate in selector ancestry even when
they keep their native painting.

## Supported properties

| Property | Accepted values |
| --- | --- |
| `background`, `background-color` | A solid color. |
| `color` | Inherited label/text color. |
| `font-family` | Ordered installed family names or `sans-serif`, `serif`, `monospace`; inherited. |
| `font-size` | 1–256 CSS pixels; `pt` converts at 96/72; inherited. |
| `font-weight` | `normal`, `bold`, 100–900; 600+ selects bold; inherited. |
| `font-style` | `normal`, `italic`; inherited. |
| `border` | `<width> solid <color>` or `none`. |
| `border-width` | 0–32px. |
| `border-color` | A solid color. |
| `border-radius` | 0–256px, clamped to widget dimensions. |
| `selection-color` | FLTK selection color; library extension. |

All properties accept `inherit` and `initial`. Zero lengths can omit units.
Colors support `#rgb`, `#rrggbb`, integer `rgb(r, g, b)`, and names black,
white, red, green, blue, gray/grey, silver, orange, purple, yellow, navy, teal,
lime, aqua, fuchsia, maroon and olive.

Font fallback selects the first installed family and requested face, otherwise
FLTK's standard sans serif. Fonts must already be installed. Sizes use FLTK
logical drawing units and follow display scaling.

## Supporting data types

These public value and configuration types supply inputs and results for the
operations above. Their fields and defaults are listed here for reference.

### FLTK_Css_Node

Declared in [fltk_css.h](../fltk_css.h).
A node supplies selector metadata and state without owning a widget:

| Public field | Default and meaning |
| --- | --- |
| `std::string type` | Empty selector type, such as `button` or `cell`. |
| `std::string id` | Empty; matches `#id`. |
| `std::vector<std::string> classes` | Empty; matches `.class` selectors. |
| `bool hovered` | `false`; `:hover`. |
| `bool focused` | `false`; `:focus`. |
| `bool pressed` | `false`; `:active`. |
| `bool disabled` | `false`; `:disabled` / `:enabled`. |
| `bool checked` | `false`; `:checked`. |
| `const FLTK_Css_Node* parent` | `nullptr`; borrowed selector ancestry. Keep the parent chain alive throughout resolution. |

### FLTK_Css_Style

A computed style is an independent value:

| Public field | Default |
| --- | --- |
| `Fl_Color background` | `fl_rgb_color(245, 246, 248)` |
| `Fl_Color color` | `fl_rgb_color(30, 35, 45)` |
| `Fl_Color border_color` | `fl_rgb_color(205, 210, 220)` |
| `Fl_Color selection_color` | `fl_rgb_color(90, 100, 230)` |
| `std::string font_family` | `"sans-serif"` |
| `int font_size` | `14` |
| `bool bold`, `italic` | `false` |
| `int border_width`, `border_radius` | `0` |

## Headers and linking

Include `<fltk_css.h>` for parsing, nodes, styles and native application, or
`<fltk_css_widgets.h>` for the widget adapters as well.

```cmake
cmake_minimum_required(VERSION 3.21)
project(css-example LANGUAGES CXX)
find_package(fltk-css 0.1 CONFIG REQUIRED)
add_executable(example main.cpp)
target_compile_features(example PRIVATE cxx_std_17)
target_link_libraries(example PRIVATE fltk-css::fltk-css)
```

The target supplies its FLTK dependency. A shared fltk-css uses shared FLTK so
focus, fonts and event state are shared with the application. Match the FLTK
linkage/runtime to the library; use `BUILD_SHARED_LIBS=OFF` for a static library.

## Limits and build options

Unsupported syntax/properties report errors. There is no CSS layout,
padding/margin, alpha, gradients, animation, variables, nesting or web-font
loading. Controls use native content insets of 10 logical pixels horizontally
and 7 vertically; labels have no inset. Rounded backgrounds do not clip
children. The library reserves `FL_FREE_BOXTYPE`, `FL_FREE_BOXTYPE + 1` and `FL_FREE_BOXTYPE + 2`.

`BUILD_SHARED_LIBS` selects shared/static linkage.
`FLTK_CSS_FETCH_FLTK=OFF` requires an installed FLTK package.
`FLTK_CSS_BUILD_EXAMPLE` controls the theme studio and `BUILD_TESTING` controls
contract tests. `FLTK_DIR` selects an installed FLTK CMake package.

## Building the example

Save the complete C++ program as `main.cpp` and the CMake block as
`CMakeLists.txt` in an empty example directory. Set `CMAKE_PREFIX_PATH` to your
installed library and FLTK prefixes, for example:

```sh
cmake -S . -B build -DCMAKE_PREFIX_PATH="C:/sdk/widgets;C:/sdk/fltk"
cmake --build build --config Release
```

Use your actual installation paths and a Visual Studio developer terminal on
Windows. Match architecture, runtime and Release/Debug configuration. See the
[README](../README.md) for library build and installation instructions.

This reference describes the public headers in this repository. It covers the
library's declared API; inherited FLTK methods and private implementation helpers
are outside its scope. Keep it aligned with header changes. Windows is the local
validation target; this reference does not establish macOS/Linux runtime or
clean-machine distribution validation.

## Native three-state checkbox

```cpp
#include <fltk_tristate_check_button.h>
auto* check = new Fl_Tristate_Check_Button(20, 20, 200, 28, "Bold");
check->state(Fl_Tristate_Check_Button::State::mixed);
check->callback([](Fl_Widget* widget, void*) {
    auto state = static_cast<Fl_Tristate_Check_Button*>(widget)->state();
    // Host maps off/on/mixed to its own model.
}, nullptr);
```

This header-only C++17 control requires only FLTK and can be used without a CSS
object. Parent ownership, GUI thread and native toggle type apply. Programmatic
state changes are silent; mouse/Space/shortcut activation commits one callback
and cycles mixed -> on -> off -> mixed. Mixed is an active gray dash, not disabled.
Set host-owned labels/tooltips/legends to explain its domain meaning.

Use state(), not the inherited binary value(), to read three states. Native drag/
hide cancellation and focus remain available; when(0) stays silent. The existing
CSS apply(widget) recognizes Fl_Check_Button and applies palette/selection color.
No new CSS selector or model/storage dependency is added. See
[design](../fltk_tristate_check_button.h.design.md) and
[decision](adr/001-tristate-checkbox.md) for callback/qualification limits.

## Optional flat native appearance (0.1.2)

Call FLTK_Css::use_flat_scheme() once on the GUI thread before showing application
windows, then css.apply_palette() and css.apply(window). This explicit process-wide
opt-in replaces raised/sunken standard boxes/frames with solid fills and subtle
palette-derived edges. Content insets, native callbacks, values and keyboard editing
remain; later native popups and scrollbar buttons share it. CSS-aware wrappers keep
their stylesheet border/radius and hover/focus/checked rules.

Later Fl::scheme/reload_scheme replaces the mode. Default parse/apply never enables
it. Round/radio/custom boxtypes and native window title bars retain their rendering.
No parser property or UI framework dependency is added. See
[ADR-002](adr/002-flat-native-scheme.md).

## Compound native fields and CSS menus (0.1.3)

apply recognizes Fl_Input_Choice as input. Its internal native menu button uses
FL_FLAT_BOX and, after recursive styling, the editable child's background/ink.
FLTK retains the outer frame, geometry, editable values, standard items and callback.
This changes appearance only when CSS is explicitly applied; it does not select
a native scheme or replace the widget. CSS-aware Fl_Menu_Button wrappers clear
their pressed pseudo-state when the synchronous native menu returns, including
cancel. A widget tracker prevents access after deletion by a menu callback.

## Native tabs and browsers

In 0.1.4 browser identifies Fl_Browser_ subclasses and textfont/textsize/textcolor
follow resolved CSS. Fl_Tabs retains its selection-color for the active tab; child
pages use their resolved background as selection_color because that property paints
the inactive tab in native FLTK. Selection accents for fields/lists remain intact.

### Menu metric extension (0.2.0)

`menu-line-spacing: 0..32px` resolves to `FLTK_Css_Style::menu_line_spacing`
(default 4, non-inherited except explicit inherit). `apply_palette()` reads the
global menu selector and sets native `Fl::menu_linespacing`; standard themes use
10. A successful parse alone has no native side effect. This is process-wide
GUI-thread policy and does not provide horizontal padding. Rebuild consumers
after upgrading from 0.1.x because the public style value has grown.


### Internal menu row padding, 0.3.1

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

Since 0.3.2, apply_menu_defaults also replaces a native Fl_Menu_Bar default
FL_UP_BOX with FL_FLAT_BOX to remove raised-box spacing above its pulldown.
Custom explicit bar boxes are preserved; the popup keeps its own framed menu_box.

## Shared ribbon/property theme roles, 0.3.3

Standard theme_source values now include button.ribbon normal/hover/checked/active
chrome, button.bold/button.italic semantics and window.properties compact text.
Consumers supply semantic classes; common styles belong here rather than copied
application files. Theme strings remain library-owned and UI-thread application
rules are unchanged. No public C++ structure or ABI changes in this patch.
