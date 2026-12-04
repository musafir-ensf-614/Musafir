# Musafir

Musafir is a flight reservation system written in C++17 with Qt 6 Widgets and
SQLite. Customers search for and book flights, flight agents manage customers and
reservations, and administrators manage flights, routes and aircraft.

## Submission package

`Musafir_Implementation.zip` contains:

| Item | What it is |
|---|---|
| `Musafir_Design_Document.docx` and `.pdf` | The design document, in Word and PDF |
| `Diagrams/` | High-resolution versions of the diagrams in the design document, as `.svg` (to view) and `.drawio` (to edit in draw.io) |
| `Musafir_Executables/Windows/` | `Musafir.exe` with the Qt and Visual C++ libraries it needs |
| `Musafir_Executables/macOS/` | `Musafir.app`, for Apple silicon and Intel Macs (macOS 12 or later) |
| `Musafir_Executables/Linux/` | `Musafir-x86_64.AppImage`, a single file for 64-bit Linux |
| `Musafir_Source.zip` | The source code: `src/`, `tests/`, `assets/`, `CMakeLists.txt` and this README |

The package is built by the GitHub Actions workflow in
`.github/workflows/package.yml`, which also runs the tests on all three systems.

## Running the executables

Extract `Musafir_Implementation.zip` first. No installation is needed.

### Windows

1. Open `Musafir_Executables\Windows` and double-click `Musafir.exe`.
2. If Windows shows "Windows protected your PC", select **More info**, then
   **Run anyway**. This appears because the app is not signed by a publisher.

Keep the folder together: `Musafir.exe` needs the files beside it.

### macOS

1. Open `Musafir_Executables/macOS` and double-click `Musafir.app`. You can
   first drag it to the Applications folder.
2. The app is signed and notarized by Apple, so it opens normally.

If macOS instead says it cannot verify the app (a build without the Apple
signing keys), select **Done**, open **System Settings > Privacy & Security**,
select **Open Anyway** next to the Musafir message, and confirm.

### Linux

1. Open `Musafir_Executables/Linux`.
2. Make `Musafir-x86_64.AppImage` executable if it is not: right-click it,
   choose **Properties > Permissions** and allow running it as a program.
   In a terminal: `chmod +x Musafir-x86_64.AppImage`.
3. Double-click it, or run `./Musafir-x86_64.AppImage`.

If it reports that FUSE is missing, install `libfuse2` (Ubuntu 22.04:
`sudo apt install libfuse2`; Ubuntu 24.04: `sudo apt install libfuse2t64`), or
run `./Musafir-x86_64.AppImage --appimage-extract-and-run`.

## Demo accounts

| Role | Username | Password |
|---|---|---|
| Customer | `customer` | `customer123` |
| Flight agent | `agent` | `agent123` |
| System administrator | `admin` | `admin123` |

## Payments

Payments are simulated: no money is charged, and any details with a valid
format are accepted.

| Method | What to enter | Example |
|---|---|---|
| Credit card | Any 16-digit card number, the name on the card, an expiry date in MM/YY format that has not passed, and a 3-digit CVV | `4111111111111111`, `Test Customer`, `12/30`, `123` |
| Debit card | Any 16-digit card number and a 4-digit PIN | `1234567812345678`, `1234` |
| PayPal | Any email address and any password | `customer@example.com`, `password` |

Spaces in a card number are ignored.

## Where the data is stored

On the first start, Musafir creates `musafir.db` with sample routes, aircraft,
flights and accounts. Delete the file to start again with fresh sample data.

| System | Location |
|---|---|
| Windows | Beside `Musafir.exe` |
| macOS (`Musafir.app`) | `~/Library/Application Support/Musafir/musafir.db` |
| Linux (AppImage) | Beside the `.AppImage` file |
| Built from source, not as an app bundle | Beside the executable |

The monthly promotion appears to a customer once, on the first day of each
month. To see it again, delete the customer's rows in the `promotion_views`
table, for example `sqlite3 musafir.db "DELETE FROM promotion_views;"`.

## Building from source

You need a C++17 compiler, CMake 3.16 or newer, and Qt 6 (Widgets and Sql)
with the SQLite driver.

### Install the tools

**Windows.** Install [MSYS2](https://www.msys2.org), open the **MSYS2 UCRT64**
terminal and run:

    pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja mingw-w64-ucrt-x86_64-qt6-base

Run the build commands below in the same terminal. Alternatively, install Qt
with the [Qt Online Installer](https://www.qt.io/download-qt-installer) and
Visual Studio 2022, and use the "x64 Native Tools Command Prompt".

**macOS.** Install the Xcode command line tools (`xcode-select --install`) and
[Homebrew](https://brew.sh), then:

    brew install qt cmake

**Ubuntu or Debian:**

    sudo apt install build-essential cmake qt6-base-dev libqt6sql6-sqlite

**Fedora:**

    sudo dnf install gcc-c++ cmake qt6-qtbase-devel

### Build and run

From the folder that contains `CMakeLists.txt`:

    cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build --config Release

Then start the app:

| System | Command |
|---|---|
| Windows (MSYS2) | `build/Musafir.exe` |
| Windows (Visual Studio generator) | `build\Release\Musafir.exe` |
| macOS | `open build/Musafir.app` |
| Linux | `./build/Musafir` |

If CMake cannot find Qt, add `-DCMAKE_PREFIX_PATH=<path to Qt>` to the first
command, for example `-DCMAKE_PREFIX_PATH=$(brew --prefix qt)` on macOS or
`-DCMAKE_PREFIX_PATH=C:/Qt/6.8.3/msvc2022_64` for the Qt Online Installer.

## Tests

The tests are optional and are not part of the normal build.

    cmake -S . -B build -DMUSAFIR_BUILD_TESTS=ON
    cmake --build build --config Release
    ctest --test-dir build -C Release --output-on-failure

`MusafirIntegrationTests` checks the control, domain and data layers, and
`MusafirWidgetTests` drives the windows for each role. Both use temporary
SQLite databases, so they never touch your `musafir.db`. The widget test uses
Qt's offscreen platform plugin.
