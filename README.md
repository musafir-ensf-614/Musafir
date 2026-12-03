# Musafir source

Build with a C++17 compiler, CMake 3.16 or newer, and Qt 6 Widgets and Sql.
The Qt installation needs the SQLite driver and the platform plugin for
the operating system.

    cmake -S . -B build
    cmake --build build --config Release

If CMake cannot locate Qt, add -DCMAKE_PREFIX_PATH with the Qt installation
path to the configure command. Run Musafir from the build output directory
(build/Release for a multi-configuration Release build). The app creates
musafir.db beside the executable.

## Tests

    cmake -S . -B build -DMUSAFIR_BUILD_TESTS=ON
    cmake --build build --config Release
    ctest --test-dir build -C Release --output-on-failure

The tests use temporary SQLite databases. The widget test requires Qt's
offscreen platform plugin.
