cmake_minimum_required(VERSION 3.20)
project(RutubeYou LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Список исходников проекта
set(APP_SOURCES
    src/main.cpp
    src/App.cpp
    src/UI.cpp
)

if(ANDROID)
    # На Android собираем как shared-библиотеку для NativeActivity / SDL2
    add_library(${PROJECT_NAME} SHARED ${APP_SOURCES})
else()
    # На Windows собираем как обычное приложение
    add_executable(${PROJECT_NAME} ${APP_SOURCES})
endif()

# Папка с заголовочными файлами (.hpp)
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# На Windows убираем лишнее окно консоли в Release-сборке
if(WIN32)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        WIN32_EXECUTABLE $<IF:$<CONFIG:Release>,TRUE,FALSE>
    )
endif()

# Копируем папку assets (шрифты и т.д.) рядом с бинарником на Windows
if(WIN32)
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:${PROJECT_NAME}>/assets
    )
endif()