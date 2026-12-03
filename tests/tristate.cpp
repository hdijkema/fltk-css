// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#include "fltk_tristate_check_button.h"
#include <FL/Fl_Double_Window.H>
#include <iostream>
#include <stdexcept>

namespace {
void require(bool value, const char* message) { if (!value) throw std::runtime_error(message); }
}
// Native event payloads qualify commit/cancel behavior without OS automation.
int main() {
    try {
        Fl_Double_Window window(320, 130);
        auto* check = new Fl_Tristate_Check_Button(20, 20, 270, 28, "Three states");
        window.end(); window.show(); Fl::check();
        int callbacks = 0;
        check->callback([](Fl_Widget*, void* p) { ++*static_cast<int*>(p); }, &callbacks);
        using State = Fl_Tristate_Check_Button::State;
        require(check->state() == State::mixed && !check->value(), "Initial checkbox is not mixed");
        check->state(State::off); check->state(State::mixed);
        require(!callbacks, "Setter emitted a callback");
        Fl::focus(check);
        const int key = Fl::e_keysym, state = Fl::e_state, x = Fl::e_x, y = Fl::e_y;
        Fl::e_keysym = ' '; Fl::e_state = 0;
        for (auto expected : {State::on, State::off, State::mixed}) {
            const auto prior = callbacks;
            check->handle(FL_KEYDOWN);
            require(check->state() == expected && callbacks == prior + 1, "Space did not commit exactly one next state");
        }
        Fl::e_x = 30; Fl::e_y = 30;
        check->handle(FL_PUSH); check->handle(FL_RELEASE);
        require(check->state() == State::on && callbacks == 4, "Mouse did not commit exactly once");
        check->handle(FL_PUSH); Fl::e_x = 310; check->handle(FL_DRAG); check->handle(FL_RELEASE);
        require(check->state() == State::on && callbacks == 4, "Mouse drag cancellation changed state or notified");
        check->deactivate(); check->handle(FL_KEYDOWN);
        require(check->state() == State::on && callbacks == 4, "Disabled checkbox accepted a key");
        check->activate(); check->when(0); check->handle(FL_KEYDOWN);
        require(check->state() == State::off && callbacks == 4, "Silent activation lost state or emitted a callback");
        check->when(FL_WHEN_RELEASE); Fl::e_x = 30;
        check->handle(FL_PUSH); check->handle(FL_HIDE); check->handle(FL_RELEASE);
        require(check->state() == State::off && callbacks == 4, "Hide did not cancel pending activation");
        Fl::e_keysym = key; Fl::e_state = state; Fl::e_x = x; Fl::e_y = y;
        window.hide();
        std::cout << "PASS tri-state setters, Space/mouse cycle, callback count, cancellation and disabled input\n";
        return 0;
    } catch (const std::exception& error) { std::cerr << error.what() << '\n'; return 1; }
}
