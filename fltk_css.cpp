#include "fltk_css.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <fstream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <tuple>

namespace {
std::string trim(const std::string& s)
{
    const auto first = s.find_first_not_of(" \t\r\n\f");
    return first == std::string::npos ? "" : s.substr(first, s.find_last_not_of(" \t\r\n\f") - first + 1);
}

std::string lower(std::string s)
{
    for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

// Split only outside quoted strings and parentheses (font names, rgb()).
std::vector<std::string> split(const std::string& text, char delimiter)
{
    std::vector<std::string> result;
    std::size_t start = 0;
    char quote = 0;
    int depth = 0;
    for (std::size_t i = 0; i < text.size(); ++i) {
        const char c = text[i];
        if (quote) {
            if (c == '\\') ++i;
            else if (c == quote) quote = 0;
        } else if (c == '\'' || c == '"') quote = c;
        else if (c == '(') ++depth;
        else if (c == ')') { if (--depth < 0) throw std::runtime_error("Unexpected ')'"); }
        else if (c == delimiter && depth == 0) {
            result.push_back(trim(text.substr(start, i - start)));
            start = i + 1;
        }
    }
    if (quote || depth != 0) throw std::runtime_error("Unclosed string or parentheses");
    result.push_back(trim(text.substr(start)));
    return result;
}

int length(const std::string& value, int minimum, int maximum, bool points = false)
{
    std::size_t end = 0;
    const double number = std::stod(value, &end);
    const std::string unit = lower(trim(value.substr(end)));
    double pixels = number;
    if (unit == "pt" && points) pixels *= 96.0 / 72.0;
    else if (unit != "px" && !(unit.empty() && number == 0))
        throw std::runtime_error("Expected a px length" + std::string(points ? " (or pt for font-size)" : ""));
    if (!std::isfinite(pixels) || pixels < minimum || pixels > maximum)
        throw std::runtime_error("Length outside supported range");
    return static_cast<int>(std::lround(pixels));
}

Fl_Color color(const std::string& value)
{
    const std::string s = lower(trim(value));
    if (!s.empty() && s[0] == '#' && (s.size() == 4 || s.size() == 7)) {
        if (!std::all_of(s.begin() + 1, s.end(), [](unsigned char c) { return std::isxdigit(c); }))
            throw std::runtime_error("Invalid hexadecimal color");
        const unsigned int n = static_cast<unsigned int>(std::stoul(s.substr(1), nullptr, 16));
        if (s.size() == 4)
            return fl_rgb_color(static_cast<uchar>(((n >> 8) & 15) * 17),
                                static_cast<uchar>(((n >> 4) & 15) * 17), static_cast<uchar>((n & 15) * 17));
        return fl_rgb_color(static_cast<uchar>(n >> 16), static_cast<uchar>(n >> 8), static_cast<uchar>(n));
    }
    if (s.size() > 5 && s.substr(0, 4) == "rgb(" && s.back() == ')') {
        const auto channels = split(s.substr(4, s.size() - 5), ',');
        if (channels.size() != 3) throw std::runtime_error("rgb() needs three channels");
        std::array<uchar, 3> rgb{};
        for (std::size_t i = 0; i < 3; ++i) {
            std::size_t end = 0;
            const int n = std::stoi(channels[i], &end);
            if (end != channels[i].size() || n < 0 || n > 255)
                throw std::runtime_error("rgb() channels must be integers from 0 to 255");
            rgb[i] = static_cast<uchar>(n);
        }
        return fl_rgb_color(rgb[0], rgb[1], rgb[2]);
    }
    static const std::map<std::string, unsigned int> names = {
        {"black", 0x000000}, {"white", 0xffffff}, {"red", 0xff0000}, {"green", 0x008000},
        {"blue", 0x0000ff}, {"gray", 0x808080}, {"grey", 0x808080}, {"silver", 0xc0c0c0},
        {"orange", 0xffa500}, {"purple", 0x800080}, {"yellow", 0xffff00}, {"navy", 0x000080},
        {"teal", 0x008080}, {"lime", 0x00ff00}, {"aqua", 0x00ffff}, {"fuchsia", 0xff00ff},
        {"maroon", 0x800000}, {"olive", 0x808000}};
    const auto it = names.find(s);
    if (it != names.end()) return fl_rgb_color(static_cast<uchar>(it->second >> 16),
        static_cast<uchar>(it->second >> 8), static_cast<uchar>(it->second));
    throw std::runtime_error("Unsupported color: " + value);
}

enum Property { Background, Color, BorderColor, SelectionColor, Family, Size, Weight, Slant, Width, Radius, MenuLineSpacing, MenuPadding, PropertyCount };
struct Declaration { Property property; std::string value; bool important = false; };

void copy_property(FLTK_Css_Style& to, const FLTK_Css_Style& from, Property p)
{
    switch (p) {
    case Background: to.background = from.background; break;
    case Color: to.color = from.color; break;
    case BorderColor: to.border_color = from.border_color; break;
    case SelectionColor: to.selection_color = from.selection_color; break;
    case Family: to.font_family = from.font_family; break;
    case Size: to.font_size = from.font_size; break;
    case Weight: to.bold = from.bold; break;
    case Slant: to.italic = from.italic; break;
    case Width: to.border_width = from.border_width; break;
    case Radius: to.border_radius = from.border_radius; break;
    case MenuLineSpacing: to.menu_line_spacing = from.menu_line_spacing; break;
    case MenuPadding: to.menu_horizontal_padding = from.menu_horizontal_padding; break;
    default: break;
    }
}

void apply_declaration(FLTK_Css_Style& style, const Declaration& declaration, const FLTK_Css_Style& parent)
{
    const auto& value = declaration.value;
    const std::string normalized = lower(value);
    if (normalized == "inherit" || normalized == "initial") {
        copy_property(style, normalized == "inherit" ? parent : FLTK_Css_Style{}, declaration.property);
        return;
    }
    switch (declaration.property) {
    case Background: style.background = color(value); break;
    case Color: style.color = color(value); break;
    case BorderColor: style.border_color = color(value); break;
    case SelectionColor: style.selection_color = color(value); break;
    case Size: style.font_size = length(value, 1, 256, true); break;
    case Width: style.border_width = length(value, 0, 32); break;
    case Radius: style.border_radius = length(value, 0, 256); break;
    case MenuLineSpacing: style.menu_line_spacing = length(value, 0, 32); break;
    case MenuPadding: style.menu_horizontal_padding = length(value, 0, 24); break;
    case Family:
        for (const auto& family : split(value, ',')) {
            if (family.empty()) throw std::runtime_error("Empty font family");
            if (family.front() == '\'' || family.front() == '"') {
                if (family.size() < 3 || family.back() != family.front())
                    throw std::runtime_error("Invalid font family string");
            } else if (family.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 -_") != std::string::npos)
                throw std::runtime_error("Invalid font family");
        }
        style.font_family = value;
        break;
    case Weight:
        if (normalized == "bold") style.bold = true;
        else if (normalized == "normal") style.bold = false;
        else if (normalized.size() == 3 && normalized[0] >= '1' && normalized[0] <= '9' && normalized.substr(1) == "00")
            style.bold = normalized[0] >= '6';
        else throw std::runtime_error("font-weight must be normal, bold or 100..900");
        break;
    case Slant:
        if (normalized != "normal" && normalized != "italic")
            throw std::runtime_error("font-style must be normal or italic");
        style.italic = normalized == "italic";
        break;
    default: break;
    }
}

std::vector<Declaration> declarations(const std::string& body)
{
    static const std::map<std::string, Property> properties = {
        {"background", Background}, {"background-color", Background}, {"color", Color},
        {"border-color", BorderColor}, {"selection-color", SelectionColor}, {"font-family", Family},
        {"font-size", Size}, {"font-weight", Weight}, {"font-style", Slant},
        {"border-width", Width}, {"border-radius", Radius}, {"menu-line-spacing", MenuLineSpacing},
        {"menu-horizontal-padding", MenuPadding}};
    std::vector<Declaration> result;
    for (const auto& item : split(body, ';')) {
        if (item.empty()) continue;
        const auto colon = item.find(':');
        if (colon == std::string::npos) throw std::runtime_error("Expected property: value");
        const std::string name = lower(trim(item.substr(0, colon)));
        std::string value = trim(item.substr(colon + 1));
        bool important = false;
        const auto bang = value.rfind('!');
        if (bang != std::string::npos && lower(trim(value.substr(bang + 1))) == "important") {
            important = true;
            value = trim(value.substr(0, bang));
        }
        if (value.empty()) throw std::runtime_error("Empty value for " + name);
        if (name == "border") {
            if (lower(value) == "none") result.push_back({Width, "0", important});
            else if (lower(value) == "inherit" || lower(value) == "initial") {
                for (auto p : {Width, BorderColor}) result.push_back({p, value, important});
            } else {
                std::istringstream stream(value);
                std::string width, kind, rest;
                stream >> width >> kind;
                std::getline(stream, rest);
                if (lower(kind) != "solid" || trim(rest).empty())
                    throw std::runtime_error("border expects: <width> solid <color>, or none");
                result.push_back({Width, width, important});
                result.push_back({BorderColor, trim(rest), important});
            }
        } else {
            const auto it = properties.find(name);
            if (it == properties.end()) throw std::runtime_error("Unsupported property: " + name);
            result.push_back({it->second, value, important});
        }
    }
    FLTK_Css_Style test;
    for (const auto& d : result) apply_declaration(test, d, FLTK_Css_Style{});
    return result;
}

struct Part {
    std::string type, id;
    std::vector<std::string> classes, states;
    bool child = false;
};
struct Selector {
    std::vector<Part> parts;
    int ids = 0, classes = 0, types = 0;
};
bool name_char(unsigned char c) { return std::isalnum(c) || c == '-' || c == '_'; }

Selector selector(const std::string& text)
{
    Selector result;
    std::size_t i = 0;
    bool child = false;
    while (i < text.size()) {
        while (i < text.size() && std::isspace(static_cast<unsigned char>(text[i]))) ++i;
        if (i == text.size()) break;
        if (text[i] == '>') {
            if (result.parts.empty() || child) throw std::runtime_error("Unexpected child combinator");
            child = true;
            ++i;
            continue;
        }
        Part part;
        part.child = child;
        child = false;
        bool any = false;
        while (i < text.size() && text[i] != '>' && !std::isspace(static_cast<unsigned char>(text[i]))) {
            const char prefix = text[i];
            if (prefix == '*') {
                if (any) throw std::runtime_error("Unexpected '*'");
                part.type = "*";
                ++i;
                any = true;
                continue;
            }
            const bool decorated = prefix == '.' || prefix == '#' || prefix == ':';
            if (decorated) ++i;
            const auto start = i;
            while (i < text.size() && name_char(static_cast<unsigned char>(text[i]))) ++i;
            if (start == i) throw std::runtime_error("Unsupported selector near: " + text.substr(i));
            const auto name = text.substr(start, i - start);
            if (prefix == '.') { part.classes.push_back(name); ++result.classes; }
            else if (prefix == '#') {
                if (!part.id.empty()) throw std::runtime_error("Multiple IDs in one compound selector");
                part.id = name; ++result.ids;
            } else if (prefix == ':') {
                static const std::vector<std::string> states = {"hover", "focus", "active", "disabled", "enabled", "checked", "root"};
                if (std::find(states.begin(), states.end(), name) == states.end())
                    throw std::runtime_error("Unsupported pseudo-class: " + name);
                part.states.push_back(name); ++result.classes;
            } else {
                if (any) throw std::runtime_error("Unexpected type selector");
                part.type = lower(name); ++result.types;
            }
            any = true;
        }
        result.parts.push_back(std::move(part));
    }
    if (result.parts.empty() || child) throw std::runtime_error("Incomplete selector");
    return result;
}

bool matches(const Part& p, const FLTK_Css_Node& n)
{
    if (!p.type.empty() && p.type != "*" && p.type != lower(n.type)) return false;
    if (!p.id.empty() && p.id != n.id) return false;
    for (const auto& c : p.classes)
        if (std::find(n.classes.begin(), n.classes.end(), c) == n.classes.end()) return false;
    for (const auto& s : p.states) {
        if (s == "hover" && (!n.hovered || n.disabled)) return false;
        if (s == "focus" && (!n.focused || n.disabled)) return false;
        if (s == "active" && (!n.pressed || n.disabled)) return false;
        if (s == "disabled" && !n.disabled) return false;
        if (s == "enabled" && n.disabled) return false;
        if (s == "checked" && !n.checked) return false;
        if (s == "root" && n.parent) return false;
    }
    return true;
}

bool matches(const Selector& s, std::size_t index, const FLTK_Css_Node* node)
{
    if (!node || !matches(s.parts[index], *node)) return false;
    if (index == 0) return true;
    if (s.parts[index].child) return matches(s, index - 1, node->parent);
    for (auto parent = node->parent; parent; parent = parent->parent)
        if (matches(s, index - 1, parent)) return true;
    return false;
}

struct Rule { Selector selector; std::vector<Declaration> declarations; };
}

struct FLTK_Css::Data
{
    std::vector<Rule> rules;
    std::vector<std::string> errors;
};

FLTK_Css::FLTK_Css() : data_(std::make_unique<Data>()) {}
FLTK_Css::~FLTK_Css() = default;
const std::vector<std::string>& FLTK_Css::errors() const { return data_->errors; }

bool FLTK_Css::parse(const std::string& css)
{
    data_->errors.clear();
    std::size_t position = 0;
    try {
        // Replace comments with spaces, preserving positions and quoted comment markers.
        std::string text = css;
        char quote = 0;
        for (std::size_t i = 0; i < text.size(); ++i) {
            if (quote) {
                if (text[i] == '\\') ++i;
                else if (text[i] == quote) quote = 0;
            } else if (text[i] == '\'' || text[i] == '"') quote = text[i];
            else if (text[i] == '/' && i + 1 < text.size() && text[i + 1] == '*') {
                position = i;
                const auto end = text.find("*/", i + 2);
                if (end == std::string::npos) throw std::runtime_error("Unclosed comment");
                for (; i < end + 2; ++i) if (text[i] != '\n') text[i] = ' ';
                --i;
            }
        }
        std::vector<Rule> parsed;
        position = 0;
        while (position < text.size()) {
            while (position < text.size() && std::isspace(static_cast<unsigned char>(text[position]))) ++position;
            if (position == text.size()) break;
            const auto open = text.find('{', position);
            if (open == std::string::npos) throw std::runtime_error("Expected '{'");
            const std::string selectors = text.substr(position, open - position);
            std::size_t close = open + 1;
            quote = 0;
            for (; close < text.size(); ++close) {
                const char c = text[close];
                if (quote) {
                    if (c == '\\') ++close;
                    else if (c == quote) quote = 0;
                } else if (c == '\'' || c == '"') quote = c;
                else if (c == '}') break;
                else if (c == '{') throw std::runtime_error("Nested rules are not supported");
            }
            if (close >= text.size()) throw std::runtime_error("Expected '}'");
            const auto values = declarations(text.substr(open + 1, close - open - 1));
            for (const auto& s : split(selectors, ',')) parsed.push_back({selector(s), values});
            position = close + 1;
        }
        data_->rules = std::move(parsed);
        return true;
    } catch (const std::exception& error) {
        const auto line = 1 + std::count(css.begin(), css.begin() + static_cast<std::ptrdiff_t>(std::min(position, css.size())), '\n');
        data_->errors.push_back("Line " + std::to_string(line) + ": " + error.what());
        return false;
    }
}

bool FLTK_Css::load(const std::string& filename)
{
    std::ifstream input(filename, std::ios::binary);
    if (!input) { data_->errors = {"Cannot open stylesheet: " + filename}; return false; }
    std::ostringstream buffer;
    buffer << input.rdbuf();
    if (input.bad()) { data_->errors = {"Cannot read stylesheet: " + filename}; return false; }
    return parse(buffer.str());
}

FLTK_Css_Style FLTK_Css::style(const FLTK_Css_Node& node, const FLTK_Css_Style* parent_style) const
{
    // Resolve ancestors when called directly; widgets can pass an already resolved parent.
    FLTK_Css_Style parent;
    if (parent_style) parent = *parent_style;
    else if (node.parent) parent = style(*node.parent);
    FLTK_Css_Style result;
    for (auto p : {Color, Family, Size, Weight, Slant}) copy_property(result, parent, p);
    using Priority = std::tuple<bool, int, int, int, std::size_t>;
    std::array<Priority, PropertyCount> priorities{};
    std::array<const Declaration*, PropertyCount> winners{};
    std::size_t order = 0;
    for (const auto& rule : data_->rules) {
        ++order;
        if (!matches(rule.selector, rule.selector.parts.size() - 1, &node)) continue;
        for (const auto& d : rule.declarations) {
            Priority priority{d.important, rule.selector.ids, rule.selector.classes, rule.selector.types, order};
            if (!winners[d.property] || priority >= priorities[d.property]) {
                priorities[d.property] = priority;
                winners[d.property] = &d;
            }
        }
    }
    for (const auto* winner : winners) if (winner) apply_declaration(result, *winner, parent);
    return result;
}
