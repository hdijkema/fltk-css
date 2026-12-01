#include "fltk_css.h"
#include <FL/Fl.H>
#include <FL/fl_draw.H>

namespace {
// Native boxes have no widget pointer. Derive a quiet edge from the current
// foreground and supplied fill, so late menus/scrollbars follow either palette.
void edge(int x,int y,int w,int h,Fl_Color color) {
    if (w <= 0 || h <= 0) return;
    fl_color(fl_color_average(FL_FOREGROUND_COLOR,color,Fl::draw_box_active() ? .22f : .12f));
    fl_rect(x,y,w,h);
}
void box(int x,int y,int w,int h,Fl_Color color) {
    fl_color(color); fl_rectf(x,y,w,h); edge(x,y,w,h,color);
}
void down(int x,int y,int w,int h,Fl_Color color) {
    box(x,y,w,h,fl_color_average(FL_FOREGROUND_COLOR,color,.02f));
}
// Keep FLTK's established content geometry and focus painter while replacing
// raised/sunken decoration. No widget registry or stylesheet lifetime is needed.
void replace(Fl_Boxtype type,Fl_Box_Draw_F* draw) {
    Fl::set_boxtype(type,draw,static_cast<uchar>(Fl::box_dx(type)),static_cast<uchar>(Fl::box_dy(type)),static_cast<uchar>(Fl::box_dw(type)),static_cast<uchar>(Fl::box_dh(type)));
}
}

// Explicit application-wide opt-in. FLTK's scheme reset also selects its plain
// native arrows; CSS-specific boxtypes and the authored document remain separate.
void FLTK_Css::use_flat_scheme() {
    Fl::scheme("base");
    for (auto type : {FL_UP_BOX,FL_THIN_UP_BOX}) replace(type,box);
    for (auto type : {FL_DOWN_BOX,FL_THIN_DOWN_BOX}) replace(type,down);
    for (auto type : {FL_UP_FRAME,FL_DOWN_FRAME,FL_THIN_UP_FRAME,FL_THIN_DOWN_FRAME}) replace(type,edge);
    Fl::redraw();
}
