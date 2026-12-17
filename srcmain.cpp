#include "App.hpp"
#include <iostream>

int main() {
    rutubeyou::App app;

    std::cout << "RutubeYou UI shell initialized\n";
    app.tick();

    app.select_tab(rutubeyou::NavTab::Shorts);
    app.select_chip("Музыка");
    app.tick();

    app.select_tab(rutubeyou::NavTab::Subscriptions);
    app.tick();

    // [UI-HOOK] Здесь позже появится главный цикл окна для Windows и Android
    return 0;
}