#ifndef FLTK_CSS_WIDGETS_H
#define FLTK_CSS_WIDGETS_H

#include "fltk_css.h"
#include <FL/Fl.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Double_Window.H>
#include <FL/Fl_Group.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Input_Choice.H>
#include <FL/fl_draw.H>
#include <algorithm>
#include <FL/Fl_Menu_Button.H>
#include <type_traits>
#include <utility>

// Metadata stays with the widget: no global registry or dangling widget entries.
class FLTK_CSS_EXPORT FLTK_Css_Widget_Info
{
public:
    virtual ~FLTK_Css_Widget_Info() = default;
    virtual FLTK_Css_Node css_node() const = 0;
};

namespace fltk_css_detail {
inline const char* type(const Fl_Widget*) { return "widget"; }
inline const char* type(const Fl_Button*) { return "button"; }
inline const char* type(const Fl_Input*) { return "input"; }
inline const char* type(const Fl_Input_Choice*) { return "input"; }
inline const char* type(const Fl_Double_Window*) { return "window"; }
inline const char* type(const Fl_Group*) { return "group"; }
inline const char* type(const Fl_Box*) { return "label"; }

FLTK_CSS_EXPORT const char* native_type(const Fl_Widget&);
FLTK_CSS_EXPORT FLTK_Css_Style resolve(const FLTK_Css&, const Fl_Widget&);
FLTK_CSS_EXPORT FLTK_Css_Style resolve(const FLTK_Css&, const Fl_Widget&, const char* type);
FLTK_CSS_EXPORT Fl_Boxtype box_type(bool content_inset = true);
FLTK_CSS_EXPORT void apply(Fl_Widget&, const FLTK_Css_Style&);

// FLTK boxtype callbacks have no widget argument. This scope supplies the style
// during native drawing, and restores it when a group draws nested CSS widgets.
class FLTK_CSS_EXPORT Paint_Scope
{
public:
    explicit Paint_Scope(const FLTK_Css_Style&);
    ~Paint_Scope();
    Paint_Scope(const Paint_Scope&) = delete;
    Paint_Scope& operator=(const Paint_Scope&) = delete;
private:
    const FLTK_Css_Style* previous_;
};
}

template<class Base>
class Fl_Css_Widget : public Base, public FLTK_Css_Widget_Info
{
public:
    // The stylesheet must outlive its widgets. FLTK owns children as usual.
    Fl_Css_Widget(FLTK_Css& stylesheet, int x, int y, int w, int h, const char* label = nullptr)
        : Base(x, y, w, h, label), stylesheet_(stylesheet)
    {
        this->box(fltk_css_detail::box_type(dynamic_cast<Fl_Box*>(this) == nullptr));
        // Buttons use a down_box while pressed. Keep both paths CSS-controlled.
        if (auto* button = dynamic_cast<Fl_Button*>(this)) button->down_box(fltk_css_detail::box_type());
        if constexpr (std::is_base_of_v<Fl_Input_Choice, Base>) resize(x,y,w,h);
    }

    void css_id(std::string id) { id_ = std::move(id); this->redraw(); }
    void css_type(std::string type) { type_ = std::move(type); this->redraw(); }
    void css_classes(std::vector<std::string> classes) { classes_ = std::move(classes); this->redraw(); }

    FLTK_Css_Node css_node() const override
    {
        FLTK_Css_Node node;
        node.type = type_.empty() ? fltk_css_detail::type(static_cast<const Base*>(this)) : type_;
        node.id = id_;
        node.classes = classes_;
        node.hovered = hovered_;
        node.focused = Fl::focus() == this;
        if constexpr (std::is_base_of_v<Fl_Input_Choice, Base>) node.focused = this->contains(Fl::focus());
        node.pressed = pressed_;
        node.disabled = !this->active_r();
        if (auto* button = dynamic_cast<const Fl_Button*>(this))
            node.checked = (button->type() == FL_TOGGLE_BUTTON || button->type() == FL_RADIO_BUTTON) && button->value();
        return node;
    }

    FLTK_Css_Style css_style() const { return fltk_css_detail::resolve(stylesheet_, *this); }

    // Compound fields keep a single outer frame and native input/menu children.
    // Text uses the same left inset as Fl_Css_Input; the arrow gets its own hit area.
    void resize(int x,int y,int w,int h) override
    {
        Base::resize(x,y,w,h);
        if constexpr (std::is_base_of_v<Fl_Input_Choice, Base>) {
            this->input()->resize(x+10,y+2,(std::max)(1,w-38),(std::max)(1,h-4));
            this->menubutton()->resize(x+w-26,y+2,24,(std::max)(1,h-4));
        }
    }

    int handle(int event) override
    {
        switch (event) {
        case FL_ENTER: hovered_ = true; this->redraw(); break;
        case FL_LEAVE: hovered_ = false; this->redraw(); break;
        case FL_PUSH: pressed_ = true; this->redraw(); break;
        case FL_RELEASE: pressed_ = false; this->redraw(); break;
        case FL_KEYDOWN:
            if (Fl::event_key() == ' ') { pressed_ = true; this->redraw(); }
            break;
        case FL_KEYUP: pressed_ = false; this->redraw(); break;
        case FL_FOCUS: case FL_UNFOCUS: this->redraw(); break;
        case FL_HIDE: case FL_DEACTIVATE:
            hovered_ = pressed_ = false; this->redraw(); break;
        default: break;
        }
        // Some FLTK callbacks delete their widget. Do not access this afterwards.
        if constexpr (std::is_base_of_v<Fl_Menu_Button, Base> || std::is_base_of_v<Fl_Input_Choice, Base>) {
            // Native menus consume their release inside popup(). Clear the CSS
            // press after that nested loop, respecting deletion by a callback.
            Fl_Widget_Tracker alive(this);
            // A native popup runs a nested event loop. Keep its CSS frame style
            // alive for that loop rather than inheriting the arrow's flat box.
            const auto popup_style=[this] {
                if constexpr (std::is_base_of_v<Fl_Input_Choice, Base>)
                    return fltk_css_detail::resolve(stylesheet_,*this->menubutton());
                else return css_style();
            }();
            fltk_css_detail::Paint_Scope popup_scope(popup_style);
            if constexpr (std::is_base_of_v<Fl_Input_Choice, Base>)
                FLTK_Css::apply_menu_defaults(*this->menubutton());
            else
                FLTK_Css::apply_menu_defaults(*this);
            const int handled = Base::handle(event);
            if (!alive.deleted() && pressed_) { pressed_ = false; this->redraw(); }
            return (event == FL_ENTER || event == FL_LEAVE) ? 1 : handled;
        } else {
            const int handled = Base::handle(event);
            return (event == FL_ENTER || event == FL_LEAVE) ? 1 : handled;
        }
    }

protected:
    void draw() override
    {
        const auto style = css_style();
        fltk_css_detail::apply(*this, style);
        fltk_css_detail::Paint_Scope scope(style);
        if constexpr (std::is_base_of_v<Fl_Input_Choice, Base>) {
            // Fl_Input_Choice::draw hard-codes native boxes. Paint its composition
            // here so CSS border/focus/radius properties apply to the entire field.
            fltk_css_detail::apply(*this->input(),style);
            const auto menu_style=fltk_css_detail::resolve(stylesheet_,*this->menubutton());
            fltk_css_detail::apply(*this->menubutton(),menu_style);
            this->input()->box(FL_FLAT_BOX);
            this->menubutton()->box(FL_FLAT_BOX);
            this->draw_box(this->box(),this->color());
            const int border=(std::max)(1,style.border_width);
            fl_push_clip(this->x()+border,this->y()+border,(std::max)(1,this->w()-2*border),(std::max)(1,this->h()-2*border));
            this->draw_child(*this->input());
            // Keep menu properties ready for both mouse and child-direct keyboard
            // popup paths, while its arrow belongs visually to the input surface.
            auto* arrow=this->menubutton();
            fl_draw_arrow(Fl_Rect(arrow->x(),arrow->y(),arrow->w(),arrow->h()),FL_ARROW_CHOICE,FL_ORIENT_NONE,
                          this->active_r() ? style.color : fl_inactive(style.color));
            fl_pop_clip();
            this->draw_label();
        } else Base::draw();
    }

private:
    FLTK_Css& stylesheet_;
    std::string id_;
    std::string type_;
    std::vector<std::string> classes_;
    bool hovered_ = false;
    bool pressed_ = false;
};

using Fl_Css_Button = Fl_Css_Widget<Fl_Button>;
using Fl_Css_Box = Fl_Css_Widget<Fl_Box>;
using Fl_Css_Group = Fl_Css_Widget<Fl_Group>;
using Fl_Css_Input = Fl_Css_Widget<Fl_Input>;
using Fl_Css_Input_Choice = Fl_Css_Widget<Fl_Input_Choice>;
using Fl_Css_Window = Fl_Css_Widget<Fl_Double_Window>;

#endif
