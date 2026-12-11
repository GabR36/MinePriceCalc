# MinePriceCalc

A production cost calculator for Minecraft items. It records farming/crafting sessions, calculates the production cost of each item using proportional allocation, and compares it with market prices to identify what is worth selling.

![screenshot](images/screenshot.png)

## Features

### Items

Item registration with support for:

* Regular and enchanted items (linked to a base item)
* Composite items (crafted from other items)
* Crafting recipes (ingredients and quantities)
* Preferred price source: market, custom price, or recipe

### Market Prices

Manual registration of each item's market price, including update date and notes.

### Equipment

Equipment registration with total uses (durability). Used to calculate depreciation per session.

### Techniques

Each technique represents a farming or crafting method (e.g., mining, fishing, blaze farm). The **melt** value — value generated per hour of work — is configured globally in the Techniques tab and used by all techniques.

### Sessions

Recording of gameplay sessions per technique, including:

* Duration
* Items gained (income) and consumed (expenses)
* Equipment used (uses per session)

### Calculator

Calculates production prices for a technique based on the average of recorded sessions:

1. **Total value** = average time × global melt
2. **Expense cost** = sum of consumed items × effective price
3. **Depreciation** = average equipment usage × (price / total uses)
4. **Remaining value** = total value − expenses − depreciation
5. The remaining value is distributed among gained items via **proportional allocation**, with saturation at market price (no item receives a suggested price higher than the market)

Calculated custom prices can be saved and used as input costs in other techniques. A technique never uses its own calculated prices as input (no circular dependency).

### Sell List

Displays items with saved custom prices that **can be sold for profit** (production price ≤ market price). Automatically updates when prices are saved in the Calculator.

## Dependencies

* Qt 6 (Core, Gui, Widgets, Sql)
* CMake 3.16+
* C++17 compiler
* SQLite (included with Qt)

## Build

```bash
mkdir build && cd build
cmake ..
make -j$(nproc)
```

The database (`minepricecalc.db`) is automatically created on first run in the user data directory
(`~/.local/share/MinePriceCalc/MinePriceCalc/` on Linux, `%APPDATA%\MinePriceCalc\MinePriceCalc\` on Windows).

## Installers

Packaging files live in `packaging/`. Each script builds from the local source tree.

| System                        | Command                                                        | Output                          |
| ----------------------------- | -------------------------------------------------------------- | ------------------------------- |
| Debian / Ubuntu / Mint        | `packaging/debian/build.sh [--install]`                        | `build-deb/minepricecalc_*.deb` |
| Fedora / RHEL                 | `packaging/fedora/build.sh [--install]`                        | `build-rpm/RPMS/*/*.rpm`        |
| Arch / Manjaro                | `cd packaging/arch && makepkg -si`                             | `packaging/arch/*.pkg.tar.zst`  |
| Windows (Developer PowerShell)| `.\packaging\windows\build.ps1 -QtDir C:\Qt\6.8.0\msvc2022_64` | `build-win/minepricecalc-*-win64.exe` (+ `.zip`) |

The Windows installer needs Qt 6 (MSVC 64-bit), Visual Studio 2022, CMake and NSIS (`winget install NSIS.NSIS`).
It bundles the Qt DLLs and creates Start menu and desktop shortcuts.

Packages are built against the distro's Qt libraries, so build on the same distro version you'll install on.

To install directly without a package: `cmake --install build --prefix /usr/local` (as root).

## Project Structure

| File                 | Description                                   |
| -------------------- | --------------------------------------------- |
| `models.h`           | Data structs (Item, Session, Technique, etc.) |
| `database.h/cpp`     | SQLite access and calculations                |
| `mainwindow.h/cpp`   | Main window with tabs                         |
| `itemswidget`        | Items management tab                          |
| `marketpriceswidget` | Market prices tab                             |
| `equipmentwidget`    | Equipment tab                                 |
| `techniqueswidget`   | Techniques tab                                |
| `sessionswidget`     | Sessions tab                                  |
| `calculatorwidget`   | Price calculator tab                          |
| `selllistwidget`     | Sell list tab                                 |
