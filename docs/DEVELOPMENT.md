# Development

`FLTK_Css::style` resolves parsed CSS rules against node metadata. CSS widgets
keep their metadata with the widget through `FLTK_Css_Widget_Info`; selector
resolution walks the actual FLTK parent chain.

`FLTK_Css::apply(widget)` applies resolved properties to ordinary native controls,
optionally recursing through groups. Native classification and property mapping
live in `fltk_css_widgets.cpp`, shared with CSS widget painting. Table and tree
implementation children are excluded from recursion. Tree item properties are
updated for both existing items and subsequently added items.

`apply(widget, "type")` overrides the selector type for one widget. Applications
can use this for their own headers or panels without adding application classes
as library dependencies. `apply_palette()` updates shared native colors and
tooltips; theme selection, file loading policy and application syntax colors
remain application responsibilities. All operations require the GUI thread.

Parser/cascade contracts run without a display. Additional native-widget
contracts are local checks enabled with `-DFLTK_CSS_NATIVE_TESTS=ON`; they need a
display. They cover ordinary inputs, text displays, trees, menus, checkboxes,
table child isolation, ancestor selectors and explicit node types. Native checks
default to OFF in hosted builds.

## API documentation

`docs/API.md` documents this repository's public headers, ownership rules and
CMake integration, with a complete C++ example. Update it when the public API
changes. The Penthario website links here rather than maintaining a second copy.

## Library website

`docs/index.html` is the standalone landing page. `docs/assets/logo.svg` is the
library's vector logo and favicon; `docs/style.css` provides responsive layout
and explicit light/dark themes. All assets and fonts are local or system-provided;
the only script is the small theme control; the library itself has no website dependency.

GitHub Pages can publish the default branch's `/docs` directory. Jekyll uses
`docs/_config.yml`, `jekyll-optional-front-matter` and the documentation layout
to render `API.md` and this guide as HTML. Repository-relative source links in
the Markdown are mapped to GitHub by the layout. Documentation stays owned by
this repository. The landing illustration is an HTML/CSS diagram, not a product
screenshot. The logo uses the same rounded-square geometry as the other widget
libraries, with a distinct symbol and accent color.

To build locally with Jekyll 3.10 and `kramdown-parser-gfm` installed:

```sh
jekyll build --source docs --destination build/site/fltk-css
python -m http.server 8000 --directory build/site
```

Open `http://localhost:8000/fltk-css/`. The destination includes the configured
repository base path so API-page assets resolve correctly. Publishing requires the repository's GitHub Pages setting;
adding these source files does not change that setting or publish the site.

## Website theme control

The homepage and documentation layout start with `data-theme="dark"`.
`theme.js` restores a saved light/dark choice before the body paints and attaches
the keyboard-accessible header button. The preference uses the site's own
`data-theme-key` in local storage; storage failures do not prevent switching.
The default is dark even when the operating system prefers light. Without
JavaScript, the pages retain their default dark appearance.

## API documentation order and library navigation

`API.md` starts with the public API's construction, ownership and behavior,
followed by a complete program. Detailed class/member references and usage
patterns precede supporting public data types and build details. Keep complete
examples self-contained when updating the API.

The homepage and documentation header include a native HTML `details` dropdown
before the theme button, linking to the other four library homepages. It uses
ordinary links and works without JavaScript. Update both headers when the
library list changes.

## Three-state control

The standalone fltk_tristate_check_button.h extends native checkbox input/painting
without CSS ownership or application logic. It is installed with the public SDK.
Native tests now include three-state interaction; tests/consumer independently
finds the installed package/header. The inspected FLTK binary setter cannot represent
mixed by value(2), so callers use the explicit state API. See
[modules](MODULES.md) and [ADR-001](adr/001-tristate-checkbox.md).

## Flat native appearance, 0.1.2

use_flat_scheme resets to FLTK base and registers simple standard box painters.
apply_palette still supplies current colors. CSS-aware boxes retain Paint_Scope.
The host explicitly chooses process-wide policy. See
[implementation](../fltk_css_scheme.cpp.design.md) and
[ADR-002](adr/002-flat-native-scheme.md).

## Native compound fields

Native styling removes the inner Fl_Input_Choice arrow frame and classifies its
parent as input. The recursive boundary reconciles the internal arrow fill/ink
after child selectors have resolved. Menu wrappers account for the release consumed
by FLTK's nested popup. Native contracts exercise real Space/Escape cancellation
and retained CSS state; the Typelior captures verify appearance in both palettes.

## Native tabs/browser correction, 0.1.4

Inactive Fl_Tabs headers use child selection_color, so the adapter maps tab-page
chrome to the page background. Browsers receive their native text properties and
a distinct browser selector. Native tests exercise switching and repeated apply.

## Menu metrics

The parser stores menu-line-spacing in the resolved style (native default 4px).
apply_palette resolves menu independently of window/field roles and updates
Fl::menu_linespacing on the GUI thread. All four canonical themes request 10px.
A plain parse/style/apply does not mutate this global metric. Last applied palette
wins across windows. Rebuild consumers of the enlarged 0.2.0 style value.

## Popup geometry and CSS scope

The active palette owns a copy of the global menu role. Its dedicated native
boxtype keeps a narrow frame. A registered native label type measures horizontal
padding inside the row highlight and draws the original text at that inset.
Late menu owners opt in through apply_menu_defaults after adding items; native
copy-on-write preserves readonly arrays and selection. This introduces no menu/widget registry or
FLTK source patch. The three reserved boxtypes, first free label type and item-pointer lifetime
are documented in API.md.

CSS is not currently an enable/disable switch. Native properties/palette and the
optional flat scheme are mutations, while CSS wrappers paint through their
stylesheet. A future true native mode must avoid these paths at startup or restore
the original state before live switching. Selecting Classic still applies CSS.

Native menubar owners use flat default bar geometry since 0.3.2. The independent
popup frame and padded labels remain unchanged. Actual title/pulldown window
edges and command activation are qualified in all four palettes.

## Shared ribbon and property roles (0.3.3)

All four standard palettes include button.ribbon (normal, hover, checked, active),
button.bold/button.italic and window.properties compact text. Ribbon chrome belongs
to the shared theme, not a document application's CSS copy. Hosts/components emit
the semantic classes and use the standard stylesheet; CSS does not own ribbon
layout, commands or authored document fonts. Typelior now consumes Office/dark
directly. The library embeds canonical CSS and installs the same files, without
runtime asset lookup or public C++ ABI changes. Native menu spacing/padding remains
the common 10px/8px contract. Applications still own genuine domain-specific roles,
for example SQL syntax, while common widgets/ribbons stay in this library.

Windows 0.3.3 qualification: build/tristate-vs native/style/checkbox suite passes
3/3; build/menu-consistency-install and build/consumer-menu-consistency pass the
installed package/header/theme consumer (1/1). Typelior's source suite passes
27/27 using the complete target. No public ABI changes or non-Windows qualification
are claimed. The older Ninja build requires an MSVC developer environment;
qualification here uses the Visual Studio generator.
