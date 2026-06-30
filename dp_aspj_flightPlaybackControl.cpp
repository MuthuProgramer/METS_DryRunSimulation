#include "dp_aspj_comm.h"

#include <QWidget>
#include <QHBoxLayout>
#include <QPushButton>
#include <QSlider>
#include <QLabel>
#include <QStyle>

CDP_FlightPlaybackControl::CDP_FlightPlaybackControl(QWidget *parent)
    : QDockWidget(parent)
{
    buildUi();
    setController(nullptr); // start detached/disabled until bound
}

// ============================================================
// UI — VLC-style transport built from Qt Widgets
// ============================================================
void CDP_FlightPlaybackControl::buildUi()
{
    setWindowTitle(tr("Flight Control"));
    setObjectName(QStringLiteral("flightControlDock"));
    setAllowedAreas(Qt::RightDockWidgetArea |Qt::BottomDockWidgetArea);

    QWidget *bar = new QWidget(this);
    bar->setObjectName(QStringLiteral("flightControlBar"));
    bar->setStyleSheet(QStringLiteral(
        "#flightControlBar { background:#2c3142; }"
        // visible transport buttons
        "QPushButton { background:#3a3f52; color:#ffffff; border:1px solid #4a5068; border-radius:8px; padding:6px 12px; font-weight:bold; }"
        "QPushButton:hover { background:#4a5068; }"
        "QPushButton:pressed { background:#5a6280; }"
        "QPushButton:disabled { background:#2a2e3c; color:#666666; }"
        // accent play/pause button
        "QPushButton#playButton { background:#3fa7ff; border-color:#3fa7ff; }"
        "QPushButton#playButton:hover { background:#5cb6ff; }"
        "QPushButton#playButton:pressed { background:#2f8fe0; }"
        // slider styling
        "QSlider::groove:horizontal { height:6px; background:#4a5068; border-radius:3px; }"
        "QSlider::sub-page:horizontal {"
        " background:qlineargradient(x1:0,y1:0,x2:1,y2:0, stop:0 #3fa7ff, stop:1 #6ad0ff);"
        " border-radius:3px; }"
        "QSlider::handle:horizontal { width:14px; margin:-5px 0; background:#ffffff;"
        " border:2px solid #3fa7ff; border-radius:8px; }"
        "QSlider::handle:horizontal:hover { background:#eaf6ff; }"
        // progress label
        "QLabel { color:#ffffff; font:600 11px 'monospace'; }"
    ));

    QHBoxLayout *layout = new QHBoxLayout(bar);
    layout->setContentsMargins(12, 8, 12, 8);
    layout->setSpacing(8);

    m_btnPrev = new QPushButton(bar);
    m_btnPlay = new QPushButton(bar);
    m_btnStop = new QPushButton(bar);
    m_btnNext = new QPushButton(bar);

    QStyle *s = style();
    m_btnPrev->setIcon(s->standardIcon(QStyle::SP_MediaSkipBackward));
    m_btnStop->setIcon(s->standardIcon(QStyle::SP_MediaStop));
    m_btnNext->setIcon(s->standardIcon(QStyle::SP_MediaSkipForward));
    // m_btnPlay icon is set by updatePlayButton() based on flight state.

    // Uniform pill-style toolbar; play is the accent-filled focal control.
    for (QPushButton *b : { m_btnPrev, m_btnStop, m_btnNext }) {
        b->setFixedSize(40, 36);
        b->setIconSize(QSize(22, 22));
        b->setCursor(Qt::PointingHandCursor);
        b->setFlat(true);
    }
    m_btnPlay->setObjectName(QStringLiteral("playButton"));
    m_btnPlay->setFixedSize(48, 40);
    m_btnPlay->setIconSize(QSize(24, 24));
    m_btnPlay->setCursor(Qt::PointingHandCursor);
    m_btnPlay->setFlat(true);

    m_btnPrev->setToolTip(tr("Previous waypoint"));
    m_btnPlay->setToolTip(tr("Play / Pause flight"));
    m_btnStop->setToolTip(tr("Stop and reset to start"));
    m_btnNext->setToolTip(tr("Next waypoint"));

    m_progressSlider = new QSlider(Qt::Horizontal, bar);
    m_progressSlider->setRange(0, 1000); // 0.1% resolution over 0..100%
    m_progressSlider->setToolTip(tr("Seek along flight path"));

    m_progressLabel = new QLabel(QStringLiteral("0%"), bar);
    m_progressLabel->setMinimumWidth(40);
    m_progressLabel->setAlignment(Qt::AlignCenter);

    layout->addWidget(m_btnPrev);
    layout->addWidget(m_btnPlay);
    layout->addWidget(m_btnStop);
    layout->addWidget(m_btnNext);
    layout->addSpacing(8);
    layout->addWidget(m_progressSlider, 1);
    layout->addWidget(m_progressLabel);

    setWidget(bar);

    // Button actions reference m_controller, so they always target the
    // currently bound controller without needing to be reconnected.
    connect(m_btnPlay, &QPushButton::clicked, this, [this]() {
        if (!m_controller) return;
        if (m_controller->isFlying())
            m_controller->stopFlight();   // pause, keep position
        else
            m_controller->startFlight();  // resume / start
    });
    connect(m_btnStop, &QPushButton::clicked, this, [this]() {
        if (m_controller) m_controller->resetFlight();
    });
    connect(m_btnPrev, &QPushButton::clicked, this, [this]() {
        if (m_controller) m_controller->prevWaypoint();
    });
    connect(m_btnNext, &QPushButton::clicked, this, [this]() {
        if (m_controller) m_controller->nextWaypoint();
    });

    // sliderMoved fires only on user interaction, so programmatic value
    // updates in onProgressChanged() never feed back into a seek.
    connect(m_progressSlider, &QSlider::sliderMoved, this, [this](int value) {
        if (m_controller) m_controller->seekToPercent(value / 10.0);
    });
}

// ============================================================
// BINDING — connect/disconnect a FlightController
// ============================================================
void CDP_FlightPlaybackControl::setController(CDP_FlightController *controller)
{
    if (m_controller == controller)
        return;

    if (m_controller)
        disconnect(m_controller, nullptr, this, nullptr);

    m_controller = controller;

    if (m_controller) {
        connect(m_controller, &CDP_FlightController::isFlyingChanged,
                this, &CDP_FlightPlaybackControl::updatePlayButton);
        connect(m_controller, &CDP_FlightController::progressPercentChanged,
                this, &CDP_FlightPlaybackControl::onProgressChanged);
    }

    const bool enabled = (m_controller != nullptr);
    m_btnPrev->setEnabled(enabled);
    m_btnPlay->setEnabled(enabled);
    m_btnStop->setEnabled(enabled);
    m_btnNext->setEnabled(enabled);
    m_progressSlider->setEnabled(enabled);

    updatePlayButton();
    onProgressChanged();
}

void CDP_FlightPlaybackControl::updatePlayButton()
{
    const bool flying = m_controller && m_controller->isFlying();
    m_btnPlay->setIcon(style()->standardIcon(
        flying ? QStyle::SP_MediaPause : QStyle::SP_MediaPlay));
}

void CDP_FlightPlaybackControl::onProgressChanged()
{
    const double pct = m_controller ? m_controller->progressPercent() : 0.0;

    // Don't fight the user while they drag the handle.
    if (!m_progressSlider->isSliderDown()) {
        m_progressSlider->blockSignals(true);
        m_progressSlider->setValue(static_cast<int>(pct * 10.0));
        m_progressSlider->blockSignals(false);
    }
    m_progressLabel->setText(QStringLiteral("%1%").arg((int)pct));
}
