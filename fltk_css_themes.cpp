#include "fltk_css.h"
#include "fltk_css_themes.h"
#include <stdexcept>

// The CSS files are canonical; CMake embeds identical text so applications need
// no runtime asset installation. Callers compose these values with local overlays.
const char* FLTK_Css::theme_source(const std::string& name)
{
    if(name=="light") return fltk_css_themes::light;
    if(name=="dark") return fltk_css_themes::dark;
    if(name=="classic") return fltk_css_themes::classic;
    if(name=="office") return fltk_css_themes::office;
    throw std::invalid_argument("Unknown fltk-css standard theme: "+name);
}
