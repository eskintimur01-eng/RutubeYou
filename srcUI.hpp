#pragma once

#include "State.hpp"
#include <string>

namespace rutubeyou::ui {

struct BrandLogo {
    std::string text = "RutubeYou";
    bool show_red_dot = true;
    float dot_radius = 4.0f;
    float dot_offset_x = 0.0f;
    float dot_offset_y = -6.0f;
};

std::string tab_title(NavTab tab);

void render_header(AppState& state, const BrandLogo& logo);
void render_sidebar(AppState& state);
void render_chips_bar(AppState& state);
void render_empty_tab_view(const AppState& state);

} // namespace rutubeyou::ui