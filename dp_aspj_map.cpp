
#include "dp_aspj_comm.h"
#include "ui_dp_aspj_map.h"

#include <QtQuick>
#include <QGraphicsObject>
#include <QQuickWidget>
#include <QQmlContext>
#include <QMessageBox>
#include <QFileDialog>
#include <QToolBar>
#include <QShowEvent>

dp_aspj_map::dp_aspj_map(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::dp_aspj_map)
{
    ui->setupUi(this);
}

dp_aspj_map::~dp_aspj_map()
{
    delete ui;
}

void dp_aspj_map::DP_BindMapModelToQML(CDP_EmitterModel *model, CDP_FlightController *fc)
{
    // Replace with shared models from MainWindow
    g_SDP_ASPJ_Handle.pm_cobj_emitterModel = model;
    g_SDP_ASPJ_Handle.pm_cobj_flightController = fc;

    setupQmlContext();

    /// - Auto-load initial data from default CSVs on startup
    /// - This replicates the same logic as clicking "Load Settings" in the dialog:
    /// - 1. Load waypoints CSV (lat/lng) → emitter markers + spline-interpolated flight path
    /// - 2. Load emitters CSV (lat/lng) → emitter markers
    /// - 3. Draw spline-interpolated paths (blue emitter path, green/blue flight paths)
    QMetaObject::invokeMethod(g_SDP_ASPJ_Handle.pm_cobj_emitterModel, "autoLoadInitialData",
        Q_ARG(QString, "Inputs/Waypoints_lat_lang.csv"),
        Q_ARG(QString, "Inputs/Emitters_lat_lang.csv"));
}

void dp_aspj_map::showEvent(QShowEvent *event)
{
    QMainWindow *mainWin = qobject_cast<QMainWindow *>(parent());
    if (mainWin && !m_emitterToolBar) {
        m_emitterToolBar = new QToolBar(tr("Emitter Control"), mainWin);

        mainWin->addToolBar(Qt::TopToolBarArea, m_emitterToolBar);
        m_emitterToolBar->hide();
    }
    QWidget::showEvent(event);
}

void dp_aspj_map::setupQmlContext()
{
    m_mapWidget = new QQuickWidget();
    if (m_mapWidget)
    {
        m_mapWidget->setResizeMode(QQuickWidget::SizeRootObjectToView);
        m_mapWidget->engine()->rootContext()->setContextProperty("emitterModel",  g_SDP_ASPJ_Handle.pm_cobj_emitterModel);
        m_mapWidget->engine()->rootContext()->setContextProperty("flightController", g_SDP_ASPJ_Handle.pm_cobj_flightController);
        m_mapWidget->engine()->rootContext()->setContextProperty("dpAspjMap", this);

        /// - Bridge the compile-time map source selection (DP_USE_ONLINE_MAP) to QML
#ifdef DP_USE_ONLINE_MAP
        m_mapWidget->engine()->rootContext()->setContextProperty("g_bUseOnlineMap", true);
#else
        m_mapWidget->engine()->rootContext()->setContextProperty("g_bUseOnlineMap", false);
#endif

        m_mapWidget->setSource(QUrl("qrc:/qml/MapView.qml"));
        ui->dp_aspj_flightmap->addWidget(m_mapWidget);
    }
}
