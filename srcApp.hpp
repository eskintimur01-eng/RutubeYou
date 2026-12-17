#pragma once

#include "State.hpp"
#include "UI.hpp"

namespace rutubeyou {

class App {
public:
    App();

    void tick();
    void select_tab(NavTab tab);
    void select_chip(const std::string& chip);

    const AppState& state() const { return state_; }

private:
    AppState state_;
    ui::BrandLogo logo_;
};

} // namespace rutubeyou