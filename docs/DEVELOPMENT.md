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
and system light/dark themes. All assets and fonts are local or system-provided;
there is no JavaScript, tracking or build dependency in the library itself.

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
