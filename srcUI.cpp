#include "UI.hpp"
#include <iostream>

namespace rutubeyou::ui {

std::string tab_title(NavTab tab) {
    switch (tab) {
        case NavTab::Home:            return "Главная";
        case NavTab::Catalog:         return "Каталог";
        case NavTab::MyStuff:         return "Моё";
        case NavTab::CatalogItems:    return "Каталог разделов";
        case NavTab::MyItems:         return "Мои разделы";
        case NavTab::TvChannels:      return "ТВ-каналы";
        case NavTab::NewsMedia:       return "Новости и СМИ";
        case NavTab::Shorts