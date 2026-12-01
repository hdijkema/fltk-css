// SPDX-License-Identifier: LGPL-2.1-or-later
#include <fltk_css.h>
#include <fltk_tristate_check_button.h>
#include <iostream>
// Installed headers/exports must provide the standalone checkbox and native styling.
int main() {
    FLTK_Css::use_flat_scheme();
    FLTK_Css css;
    if (!css.parse("button { selection-color: #557799; }")) return 1;
    Fl_Tristate_Check_Button check(0, 0, 150, 28, "Installed");
    css.apply(check);
    check.state(Fl_Tristate_Check_Button::State::on);
    if (!check.value() || check.selection_color() != fl_rgb_color(0x55, 0x77, 0x99)) return 1;
    std::cout << "PASS installed tri-state header and CSS target\n";
    return 0;
}
