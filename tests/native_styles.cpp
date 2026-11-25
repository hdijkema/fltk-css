#include "fltk_css_widgets.h"
#include <FL/Fl_Check_Button.H>
#include <FL/Fl_Menu_Button.H>
#include <FL/Fl_Text_Display.H>
#include <FL/Fl_Text_Buffer.H>
#include <FL/Fl_Table.H>
#include <FL/Fl_Tree.H>
#include <iostream>
#include <stdexcept>

void check(bool condition, const char* message)
{
    if (!condition) throw std::runtime_error(message);
}
int main()
{
    try {
        FLTK_Css css;
        check(css.parse("window { background: #112233; color: #ddeeff; } "
                        ".card > input { background: #334455; color: #abcdef; } "
                        "display { font-family: monospace; font-size: 17px; color: #aabbcc; } "
                        "tree { color: #123456; border-color: #345678; } "
                        "button { selection-color: #557799; } "
                        "menu { color: #224466; font-size: 16px; } "
                        "special { color: #776655; }"), "Native stylesheet parses");
        Fl_Text_Buffer buffer;
        Fl_Css_Window window(css, 0, 0, 500, 500);
        auto* card = new Fl_Css_Group(css, 0, 0, 500, 500);
        card->css_classes({"card"});
        auto* input = new Fl_Input(0, 0, 100, 25);
        auto* display = new Fl_Text_Display(0, 30, 100, 50);
        display->buffer(&buffer);
        auto* tree = new Fl_Tree(0, 90, 100, 100);
        auto* existing = tree->add("existing");
        auto* table = new Fl_Table(110, 90, 100, 100);
        table->begin();
        auto* internal = new Fl_Button(0, 0, 50, 20);
        table->end();
        internal->color(FL_RED);
        auto* button = new Fl_Check_Button(0, 200, 100, 25);
        auto* menu = new Fl_Menu_Button(0, 230, 100, 25);
        card->end();
        window.end();
        css.apply(window);
        check(input->color() == fl_rgb_color(0x33,0x44,0x55) && input->textcolor() == fl_rgb_color(0xab,0xcd,0xef),
              "Native input resolves selectors through CSS ancestors");
        check(display->textfont() == FL_COURIER && display->textsize() == 17, "Display font properties");
        check(existing->labelfgcolor() == fl_rgb_color(0x12,0x34,0x56) &&
              tree->add("new")->labelfgcolor() == existing->labelfgcolor(), "Existing and future tree items");
        check(internal->color() == FL_RED, "Table internals retain their own styling");
        check(button->selection_color() == fl_rgb_color(0x55,0x77,0x99), "Checkbox selection color");
        check(menu->textcolor() == fl_rgb_color(0x22,0x44,0x66) && menu->textsize() == 16, "Native menu text");
        input->color(FL_BLUE);
        css.apply(window, false);
        check(input->color() == FL_BLUE, "Single-widget application does not recurse");
        css.apply(*input, "special");
        check(input->textcolor() == fl_rgb_color(0x77,0x66,0x55), "Explicit type override");
        css.apply_palette("window", "display");
        check(Fl::get_color(FL_FOREGROUND_COLOR) == fl_rgb_color(0xdd,0xee,0xff), "Shared foreground palette");
        display->buffer(nullptr);
        std::cout << "Native CSS contracts passed\n";
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
