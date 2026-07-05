/**
 * \file   dp_aspj_map.cpp
 * \brief  Map container widget (dp_aspj_map) implementation.
 *
 * Hosts the QQuickWidget that loads MapView.qml, exposes the emitter model,
 * flight controller and the online-map flag to QML as context properties,
 * kicks off the initial CSV auto-load and creates the emitter-control toolbar.
 *
 * \version 1.00
 *
 * \Copyright (C) 2026 Data Patterns (India) Ltd.
 */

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
#include <QDockWidget>
#include <QMenuBar>
#include <QStatusBar>

/*!
 *  \fn     dp_aspj_map::dp_aspj_map(QWidget *parent)
 *  \brief  Constructor — builds the widget from its generated UI.
 *
 *  \param [in] parent : Parent widget for ownership.
 *
 *  \author Sriram J
 *  \date   03 July 2026
 *
 *  \retval : NA
 */
dp_aspj_map::dp_aspj_map(QWidget *parent) :
    QWidget(parent),
    m_pUi(new Ui::dp_aspj_map)
{
    /// - Build the widget from the generated UI
    m_pUi->setupUi(this);
}

/*!
 *  \fn     dp_aspj_map::~dp_aspj_map()
 *  \brief  Destructor — releases the generated UI object.
 *
 *  \author Sriram J
 *  \date   03 July 2026
 *
 *  \retval : NA
 */
dp_aspj_map::~dp_aspj_map()
{
    /// - Free the generated UI object
    delete m_pUi;
}

/*!
 *  \fn     void dp_aspj_map::DP_BindMapModelToQML(CDP_EmitterModel *in_pcEmitterModel, CDP_FlightController *in_pcFlightController)
 *  \brief  Stores the shared models in the global handle, wires the QML context
 *          and auto-loads the initial waypoint/emitter CSVs.
 *
 *  \param [in] in_pcEmitterModel     : Shared emitter model instance.
 *  \param [in] in_pcFlightController : Shared flight controller instance.
 *
 *  \author Sriram J
 *  \date   03 July 2026
 *
 *  \retval : NA
 */
void dp_aspj_map::DP_BindMapModelToQML(CDP_EmitterModel *in_pcEmitterModel, CDP_FlightController *in_pcFlightController)
{
    /// - Replace the global handle models with the shared ones from MainWindow
    g_SDP_ASPJ_Handle.pm_cobj_emitterModel = in_pcEmitterModel;
    g_SDP_ASPJ_Handle.pm_cobj_flightController = in_pcFlightController;

    /// - Set up the QML context (models + flags) and load MapView.qml
    setupQmlContext();

    /// - Auto-load initial data from default CSVs on startup. This replicates
    ///   the same logic as clicking "Load Settings" in the dialog:
    ///   1. Load waypoints CSV (lat/lng) -> emitter markers + spline flight path
    ///   2. Load emitters CSV (lat/lng)  -> emitter markers
    ///   3. Draw spline-interpolated paths (blue emitter path, green/blue flight)
    QMetaObject::invokeMethod(g_SDP_ASPJ_Handle.pm_cobj_emitterModel, "autoLoadInitialData",
        Q_ARG(QString, "Inputs/Waypoints_lat_lang.csv"),
        Q_ARG(QString, "Inputs/Emitters_lat_lang.csv"));
}

/*!
 *  \fn     void dp_aspj_map::showEvent(QShowEvent *in_pqShowEvent)
 *  \brief  Creates the top emitter-control toolbar the first time the widget is
 *          shown (hidden by default).
 *
 *  \param [in] in_pqShowEvent : Qt show event forwarded to the base class.
 *
 *  \author Sriram J
 *  \date   03 July 2026
 *
 *  \retval : NA
 */
void dp_aspj_map::showEvent(QShowEvent *in_pqShowEvent)
{
    /// - Parent main window, initialised up front
    QMainWindow *pMainWindow = nullptr;

    /// - Resolve the parent as a QMainWindow
    pMainWindow = qobject_cast<QMainWindow *>(parent());

    /// - Create the emitter toolbar once, only when a main window parent exists
    if (pMainWindow != nullptr && m_emitterToolBar == nullptr)
    {
        /// - Build the toolbar, dock it at the top and keep it hidden initially
        m_emitterToolBar = new QToolBar(tr("Emitter Control"), pMainWindow);
        pMainWindow->addToolBar(Qt::TopToolBarArea, m_emitterToolBar);
        m_emitterToolBar->hide();
    }

    /// - Forward the event to the base class
    QWidget::showEvent(in_pqShowEvent);
}

/*!
 *  \fn     void dp_aspj_map::setupQmlContext()
 *  \brief  Creates the QQuickWidget, exposes the emitter model, flight
 *          controller, this widget and the online-map flag to QML, then loads
 *          MapView.qml into the map layout.
 *
 *  \author Sriram J
 *  \date   03 July 2026
 *
 *  \retval : NA
 */
void dp_aspj_map::setupQmlContext()
{
    /// - Create the QQuickWidget that hosts the QML map view
    m_mapWidget = new QQuickWidget();

    /// - Configure and populate the widget when creation succeeded
    if (m_mapWidget != nullptr)
    {
        /// - Resize the root QML object to follow the widget size
        m_mapWidget->setResizeMode(QQuickWidget::SizeRootObjectToView);

        /// - Expose the C++ models and this widget to QML as context properties
        m_mapWidget->engine()->rootContext()->setContextProperty("emitterModel",  g_SDP_ASPJ_Handle.pm_cobj_emitterModel);
        m_mapWidget->engine()->rootContext()->setContextProperty("flightController", g_SDP_ASPJ_Handle.pm_cobj_flightController);
        m_mapWidget->engine()->rootContext()->setContextProperty("dpAspjMap", this);

        /// - Bridge the compile-time map source selection (DP_USE_ONLINE_MAP) to QML
#ifdef DP_USE_ONLINE_MAP
        m_mapWidget->engine()->rootContext()->setContextProperty("g_bUseOnlineMap", true);
#else
        m_mapWidget->engine()->rootContext()->setContextProperty("g_bUseOnlineMap", false);
#endif

        /// - Load the QML map view and add the widget to the map layout
        m_mapWidget->setSource(QUrl("qrc:/qml/MapView.qml"));
        m_pUi->dp_aspj_flightmap->addWidget(m_mapWidget);
    }
}

/*!
 *  \fn     void dp_aspj_map::DP_ToggleFullScreen()
 *  \brief  VLC-style full-screen toggle for the map. First call: remember and
 *          hide every visible dock/toolbar plus the menu bar and status bar of
 *          the parent main window, then show the window full-screen so only the
 *          map remains. Second call: restore exactly what was hidden and the
 *          previous (maximised/normal) window state. Called from the QML
 *          full-screen button via the "dpAspjMap" context property.
 *
 *  \author Sriram J
 *  \date   05 July 2026
 *
 *  \retval : NA
 */
void dp_aspj_map::DP_ToggleFullScreen()
{
    /// - Top-level main window that owns the docks/toolbars/menus, resolved up front
    QMainWindow *pMainWindow = qobject_cast<QMainWindow *>(this->window());

    /// - Only act when the widget actually lives inside a QMainWindow
    if (pMainWindow != nullptr)
    {
        if (m_bFullScreen == false)
        {
            /// - ENTER full screen ------------------------------------------------
            /// - Start from a clean record of what we hide
            m_qlHiddenChrome.clear();

            /// - Hide every currently-visible dock widget (flight display, playback…)
            for (QDockWidget *pDock : pMainWindow->findChildren<QDockWidget *>())
            {
                if (pDock->isVisible() == true)
                {
                    m_qlHiddenChrome.append(pDock);
                    pDock->hide();
                }
            }

            /// - Hide every currently-visible toolbar (emitter control, etc.)
            for (QToolBar *pToolBar : pMainWindow->findChildren<QToolBar *>())
            {
                if (pToolBar->isVisible() == true)
                {
                    m_qlHiddenChrome.append(pToolBar);
                    pToolBar->hide();
                }
            }

            /// - Hide the menu bar if present and visible
            if (pMainWindow->menuBar() != nullptr && pMainWindow->menuBar()->isVisible() == true)
            {
                m_qlHiddenChrome.append(pMainWindow->menuBar());
                pMainWindow->menuBar()->hide();
            }

            /// - Hide the status bar if present and visible
            if (pMainWindow->statusBar() != nullptr && pMainWindow->statusBar()->isVisible() == true)
            {
                m_qlHiddenChrome.append(pMainWindow->statusBar());
                pMainWindow->statusBar()->hide();
            }

            /// - NOTE: the window state itself is left untouched (no showFullScreen).
            ///   Only the surrounding widgets are hidden, so the map simply fills
            ///   the existing application window — the title bar / taskbar stay put.
            m_bFullScreen = true;
        }
        else
        {
            /// - EXIT map-maximise -----------------------------------------------
            /// - Show again every widget we hid on the way in (original layout)
            for (QWidget *pWidget : m_qlHiddenChrome)
            {
                pWidget->show();
            }
            m_qlHiddenChrome.clear();
            m_bFullScreen = false;
        }
    }
}
