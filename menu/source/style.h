// SPDX-License-Identifier: GPL-2.0-or-later

// The menu's styles: how the library looks and moves. A style is a folder: style.json (its colours, background, text,
// buttons, cursor and rules) and layout.js (where each game stands, each frame: JavaScript, run by QuickJS-ng). The ones
// that come with the menu are built in (styles/ in the source, styles_builtin.h); a user's go in /nx2-flow/styles/<id>/.
// docs/styles.md says everything a style can say.
#pragma once

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "ui_views.h"

namespace Flow {

using SwitchFrontend::Ui::Canvas;
using SwitchFrontend::Ui::Image;
using SwitchFrontend::Ui::u32;

/// One layer of a style's background, drawn back to front.
struct StyleLayer {
    std::string type;          // gradient, image, waves, bubbles, particles, glow
    u32 color{0xFFFFFFFFu}, top{}, bottom{};
    float from{0.0f}, to{1.0f}; // (gradient: from where to where down the screen, 0..1; to_floor: down to the shelf's floor)
    bool from_floor{}, to_floor{};
    std::string file;          // (image: a PNG, JPEG or GIF in the style's folder)
    std::string fit{"cover"};  // cover, contain, stretch, tile
    float alpha{1.0f};
    float pulse_min{1.0f}, pulse_max{1.0f}, pulse_period{0.0f}; // (alpha going between the two, over the period in seconds)
    float scroll_x{}, scroll_y{}; // (pixels a second)
    float x{0.5f}, y{0.5f}, radius{300.0f};
    int count{3};
    float size_min{20.0f}, size_max{60.0f};
    float speed{1.0f}, amplitude{30.0f}, wavelength{400.0f}, thickness{80.0f};
    int seed{1};
    // (the pictures, loaded when first drawn)
    bool loaded{};
    std::vector<Image> frames;
    std::vector<int> delays_ms;
    int total_ms{};
};

/// A button shown on the shelf: what it does stays the menu's (the button is fixed), the label is the style's.
struct StylePill {
    std::string action; // play, flip, options, start_settings, shelf, views
    std::string label;
};

struct Style {
    std::string id;             // the folder's name (a built-in's own)
    std::string name, author, description;
    bool builtin{};
    std::string folder;         // a user's: its folder on the card (as a path of the card); a built-in's: empty
    std::string native;         // a built-in's: the menu's own drawing of it, used when the menu draws in software
    std::string layout_source;  // layout.js
    std::string layout_name;    // (where it came from, for messages)
    bool endless{true};
    bool folders{};
    std::string navigation{"line"}; // line (left and right), grid
    int columns{1};
    std::string theme{"user"};  // dark, light, or the user's setting
    std::map<std::string, u32> colors;
    std::vector<StyleLayer> background; // empty: the menu's own wall and floor
    bool reflection{true}, floating{true}, cases{true};
    bool show_header{true}, show_host{true}, show_counter{true};
    bool show_title{true}, show_subtitle{true};
    bool show_clock{};
    int clock_x{-1}, clock_y{40}, clock_size{20}; // (x -1: the middle)
    u32 outline_color{};   // (0: the accent's)
    int title_y{-126}, title_size{28}, subtitle_y{-100}, subtitle_size{17}; // (from the bottom when negative)
    bool show_pills{true}, show_corners{true};
    std::vector<StylePill> pills; // empty: the menu's own
    std::string cursor_file;
    int cursor_hot_x{}, cursor_hot_y{}, cursor_size{48};
    bool cursor_player{};
    std::string cursor_player_text{"P1"};
    u32 cursor_player_color{0xFFE0B000u};
    bool cursor_loaded{};
    Image cursor;
    std::string problem;        // what was wrong with it (it is listed, and not used)
};

/// Every style: the built-in ones first, then the card's (/nx2-flow/styles/*/style.json), each by its folder's name.
std::vector<Style> LoadStyles();

/// A built-in style written to /nx2-flow/styles/<id>-copy/ (or -copy2...), to start one's own from. `to`: the folder made.
bool CopyStyle(const Style& style, std::string& to, std::string& error);

/// The menu's colours as the style says (after the dark or light theme is applied).
void ApplyStyleColors(const Style& style);

/// The style's background, its layers back to front. False when it has none (the menu draws its own). `selected_art`: the
/// selected game's cover, for a layer of type "selected" (null: none).
bool DrawStyleBackground(Canvas& c, Style& style, float time, float floor, const Image* selected_art = nullptr);

/// The style's cursor (its picture loaded the first time); null when it has none.
const Image* StyleCursor(Style& style);

/// What layout.js is given each frame.
struct LayoutInput {
    int count{};
    float position{};      // the eased place of the selected game (on an endless shelf, past the games' own places)
    int selected{};        // the selected game's place
    float time{}, flip{};
    int x{}, y{}, w{}, h{}; // the shelf's area
    float case_h{}, floor{};
    bool loop{}, gpu{};
    int columns{1};
};

/// What layout.js says of one game: where it stands, how it is turned, what it is.
struct LayoutItem {
    int place{};           // its place (the game: the place's index, round the games on an endless shelf)
    float x{}, y{}, h{};   // its middle on screen, and its height
    float yaw{}, pitch{}, roll{};
    float shade{};
    float aspect{0.615f}, depth{0.105f};
    bool plain{};          // a plain card, no case's rim or hinge
    bool reflect{true};
    float z{};             // drawn from the lowest to the highest
    bool icon{};           // its face is the game's icon, not its cover
    float gloss{};         // a glassy shine over its face, 0..1
    bool outline{};        // a ring round it (the selected one, say)
    // (its title written beside it: dx, dy from its middle; align left, center or right)
    bool label{};
    float label_dx{}, label_dy{};
    int label_size{18};
    std::string label_align{"center"};
    bool label_sub{};      // the publisher under the title
    float label_alpha{1.0f};
};

/// A style's layout.js, run each frame. One at a time: the style in use.
class StyleScript {
public:
    StyleScript();
    ~StyleScript();
    StyleScript(const StyleScript&) = delete;
    StyleScript& operator=(const StyleScript&) = delete;

    /// False, with `error`, when it doesn't load (a mistake in it, no function layout).
    bool Load(const Style& style, std::string& error);
    /// False, with `error`, when it fails or takes too long (a frame's budget).
    bool Layout(const LayoutInput& in, std::vector<LayoutItem>& out, std::string& error);
    void Unload();
    const std::string& Loaded() const { return loaded; }

private:
    struct Impl;
    std::unique_ptr<Impl> impl;
    std::string loaded;
};

} // namespace Flow
