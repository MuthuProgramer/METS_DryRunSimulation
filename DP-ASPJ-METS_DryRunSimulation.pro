# ============================================================
# JammerMapProject.pro — Professional Qt Widgets + QML Hybrid
# ============================================================
# Architecture:
#   - Qt Widgets: MainWindow.ui, QStackedWidget, QTableWidget
#   - QML: MapView, RadarDisplay, CockpitDisplay (via QQuickWidget)
#   - C++ Models: EmitterModel, CDP_FlightController (exposed to QML)
# ============================================================

QT += core gui widgets qml quick quickwidgets location positioning


greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11


# Enable High DPI scaling
DEFINES += QT_DEPRECATED_WARNINGS

# ============================================================
# SOURCES
# ============================================================
SOURCES += \
    DP_EmitterRelParam.cpp \
    dp_aspj_emitter_component.cpp \
    dp_aspj_flightPlaybackControl.cpp \
    dp_aspj_flight_component.cpp \
    dp_aspj_loadsettings.cpp \
    dp_aspj_map.cpp \
    dp_rwr_flight_display.cpp \
    dp_rwr_flight_display_draw_functions.cpp \
    dp_rwr_polarplot_power_vs_doa.cpp \
    dp_spline_interpolation.cpp \
    dp_symbol_draw_polar_plot.cpp \
    main.cpp \
    mainwindow.cpp

# ============================================================
# HEADERS
# ============================================================
HEADERS += \
    DP_EmitterRelParam.h \
    DP_LocationFixing_Pro.h \
    DP_Types.h \
    dp_aspj_comm.h \
    dp_aspj_emitter_component.h \
    dp_aspj_flightPlaybackControl.h \
    dp_aspj_flight_component.h \
    dp_aspj_loadsettings.h \
    dp_aspj_macros.h \
    dp_aspj_map.h \
    dp_aspj_structures.h \
    dp_rwr_flight_display.h \
    dp_rwr_polarplot_power_vs_doa.h \
    dp_spline_interpolation.h \
    dp_symbol_draw_polar_plot.h \
    mainwindow.h

# ============================================================
# UI FORMS (compiled by uic)
# ============================================================
FORMS += \
    cloadsettings.ui \
    dp_aspj_map.ui \
    dp_rwr_flight_display.ui \
    dp_rwr_polarplot_power_vs_doa.ui \
    mainwindow.ui

# ============================================================
# RESOURCES (QML + icons compiled by rcc)
# ============================================================
RESOURCES += \
    resources.qrc

# ============================================================
# PERMANENT TIMESTAMP FIX
# Prevents 'modification time in future' build loop
# ============================================================
system(find $$PWD -type f -exec touch {} +)

# ============================================================
# DEPLOYMENT
# ============================================================
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target


# LFLIB/DF_LibGeneration ships only as a Windows DLL + MinGW import library.
# On Windows, link it. On other platforms, build a native implementation of
# the geodesy routines the app uses (see DP_LocationFixing_Pro_posix.cpp).
win32: LIBS += -L$$PWD/LFLIB/ -lDF_LibGeneration
else: SOURCES += DP_LocationFixing_Pro_posix.cpp

INCLUDEPATH += $$PWD/LFLIB
DEPENDPATH += $$PWD/LFLIB

# Application (exe) icon — EW radar theme
win32:  RC_ICONS = icons/app_ew.ico
macx:   ICON     = icons/app_ew.icns
