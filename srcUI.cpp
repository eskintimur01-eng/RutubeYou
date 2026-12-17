#include "UI.hpp"
#include "imgui.h"
#include <array>
#include <cstring>

namespace rutubeyou::ui {

std::string tab_title(NavTab tab) {
    switch (tab) {
        case NavTab::Home:           return "Главная";
        case NavTab::Catalog:        return "Каталог";
        case NavTab::MyStuff:        return "Моё";
        case NavTab::CatalogItems:   return "Кино и сериалы";
        case NavTab::MyItems:        return "Детям";
        case NavTab::TvChannels:     return "ТВ-каналы";
        case NavTab::NewsMedia:      return "Новости и СМИ";
        case NavTab::Shorts:         return "Shorts";
        case NavTab::Prostokvashino: return "Простоквашино";
        case NavTab::Sport:          return "Спорт";
        case NavTab::Bloggers:       return "Для блогеров";
        case NavTab::Subscriptions:  return "Подписки";
        case NavTab::History:        return "История просмотра";
        case NavTab::Playlists:      return "Плейлисты";
        case NavTab::WatchLater:     return "Смотреть позже";
        case NavTab::Comments:       return "Комментарии";
        case NavTab::Liked:          return "Понравилось";
    }
    return "Главная";
}

void render_header(AppState& state, const BrandLogo& logo) {
    ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->Pos);
    ImGui::SetNextWindowSize(ImVec2(viewport->Size.x, 56.0f));

    ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration |
                             ImGuiWindowFlags_NoMove |
                             ImGuiWindowFlags_NoSavedSettings |
                             ImGuiWindowFlags_NoBringToFrontOnFocus;

    ImGui::PushStyleColor(ImGuiCol_WindowBg, IM_COL32(18, 22, 26, 255));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(14.0f, 10.0f));

    if (ImGui::Begin("##Header", nullptr, flags)) {
        // Бургер-кнопка
        if (ImGui::Button("=", ImVec2(32, 32))) {
            state.sidebar_open = !state.sidebar_open;
        }
        ImGui::SameLine(0.0f, 14.0f);

        // Логотип RutubeYou + красная точка сверху
        ImVec2 logo_pos = ImGui::GetCursorScreenPos();
        ImGui::SetWindowFontScale(1.35f);
        ImGui::TextUnformatted("RUTUBEYOU");
        ImVec2 text_size = ImGui::CalcTextSize("RUTUBEYOU");
        ImGui::SetWindowFontScale(1.0f);

        if (logo.show_red_dot) {
            ImDrawList* draw = ImGui::GetWindowDrawList();
            ImVec2 dot_center(
                logo_pos.x + text_size.x + 6.0f + logo.dot_offset_x,
                logo_pos.y + 6.0f
            );
            draw->AddCircleFilled(dot_center, logo.dot_radius, IM_COL32(235, 38, 65, 255));
        }

        // Поле поиска по центру
        float search_width = ImGui::GetWindowWidth() * 0.36f;
        float search_x = (ImGui::GetWindowWidth() - search_width) * 0.5f;
        ImGui::SameLine(search_x);

        static char search_buf[256] = "";
        ImGui::SetNextItemWidth(search_width);
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 14.0f);
        if (ImGui::InputTextWithHint("##search", "Поиск", search_buf, sizeof(search_buf))) {
            state.search_query = search_buf;
        }
        ImGui::PopStyleVar();

        // Кнопка "Войти" справа
        ImGui::SameLine(ImGui::GetWindowWidth() - 96.0f);
        ImGui::PushStyleColor(ImGuiCol_Button, IM_COL32(240, 240, 245, 255));
        ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(15, 18, 22, 255));
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 16.0f);
        ImGui::Button("Войти", ImVec2(76, 32));
        ImGui::PopStyleVar();
        ImGui::PopStyleColor(2);
    }
    ImGui::End();
    ImGui::PopStyleVar();
    ImGui::PopStyleColor();
}

void render_sidebar(AppState& state) {
    if (!state.sidebar_open) return;

    ImGuiViewport* viewport = ImGui::GetMainViewport();
    float top_offset = 56.0f;
    ImGui::SetNextWindowPos(ImVec2(viewport->Pos.x, viewport->Pos.y + top_offset));
    ImGui::SetNextWindowSize(ImVec2(220.0f, viewport->Size.y - top_offset));

    ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration |
                             ImGuiWindowFlags_NoMove |
                             ImGuiWindowFlags_NoSavedSettings;

    ImGui::PushStyleColor(ImGuiCol_WindowBg, IM_COL32(18, 22, 26, 255));
    if (ImGui::Begin("##Sidebar", nullptr, flags)) {
        auto draw_tab = [&](NavTab tab) {
            bool selected = (state.active_tab == tab);
            if (selected) {
                ImGui::PushStyleColor(ImGuiCol_Button, IM_COL32(42, 48, 56, 255));
            } else {
                ImGui::PushStyleColor(ImGuiCol_Button, IM_COL32(0, 0, 0, 0));
            }
            if (ImGui::Button(tab_title(tab).c_str(), ImVec2(-1.0f, 34.0f))) {
                state.active_tab = tab;
            }
            ImGui::PopStyleColor();
        };

        const std::array<NavTab, 10> main_tabs = {
            NavTab::Home, NavTab::Catalog, NavTab::CatalogItems,
            NavTab::MyItems, NavTab::TvChannels, NavTab::NewsMedia,
            NavTab::Shorts, NavTab::Prostokvashino, NavTab::Sport,
            NavTab::Bloggers
        };
        for (auto tab : main_tabs) draw_tab(tab);

        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();
        ImGui::TextDisabled("Моё");
        ImGui::Spacing();

        const std::array<NavTab, 6> my_tabs = {
            NavTab::Subscriptions, NavTab::History, NavTab::Playlists,
            NavTab::WatchLater, NavTab::Comments, NavTab::Liked
        };
        for (auto tab : my_tabs) draw_tab(tab);
    }
    ImGui::End();
    ImGui::PopStyleColor();
}

void render_chips_bar(AppState& state) {
    ImGuiViewport* viewport = ImGui::GetMainViewport();
    float left_offset = state.sidebar_open ? 220.0f : 0.0f;
    ImGui::SetNextWindowPos(ImVec2(viewport->Pos.x + left_offset, viewport->Pos.y + 56.0f));
    ImGui::SetNextWindowSize(ImVec2(viewport->Size.x - left_offset, 48.0f));

    ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration |
                             ImGuiWindowFlags_NoMove |
                             ImGuiWindowFlags_NoSavedSettings |
                             ImGuiWindowFlags_HorizontalScrollbar;

    ImGui::PushStyleColor(ImGuiCol_WindowBg, IM_COL32(14, 17, 21, 255));
    if (ImGui::Begin("##Chips", nullptr, flags)) {
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 14.0f);
        for (size_t i = 0; i < state.chips.size(); ++i) {
            const std::string& chip = state.chips[i];
            bool active = (state.active_chip == chip);
            if (active) {
                ImGui::PushStyleColor(ImGuiCol_Button, IM_COL32(235, 238, 242, 255));
                ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(15, 18, 22, 255));
            } else {
                ImGui::PushStyleColor(ImGuiCol_Button, IM_COL32(34, 40, 48, 255));
                ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(230, 234, 240, 255));
            }
            if (ImGui::Button(chip.c_str(), ImVec2(0.0f, 30.0f))) {
                state.active_chip = chip;
            }
            ImGui::PopStyleColor(2);
            if (i + 1 < state.chips.size()) {
                ImGui::SameLine(0.0f, 8.0f);
            }
        }
        ImGui::PopStyleVar();
    }
    ImGui::End();
    ImGui::PopStyleColor();
}

void render_empty_tab_view(const AppState& state) {
    ImGuiViewport* viewport = ImGui::GetMainViewport();
    float left_offset = state.sidebar_open ? 220.0f : 0.0f;
    float top_offset = 104.0f;

    ImGui::SetNextWindowPos(ImVec2(viewport->Pos.x + left_offset, viewport->Pos.y + top_offset));
    ImGui::SetNextWindowSize(ImVec2(viewport->Size.x - left_offset, viewport->Size.y - top_offset));

    ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration |
                             ImGuiWindowFlags_NoMove |
                             ImGuiWindowFlags_NoSavedSettings;

    ImGui::PushStyleColor(ImGuiCol_WindowBg, IM_COL32(14, 17, 21, 255));
    if (ImGui::Begin("##Content", nullptr, flags)) {
        ImGui::SetCursorPos(ImVec2(32.0f, 32.0f));
        ImGui::SetWindowFontScale(1.6f);
        ImGui::Text("%s", tab_title(state.active_tab).c_str());
        ImGui::SetWindowFontScale(1.0f);

        ImGui::SetCursorPos(ImVec2(32.0f, 74.0f));
        ImGui::TextDisabled("Категория: %s", state.active_chip.c_str());

        ImGui::SetCursorPos(ImVec2(32.0f, 108.0f));
        ImGui::TextDisabled("Пустая вкладка (UI-каркас без видео)");
    }
    ImGui::End();
    ImGui::PopStyleColor();
}

} // namespace rutubeyou::uiShorts