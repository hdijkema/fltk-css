#include "fltk_css_widgets.h"
#include <cstdlib>
#include <iostream>
#include <cmath>

namespace {
int checks = 0;
void check(bool condition, const char* message)
{
    ++checks;
    if (!condition) { std::cerr << "FAIL: " << message << '\n'; std::exit(1); }
}
}

int main(int argc, char** argv)
{
    FLTK_Css css;
    FLTK_Css_Node menu; menu.type="menu";
    check(css.style(menu).menu_line_spacing==4,"An unthemed menu retains native spacing");
    check(css.parse("menu { menu-line-spacing: 8px; } menu { menu-line-spacing: 10px; }"),"Menu spacing parses");
    check(css.style(menu).menu_line_spacing==10,"Later menu spacing overrides earlier rules");
    check(!css.parse("menu { menu-line-spacing: -1px; }"),"Negative menu spacing is rejected");
    check(css.style(menu).menu_line_spacing==10,"Failed spacing parse preserves the last theme");
    check(!css.parse("menu { menu-line-spacing: 33px; }"),"Excessive menu spacing is rejected");
    check(css.parse("menu { menu-line-spacing: initial; }"),"Native spacing can be restored explicitly");
    check(css.style(menu).menu_line_spacing==4,"Initial spacing is native FLTK's four pixels");
    check(css.parse("menu { menu-horizontal-padding: 8px; }"),"Horizontal menu padding parses");
    check(css.style(menu).menu_horizontal_padding==8,"Horizontal padding is retained");
    check(!css.parse("menu { menu-horizontal-padding: -1px; }"),"Negative menu padding is rejected");
    check(css.style(menu).menu_horizontal_padding==8,"Invalid padding keeps the previous theme");
    FLTK_Css_Node root;
    root.type = "window";
    root.classes = {"app"};
    FLTK_Css_Node group;
    group.type = "group";
    group.classes = {"card"};
    group.parent = &root;
    FLTK_Css_Node button;
    button.type = "button";
    button.id = "save";
    button.classes = {"primary", "wide"};
    button.parent = &group;

    check(css.parse(R"(
        /* Theme defaults */
        :root { color: #123; font-family: "Missing font", monospace; font-size: 12pt; font-weight: bold; }
        button, input { background: rgb(20, 30, 40); border: 2px solid #abc; border-radius: 8px; }
        .app button.primary { color: red; }
        .card > button.wide { color: green; }
        #save { color: blue; }
        button:hover { background-color: #456; }
        button:disabled { background-color: #789; }
    )"), "Parse supported CSS");
    auto s = css.style(button);
    check(s.color == fl_rgb_color(0, 0, 255), "ID specificity");
    check(s.background == fl_rgb_color(20, 30, 40), "rgb color");
    check(s.font_size == 16 && s.bold, "Font inheritance and point conversion");
    check(s.font_family == "\"Missing font\", monospace", "Font fallback list preserved");
    check(s.border_width == 2 && s.border_radius == 8, "Border shorthand and radius");
    check(s.border_color == fl_rgb_color(170, 187, 204), "Short hex color");
    check(css.style(group).border_width == 0, "Borders do not inherit");
    button.hovered = true;
    check(css.style(button).background == fl_rgb_color(68, 85, 102), "Hover matches");
    button.disabled = true;
    check(css.style(button).background == fl_rgb_color(119, 136, 153), "Disabled suppresses hover");
    button.disabled = button.hovered = false;

    check(css.parse("#save { color: red; } button { color: green !important; color: blue; }"), "Parse important");
    check(css.style(button).color == fl_rgb_color(0, 128, 0), "Important beats specificity and later normal declaration");
    check(css.parse("button { color: red; color: blue; } button { color: green; }"), "Parse source order");
    check(css.style(button).color == fl_rgb_color(0, 128, 0), "Last rule wins");
    check(css.parse(".app > button { color: red; } .card > button.primary.wide { color: blue; }"), "Parse child selectors");
    check(css.style(button).color == fl_rgb_color(0, 0, 255), "Child and compound class selectors");
    check(css.parse(".app button { color: red; } .card button { color: blue; }"), "Parse descendants");
    check(css.style(button).color == fl_rgb_color(0, 0, 255), "Equal specificity source order");
    check(css.parse(".app > button { color: red; }"), "Parse strict child test");
    check(css.style(button).color != fl_rgb_color(255, 0, 0), "Child selector cannot jump a parent");
    check(css.parse(".app > .card button { color: red; }"), "Parse chained combinators");
    check(css.style(button).color == fl_rgb_color(255, 0, 0), "Chained child and descendant combinators");
    check(css.parse("window { font-size: 20px; } button { font-size: initial; color: inherit; }"), "Parse explicit inheritance");
    check(css.style(button).font_size == 14, "Initial overrides inherited size");

    check(css.parse("button:focus:active:checked { font-style: italic; }"), "Parse combined states");
    button.focused = button.pressed = button.checked = true;
    check(css.style(button).italic, "Combined states match");
    button.pressed = false;
    check(!css.style(button).italic, "Combined states require every state");

    check(css.parse("button { color: #f00; }"), "Load baseline for atomicity");
    for (const auto* invalid : {
        "button { color: #xyz; }", "button { font-size: 0px; }", "button { font-size: 20em; }",
        "button { font-weight: 901; }", "button { border: 2px dashed red; }",
        "button { unknown: 1; }", "button:hovering { color: red; }", "button > { color: red; }",
        "button { color: red;", "button { font-family: \"unterminated; }", "/* unterminated",
        "button, { color: red; }", "button { background: rgb(256,0,0); }",
        "button { border-radius: -2px; }", "button { font-family: ; }",
        "button { color: red; } garbage", "button { color: red; input { color: blue; }}"
    }) {
        check(!css.parse(invalid), invalid);
        check(!css.errors().empty(), "Useful diagnostic available");
        check(css.style(button).color == fl_rgb_color(255, 0, 0), "Failed parse retains prior stylesheet");
    }
    check(!css.load("this-file-does-not-exist.css"), "Missing file returns error");
    check(css.style(button).color == fl_rgb_color(255, 0, 0), "Failed file load is atomic");
    check(css.parse("/* empty theme */"), "Empty stylesheet is valid");
    check(css.errors().empty(), "Successful parse clears diagnostics");

    // Resolve actual FLTK parent relationships without opening a display.
    check(css.parse("window { font-size: 18px; } .card > button { color: red; } .card button { font-weight: bold; }"), "Widget stylesheet");
    Fl_Css_Window window(css, 0, 0, 400, 300);
    Fl_Css_Group card(css, 0, 0, 300, 200);
    card.css_classes({"card"});
    Fl_Group* ordinary = new Fl_Group(0, 0, 200, 100);
    auto* nested = new Fl_Css_Button(css, 0, 0, 100, 40, "Nested");
    ordinary->end();
    card.end();
    window.end();
    check(nested->css_style().font_size == 18, "Widget ancestor font inheritance");
    check(nested->css_style().bold, "Descendant across ordinary group");
    check(nested->css_style().color != fl_rgb_color(255, 0, 0), "Child selector does not skip ordinary group");
    card.deactivate();
    check(nested->css_node().disabled, "Disabled parent disables CSS descendants");
    card.activate();
    check(!nested->css_node().disabled, "Reactivated parent enables CSS descendants");
    // Stack children must be removed before their parent's destructor.
    window.remove(card);
    for (int i = 1; i < argc; ++i) check(css.load(argv[i]), argv[i]);
    auto luminance=[](Fl_Color color) {
        unsigned char r,g,b; Fl::get_color(color,r,g,b);
        auto channel=[](unsigned char value) { const double c=value/255.0; return c<=.04045 ? c/12.92 : std::pow((c+.055)/1.055,2.4); };
        return .2126*channel(r)+.7152*channel(g)+.0722*channel(b);
    };
    auto contrast=[&](Fl_Color a,Fl_Color b) {
        const double left=luminance(a),right=luminance(b);
        return (std::max(left,right)+.05)/(std::min(left,right)+.05);
    };
    for(const char* theme : {"light","dark","classic","office"}) {
        check(css.parse(FLTK_Css::theme_source(theme)),"Standard theme parses");
        nested->type(FL_RADIO_BUTTON); nested->value(0);
        const auto unselected=nested->css_style().background;
        nested->value(1);
        check(nested->css_node().checked && nested->css_style().background!=unselected,"Selected native radio option has visible theme feedback");
        nested->value(0);
        check(!nested->css_node().checked && nested->css_style().background==unselected,"Unselected radio restores normal theme feedback");
        nested->type(FL_TOGGLE_BUTTON); nested->value(1);
        check(nested->css_node().checked && nested->css_style().background!=unselected,"Toggle options use the same persistent checked feedback");
        nested->type(FL_NORMAL_BUTTON);
        check(!nested->css_node().checked,"Ordinary momentary buttons do not acquire a persistent checked state");
        nested->value(0);
        FLTK_Css_Node ribbon; ribbon.type="button"; ribbon.classes={"ribbon"};
        const auto ribbon_style=css.style(ribbon);
        check(ribbon_style.background==css.style(root).background && ribbon_style.font_size==13,"Shared ribbon chrome follows the standard theme");
        ribbon.hovered=true;
        check(css.style(ribbon).background!=ribbon_style.background,"Shared ribbon hover is visible");
        ribbon.hovered=false; ribbon.checked=true;
        check(css.style(ribbon).background!=ribbon_style.background,"Shared ribbon checked state is visible");
        FLTK_Css_Node properties; properties.type="window"; properties.classes={"properties"};
        FLTK_Css_Node property_input; property_input.type="input"; property_input.parent=&properties;
        check(css.style(property_input).font_size==13,"Shared property roles keep compact native text");
        FLTK_Css_Node tabs; tabs.type="tabs";
        check(css.style(tabs).selection_color==css.style(root).background,"Native active tabs use the window surface instead of the text-selection accent");
        FLTK_Css_Node tree; tree.type="tree";
        const auto tree_style=css.style(tree);
        const auto selected_text=fl_contrast(tree_style.color,tree_style.selection_color);
        check(contrast(selected_text,tree_style.selection_color)>=4.5,"Native selected tree text has readable contrast");
        if(std::string(theme)=="light" || std::string(theme)=="office" || std::string(theme)=="classic")
            check(Fl::get_color(selected_text)==Fl::get_color(FL_WHITE),"Light desktop themes use white selection text on blue");
        FLTK_Css_Node field; field.type="input";
        check(css.style(field).border_width>=1,"Standard theme keeps a visible field boundary");
        check(contrast(css.style(field).border_color,css.style(field).background)>=3,"Standard field boundary has measurable contrast");
        check(contrast(css.style(field).color,css.style(field).background)>=4.5,"Standard field text is readable");
        field.focused=true;
        check(css.style(field).border_width>=1 && contrast(css.style(field).border_color,css.style(field).background)>=3,"Focused field retains its readable frame");
        field.focused=false; field.disabled=true;
        check(css.style(field).border_width>=1 && contrast(css.style(field).color,css.style(field).background)>=3,"Disabled fields retain a boundary and readable muted text");
    }
    bool unknown=false;
    try { FLTK_Css::theme_source("missing"); } catch(const std::invalid_argument&) { unknown=true; }
    check(unknown,"Unknown standard theme is rejected explicitly");
    std::cout << checks << " CSS checks passed\n";
}
