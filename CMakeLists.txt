cmake_minimum_required(VERSION 3.16)
project(Musafir VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Sql)

file(GLOB_RECURSE MUSAFIR_SOURCES
    ${CMAKE_SOURCE_DIR}/src/*.cpp
    ${CMAKE_SOURCE_DIR}/src/*.h
)

list(REMOVE_ITEM MUSAFIR_SOURCES "${CMAKE_SOURCE_DIR}/src/main.cpp")
add_library(MusafirCore OBJECT ${MUSAFIR_SOURCES})
target_include_directories(MusafirCore PUBLIC "${CMAKE_SOURCE_DIR}/src")
target_link_libraries(MusafirCore PUBLIC Qt6::Widgets Qt6::Sql)

add_executable(Musafir src/main.cpp)
target_link_libraries(Musafir PRIVATE MusafirCore)

if(WIN32)
    set_target_properties(Musafir PROPERTIES WIN32_EXECUTABLE TRUE)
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
