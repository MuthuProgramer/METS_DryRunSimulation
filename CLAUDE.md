# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

**METS Dry Run Simulation** — A Qt 5.14.2 Widgets + QML hybrid application that displays a 2D geospatial map with emitter markers, animated aircraft flight paths, and cockpit/radar instrumentation displays. Built for the DTARANG project by Data Patterns (India).

Single QML entry point: **`MapView.qml`** — loaded by `QQuickWidget` inside the `dp_aspj_map` widget (promoted Qt widget in the MainWindow's QStackedWidget).

## Build & Run

### Prerequisites
- Qt 5.14.2 with modules: `core`, `gui`, `widgets`, `qml`, `quick`, `quickwidgets`, `location`, `positioning`
- Compiler: GCC (Linux), or MinGW / MSVC (Windows)

### Geodesy library is platform-split (important)
The geodesy routines come from `LFLIB/DF_LibGeneration`, which ships **only** as a Windows DLL + MinGW import library. The `.pro` splits by platform:
- **Windows**: links the prebuilt lib — `win32: LIBS += -lDF_LibGeneration`
- **Non-Windows (Linux/macOS)**: compiles a native reimplementation, `DP_LocationFixing_Pro_posix.cpp`, instead of linking the DLL

So on Linux there is **no** DLL dependency. If you change geodesy behavior, keep `DP_LocationFixing_Pro_posix.cpp` and the Windows lib in sync.

### Build Commands
```bash
qmake DP-ASPJ-METS_DryRunSimulation.pro
make               # GCC / MinGW  (Linux: plain `make`)
nmake              # MSVC
```
The dev machine here is Linux; the resulting binary is `./DP-ASPJ-METS_DryRunSimulation`. A `compile_commands.json` is present for clangd/tooling.

### Run in Qt Creator
1. Open `DP-ASPJ-METS_DryRunSimulation.pro` in Qt Creator
2. Configure your kit (GCC / MinGW / MSVC)
3. Build and Run

### Debug Builds
```bash
qmake DP-ASPJ-METS_DryRunSimulation.pro CONFIG+=debug_and_release
make debug           # or nmake debug (MSVC)
```

## Architecture

```
DP-ASPJ-METS_DryRunSimulation/
├── main.cpp                    # Entry point — QApplication → MainWindow → showMaximized()
├── DP-ASPJ-METS_DryRunSimulation.pro   # qmake project file
├── resources.qrc               # QML + icons compiled into binary via rcc
│
├── MainWindow Layer (Qt Widgets)
│   ├── mainwindow.h/.cpp/.ui   # QMainWindow, QStackedWidget, model ownership, theme loading
│   └── dp_aspj_map.h/.cpp/.ui  # Primary map widget — hosts QQuickWidget, emitter CSV/toolbar
│
├── Qt Widgets Displays (sub-widgets in stacked widget)
│   ├── dp_rwr_flight_display.h/.cpp/.ui          # Flight display panel (Canvas-based)
│   ├── dp_rwr_flight_display_draw_functions.cpp  # Canvas drawing helpers (shapes, text, symbols)
│   ├── dp_rwr_polarplot_power_vs_doa.h/.cpp/.ui  # Polar plot widget (power vs DoA)
│   ├── dp_symbol_draw_polar_plot.h/.cpp          # Polar symbol rendering
│   ├── dp_aspj_loadsettings.h/.cpp (cloadsettings.ui)  # CLoadSettings dialog — load CSVs, set waypoints, speed
│   ├── dp_aspj_flightPlaybackControl.h/.cpp      # CDP_FlightPlaybackControl — VLC-style QDockWidget transport bar
│   ├── DP_EmitterRelParam.h/.cpp                 # Emitter relative parameter calculations
│   ├── DP_LocationFixing_Pro.h                   # Location fixing utilities (Windows path)
│   └── DP_LocationFixing_Pro_posix.cpp           # POSIX geodesy impl — built on non-Windows in place of the DLL
│
├── C++ Data Models (exposed to QML via setContextProperty in dp_aspj_map.cpp)
│   ├── dp_aspj_emitter_component.h/.cpp   # CDP_EmitterModel — QAbstractListModel of emitter markers
│   └── dp_aspj_flight_component.h/.cpp    # CDP_FlightController — aircraft flight sim (waypoints, interpolation, bearing)
│
├── Shared Constants & Types
│   ├── dp_aspj_comm.h          # Master include — aggregates all module headers (avoid circular deps)
│   ├── dp_aspj_macros.h        # Color codes, symbol codes, angle constants, pen widths
│   ├── dp_aspj_structures.h    # S_RWR_THREAT_SYMBOL_INFO, S_RWR_THREAT_LIST, display params
│   └── DP_Types.h              # Platform-agnostic type definitions (U8BIT, U16BIT, FDOUBLE, etc.)
│
├── QML UI (loaded by QQuickWidget in dp_aspj_map → resources.qrc)
│   ├── MapView.qml             # Main map view — Map with 5 layers (emitters, paths, aircraft)
│   ├── AircraftItem.qml        # Aircraft symbol with bearing rotation
│   ├── EmitterRangeRings.qml   # Concentric range rings around a target coordinate
│   ├── MapToolbar.qml          # Right-side vertical toolbar (toggles, flight controls)
│   └── RWRingsCanvas.qml       # Canvas-based range rings for aircraft when not flying
│
├── Res/Style/                    # ~35 QSS stylesheet themes (Charcoal, Sky, Neon, etc.)
├── icons/
│   ├── Fighter.png             # Aircraft symbol used by MapView.qml (64x64, pointing UP)
│   ├── emitter.png             # Emitter antenna icon
│   └── EmitterMarker.png       # Emitter icon used by MapView.qml
│
├── Inputs/
│   ├── Emitters_lat_lang.csv       # Emitter locations (lat, lng, range km) — 10 emitters
│   ├── Waypoints_lat_lang.csv      # Flight path waypoints (lat, lng) — 20 points
│   └── WayPoint_Emitter_Distance.csv     # Pre-computed waypoint-emitter distances
│
└── LFLIB/
    ├── DF_LibGeneration.dll       # External library (Windows)
    ├── libDF_LibGeneration.a      # External library (static)
    └── DF_LibGeneration.prl       # Linker metadata
```

## Key Components

### C++ Backend
> Note: the C++ classes use a `CDP_` prefix while their files/QML context names do not.
- **CDP_EmitterModel** (`dp_aspj_emitter_component.h`): `QAbstractListModel` with roles `NameRole`, `CoordinateRole`, `LatRole`, `LngRole`. Supports CSV loading, bounding circle calculation, and spline-interpolated emitter path. Connected to the flight controller via `setFlightController()`. Exposed as `emitterModel` to QML.
- **CDP_FlightController** (`dp_aspj_flight_component.h`): Manages aircraft simulation with waypoints, `QTimer`-based position interpolation at 20 Hz (50ms interval), bearing calculation via `QGeoCoordinate::azimuthTo()`. Default speed: 20000 m/s (~Mach 58). Q_INVOKABLE methods: `startFlight()`, `stopFlight()`, `resetFlight()`, `addWaypoint()`, `setSpeed()`, `autoFitMapToPath()`. Q_PROPERTY signals drive QML reactivity. Exposed as `flightController` to QML.
- **CDP_FlightPlaybackControl** (`dp_aspj_flightPlaybackControl.h`): Reusable VLC-style `QDockWidget` transport bar (prev / play-pause / stop / next + seek slider). Holds no flight logic — bind to a `CDP_FlightController` via `setController()`; it only drives and reflects controller state.
- **CLoadSettings** (`dp_aspj_loadsettings.h`, form `cloadsettings.ui`): QDialog for loading waypoints CSV, emitter CSV, and setting aircraft speed. Emits signals for file paths and speed changes.
- **dp_aspj_map** (`dp_aspj_map.h`): Widget container hosting `QQuickWidget` (promoted in `.ui` to load QML). Wires the QML context in `dp_aspj_map.cpp` via `setContextProperty()` — exposes `emitterModel`, `flightController`, `dpAspjMap` (this widget), and `g_bUseOnlineMap` (bool selecting the online tile server vs. offline tiles). Also creates a top `QToolBar` on show for emitter control.

> The model/controller instances are **not** `new`'d in `dp_aspj_map.cpp`; they live on the global `g_SDP_ASPJ_Handle` (`pm_cobj_emitterModel`, `pm_cobj_flightController`) and are only bound to the QML context here. Note also that stale `emittermodel.*` / `flightcontroller.*` object/moc artifacts from the pre-rename layout may linger in the build tree — the current source files are `dp_aspj_emitter_component.*` and `dp_aspj_flight_component.*`.

### Shared Types & Constants
- **DP_Types.h**: Platform-agnostic types (`U8BIT`, `U16BIT`, `FDOUBLE`, etc.) with MSVC/GCC compatibility.
- **dp_aspj_macros.h**: Color codes (RWR, polar plot), threat symbol codes (1–188), angle/degree constants, circle scaling factors, pen width presets, RWR color table.
- **dp_aspj_structures.h**: `S_RWR_THREAT_SYMBOL_INFO` (per-threat data), `S_RWR_THREAT_LIST` (128 threats), waypoint/emitter location structs, global handle `g_SDP_ASPJ_Handle`.
- **dp_aspj_comm.h**: Master include — aggregates all module headers. Avoid circular dependencies.
- **DP_EmitterRelParam.h/cpp**: Emitter relative parameter calculations (distance, angle between waypoints and emitters).
- **DP_LocationFixing_Pro.h**: Location fixing utilities.

### QML Frontend
- **MapView.qml** (only QML entry point): Loaded by `QQuickWidget` inside `dp_aspj_map`. Contains a `Map` with 5 layers:
  1. Emitter markers via `MapItemView` + `EmitterMarker.png`
  2. Completed flight path — green `MapPolyline`
  3. Remaining flight path — blue `MapPolyline`
  4. Aircraft icon + range rings via `MapQuickItem`
  5. 5km emitter range circles (visible when aircraft is within 20km)
  - Custom tile server: `maps.datapatterns.co.in`
  - Includes: `MapToolbar`, status overlay, zoom controls, degree tick labels
- **MapToolbar.qml**: Right-side vertical toolbar with toggles (emitters, LOB history, auto-align, measure distance, range rings, auto-bearing) and flight controls (start/stop/reset).
- **AircraftItem.qml**: Aircraft symbol with bearing rotation.
- **EmitterRangeRings.qml**: Concentric range circles around a target coordinate.
- **RWRingsCanvas.qml**: Canvas-based range rings (5–25 km) drawn for aircraft when not flying.

### Qt Widgets Displays
- **dp_aspj_map**: Main widget container — hosts `QQuickWidget`, has emitter CSV loading and path toggle toolbars.
- **dp_rwr_flight_display**: Standalone Canvas-based flight display panel (~984 lines). Uses `QPainter` for custom rendering with gradient circles, threat symbols, and text overlays.
- **dp_rwr_polarplot_power_vs_doa**: Polar plot widget (power vs Direction of Arrival).
- **dp_spline_interpolation**: Cubic spline interpolation for smoothing paths (distance-parameterized, 50 points/segment). Uses non-matrix parametric natural cubic spline.
- **dp_symbol_draw_polar_plot**: Polar symbol rendering engine.

## Data Flow

```
C++ Models (setContextProperty in dp_aspj_map.cpp) ──→ QQmlContext ──→ QML bindings (Q_PROPERTY + NOTIFY)
       │  (instances live on g_SDP_ASPJ_Handle)        │
       ├─ CDP_EmitterModel ──→ MapItemView delegate ──→ EmitterMarker icons + 5km range circles
       ├─ CDP_FlightController ──→ MapPolyline paths ──→ flight path lines (completed green, remaining blue)
       └─ CDP_FlightController ──→ MapQuickItem ──→ aircraft icon with bearing rotation
```

## Style Themes

~35 QSS stylesheet files in `Res/Style/`:
- **Charcoal** (`Charcoal.qss`, `DarkBrown.qss`, `CharGradient.qss`) — Dark themes
- **Windows** (`Windows.qss`, `Windows-Blue.qss`, `Windows-Green.qss`, `Windows-Purple.qss`, `Windows-Qt.qss`, and `- BG` gradient variants) — Windows-style themes
- **Neon** (`CyanNeon.qss`, `CyanNeon-BG.qss`, `SkyNeon.qss`) — High-contrast neon
- **Classic** (`ClassicVC.qss`, `ClassicVC-Modern.qss`) — Traditional Windows look
- **Other** (`Default.qss`, `Test.qss`, `WaterBlue.qss`, `SunRise.qss`, `UserLogin.qss`, `styles.qss`, `BlueCerelian.qss`, `FarmerGreen.qss`, `Old-fashion.qss`, `Sky.qss`, `CaveBlue.qss`, `BlueBlack.qss`, `BlueBlackRadGrad.qss`, `Bluerr.qss`, etc.)

Default: `Charcoal.qss` (applied in `MainWindow::on_action_Default_Theme_triggered()`).

## Key Files to Edit

| Task | Files to Edit |
|------|--------------|
| Change emitter locations | `Inputs/Emitters_lat_lang.csv` or `dp_aspj_emitter_component.cpp` (CSV loading) |
| Change flight waypoints | `Inputs/Waypoints_lat_lang.csv` or `cloadsettings.ui` |
| Change aircraft speed | `dp_aspj_flight_component.cpp` (`m_speed`, default 20000 m/s) |
| Change geodesy math (Linux) | `DP_LocationFixing_Pro_posix.cpp` (POSIX build; Windows uses the DLL) |
| Modify QML map view | `qml/MapView.qml` (the only QML entry point) |
| Add new QML component | New `.qml` + add to `resources.qrc` |
| Change UI theme | `Res/Style/` — create `.qss` file, add action in `mainwindow.cpp` |
| Add new widget display | New `.h/.cpp/.ui` + add to `.pro` SOURCES/FORMS/HEADERS |
| Add external library | Add `LIBS +=` and `INCLUDEPATH` in `.pro` |

## Important Notes

- The project uses `CONFIG += c++11` and targets Qt 5.14.2
- High DPI scaling is enabled via `QT_DEPRECATED_WARNINGS`
- The `system(find ...)` line in `.pro` prevents 'modification time in future' build loop
- Makefile artifacts (`Makefile`, `Makefile.Debug`, `Makefile.Release`, `.qmake.stash`) are generated by qmake
- Icons should be 64x64 px transparent PNGs, with aircraft pointing UP
- Map tiles: custom tile server `maps.datapatterns.co.in` (see `MapView.qml` lines 81–99)
- `dp_aspj_comm.h` is a master include — avoid circular dependencies
- `g_SDP_ASPJ_Handle` (global `S_DP_ASPJ_HANDLE`) is defined in `mainwindow.cpp`
- Aircraft speed: default 20000 m/s (~Mach 58), updated every 50ms via `QTimer`
- Spline interpolation: distance-parameterized, non-matrix natural cubic splines with 50 points per segment
- Map source is switchable: `g_bUseOnlineMap` (context property set in `dp_aspj_map.cpp`) chooses the online tile server vs. offline tiles in `MapView.qml`
- **Coding standard**: new/edited C/C++ must follow the mandatory **SDG Coding Guidelines** — Hungarian-ish naming, single `return` per function, Doxygen comment per declaration, opening brace on its own line, fixed-width types from `DP_Types.h` (`U8BIT`/`U16BIT`/`FDOUBLE`, …). Match the surrounding code.
- Git remote: `https://git.datapatterns.co.in/yib2815_8222_jammer_pod/sdg/mets/mets_dryrunsimulation.git`
- The `.claude/` directory contains code review prompt files for C-style checks (null pointer, array bounds, memory leaks, etc.) but this is a C++/Qt project — those prompts may not be directly applicable
