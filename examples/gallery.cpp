#include "fltk_css_widgets.h"
#include <FL/Fl_Image_Surface.H>
#include <FL/Fl_RGB_Image.H>
#include <FL/fl_ask.H>
#include <filesystem>
#include <fstream>
#include <iostream>

namespace {
Fl_Css_Box* label(FLTK_Css& css, int x, int y, int w, int h, const char* text,
                  std::vector<std::string> classes = {})
{
    auto* box = new Fl_Css_Box(css, x, y, w, h, text);
    box->css_classes(std::move(classes));
    box->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE | FL_ALIGN_CLIP);
    return box;
}

struct Gallery {
    FLTK_Css css;
    std::filesystem::path themes;
    Fl_Css_Window window;
    Fl_Css_Box* status = nullptr;
    Fl_Css_Button* dark = nullptr;
    Fl_Css_Button* light = nullptr;
    Fl_Css_Group* sample = nullptr;
    bool is_light = false;

    explicit Gallery(const std::filesystem::path& directory)
        : themes(directory), window(css, 100, 100, 1080, 764, "FLTK CSS / Theme studio")
    {
        window.css_classes({"app"});
        auto* rail = new Fl_Css_Group(css, 0, 0, 218, 764);
        rail->css_classes({"rail"});
        label(css, 24, 27, 172, 28, "fltk / css", {"brand"});
        label(css, 24, 57, 170, 24, "SMALL TOOLKIT. BIG CHARACTER.", {"micro"});
        label(css, 24, 124, 170, 24, "WORKSPACE", {"eyebrow"});
        auto* selected = label(css, 16, 162, 186, 44, "  Aa   Typography", {"nav", "selected"});
        selected->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
        label(css, 26, 217, 170, 30, "01   Font families", {"nav-detail"});
        label(css, 26, 252, 170, 30, "02   Type scale", {"nav-detail"});
        label(css, 26, 287, 170, 30, "03   Interactive states", {"nav-detail"});
        label(css, 24, 616, 170, 25, "NATIVE AT HEART", {"eyebrow"});
        label(css, 24, 646, 170, 24, "FLTK widgets.", {"rail-copy"});
        label(css, 24, 671, 170, 24, "Your visual language.", {"rail-copy"});
        label(css, 24, 721, 170, 20, "C++17  /  CSS  /  v0.1", {"micro"});
        rail->end();

        label(css, 252, 24, 440, 24, "COMPONENT LIBRARY     /     TYPOGRAPHY", {"eyebrow"});
        dark = new Fl_Css_Button(css, 858, 23, 90, 36, "Dark");
        dark->type(FL_TOGGLE_BUTTON);
        dark->css_classes({"theme-toggle"});
        dark->value(1);
        dark->callback([](Fl_Widget*, void* data) { static_cast<Gallery*>(data)->theme(false); }, this);
        light = new Fl_Css_Button(css, 954, 23, 90, 36, "Light");
        light->type(FL_TOGGLE_BUTTON);
        light->css_classes({"theme-toggle"});
        light->callback([](Fl_Widget*, void* data) { static_cast<Gallery*>(data)->theme(true); }, this);

        label(css, 252, 88, 700, 58, "Make native feel personal.", {"headline"});
        label(css, 254, 151, 770, 30, "A little CSS. A considered interface. Built with real FLTK widgets.", {"subtitle"});

        auto* specimen = new Fl_Css_Group(css, 252, 206, 792, 184);
        sample = specimen;
        specimen->css_classes({"card", "specimen"});
        label(css, 274, 221, 530, 26, "01  /  THE FONT IS PART OF THE FEELING", {"eyebrow"});
        label(css, 274, 260, 610, 67, "Aa  Beautifully simple.", {"display"});
        label(css, 276, 339, 550, 28, "Sans serif. Clear hierarchy. Room to breathe.", {"muted"});
        label(css, 881, 339, 140, 28, "40px / 700", {"code", "muted"});
        specimen->end();

        auto* fonts = new Fl_Css_Group(css, 252, 410, 384, 210);
        fonts->css_classes({"card"});
        label(css, 274, 425, 330, 26, "02  /  DIFFERENT VOICES", {"eyebrow"});
        label(css, 274, 463, 330, 38, "The quiet confidence of serif.", {"serif"});
        label(css, 274, 507, 330, 34, "const style = \"yours\";", {"code", "code-sample"});
        label(css, 274, 552, 330, 32, "A softer note, in italic.", {"italic"});
        fonts->end();

        auto* controls = new Fl_Css_Group(css, 656, 410, 388, 210);
        controls->css_classes({"card"});
        label(css, 678, 425, 340, 26, "03  /  MADE TO INTERACT", {"eyebrow"});
        auto* input = new Fl_Css_Input(css, 678, 465, 344, 42);
        input->value("A name for your next idea");
        input->css_classes({"text-field"});
        auto* primary = new Fl_Css_Button(css, 678, 523, 165, 43, "Create something");
        primary->css_classes({"primary"});
        primary->callback([](Fl_Widget*, void* data) {
            auto* gallery = static_cast<Gallery*>(data);
            gallery->status->copy_label("Ready. Your FLTK callback works, just as usual.");
            gallery->status->redraw();
        }, this);
        auto* disabled = new Fl_Css_Button(css, 855, 523, 167, 43, "Coming later");
        disabled->deactivate();
        label(css, 678, 575, 344, 27, "Try hover, click, Tab and keyboard focus.", {"muted", "small"});
        controls->end();

        auto* note = new Fl_Css_Group(css, 252, 640, 792, 70);
        note->css_classes({"note"});
        label(css, 272, 650, 752, 24, "Same widgets. A whole new atmosphere.", {"note-title"});
        label(css, 272, 677, 752, 23, "Switch themes above. Edit themes/dark.css or light.css, then press Reload CSS.", {"small", "muted"});
        note->end();
        status = label(css, 252, 725, 610, 25, "Ready. Styles are loaded from a real CSS file.", {"small", "muted"});
        auto* reload = new Fl_Css_Button(css, 900, 721, 144, 32, "Reload CSS");
        reload->css_classes({"quiet"});
        reload->callback([](Fl_Widget*, void* data) {
            auto* gallery = static_cast<Gallery*>(data);
            gallery->theme(gallery->is_light);
        }, this);
        window.end();
    }

    bool theme(bool light_theme)
    {
        if (!css.load((themes / (light_theme ? "light.css" : "dark.css")).string())) {
            status->copy_label(css.errors().front().c_str());
            status->redraw();
            std::cerr << css.errors().front() << '\n';
            return false;
        }
        is_light = light_theme;
        dark->value(!is_light);
        light->value(is_light);
        status->copy_label(is_light ? "Light theme loaded. Same CSS engine, a different mood." : "Dark theme loaded. Make something beautiful.");
        window.redraw();
        return true;
    }

    bool snapshot(const std::string& filename)
    {
        Fl_Image_Surface surface(window.w(), window.h());
        Fl_Surface_Device::push_current(&surface);
        // An unmapped FLTK window ignores damage(). Force a complete offscreen frame.
        window.clear_damage(FL_DAMAGE_ALL);
        surface.draw(&window);
        Fl_RGB_Image* image = surface.image();
        Fl_Surface_Device::pop_current();
        if (!image) return false;
        const int stride = image->ld() ? image->ld() : image->w() * image->d();
        auto pixel_matches = [&](int x, int y, Fl_Color expected) {
            uchar r, g, b;
            Fl::get_color(expected, r, g, b);
            const auto* pixel = reinterpret_cast<const uchar*>(image->data()[0] + y * stride + x * image->d());
            return pixel[0] == r && pixel[1] == g && pixel[2] == b;
        };
        if (!pixel_matches(240, 190, window.css_style().background) ||
            !pixel_matches(sample->x() + 5, sample->y() + sample->h() / 2, sample->css_style().background)) {
            delete image;
            std::cerr << "Incomplete theme render\n";
            return false;
        }
        std::ofstream file(filename, std::ios::binary);
        file << "P6\n" << image->w() << ' ' << image->h() << "\n255\n";
        for (int y = 0; y < image->h(); ++y)
            for (int x = 0; x < image->w(); ++x)
                file.write(image->data()[0] + y * stride + x * image->d(), 3);
        delete image;
        return file.good();
    }
};
}

int main(int argc, char** argv)
{
    const auto executable = std::filesystem::absolute(argv[0]);
    Gallery gallery(executable.parent_path() / "themes");
    if (!gallery.theme(false)) return 1;
    if (argc >= 3 && std::string(argv[1]) == "--snapshot") {
        gallery.window.set_visible(); // Allow offscreen drawing without mapping a native window.
        if (!gallery.snapshot(std::string(argv[2]) + "-dark.ppm")) return 2;
        if (!gallery.theme(true) || !gallery.snapshot(std::string(argv[2]) + "-light.ppm")) return 3;
        return 0;
    }
    gallery.window.show();
    return Fl::run();
}
