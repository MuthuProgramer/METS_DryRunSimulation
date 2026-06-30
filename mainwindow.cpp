#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QQuickWidget>
#include <QQmlContext>
#include <QMessageBox>

#include "dp_aspj_comm.h"
#include "dp_aspj_map.h"
#include <QMetaType>
Q_DECLARE_METATYPE(S_DP_ASPJ_EMIT_WITHIN_RANGE*)

S_DP_ASPJ_HANDLE g_SDP_ASPJ_Handle;


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    Update_GUI();


}

MainWindow::~MainWindow()
{
    delete ui;
}


/// @brief Setup QML context properties (models exposed to QML)
void MainWindow::setupQmlContext()
{
    // This method is no longer called directly — model setup is handled by dp_aspj_map::setupQmlContext()
    // Kept as stub to satisfy the declared method
}


void MainWindow::Update_GUI()
{

    /// Initialise the global variables
    Init_Globalvariable();

     /// - For Connecting an signal slot function
    SignalSlots_Function();

    /// - Removing an unused controls
    Remove_Unused_Controls();

    /// - Update the default style sheet
    on_action_Default_Theme_triggered();

    /// - Fit table columns and hide horizontal scrollbar
    QTableWidget *tbl = ui->tbw_updateEmitterDisAngle;
    tbl->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    tbl->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    /// - Get the dp_aspj_map widget from the stacked widget and share models
    dp_aspj_map *mapWidget = qobject_cast<dp_aspj_map*>(ui->jammer_sim_map->widget(0));
    if (mapWidget) {
        mapWidget->DP_BindMapModelToQML(g_SDP_ASPJ_Handle.pm_cobj_emitterModel, g_SDP_ASPJ_Handle.pm_cobj_flightController);
    }

    /// - Add flight playback dock widget directly after the flight display dock
    CDP_FlightPlaybackControl *pPlaybackDock = new CDP_FlightPlaybackControl(this);
    pPlaybackDock->setWindowTitle(tr("Flight Playback"));
    pPlaybackDock->setObjectName(QStringLiteral("flightPlaybackDock"));
    addDockWidget(Qt::RightDockWidgetArea, pPlaybackDock);
    splitDockWidget(ui->dockWidget_flightDisplay, pPlaybackDock, Qt::Vertical);
    pPlaybackDock->setController(g_SDP_ASPJ_Handle.pm_cobj_flightController);
    g_SDP_ASPJ_Handle.pm_cobj_flightPlaybackCtrl = pPlaybackDock;

     /// - Save the geometry
    cm_qbarrState = saveState(0);
    cm_qbarrGeometry = saveGeometry();
}


void MainWindow::Init_Globalvariable()
{

    /// - create memory for emitter model  class
    g_SDP_ASPJ_Handle.pm_cobj_emitterModel   = new CDP_EmitterModel(this);

    /// - create memory for flight controller class
    g_SDP_ASPJ_Handle.pm_cobj_flightController   = new CDP_FlightController(this);

    /// - create memory for load settings class
    g_SDP_ASPJ_Handle.pm_cobj_loadSettings   = new CLoadSettings(this);

    /// - Cockpit display is created by the UI (promoted widget). Point the global
    ///   handle at that instance so signals/handle access resolve to a live object.
    g_SDP_ASPJ_Handle.pm_cobj_flightCockPitDisplay = ui->graphicsView_2;

    /// - Connect emitter model with flight controller
    g_SDP_ASPJ_Handle.pm_cobj_emitterModel->setFlightController(g_SDP_ASPJ_Handle.pm_cobj_flightController);

    /// - Connect load settings with emitter model and flight controller
    g_SDP_ASPJ_Handle.pm_cobj_loadSettings->setEmitterModel(g_SDP_ASPJ_Handle.pm_cobj_emitterModel);
    g_SDP_ASPJ_Handle.pm_cobj_loadSettings->setFlightController(g_SDP_ASPJ_Handle.pm_cobj_flightController);

}

void MainWindow::on_action_Default_Theme_triggered()
{
    QFile file("./Res/Style/Charcoal.qss");
    file.open(QFile::ReadOnly);
    QString qsStylesheet = QLatin1String(file.readAll());
    setStyleSheet(qsStylesheet);
}


void MainWindow::on_actionLoad_Settings_triggered()
{
    g_SDP_ASPJ_Handle.pm_cobj_loadSettings->exec();
}

void MainWindow::on_actionDefault_triggered()
{
    restoreState(cm_qbarrState,0);
    restoreGeometry(cm_qbarrGeometry);
    this->setWindowState(Qt::WindowMaximized);

    cm_qbarrState = saveState(0);
    cm_qbarrGeometry = saveGeometry();
}



void MainWindow::SignalSlots_Function()
{

    /// - For Printlog function to update the flight angle and distance in an ActionLog
    connect(g_SDP_ASPJ_Handle.pm_cobj_flightController, SIGNAL(Sig_PrintLog(QString,short)), this, SLOT(PrintLog(QString,short)));

    connect(g_SDP_ASPJ_Handle.pm_cobj_flightCockPitDisplay, SIGNAL(Sig_PrintLog(QString,short)), this, SLOT(PrintLog(QString,short)));

    /// - For Printlog function to update the flight angle and distance in an ActionLog
    connect(g_SDP_ASPJ_Handle.pm_cobj_flightController, SIGNAL(Sig_updateEmitterDetailsToTable(S_DP_ASPJ_EMIT_WITHIN_RANGE*,int,int)), this, SLOT(Slot_updateEmitterDetailsToTable(S_DP_ASPJ_EMIT_WITHIN_RANGE*,int,int)));
}

void MainWindow::Remove_Unused_Controls()
{
    /// - Initially hide dialog box of load settings
    g_SDP_ASPJ_Handle.pm_cobj_loadSettings->hide();

    /// - Hide the polor plot since it is not needed
    ui->tw_flightDisplay->removeTab(0);
}

void MainWindow::on_actionCharcoal_triggered()
{
    QFile file("./Res/Style/Charcoal.qss");
    file.open(QFile::ReadOnly);
    QString qsStylesheet = QLatin1String(file.readAll());
    setStyleSheet(qsStylesheet);
}

void MainWindow::PrintLog(QString in_qsMessage, short in_sStatus)
{
    QDateTime qdCurrentDateTime = QDateTime::currentDateTime();
    QString qsCurrentDateTime = qdCurrentDateTime.toString("dd/MM/yyyy HH:mm:ss:zzz");

    if(in_sStatus <= DP_ASPJ_FAILURE)
    {
        qsCurrentDateTime += " [Failure] , " + in_qsMessage +" ";
        ui->tb_PrintLog->append("<font color = 'red'>" +qsCurrentDateTime + "\n");
    }

    if(in_sStatus == DP_ASPJ_SUCCESS)
    {
        qsCurrentDateTime += " [Success] , " + in_qsMessage +" ";
        ui->tb_PrintLog->append("<font color = 'green'>" + qsCurrentDateTime + "\n");
    }

    if(in_sStatus == 2)
    {
        qsCurrentDateTime += " [Message] ," +  in_qsMessage +" ";
        ui->tb_PrintLog->append("<font color = 'blue'>" + qsCurrentDateTime + "\n");
    }

    ui->tb_PrintLog->moveCursor(QTextCursor::End);

    /// - Limit the action log text to prevent unbounded memory growth
    /// - Keep only the last 1000 lines to prevent memory leaks (Qt 5.14.2 compatible)
    QTextDocument *doc = ui->tb_PrintLog->document();
    if(doc && doc->blockCount() > 1000)
    {
        QTextCursor cursor(doc->begin());
        int linesToRemove = doc->blockCount() - 1000;
        for(int i = 0; i < linesToRemove; ++i)
        {
            cursor.select(QTextCursor::BlockUnderCursor);
            cursor.removeSelectedText();
            cursor.deleteChar(); // Delete the newline character
        }
    }
}

/// \brief Update emitter details table for the current flight segment
///        Clears previous segment data on segment change, then inserts all
///        emitter rows for the current segment one by one.
/// \param[in] in_sEmiDetWithinRange : pointer to emitter detection data for current waypoint segment
/// \param[in] in_iCurrentSegment    : current flight segment index
/// \param[in] in_iCurrEmitterCnt    : current emitter index within segment
/// \return void
void MainWindow::Slot_updateEmitterDetailsToTable(S_DP_ASPJ_EMIT_WITHIN_RANGE *in_sEmiDetWithinRange, int in_iCurrentSegment, int in_iCurrEmitterCnt)
{
    /// Declare all variables at the start of the function body
    QTableWidget *pTbl = NULL;
    QTableWidgetItem *pItem = NULL;
    bool bValidatePassed = false;
    int iCurrentRow = 0;
    QString strEmitterName;
    QString strLatText;
    QString strLonText;
    QString strDistText;
    QString strAngleText;

    /// Track the last segment processed to detect segment change
    static int siLastSegment = -1;

    /// Validate input pointer — set flag instead of early return per coding guidelines
    if (in_sEmiDetWithinRange == NULL)
    {
        bValidatePassed = false;
    }
    else
    {
        bValidatePassed = true;
    }

    /// Return if validation failed
    if (!bValidatePassed)
    {
        return;
    }

    /// Get pointer to emitter details table widget
    pTbl = ui->tbw_updateEmitterDisAngle;

    /// Detect segment change — clear table once when a new segment starts
    if (in_iCurrentSegment != siLastSegment)
    {
        /// Clear all rows when switching to a new waypoint segment
        pTbl->setRowCount(0);
        siLastSegment = in_iCurrentSegment;
    }

    /// Ensure the table has enough rows for the current emitter index
    iCurrentRow = pTbl->rowCount();
    if (in_iCurrEmitterCnt >= iCurrentRow)
    {
        pTbl->setRowCount(in_iCurrEmitterCnt + 1);
    }

    /// Insert and set Emitter No column text
    strEmitterName = QString("Emitter %1").arg(in_iCurrEmitterCnt + 1);
    pItem = pTbl->item(in_iCurrEmitterCnt, 0);
    if (pItem == NULL)
    {
        pItem = new QTableWidgetItem();
        pTbl->setItem(in_iCurrEmitterCnt, 0, pItem);
    }
    pItem->setText(strEmitterName);

    /// Insert and set Latitude column text
    strLatText = QString::number(in_sEmiDetWithinRange->m_SEmtrRelParam[in_iCurrEmitterCnt].m_fdEmitLat, 'f', 1);
    pItem = pTbl->item(in_iCurrEmitterCnt, 1);
    if (pItem == NULL)
    {
        pItem = new QTableWidgetItem();
        pTbl->setItem(in_iCurrEmitterCnt, 1, pItem);
    }
    pItem->setText(strLatText);

    /// Insert and set Longitude column text
    strLonText = QString::number(in_sEmiDetWithinRange->m_SEmtrRelParam[in_iCurrEmitterCnt].m_fdEmitLon, 'f', 1);
    pItem = pTbl->item(in_iCurrEmitterCnt, 2);
    if (pItem == NULL)
    {
        pItem = new QTableWidgetItem();
        pTbl->setItem(in_iCurrEmitterCnt, 2, pItem);
    }
    pItem->setText(strLonText);

    /// Insert and set Distance (km) column text
    strDistText = QString::number(in_sEmiDetWithinRange->m_SEmtrRelParam[in_iCurrEmitterCnt].m_fdEmitterDist, 'f', 1);
    pItem = pTbl->item(in_iCurrEmitterCnt, 3);
    if (pItem == NULL)
    {
        pItem = new QTableWidgetItem();
        pTbl->setItem(in_iCurrEmitterCnt, 3, pItem);
    }
    pItem->setText(strDistText);

    /// Insert and set Angle (deg) column text
    strAngleText = QString::number(in_sEmiDetWithinRange->m_SEmtrRelParam[in_iCurrEmitterCnt].m_fdEmitterAngle, 'f', 1);
    pItem = pTbl->item(in_iCurrEmitterCnt, 4);
    if (pItem == NULL)
    {
        pItem = new QTableWidgetItem();
        pTbl->setItem(in_iCurrEmitterCnt, 4, pItem);
    }
    pItem->setText(strAngleText);
}
