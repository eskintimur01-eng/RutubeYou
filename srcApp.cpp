#include "App.hpp"

namespace rutubeyou {

App::App() {
    logo_.text = "RutubeYou";
    logo_.show_red_dot = true;
}

void App::tick() {
    ui::render_header(state_, logo_);
    ui::render_sidebar(state_);
    ui::render_chips_bar(state_);
    ui::render_empty_tab_view(state_);
}

void App::select_tab(NavTab tab) {
    state_.active_tab = tab;
}

void App::select_chip(const std::string& chip) {
    state_.active_chip = chip;
}

} // namespace rutubeyou