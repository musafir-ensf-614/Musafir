cmake_minimum_required(VERSION 3.16)
# Release builds pass the version from the Git tag (v0.2 gives 0.2); other builds use the default.
set(MUSAFIR_VERSION "" CACHE STRING "Version shown in the app")
if(NOT MUSAFIR_VERSION)
    set(MUSAFIR_VERSION "0.1")
endif()
project(Musafir VERSION ${MUSAFIR_VERSION} LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Sql)

file(GLOB_RECURSE MUSAFIR_SOURCES
    ${CMAKE_SOURCE_DIR}/src/*.cpp
    ${CMAKE_SOURCE_DIR}/src/*.h
)

list(REMOVE_ITEM MUSAFIR_SOURCES "${CMAKE_SOURCE_DIR}/src/main.cpp")
add_library(MusafirCore OBJECT ${MUSAFIR_SOURCES})
target_include_directories(MusafirCore PUBLIC "${CMAKE_SOURCE_DIR}/src")
target_link_libraries(MusafirCore PUBLIC Qt6::Widgets Qt6::Sql)

# App icon: a Qt resource for the window icon, plus the file each system shows for the app.
set(MUSAFIR_APP_SOURCES src/main.cpp assets/icons/musafir.qrc)
if(WIN32)
    list(APPEND MUSAFIR_APP_SOURCES assets/icons/musafir.rc)
elseif(APPLE)
    set_source_files_properties(assets/icons/Musafir.icns PROPERTIES MACOSX_PACKAGE_LOCATION Resources)
    list(APPEND MUSAFIR_APP_SOURCES assets/icons/Musafir.icns)
endif()

# WIN32 and MACOSX_BUNDLE make a windowed app: no console on Windows, a Musafir.app on macOS.
add_executable(Musafir WIN32 MACOSX_BUNDLE ${MUSAFIR_APP_SOURCES})
target_link_libraries(Musafir PRIVATE MusafirCore)

if(APPLE)
    set_target_properties(Musafir PROPERTIES
        MACOSX_BUNDLE_ICON_FILE "Musafir.icns"
        MACOSX_BUNDLE_BUNDLE_NAME "Musafir"
        MACOSX_BUNDLE_GUI_IDENTIFIER "com.github.musafir-ensf-614.musafir"
        MACOSX_BUNDLE_BUNDLE_VERSION "${PROJECT_VERSION}"
        MACOSX_BUNDLE_SHORT_VERSION_STRING "${PROJECT_VERSION}")
endif()

# Integration tests use a temporary SQLite database, never the submitted user database.
option(MUSAFIR_BUILD_TESTS "Build Musafir integration and widget checks" OFF)
if(MUSAFIR_BUILD_TESTS)
    enable_testing()
    file(GLOB_RECURSE MUSAFIR_TEST_SOURCES
        ${CMAKE_SOURCE_DIR}/src/control/*.cpp
        ${CMAKE_SOURCE_DIR}/src/domain/*.cpp
        ${CMAKE_SOURCE_DIR}/src/data/*.cpp)
    add_executable(MusafirIntegrationTests tests/IntegrationTests.cpp ${MUSAFIR_TEST_SOURCES})
    target_include_directories(MusafirIntegrationTests PRIVATE ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(MusafirIntegrationTests PRIVATE Qt6::Core Qt6::Sql)
    add_test(NAME MusafirIntegrationTests COMMAND MusafirIntegrationTests)

    add_executable(MusafirWidgetTests tests/WidgetChecks.cpp)
    target_link_libraries(MusafirWidgetTests PRIVATE MusafirCore)
    add_test(NAME MusafirWidgetTests COMMAND MusafirWidgetTests)
    set_tests_properties(MusafirWidgetTests PROPERTIES
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
        TIMEOUT 30)
endif()
