#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QQuickWidget>
#include <QQmlContext>
#include <QGeoCoordinate>
#include <QList>

#include "dp_aspj_comm.h"
#include "dp_aspj_flightPlaybackControl.h"


namespace Ui {
class MainWindow;
}

/**
 * @brief Main application window
 *
 * Professional Qt Widgets + QML hybrid architecture:
 * - MainWindow.ui contains the base layout with QStackedWidget
 * - MapWidget is a promoted QQuickWidget that loads QML
 * - Data models (CDP_EmitterModel, CDP_FlightController) live in C++
 * - Exposed to QML via QQmlContext for live binding
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *in_pqParent = nullptr);
    ~MainWindow();

    QByteArray      cm_qbarrDefaultState;             /*!< Default (UI) dock layout state */
    QByteArray      cm_qbarrDefaultGeometry;          /*!< Default (UI) window geometry */
    QByteArray      cm_qbarrState;                    /*!< Current dock layout state */
    QByteArray      cm_qbarrGeometry;                 /*!< Current window geometry */

private slots:

    /// @brief Setup QML context properties (models exposed to QML)
    void setupQmlContext();

    /// @brief Connect signals between C++ models and UI
    void SignalSlots_Function();

    /// @brief Update the action log text box
    void PrintLog(QString in_qsMessage, short in_sStatus);

    /// @brief Update emitter details table for current flight segment
    void Slot_updateEmitterDetailsToTable(S_DP_ASPJ_EMIT_WITHIN_RANGE *in_sEmiDetWithinRange, int in_iCurrentSegment, int in_iCurrEmitterCnt);

    void on_actionCharcoal_triggered();

    void on_actionLoad_Settings_triggered();

    void on_action_Default_Theme_triggered();

    void on_actionDefault_triggered();

public:
    void Update_GUI();

    void Init_Globalvariable();

    void Remove_Unused_Controls();

    Ui::MainWindow *ui;

};

#endif // MAINWINDOW_H
