#include "fltk_css_widgets.h"
#include <FL/fl_draw.H>
#include <FL/Fl_Text_Editor.H>
#include <FL/Fl_Menu_.H>
#include <FL/Fl_Menu_Bar.H>
#include <FL/Fl_Input_Choice.H>
#include <FL/Fl_Tree.H>
#include <FL/Fl_Table.H>
#include <FL/Fl_Tabs.H>
#include <FL/Fl_Browser_.H>
#include <FL/Fl_Scrollbar.H>
#include <FL/Fl_Check_Button.H>
#include <FL/Fl_Tooltip.H>
#include <algorithm>
#include <cctype>
#include <map>
#include <sstream>

namespace {
thread_local const FLTK_Css_Style* painting = nullptr;
FLTK_Css_Style active_menu;
constexpr Fl_Boxtype menu_box = static_cast<Fl_Boxtype>(FL_FREE_BOXTYPE + 2);
constexpr Fl_Labeltype menu_label = FL_FREE_LABELTYPE;

// FLTK measures this same label when calculating rows, menubar hits and submenus.
// Keep padding inside each item's highlight without inserting spaces into its text.
void measure_menu_label(const Fl_Label* label, int& w, int& h)
{
    Fl_Label native=*label;
    native.type=FL_NORMAL_LABEL;
    native.measure(w,h);
    w+=2*active_menu.menu_horizontal_padding;
}
void draw_menu_label(const Fl_Label* label, int x, int y, int w, int h, Fl_Align align)
{
    Fl_Label native=*label;
    native.type=FL_NORMAL_LABEL;
    const int padding=active_menu.menu_horizontal_padding;
    native.draw(x+padding,y,std::max(0,w-2*padding),h,align);
}

// Native replace() supplies copy-on-write for caller-owned const arrays. Its
// borrowed-string mode must keep the original label pointer, while add()-owned
// menus duplicate the identical text. Preserve the selected index across a copy.
void pad_menu_items(Fl_Menu_& menu)
{
    const auto type=active_menu.menu_horizontal_padding ? menu_label : FL_NORMAL_LABEL;
    const int count=menu.size();
    const auto* current=menu.mvalue();
    int first=-1, selected=-1;
    for(int i=0;i<count;++i) {
        const auto& item=menu.menu()[i];
        if(&item==current) selected=i;
        if(first<0 && item.text && (item.labeltype()==FL_NORMAL_LABEL || item.labeltype()==menu_label) && item.labeltype()!=type)
            first=i;
    }
    if(first<0) return;
    const char* original=menu.menu()[first].text;
    const std::string label=original;
    menu.replace(first,label.c_str());
    if(menu.menu()[first].text==label.c_str()) menu.replace(first,original);
    auto* items=const_cast<Fl_Menu_Item*>(menu.menu());
    for(int i=0;i<count;++i)
        if(items[i].text && (items[i].labeltype()==FL_NORMAL_LABEL || items[i].labeltype()==menu_label))
            items[i].labeltype(type);
    if(selected>=0) menu.value(selected);
    else menu.value(current);
}

// FLTK measures popup width and hit testing from this box's real content insets.
// Keep late keyboard/context popups independent of a borrowed parent paint scope.
void paint_menu(int x, int y, int w, int h, Fl_Color)
{
    if(w<=0 || h<=0) return;
    fl_color(active_menu.background);
    fl_rectf(x,y,w,h);
    fl_color(active_menu.border_color);
    const int border=std::min({active_menu.border_width,w/2,h/2});
    for(int edge=0; edge<border; ++edge)
        fl_rect(x+edge,y+edge,w-2*edge,h-2*edge);
}

void paint_box(int x, int y, int w, int h, Fl_Color fallback)
{
    if (w <= 0 || h <= 0) return;
    if (!painting) {
        // A native child can open its menu directly from the keyboard, bypassing
        // the parent's paint scope. Preserve a visible neutral boundary there too.
        fl_color(fallback); fl_rectf(x,y,w,h);
        fl_color(fl_color_average(FL_FOREGROUND_COLOR,fallback,.5f));
        fl_rect(x,y,w,h); return;
    }
    const auto& s = *painting;
    const int radius = std::min({s.border_radius, w / 2, h / 2});
    const int border = std::min({s.border_width, w / 2, h / 2});
    fl_color(border ? s.border_color : s.background);
    if (radius) fl_rounded_rectf(x, y, w, h, radius);
    else fl_rectf(x, y, w, h);
    if (border && w > 2 * border && h > 2 * border) {
        fl_color(s.background);
        const int inner_radius = std::max(0, radius - border);
        if (inner_radius) fl_rounded_rectf(x + border, y + border, w - 2 * border, h - 2 * border, inner_radius);
        else fl_rectf(x + border, y + border, w - 2 * border, h - 2 * border);
    }
}

std::string normalized(std::string text)
{
    std::string out;
    for (unsigned char c : text)
        if (!std::isspace(c) && c != '\'' && c != '"') out += static_cast<char>(std::tolower(c));
    return out;
}

Fl_Font font(const FLTK_Css_Style& style)
{
    const std::string key = style.font_family + (style.bold ? ":bold" : ":normal") + (style.italic ? ":italic" : "");
    static std::map<std::string, Fl_Font> cache;
    const auto known = cache.find(key);
    if (known != cache.end()) return known->second;
    // Generic FLTK families need no system font scan during application startup.
    static int count = -1;
    const int attributes = (style.bold ? FL_BOLD : 0) | (style.italic ? FL_ITALIC : 0);
    std::istringstream names(style.font_family);
    std::string name;
    Fl_Font chosen = FL_HELVETICA + attributes;
    while (std::getline(names, name, ',')) {
        name = normalized(name);
        if (name == "sans-serif" || name == "serif" || name == "monospace") {
            chosen = (name == "serif" ? FL_TIMES : name == "monospace" ? FL_COURIER : FL_HELVETICA) + attributes;
            break;
        }
        bool found = false;
        if(count<0)count=Fl::set_fonts("*");
        for (int i = 0; i < count; ++i) {
            int flags = 0;
            std::string actual = normalized(Fl::get_font_name(i, &flags));
            // FLTK returns display names including the face style suffix.
            if (flags & FL_ITALIC) {
                const auto at = actual.rfind("italic");
                if (at != std::string::npos && at + 6 == actual.size()) actual.erase(at);
                const auto oblique = actual.rfind("oblique");
                if (oblique != std::string::npos && oblique + 7 == actual.size()) actual.erase(oblique);
            }
            if (flags & FL_BOLD) {
                const auto at = actual.rfind("bold");
                if (at != std::string::npos && at + 4 == actual.size()) actual.erase(at);
            }
            if (actual == name && (flags & (FL_BOLD | FL_ITALIC)) == attributes) {
                chosen = i;
                found = true;
                break;
            }
        }
        if (found) break;
    }
    cache[key] = chosen;
    return chosen;
}
}

namespace fltk_css_detail {
Fl_Boxtype box_type(bool content_inset)
{
    static const bool initialized = [] {
        Fl::set_boxtype(FL_FREE_BOXTYPE, paint_box, 10, 7, 20, 14);
        Fl::set_boxtype(static_cast<Fl_Boxtype>(FL_FREE_BOXTYPE + 1), paint_box, 0, 0, 0, 0);
        return true;
    }();
    (void)initialized;
    return static_cast<Fl_Boxtype>(FL_FREE_BOXTYPE + (content_inset ? 0 : 1));
}

Paint_Scope::Paint_Scope(const FLTK_Css_Style& style) : previous_(painting) { painting = &style; }
Paint_Scope::~Paint_Scope() { painting = previous_; }

void apply(Fl_Widget& widget, const FLTK_Css_Style& style)
{
    const auto face = font(style);
    widget.color(style.background);
    widget.labelcolor(style.color);
    widget.labelfont(face);
    widget.labelsize(style.font_size);
    widget.selection_color(dynamic_cast<Fl_Button*>(&widget) ? style.background : style.selection_color);
    // FLTK paints an inactive tab with its page's selection_color, rather than
    // the tabs widget's color. A page is chrome, not a selectable list item.
    if (dynamic_cast<Fl_Tabs*>(widget.parent())) widget.selection_color(style.background);
    // A compound field has one outer frame; keep its native arrow unframed.
    // Editing, menu callbacks and FLTK's internal placement remain unchanged.
    if (auto* choice = dynamic_cast<Fl_Input_Choice*>(&widget)) {
        choice->menubutton()->box(FL_FLAT_BOX);
        FLTK_Css::apply_menu_defaults(*choice->menubutton());
    }
    if (auto* input = dynamic_cast<Fl_Input_*>(&widget)) {
        input->textfont(face);
        input->textsize(style.font_size);
        input->textcolor(style.color);
        input->cursor_color(style.color);
    }
    if (auto* view = dynamic_cast<Fl_Text_Display*>(&widget)) {
        view->textfont(face);
        view->textsize(style.font_size);
        view->textcolor(style.color);
        view->cursor_color(style.color);
        view->linenumber_bgcolor(style.background);
        view->linenumber_fgcolor(fl_color_average(style.color, style.background, 0.6f));
    }
    if (auto* menu = dynamic_cast<Fl_Menu_*>(&widget)) {
        FLTK_Css::apply_menu_defaults(*menu);
        menu->color(style.background);
        menu->selection_color(style.selection_color);
        menu->textfont(face);
        menu->textsize(style.font_size);
        menu->textcolor(style.color);
    }
    if (auto* browser = dynamic_cast<Fl_Browser_*>(&widget)) {
        browser->textfont(face);
        browser->textsize(style.font_size);
        browser->textcolor(style.color);
    }
    if (dynamic_cast<Fl_Check_Button*>(&widget)) widget.selection_color(style.selection_color);
    if (auto* tree = dynamic_cast<Fl_Tree*>(&widget)) {
        tree->item_labelfont(face);
        tree->item_labelsize(style.font_size);
        tree->item_labelfgcolor(style.color);
        tree->item_labelbgcolor(style.background);
        tree->connectorcolor(style.border_color);
        for (auto* item = tree->first(); item; item = tree->next(item)) {
            item->labelfont(face);
            item->labelsize(style.font_size);
            item->labelfgcolor(style.color);
            item->labelbgcolor(style.background);
        }
    }
}

// Classify native controls before their group/button base classes.
const char* native_type(const Fl_Widget& widget)
{
    if (widget.as_window()) return "window";
    if (dynamic_cast<const Fl_Menu_*>(&widget)) return "menu";
    if (dynamic_cast<const Fl_Text_Editor*>(&widget)) return "editor";
    if (dynamic_cast<const Fl_Text_Display*>(&widget)) return "display";
    if (dynamic_cast<const Fl_Input_*>(&widget)) return "input";
    if (dynamic_cast<const Fl_Input_Choice*>(&widget)) return "input";
    if (dynamic_cast<const Fl_Tree*>(&widget)) return "tree";
    if (dynamic_cast<const Fl_Browser_*>(&widget)) return "browser";
    if (dynamic_cast<const Fl_Table*>(&widget)) return "table";
    if (dynamic_cast<const Fl_Tabs*>(&widget)) return "tabs";
    if (dynamic_cast<const Fl_Scrollbar*>(&widget)) return "scrollbar";
    if (dynamic_cast<const Fl_Button*>(&widget)) return "button";
    if (dynamic_cast<const Fl_Box*>(&widget)) return "label";
    return widget.as_group() ? "group" : "widget";
}

// Keep the original exported entry point for existing CSS widget consumers.
FLTK_Css_Style resolve(const FLTK_Css& sheet, const Fl_Widget& widget)
{
    return resolve(sheet, widget, nullptr);
}

FLTK_Css_Style resolve(const FLTK_Css& sheet, const Fl_Widget& widget, const char* type)
{
    std::vector<const Fl_Widget*> chain;
    for (auto* current = &widget; current; current = current->parent()) chain.push_back(current);
    std::reverse(chain.begin(), chain.end());
    // Keep all actual FLTK ancestors, so child combinators never jump a group.
    std::vector<FLTK_Css_Node> nodes;
    nodes.reserve(chain.size());
    FLTK_Css_Style inherited;
    for (const auto* current : chain) {
        if (const auto* info = dynamic_cast<const FLTK_Css_Widget_Info*>(current)) nodes.push_back(info->css_node());
        else {
            FLTK_Css_Node node;
            node.type = native_type(*current);
            node.disabled = !current->active_r();
            nodes.push_back(std::move(node));
        }
        if (current == &widget && type) nodes.back().type = type;
        nodes.back().parent = nodes.size() > 1 ? &nodes[nodes.size() - 2] : nullptr;
        inherited = sheet.style(nodes.back(), &inherited);
    }
    return inherited;
}
}

void FLTK_Css::apply(Fl_Widget& widget, const char* type) const
{
    fltk_css_detail::apply(widget, fltk_css_detail::resolve(*this, widget, type));
    widget.redraw();
}

void FLTK_Css::apply(Fl_Widget& widget, bool recursive) const
{
    apply(widget, static_cast<const char*>(nullptr));
    // These widgets own implementation children whose colors/geometry must remain native.
    if (recursive && !dynamic_cast<Fl_Table*>(&widget) && !dynamic_cast<Fl_Tree*>(&widget))
        if (auto* group = widget.as_group())
            for (int i = 0; i < group->children(); ++i) apply(*group->child(i));
    // The internal menu is part of the editable field, not a second button face.
    if (auto* choice = dynamic_cast<Fl_Input_Choice*>(&widget)) {
        choice->menubutton()->color(choice->input()->color());
        choice->menubutton()->labelcolor(choice->input()->textcolor());
    }
}

void FLTK_Css::apply_palette(const char* window_type, const char* field_type) const
{
    FLTK_Css_Node node;
    node.type = window_type;
    const auto window = style(node);
    node.type = field_type;
    const auto field = style(node);
    node.type = "menu";
    const auto menu = style(node);
    active_menu = menu;
    Fl::set_boxtype(menu_box,paint_menu,2,2,4,4);
    Fl::set_labeltype(menu_label,draw_menu_label,measure_menu_label);
    Fl::menu_linespacing(menu.menu_line_spacing);
    unsigned char r, g, b;
    Fl::get_color(window.background, r, g, b);
    Fl::background(r, g, b);
    Fl::get_color(field.background, r, g, b);
    Fl::background2(r, g, b);
    Fl::get_color(window.color, r, g, b);
    Fl::foreground(r, g, b);
    Fl::get_color(window.selection_color, r, g, b);
    Fl::set_color(FL_SELECTION_COLOR, r, g, b);
    Fl_Tooltip::color(window.background);
    Fl_Tooltip::textcolor(window.color);
}

// Apply after population: plain menu items share measured inner padding, while
// the popup frame stays thin and native highlights include the added space.
void FLTK_Css::apply_menu_defaults(Fl_Menu_& menu)
{
    // Native menubar titles use box_dy()+1 as their gap above a pulldown.
    // A flat bar removes the raised-box inset; the popup keeps its own frame.
    if(dynamic_cast<Fl_Menu_Bar*>(&menu) && menu.box()==FL_UP_BOX)
        menu.box(FL_FLAT_BOX);
    const auto box = menu.menu_box();
    if (box==FL_NO_BOX || box==FL_UP_BOX || box==menu_box || box==fltk_css_detail::box_type(false))
        menu.menu_box(active_menu.menu_horizontal_padding ? menu_box : FL_UP_BOX);
    menu.color(active_menu.background);
    menu.selection_color(active_menu.selection_color);
    menu.textfont(font(active_menu));
    menu.textsize(active_menu.font_size);
    menu.textcolor(active_menu.color);
    pad_menu_items(menu);
}
