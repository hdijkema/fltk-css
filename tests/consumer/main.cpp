// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#include <fltk_css.h>
#include <fltk_css_widgets.h>
#include <fltk_tristate_check_button.h>
#include <FL/Fl_Group.H>
#include <FL/Fl_Tabs.H>
#include <FL/Fl_Hold_Browser.H>
#include <iostream>
// Installed headers/exports must provide the standalone checkbox and native styling.
int main() {
    FLTK_Css standard;
    if(!standard.parse(FLTK_Css::theme_source("office"))) return 10;
    FLTK_Css_Node ribbon; ribbon.type="button"; ribbon.classes={"ribbon"};
    if(standard.style(ribbon).font_size!=13) return 13;
    standard.apply_palette();
    if(Fl::menu_linespacing()!=10) return 11;
    Fl_Menu_Button menu(0,0,180,28);
    menu.add("Padded");
    FLTK_Css::apply_menu_defaults(menu);
    if(Fl::box_dx(menu.menu_box())!=2 || menu.menu()[0].labeltype()==FL_NORMAL_LABEL) return 12;
    Fl_Css_Input_Choice choice(standard,0,0,180,32); choice.value("Editable");

    FLTK_Css::use_flat_scheme();
    FLTK_Css css;
    if (!css.parse("button { selection-color: #557799; }")) return 1;
    Fl_Tristate_Check_Button check(0, 0, 150, 28, "Installed");
    css.apply(check);
    check.state(Fl_Tristate_Check_Button::State::on);
    if (!check.value() || check.selection_color() != fl_rgb_color(0x55, 0x77, 0x99)) return 1;
    Fl_Group root(0,0,300,200);
    auto* tabs=new Fl_Tabs(0,0,300,200);
    auto* page=new Fl_Group(0,25,300,175,"Page");
    auto* browser=new Fl_Hold_Browser(5,30,290,160);
    page->end(); tabs->end(); root.end();
    if(!css.parse("* { selection-color: #0066cc; font-size: 13px; } group { background: #e4e6e8; }")) return 1;
    css.apply(root);
    if(page->selection_color()!=page->color() || browser->textsize()!=13) return 1;
    std::cout << "PASS installed tri-state header and CSS target\n";
    return 0;
}
