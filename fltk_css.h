#ifndef FLTK_CSS_H
#define FLTK_CSS_H

#include "fltk-css_global.h"
#include <FL/Enumerations.H>
#include <memory>
#include <string>
#include <vector>
class Fl_Widget;
class Fl_Menu_;

struct FLTK_Css_Node
{
    std::string type;
    std::string id;
    std::vector<std::string> classes;
    bool hovered = false;
    bool focused = false;
    bool pressed = false;
    bool disabled = false;
    bool checked = false;
    const FLTK_Css_Node* parent = nullptr;
};

struct FLTK_Css_Style
{
    Fl_Color background = fl_rgb_color(245, 246, 248);
    Fl_Color color = fl_rgb_color(30, 35, 45);
    Fl_Color border_color = fl_rgb_color(205, 210, 220);
    Fl_Color selection_color = fl_rgb_color(90, 100, 230);
    std::string font_family = "sans-serif";
    int font_size = 14;
    bool bold = false;
    bool italic = false;
    int border_width = 0;
    int border_radius = 0;
    // FLTK extension: extra pixels per menu row, applied process-wide by apply_palette.
    int menu_line_spacing = 4;
    int menu_horizontal_padding = 0;
};

// A failed load keeps the previous stylesheet. Use on the FLTK UI thread.
class FLTK_Css
{
public:
    FLTK_CSS_EXPORT FLTK_Css();
    FLTK_CSS_EXPORT ~FLTK_Css();
    FLTK_Css(const FLTK_Css&) = delete;
    FLTK_Css& operator=(const FLTK_Css&) = delete;

    FLTK_CSS_EXPORT bool parse(const std::string& css);
    FLTK_CSS_EXPORT bool load(const std::string& filename);
    FLTK_CSS_EXPORT const std::vector<std::string>& errors() const;
    FLTK_CSS_EXPORT FLTK_Css_Style style(const FLTK_Css_Node& node,
                         const FLTK_Css_Style* parent_style = nullptr) const;

    // Apply resolved styles to ordinary FLTK widgets on the GUI thread. Recursion
    // follows groups, but leaves table/tree internals to their native implementation.
    // Uses actual widget ancestry and CSS widget metadata for selector resolution.
    FLTK_CSS_EXPORT void apply(Fl_Widget&, bool recursive = true) const;
    // Apply one explicit selector type to one widget; no recursive child styling.
    FLTK_CSS_EXPORT void apply(Fl_Widget&, const char* type) const;
    // Update the shared FLTK palette and tooltip colors from two CSS node types.
    // Also apply menu-line-spacing from the global menu selector. This affects native
    // menus/dialogs created later; the last active palette wins. Call on the GUI thread.
    FLTK_CSS_EXPORT void apply_palette(const char* window_type = "window",
                                       const char* field_type = "input") const;
    // Apply the active palette's native popup metrics/font/colors to a late menu.
    // GUI thread, after adding items; no stylesheet/widget ownership retained.
    // Label text/callbacks/current selection are retained; copy-on-write may move
    // the item array. Custom labels/boxes remain caller-owned; normal labels get padding.
    FLTK_CSS_EXPORT static void apply_menu_defaults(Fl_Menu_&);

    // goal: Opt the application into flat native button/field/menu/tab borders.
    // pre: GUI thread, preferably before constructing/showing application windows.
    // result: Process-wide FLTK base scheme with flat standard boxes; palette,
    //         widget callbacks/values and native content insets are retained.
    // internals: Standard boxtype painters use current palette colors, including
    //            later popups. CSS-aware boxes keep their stylesheet rendering.
    // Calling Fl::scheme/reload_scheme later replaces this optional appearance.
    FLTK_CSS_EXPORT static void use_flat_scheme();

    // Immutable built-in light/dark/classic/office CSS. The library owns the
    // returned text until unload; append application CSS before parse(). Unknown
    // names throw std::invalid_argument and never alter an existing stylesheet.
    FLTK_CSS_EXPORT static const char* theme_source(const std::string& name);

private:
    struct Data;
    std::unique_ptr<Data> data_;
};

#endif // FLTK_CSS_H
