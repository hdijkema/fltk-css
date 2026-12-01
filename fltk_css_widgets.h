#ifndef FLTK_CSS_WIDGETS_H
#define FLTK_CSS_WIDGETS_H

#include "fltk_css.h"
#include <FL/Fl.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Double_Window.H>
#include <FL/Fl_Group.H>
#include <FL/Fl_Input.H>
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
        node.pressed = pressed_;
        node.disabled = !this->active_r();
        if (auto* button = dynamic_cast<const Fl_Button*>(this))
            node.checked = button->type() == FL_TOGGLE_BUTTON && button->value();
        return node;
    }

    FLTK_Css_Style css_style() const { return fltk_css_detail::resolve(stylesheet_, *this); }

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
        if constexpr (std::is_base_of_v<Fl_Menu_Button, Base>) {
            // Native menus consume their release inside popup(). Clear the CSS
            // press after that nested loop, respecting deletion by a callback.
            Fl_Widget_Tracker alive(this);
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
        Base::draw();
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
using Fl_Css_Window = Fl_Css_Widget<Fl_Double_Window>;

#endif
