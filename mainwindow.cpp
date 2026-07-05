/**
 * \file   mainwindow.cpp
 * \brief  Main application window (MainWindow) implementation.
 *
 * Owns the C++ data models via the global handle, wires the model/UI signals,
 * builds the flight-playback dock, applies the theme, prints the action log and
 * fills the emitter detail table for the current flight segment.
 *
 * \version 1.00
 *
 * \Copyright (C) 2026 Data Patterns (India) Ltd.
 */

#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QQuickWidget>
#include <QQmlContext>
#include <QMessageBox>

#include "dp_aspj_comm.h"
#include "dp_aspj_map.h"
#include <QMetaType>

/// - Register the emitter-detection pointer type for queued signal/slot use
Q_DECLARE_METATYPE(S_DP_ASPJ_EMIT_WITHIN_RANGE*)

/// - Single global application handle instance
S_DP_ASPJ_HANDLE g_SDP_ASPJ_Handle;

/*!
 *  \fn     MainWindow::MainWindow(QWidget *in_pqParent)
 *  \brief  Constructor — builds the UI and runs the GUI initialisation.
 *
 *  \param [in] in_pqParent : Parent widget for ownership.
 *
 *  \author Sriram J
 *  \date   03 July 2026
 *
 *  \retval : NA
 */
MainWindow::MainWindow(QWidget *in_pqParent)
    : QMainWindow(in_pqParent)
    , ui(new Ui::MainWindow)
{
    /// - Build the widget tree from the generated UI
    ui->setupUi(this);

    /// - Run the one-time GUI setup (models, signals, theme, docks)
    Update_GUI();
}

/*!
 *  \fn     MainWindow::~MainWindow()
 *  \brief  Destructor — releases the generated UI object.
 *
 *  \author Sriram J
 *  \date   03 July 2026
 *
 *  \retval : NA
 */
MainWindow::~MainWindow()
{
    /// - Free the generated UI object
    delete ui;
}

/*!
 *  \fn     void MainWindow::setupQmlContext()
 *  \brief  Legacy stub. QML model setup is now handled by
 *          dp_aspj_map::setupQmlContext(); kept to satisfy the declaration.
 *
 *  \author Sriram J
 *  \date   03 July 2026
 *
 *  \retval : NA
 */
void MainWindow::setupQmlContext()
{
    /// - Intentionally empty (model setup moved to dp_aspj_map::setupQmlContext())
}

/*!
 *  \fn     void MainWindow::Update_GUI()
 *  \brief  One-time GUI initialisation: globals, signal/slot wiring, unused
 *          control removal, theme, table setup, model binding and the flight
 *          playback dock.
 *
 *  \author Sriram J
 *  \date   03 July 2026
 *
 *  \retval : NA
 */
void MainWindow::Update_GUI()
{
    /// - Local widget pointers, declared and initialised up front
    QTableWidget              *pTbl = nullptr;
    dp_aspj_map               *pMapWidget = nullptr;
    CDP_FlightPlaybackControl *pPlaybackDock = nullptr;

    /// - Initialise the global model/handle objects
    Init_Globalvariable();

    /// - Connect the model/UI signals and slots
    SignalSlots_Function();

    /// - Remove/hide controls that are not needed
    Remove_Unused_Controls();

    /// - Apply the default (Charcoal) theme
    on_action_Default_Theme_triggered();

    /// - Fit the emitter table columns and hide its horizontal scrollbar
    pTbl = ui->tbw_updateEmitterDisAngle;
    pTbl->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    pTbl->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    /// - Fetch the map widget from the stacked widget and share the models
    pMapWidget = qobject_cast<dp_aspj_map*>(ui->jammer_sim_map->widget(0));
    if (pMapWidget != nullptr)
    {
        pMapWidget->DP_BindMapModelToQML(g_SDP_ASPJ_Handle.pm_cobj_emitterModel, g_SDP_ASPJ_Handle.pm_cobj_flightController);
    }

    /// - Add the flight playback dock directly after the flight display dock
    pPlaybackDock = new CDP_FlightPlaybackControl(this);
    pPlaybackDock->setWindowTitle(tr("Flight Playback"));
    pPlaybackDock->setObjectName(QStringLiteral("flightPlaybackDock"));
    addDockWidget(Qt::RightDockWidgetArea, pPlaybackDock);
    splitDockWidget(ui->dockWidget_flightDisplay, pPlaybackDock, Qt::Vertical);
    pPlaybackDock->setController(g_SDP_ASPJ_Handle.pm_cobj_flightController);
    g_SDP_ASPJ_Handle.pm_cobj_flightPlaybackCtrl = pPlaybackDock;

    /// - Make sure the dock is visible and floated to the front (guards against
    ///   a platform docking the split panel collapsed or behind another dock)
    pPlaybackDock->setVisible(true);
    pPlaybackDock->raise();

    /// - Save the initial dock layout and window geometry
    cm_qbarrState = saveState(0);
    cm_qbarrGeometry = saveGeometry();
}

/*!
 *  \fn     void MainWindow::Init_Globalvariable()
 *  \brief  Creates the model objects, points the cockpit handle at the promoted
 *          widget and wires the models together.
 *
 *  \author Sriram J
 *  \date   03 July 2026
 *
 *  \retval : NA
 */
void MainWindow::Init_Globalvariable()
{
    /// - Create the emitter model
    g_SDP_ASPJ_Handle.pm_cobj_emitterModel = new CDP_EmitterModel(this);

    /// - Create the flight controller
    g_SDP_ASPJ_Handle.pm_cobj_flightController = new CDP_FlightController(this);

    /// - Create the load-settings dialog
    g_SDP_ASPJ_Handle.pm_cobj_loadSettings = new CLoadSettings(this);

    /// - The cockpit display is created by the UI (promoted widget); point the
    ///   global handle at that instance so signals/handle access are valid
    g_SDP_ASPJ_Handle.pm_cobj_flightCockPitDisplay = ui->graphicsView_2;

    /// - Connect the emitter model to the flight controller
    g_SDP_ASPJ_Handle.pm_cobj_emitterModel->setFlightController(g_SDP_ASPJ_Handle.pm_cobj_flightController);

    /// - Connect the load-settings dialog to the emitter model and flight controller
    g_SDP_ASPJ_Handle.pm_cobj_loadSettings->setEmitterModel(g_SDP_ASPJ_Handle.pm_cobj_emitterModel);
    g_SDP_ASPJ_Handle.pm_cobj_loadSettings->setFlightController(g_SDP_ASPJ_Handle.pm_cobj_flightController);
}

/*!
 *  \fn     void MainWindow::on_action_Default_Theme_triggered()
 *  \brief  Applies the default (Charcoal) stylesheet to the window.
 *
 *  \author Sriram J
 *  \date   03 July 2026
 *
 *  \retval : NA
 */
void MainWindow::on_action_Default_Theme_triggered()
{
    /// - Style sheet file and text, declared up front
    QFile qfFile("./Res/Style/Charcoal.qss");
    QString qsStylesheet;

    /// - Read the QSS file and apply it as the window stylesheet
    qfFile.open(QFile::ReadOnly);
    qsStylesheet = QLatin1String(qfFile.readAll());
    setStyleSheet(qsStylesheet);
}

/*!
 *  \fn     void MainWindow::on_actionLoad_Settings_triggered()
 *  \brief  Opens the modal Load Settings dialog.
 *
 *  \author Sriram J
 *  \date   03 July 2026
 *
 *  \retval : NA
 */
void MainWindow::on_actionLoad_Settings_triggered()
{
    /// - Show the load-settings dialog modally
    g_SDP_ASPJ_Handle.pm_cobj_loadSettings->exec();
}

/*!
 *  \fn     void MainWindow::on_actionDefault_triggered()
 *  \brief  Restores the saved dock layout/geometry, maximises the window and
 *          re-saves the state.
 *
 *  \author Sriram J
 *  \date   03 July 2026
 *
 *  \retval : NA
 */
void MainWindow::on_actionDefault_triggered()
{
    /// - Restore the saved dock layout and geometry, then maximise
    restoreState(cm_qbarrState, 0);
    restoreGeometry(cm_qbarrGeometry);
    this->setWindowState(Qt::WindowMaximized);

    /// - Re-save the (now restored/maximised) state
    cm_qbarrState = saveState(0);
    cm_qbarrGeometry = saveGeometry();
}

/*!
 *  \fn     void MainWindow::SignalSlots_Function()
 *  \brief  Connects the flight controller and cockpit display signals to the
 *          MainWindow slots.
 *
 *  \author Sriram J
 *  \date   03 July 2026
 *
 *  \retval : NA
 */
void MainWindow::SignalSlots_Function()
{
    /// - Flight controller log messages -> action log
    connect(g_SDP_ASPJ_Handle.pm_cobj_flightController, SIGNAL(Sig_PrintLog(QString,short)), this, SLOT(PrintLog(QString,short)));

    /// - Cockpit display log messages -> action log
    connect(g_SDP_ASPJ_Handle.pm_cobj_flightCockPitDisplay, SIGNAL(Sig_PrintLog(QString,short)), this, SLOT(PrintLog(QString,short)));

    /// - Detected-emitter details -> emitter detail table
    connect(g_SDP_ASPJ_Handle.pm_cobj_flightController, SIGNAL(Sig_updateEmitterDetailsToTable(S_DP_ASPJ_EMIT_WITHIN_RANGE*,int,int)), this, SLOT(Slot_updateEmitterDetailsToTable(S_DP_ASPJ_EMIT_WITHIN_RANGE*,int,int)));
}

/*!
 *  \fn     void MainWindow::Remove_Unused_Controls()
 *  \brief  Hides controls that are not needed at startup.
 *
 *  \author Sriram J
 *  \date   03 July 2026
 *
 *  \retval : NA
 */
void MainWindow::Remove_Unused_Controls()
{
    /// - Hide the load-settings dialog initially
    g_SDP_ASPJ_Handle.pm_cobj_loadSettings->hide();

    /// - Remove the (unused) polar-plot tab
    ui->tw_flightDisplay->removeTab(0);

}

/*!
 *  \fn     void MainWindow::on_actionCharcoal_triggered()
 *  \brief  Applies the Charcoal stylesheet to the window.
 *
 *  \author Sriram J
 *  \date   03 July 2026
 *
 *  \retval : NA
 */
void MainWindow::on_actionCharcoal_triggered()
{
    /// - Style sheet file and text, declared up front
    QFile qfFile("./Res/Style/Charcoal.qss");
    QString qsStylesheet;

    /// - Read the QSS file and apply it as the window stylesheet
    qfFile.open(QFile::ReadOnly);
    qsStylesheet = QLatin1String(qfFile.readAll());
    setStyleSheet(qsStylesheet);
}

/*!
 *  \fn     void MainWindow::PrintLog(QString in_qsMessage, short in_sStatus)
 *  \brief  Appends a colour-coded, timestamped message to the action log and
 *          trims the log to the most recent 1000 lines.
 *
 *  \param [in] in_qsMessage : Message text to log.
 *  \param [in] in_sStatus   : Status code (failure/success/message).
 *
 *  \author Sriram J
 *  \date   03 July 2026
 *
 *  \retval : NA
 */
void MainWindow::PrintLog(QString in_qsMessage, short in_sStatus)
{
    /// - Working values declared and initialised up front
    QDateTime qdtCurrentDateTime = QDateTime::currentDateTime();
    QString qsCurrentDateTime;
    QTextDocument *pDoc = nullptr;
    QTextCursor qtcCursor;
    int iLinesToRemove = 0;
    int iLine = 0;

    /// - Format the current timestamp
    qsCurrentDateTime = qdtCurrentDateTime.toString("dd/MM/yyyy HH:mm:ss:zzz");

    /// - Failure status: append in red
    if (in_sStatus <= DP_ASPJ_FAILURE)
    {
        qsCurrentDateTime += " [Failure] , " + in_qsMessage + " ";
        ui->tb_PrintLog->append("<font color = 'red'>" + qsCurrentDateTime + "\n");
    }

    /// - Success status: append in green
    if (in_sStatus == DP_ASPJ_SUCCESS)
    {
        qsCurrentDateTime += " [Success] , " + in_qsMessage + " ";
        ui->tb_PrintLog->append("<font color = 'green'>" + qsCurrentDateTime + "\n");
    }

    /// - Informational message (status 2): append in blue
    if (in_sStatus == 2)
    {
        qsCurrentDateTime += " [Message] ," + in_qsMessage + " ";
        ui->tb_PrintLog->append("<font color = 'blue'>" + qsCurrentDateTime + "\n");
    }

    /// - Keep the newest entry visible
    ui->tb_PrintLog->moveCursor(QTextCursor::End);

    /// - Cap the action log to the last 1000 lines to bound memory growth
    pDoc = ui->tb_PrintLog->document();
    if (pDoc != nullptr && pDoc->blockCount() > 1000)
    {
        /// - Remove the oldest lines from the top of the document
        qtcCursor = QTextCursor(pDoc->begin());
        iLinesToRemove = pDoc->blockCount() - 1000;
        for (iLine = 0; iLine < iLinesToRemove; ++iLine)
        {
            qtcCursor.select(QTextCursor::BlockUnderCursor);
            qtcCursor.removeSelectedText();
            qtcCursor.deleteChar(); // Delete the newline character
        }
    }
}

/*!
 *  \fn     void MainWindow::Slot_updateEmitterDetailsToTable(S_DP_ASPJ_EMIT_WITHIN_RANGE *in_sEmiDetWithinRange, int in_iCurrentSegment, int in_iCurrEmitterCnt)
 *  \brief  Updates the emitter detail table for the current flight segment.
 *          Clears previous segment rows on a segment change, then inserts the
 *          emitter row (name, lat, lon, distance, angle) for the current index.
 *
 *  \param [in] in_sEmiDetWithinRange : Emitter detection data for the current waypoint segment.
 *  \param [in] in_iCurrentSegment    : Current flight segment index.
 *  \param [in] in_iCurrEmitterCnt    : Current emitter index within the segment.
 *
 *  \author Sriram J
 *  \date   03 July 2026
 *
 *  \retval : NA
 */
void MainWindow::Slot_updateEmitterDetailsToTable(S_DP_ASPJ_EMIT_WITHIN_RANGE *in_sEmiDetWithinRange, int in_iCurrentSegment, int in_iCurrEmitterCnt)
{
    /// - Declare all working values at the start of the function body
    QTableWidget *pTbl = NULL;
    QTableWidgetItem *pItem = NULL;
    bool bValidatePassed = false;
    int iCurrentRow = 0;
    QString strEmitterName;
    QString strLatText;
    QString strLonText;
    QString strDistText;
    QString strAngleText;

    /// - Track the last segment processed to detect a segment change
    static int siLastSegment = -1;

    /// - Validate the input pointer (set a flag instead of returning early)
    if (in_sEmiDetWithinRange == NULL)
    {
        bValidatePassed = false;
    }
    else
    {
        bValidatePassed = true;
    }

    /// - Bail out if validation failed
    if (!bValidatePassed)
    {
        return;
    }

    /// - Emitter details table widget
    pTbl = ui->tbw_updateEmitterDisAngle;

    /// - On a new waypoint segment, clear the table once
    if (in_iCurrentSegment != siLastSegment)
    {
        pTbl->setRowCount(0);
        siLastSegment = in_iCurrentSegment;
    }

    /// - Ensure the table has enough rows for the current emitter index
    iCurrentRow = pTbl->rowCount();
    if (in_iCurrEmitterCnt >= iCurrentRow)
    {
        pTbl->setRowCount(in_iCurrEmitterCnt + 1);
    }

    /// - Column 0: Emitter number
    strEmitterName = QString("Emitter %1").arg(in_iCurrEmitterCnt + 1);
    pItem = pTbl->item(in_iCurrEmitterCnt, 0);
    if (pItem == NULL)
    {
        pItem = new QTableWidgetItem();
        pTbl->setItem(in_iCurrEmitterCnt, 0, pItem);
    }
    pItem->setText(strEmitterName);

    /// - Column 1: Latitude
    strLatText = QString::number(in_sEmiDetWithinRange->m_SEmtrRelParam[in_iCurrEmitterCnt].m_fdEmitLat, 'f', 1);
    pItem = pTbl->item(in_iCurrEmitterCnt, 1);
    if (pItem == NULL)
    {
        pItem = new QTableWidgetItem();
        pTbl->setItem(in_iCurrEmitterCnt, 1, pItem);
    }
    pItem->setText(strLatText);

    /// - Column 2: Longitude
    strLonText = QString::number(in_sEmiDetWithinRange->m_SEmtrRelParam[in_iCurrEmitterCnt].m_fdEmitLon, 'f', 1);
    pItem = pTbl->item(in_iCurrEmitterCnt, 2);
    if (pItem == NULL)
    {
        pItem = new QTableWidgetItem();
        pTbl->setItem(in_iCurrEmitterCnt, 2, pItem);
    }
    pItem->setText(strLonText);

    /// - Column 3: Distance (km)
    strDistText = QString::number(in_sEmiDetWithinRange->m_SEmtrRelParam[in_iCurrEmitterCnt].m_fdEmitterDist, 'f', 1);
    pItem = pTbl->item(in_iCurrEmitterCnt, 3);
    if (pItem == NULL)
    {
        pItem = new QTableWidgetItem();
        pTbl->setItem(in_iCurrEmitterCnt, 3, pItem);
    }
    pItem->setText(strDistText);

    /// - Column 4: Angle (deg)
    strAngleText = QString::number(in_sEmiDetWithinRange->m_SEmtrRelParam[in_iCurrEmitterCnt].m_fdEmitterAngle, 'f', 1);
    pItem = pTbl->item(in_iCurrEmitterCnt, 4);
    if (pItem == NULL)
    {
        pItem = new QTableWidgetItem();
        pTbl->setItem(in_iCurrEmitterCnt, 4, pItem);
    }
    pItem->setText(strAngleText);
}
