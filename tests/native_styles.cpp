#include "fltk_css_widgets.h"
#include <FL/Fl_Check_Button.H>
#include <FL/Fl_Menu_Button.H>
#include <FL/Fl_Menu_Bar.H>
#include <FL/Fl_Menu_Window.H>
#include <FL/Fl_Input_Choice.H>
#include <FL/Fl_Text_Display.H>
#include <FL/Fl_Text_Buffer.H>
#include <FL/Fl_Table.H>
#include <FL/Fl_Tree.H>
#include <FL/Fl_Tabs.H>
#include <FL/Fl_Hold_Browser.H>
#include <FL/Fl_Image_Surface.H>
#include <memory>
#include <iostream>
#include <stdexcept>

void check(bool condition, const char* message)
{
    if (!condition) throw std::runtime_error(message);
}
// Cancel only the synthetic menu, retrying if native show has not grabbed yet.
void cancel_menu(void* context) {
    auto* menu = Fl::grab();
    if (!menu) { Fl::add_timeout(.01,cancel_menu,context); return; }
    *static_cast<bool*>(context) = true;
    const int key = Fl::e_keysym; Fl::e_keysym = FL_Escape;
    Fl::handle(FL_KEYDOWN,menu); Fl::e_keysym = key;
}
struct MenuProbe {
    int width=0, height=0, row_height=0, inset=0;
    bool click=false, hovered=false, filled=false;
    Fl_Color fill=FL_SELECTION_COLOR;
};
// Measure/click only the fixture's grabbed popup, including its right-side hit area.
void probe_menu(void* context)
{
    auto& probe=*static_cast<MenuProbe*>(context);
    auto* popup=Fl::grab();
    if(!popup) { Fl::add_timeout(.01,probe_menu,context); return; }
    probe.width=popup->w(); probe.height=popup->h();
    if(probe.click) {
        Fl::e_x=popup->w()-probe.inset-2;
        Fl::e_y=probe.inset+1+probe.row_height/2;
        Fl::e_x_root=popup->x_root()+Fl::e_x; Fl::e_y_root=popup->y_root()+Fl::e_y;
        if(!probe.hovered) {
            popup->handle(FL_MOVE);
            probe.hovered=true;
            Fl::add_timeout(.02,probe_menu,context);
            return;
        }
        Fl_Image_Surface surface(popup->w(),popup->h());
        Fl_Surface_Device::push_current(&surface);
        surface.draw(popup);
        std::unique_ptr<Fl_RGB_Image> pixels(surface.image());
        Fl_Surface_Device::pop_current();
        unsigned char r,g,b; Fl::get_color(probe.fill,r,g,b);
        probe.filled=true;
        for(int x : {probe.inset+2,popup->w()-probe.inset-3}) {
            const auto* pixel=reinterpret_cast<const unsigned char*>(pixels->data()[0])+
                (Fl::e_y*pixels->w()+x)*pixels->d();
            probe.filled=probe.filled && pixel[0]==r && pixel[1]==g && pixel[2]==b;
        }
        Fl::e_keysym=FL_Button+FL_LEFT_MOUSE; Fl::e_state=FL_BUTTON1; Fl::e_is_click=1;
        popup->handle(FL_PUSH);
        Fl::e_state=0; Fl::e_is_click=0;
        popup->handle(FL_RELEASE);
    } else {
        Fl::e_keysym=FL_Escape; Fl::handle(FL_KEYDOWN,popup);
    }
}
struct BarProbe {
    Fl_Menu_Bar* bar;
    int gap=-1, anchor=-1;
};
// Inspect only native menu windows created by our fixture, then choose its first
// command. This qualifies the real title-to-popup join, not just box properties.
void probe_bar(void* context)
{
    auto& probe=*static_cast<BarProbe*>(context);
    Fl_Window* title=nullptr;
    Fl_Window* dropdown=nullptr;
    const int bottom=probe.bar->window()->y_root()+probe.bar->y()+probe.bar->h();
    for(auto* window=Fl::first_window();window;window=Fl::next_window(window)) {
        if(!window->shown() || !dynamic_cast<Fl_Menu_Window*>(window) || window->w()>=probe.bar->w()) continue;
        if(window->y_root()>=bottom && window->h()>probe.bar->h()) dropdown=window;
        else if(window->y_root()<bottom && window->y_root()+window->h()<=bottom) title=window;
    }
    if(!title || !dropdown) return;
    probe.gap=dropdown->y_root()-(title->y_root()+title->h());
    probe.anchor=dropdown->y_root()-bottom;
    Fl::e_x=dropdown->w()-5; Fl::e_y=15;
    Fl::e_x_root=dropdown->x_root()+Fl::e_x; Fl::e_y_root=dropdown->y_root()+Fl::e_y;
    Fl::e_keysym=FL_Button+FL_LEFT_MOUSE; Fl::e_state=FL_BUTTON1; Fl::e_is_click=1;
    dropdown->handle(FL_PUSH);
    Fl::e_state=0; Fl::e_is_click=0; dropdown->handle(FL_RELEASE);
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
                        "tabs { selection-color: #ffffff; } "
                        "group { background: #e4e6e8; } "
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
        auto* size = new Fl_Input_Choice(0,270,100,28); size->add("11|13"); size->value("13");
        auto* styled_menu = new Fl_Css_Widget<Fl_Menu_Button>(css,150,230,100,28,"Options");
        styled_menu->css_type("button"); styled_menu->add("One");
        auto* tabs = new Fl_Tabs(260,300,220,150);
        auto* first = new Fl_Group(260,325,220,125,"First"); first->end();
        auto* second = new Fl_Group(260,325,220,125,"Second");
        auto* browser = new Fl_Hold_Browser(265,330,200,100); browser->add("Sample");
        second->end(); tabs->end(); tabs->value(first);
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
        check(first->selection_color()==first->color() && second->selection_color()==second->color(),
              "Inactive tabs use page chrome, not the global selection accent");
        check(tabs->selection_color()==fl_rgb_color(255,255,255),"Active tab retains its explicit selection color");
        check(browser->textsize()==browser->labelsize() && browser->textcolor()==browser->labelcolor(),
              "Native browser text follows the same stylesheet as labels");
        tabs->value(second); css.apply(window);
        check(first->selection_color()==first->color(),"Switching/reapplying theme changes inactive tab fill");
        check(size->menubutton()->box() == FL_FLAT_BOX && size->menubutton()->color() == size->input()->color() &&
              std::string(size->value()) == "13", "Compound input styling changed the value or kept a nested button frame");
        check(size->menubutton()->menu_box()!=FL_NO_BOX && size->menubutton()->menu_box()!=FL_FLAT_BOX,
              "Native compound popup retains a frame independently of its arrow");
        size->menubutton()->menu_box(FL_BORDER_BOX); css.apply(*size);
        check(size->menubutton()->menu_box()==FL_BORDER_BOX,"Explicit native popup box is preserved");
        window.show();
        bool cancelled = false;
        Fl::add_timeout(.01,cancel_menu,&cancelled);
        const int old_key = Fl::e_keysym, old_state = Fl::e_state;
        Fl::e_keysym = ' '; Fl::e_state = 0;
        styled_menu->handle(FL_KEYDOWN);
        Fl::e_keysym = old_key; Fl::e_state = old_state;
        Fl::remove_timeout(cancel_menu,&cancelled);
        check(cancelled && !styled_menu->css_node().pressed, "Native menu cancellation retained CSS pressed state");
        window.hide();
        input->color(FL_BLUE);
        css.apply(window, false);
        check(input->color() == FL_BLUE, "Single-widget application does not recurse");
        css.apply(*input, "special");
        check(input->textcolor() == fl_rgb_color(0x77,0x66,0x55), "Explicit type override");
        css.apply_palette("window", "display");
        check(Fl::get_color(FL_FOREGROUND_COLOR) == fl_rgb_color(0xdd,0xee,0xff), "Shared foreground palette");
        display->buffer(nullptr);
        for(const char* theme : {"light","dark","classic","office"}) {
            FLTK_Css standard;
            check(standard.parse(FLTK_Css::theme_source(theme)),"Built-in native theme parses");
            FLTK_Css::use_flat_scheme(); standard.apply_palette("window","input");
            check(Fl::menu_linespacing()==10,"Standard themes apply comfortable native menu spacing");
            Fl_Double_Window sample(500,180);
            Fl_Css_Input field(standard,20,30,200,32);
            Fl_Css_Input_Choice combo(standard,240,30,240,32);
            Fl_Menu_Button popup(20,80,200,28,"Popup");
            Fl_Menu_Bar bar(10,125,470,28);
            bar.add("View/First"); bar.add("View/Second");
            popup.box(FL_NO_BOX);
            popup.add("First",FL_CTRL+'f',nullptr);
            popup.add("Checked",0,nullptr,nullptr,FL_MENU_TOGGLE|FL_MENU_VALUE);
            popup.add("More/Leaf");
            combo.add("Alpha|Beta"); combo.value("Alpha"); sample.end(); standard.apply(sample);
            sample.show(); Fl::check();
            check(combo.css_node().type=="input" && combo.css_style().border_width>=1,"Editable combo uses CSS input styling and a real frame");
            check(combo.input()->x()-combo.x()==10 && combo.input()->y()-combo.y()==2,"Editable combo keeps stable text/arrow geometry");
            Fl::focus(combo.input());
            check(combo.css_node().focused,"Input child focus belongs to the compound field");
            combo.deactivate(); check(combo.css_node().disabled,"Compound disabled state follows its owner"); combo.activate();
            bool dismissed=false; Fl::add_timeout(.01,cancel_menu,&dismissed);
            Fl::e_x=combo.menubutton()->x()+10; Fl::e_y=combo.menubutton()->y()+10;
            Fl::e_x_root=sample.x_root()+Fl::e_x; Fl::e_y_root=sample.y_root()+Fl::e_y;
            Fl::e_keysym=FL_Button+FL_LEFT_MOUSE; Fl::e_state=FL_BUTTON1; Fl::e_is_click=1;
            Fl::handle(FL_PUSH,&sample); Fl::remove_timeout(cancel_menu,&dismissed); Fl::e_state=0;
            check(dismissed && std::string(combo.value())=="Alpha" && !combo.css_node().pressed,"Compound native popup cancels without value/pressed-state damage");
            FLTK_Css compact;
            check(compact.parse(std::string(FLTK_Css::theme_source(theme))+"menu { menu-horizontal-padding: 0px; }"),"Compact menu theme parses");
            compact.apply_palette(); FLTK_Css::apply_menu_defaults(popup);
            popup.menu_box(FL_BORDER_BOX);
            MenuProbe baseline;
            Fl::add_timeout(.01,probe_menu,&baseline);
            check(!popup.popup(),"Baseline native popup cancels");
            Fl::remove_timeout(probe_menu,&baseline);
            standard.apply_palette();
            popup.menu_box(FL_NO_BOX); FLTK_Css::apply_menu_defaults(popup);
            int measured_height=0; popup.menu()[0].measure(&measured_height,&popup);
            MenuProbe padded;
            padded.inset=Fl::box_dx(popup.menu_box());
            padded.row_height=measured_height+Fl::menu_linespacing(); padded.click=true;
            padded.fill=popup.selection_color();
            Fl::add_timeout(.01,probe_menu,&padded);
            bool click_timeout=false;
            Fl::add_timeout(.25,cancel_menu,&click_timeout);
            const auto* chosen=popup.popup();
            Fl::remove_timeout(probe_menu,&padded);
            Fl::remove_timeout(cancel_menu,&click_timeout);
            check(chosen==popup.menu(),"Right-side mouse hit still selects the first native menu row");
            check(padded.inset==2 && padded.width-baseline.width==18,
                  "Native row measurement includes internal padding with a narrow outer frame");
            check(padded.height-baseline.height==2,"Horizontal padding does not enlarge top/bottom gutters");
            check(padded.filled,"Hovered row includes both internal horizontal padding areas");
            check(std::string(popup.menu()[0].label())=="First" && popup.menu()[1].value(),"Padding keeps labels, shortcuts and check state intact");
            BarProbe join{&bar};
            Fl::e_x=bar.x()+20; Fl::e_y=bar.y()+12;
            Fl::e_x_root=sample.x_root()+Fl::e_x; Fl::e_y_root=sample.y_root()+Fl::e_y;
            Fl::add_timeout(.02,probe_bar,&join);
            bool bar_timeout=false; Fl::add_timeout(.3,cancel_menu,&bar_timeout);
            bar.play_menu(bar.menu());
            Fl::remove_timeout(probe_bar,&join); Fl::remove_timeout(cancel_menu,&bar_timeout);
            check(join.anchor==0 && join.gap==1,"Native pulldown meets the bar at its one-pixel seam, without raised-box spacing");
            check(bar.mvalue()==bar.menu()+1,"Menubar command remains clickable after styling");
            static const Fl_Menu_Item readonly[] = {
                {"Immutable first",FL_CTRL+'i',nullptr,nullptr,0},
                {"Immutable checked",0,nullptr,nullptr,FL_MENU_TOGGLE|FL_MENU_VALUE},
                {nullptr}
            };
            Fl_Menu_Button borrowed(0,0,0,0);
            borrowed.menu(readonly); borrowed.value(1);
            FLTK_Css::apply_menu_defaults(borrowed);
            check(borrowed.menu()!=readonly && readonly[0].labeltype()==FL_NORMAL_LABEL,
                  "Styling copies a readonly menu without mutating caller storage");
            check(borrowed.mvalue()==borrowed.menu()+1 && borrowed.menu()[1].value() &&
                  borrowed.menu()[0].shortcut()==(FL_CTRL+'i') &&
                  std::string(borrowed.menu()[0].label())=="Immutable first",
                  "Copy-on-write keeps current selection, labels, shortcuts and flags");
            const auto* stable=borrowed.menu();
            FLTK_Css::apply_menu_defaults(borrowed);
            check(borrowed.menu()==stable,"Repeated styling does not copy an already styled menu");
            compact.apply_palette(); FLTK_Css::apply_menu_defaults(borrowed);
            check(borrowed.menu()[0].labeltype()==FL_NORMAL_LABEL && borrowed.value()==1,
                  "Zero padding restores native label measurement and keeps selection");
            sample.hide();
        }
        std::cout << "Native CSS contracts passed\n";
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
