// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#pragma once
#include <FL/Fl.H>
#include <FL/Fl_Check_Button.H>
#include <FL/fl_draw.H>
#include <algorithm>

// goal: Native checkbox input with off/on/mixed values and a themed gray dash.
// pre: GUI thread; ordinary FLTK parent ownership. Do not change toggle type.
// result: Activation cycles mixed -> on -> off -> mixed, with one callback after
//         commit. state() is the authoritative value; inherited value() is binary.
// internals: Native mouse/keyboard/shortcut/focus handling commits through a local
//            callback, then the original callback receives the new state. Setters
//            are silent. Mixed has no domain meaning until assigned by the host.
class Fl_Tristate_Check_Button : public Fl_Check_Button {
public:
    enum class State { off, on, mixed };
    Fl_Tristate_Check_Button(int x, int y, int w, int h, const char* text = nullptr)
        : Fl_Check_Button(x, y, w, h, text) {}
    State state() const noexcept { return state_; }
    void state(State value) {
        state_ = value;
        Fl_Check_Button::value(value == State::on);
        redraw();
    }
    // Keep FLTK's drag cancellation and Space/shortcut/focus conventions. User
    // callbacks run only after native dispatch returns, and may delete this widget.
    int handle(int event) override {
        if (!active_r() && (event == FL_PUSH || event == FL_KEYDOWN || event == FL_SHORTCUT)) return 0;
        auto* saved_callback = callback();
        void* saved_context = user_data();
        const auto saved_when = when();
        bool committed = false;
        callback([](Fl_Widget*, void* context) { *static_cast<bool*>(context) = true; }, &committed);
        when(FL_WHEN_RELEASE);
        const auto handled = Fl_Check_Button::handle(event);
        callback(saved_callback, saved_context);
        when(static_cast<unsigned char>(saved_when));
        if (event == FL_HIDE || event == FL_DEACTIVATE) Fl_Check_Button::value(state_ == State::on);
        if (committed) {
            state(next(state_));
            set_changed();
            if (saved_when & (FL_WHEN_CHANGED | FL_WHEN_RELEASE)) do_callback();
        }
        return handled;
    }
protected:
    // Paint ordinary native labels, focus and square frame; replace only mixed ink.
    void draw() override {
        Fl_Check_Button::draw();
        auto displayed = state_;
        if (Fl::pushed() == this && bool(Fl_Check_Button::value()) != (state_ == State::on)) displayed = next(state_);
        if (displayed != State::mixed) return;
        const int side = std::min(labelsize(), 25);
        const int left = x() + Fl::box_dx(box()) + 2 + Fl::box_dx(down_box());
        const int top = y() + (h() - side) / 2 + Fl::box_dy(down_box());
        const int width = side - Fl::box_dw(down_box());
        const int height = side - Fl::box_dh(down_box());
        if (width < 4 || height < 4) return;
        const auto background = fl_color_average(labelcolor(), FL_BACKGROUND2_COLOR, .18f);
        fl_color(active_r() ? background : fl_inactive(background));
        fl_rectf(left, top, width, height);
        auto ink = fl_contrast(fl_color_average(labelcolor(), FL_BACKGROUND2_COLOR, .65f), background);
        fl_color(active_r() ? ink : fl_inactive(ink));
        fl_rectf(left + 2, top + height / 2 - 1, width - 4, 2);
    }
private:
    static State next(State value) { return value == State::mixed ? State::on : value == State::on ? State::off : State::mixed; }
    State state_ = State::mixed;
};
