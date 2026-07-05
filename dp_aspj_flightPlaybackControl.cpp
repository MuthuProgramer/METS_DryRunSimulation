/**
 * \file   dp_aspj_flightPlaybackControl.cpp
 * \brief  VLC-style flight transport dock (CDP_FlightPlaybackControl) implementation.
 *
 * A reusable QDockWidget with prev / play-pause / stop / next / loop buttons and
 * a seek slider. It holds no flight logic — it drives and reflects a bound
 * CDP_FlightController. Includes two file-local helpers: a hand-drawn "repeat"
 * icon and a small button click animation.
 *
 * \version 1.00
 *
 * \Copyright (C) 2026 Data Patterns (India) Ltd.
 */

#include "dp_aspj_comm.h"

#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QPushButton>
#include <QSlider>
#include <QLabel>
#include <QStyle>
#include <QPropertyAnimation>
#include <QIcon>
#include <QPixmap>
#include <QPainter>

/*!
 *  \fn     static QIcon makeRepeatIcon(const QColor &color, int size)
 *  \brief  Draws the classic media-player "repeat" icon (rounded loop + two
 *          arrowheads) into a QIcon, so it renders identically on all platforms.
 *
 *  \param [in] color : Stroke colour of the icon.
 *  \param [in] size  : Pixmap size in pixels.
 *
 *  \author Sriram J
 *  \date   03 July 2026
 *
 *  \retval : The rendered repeat icon.
 */
static QIcon makeRepeatIcon(const QColor &color, int size = 64)
{
    QPixmap pm(size, size);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing, true);
    QPen pen(color, size * 0.09);
    pen.setCapStyle(Qt::RoundCap);
    pen.setJoinStyle(Qt::RoundJoin);
    p.setPen(pen);
    p.setBrush(Qt::NoBrush);

    QRectF loop(size * 0.16, size * 0.28, size * 0.68, size * 0.44);
    qreal rr = loop.height() / 2.0;
    p.drawRoundedRect(loop, rr, rr);

    qreal a = size * 0.13;
    // top edge → right-pointing arrowhead
    QPointF t(loop.left() + loop.width() * 0.60, loop.top());
    p.drawLine(t, t + QPointF(-a, -a));
    p.drawLine(t, t + QPointF(-a,  a));
    // bottom edge → left-pointing arrowhead
    QPointF b(loop.left() + loop.width() * 0.40, loop.bottom());
    p.drawLine(b, b + QPointF(a, -a));
    p.drawLine(b, b + QPointF(a,  a));

    p.end();
    return QIcon(pm);
}

/*!
 *  \fn     static void animateButtonPress(QPushButton *b)
 *  \brief  Plays a quick "press pop": briefly shrinks the button icon and springs
 *          it back, giving tactile feedback on click.
 *
 *  \param [in] b : Button to animate.
 *
 *  \author Sriram J
 *  \date   03 July 2026
 *
 *  \retval : NA
 */
static void animateButtonPress(QPushButton *b)
{
    QPropertyAnimation *anim = new QPropertyAnimation(b, "iconSize", b);
    anim->setDuration(170);
    anim->setKeyValueAt(0.0, QSize(22, 22));
    anim->setKeyValueAt(0.4, QSize(14, 14));
    anim->setKeyValueAt(1.0, QSize(22, 22));
    anim->setEasingCurve(QEasingCurve::OutBack);
    anim->start(QAbstractAnimation::DeleteWhenStopped);
}

/*!
 *  \fn     CDP_FlightPlaybackControl::CDP_FlightPlaybackControl(QWidget *in_pqParent)
 *  \brief  Constructor — builds the transport bar and starts detached/disabled
 *          until a controller is bound.
 *
 *  \param [in] in_pqParent : Parent widget for ownership.
 *
 *  \author Sriram J
 *  \date   03 July 2026
 *
 *  \retval : NA
 */
CDP_FlightPlaybackControl::CDP_FlightPlaybackControl(QWidget *in_pqParent)
    : QDockWidget(in_pqParent)
{
    /// - Build the transport UI
    buildUi();

    /// - Start with no controller (controls disabled) until setController() is called
    setController(nullptr);
}

/*!
 *  \fn     void CDP_FlightPlaybackControl::buildUi()
 *  \brief  Builds the VLC-style transport bar: styled dock content, the
 *          prev/play/stop/next/loop buttons and the seek slider, laid out with
 *          the progress row above the button row, and wires every action to the
 *          bound controller (and the click animation).
 *
 *  \author Sriram J
 *  \date   03 July 2026
 *
 *  \retval : NA
 */
void CDP_FlightPlaybackControl::buildUi()
{
    setWindowTitle(tr("Flight Control"));
    setObjectName(QStringLiteral("flightControlDock"));
    setAllowedAreas(Qt::RightDockWidgetArea |Qt::BottomDockWidgetArea);

    QWidget *bar = new QWidget(this);
    bar->setObjectName(QStringLiteral("flightControlBar"));
    // A plain QWidget won't paint its stylesheet background under some styles
    // (e.g. native Windows) unless this attribute is set.
    bar->setAttribute(Qt::WA_StyledBackground, true);
    // IMPORTANT: every selector is scoped under "#flightControlBar" so these
    // rules out-specify the application theme (e.g. Charcoal.qss applies a
    // generic "QPushButton { background-color:#455364 }" on the MainWindow,
    // which cascades into this dock). A bare "QPushButton" selector here has
    // the SAME specificity as the theme's and gets overridden on some
    // platforms/styles — hence the buttons appeared un-coloured on Linux while
    // looking fine on Windows. The "#flightControlBar" id prefix guarantees a
    // higher specificity, so the transport bar keeps its colours everywhere.
    bar->setStyleSheet(QStringLiteral(
        "#flightControlBar { background:#2c3142; }"
        // visible transport buttons
        "#flightControlBar QPushButton { background:#3a3f52; color:#ffffff; border:1px solid #4a5068; border-radius:8px; padding:6px 12px; font-weight:bold; }"
        "#flightControlBar QPushButton:hover { background:#4a5068; }"
        "#flightControlBar QPushButton:pressed { background:#5a6280; }"
        "#flightControlBar QPushButton:disabled { background:#2a2e3c; color:#666666; }"
        // accent play/pause button
        "#flightControlBar QPushButton#playButton { background:#3fa7ff; border-color:#3fa7ff; }"
        "#flightControlBar QPushButton#playButton:hover { background:#5cb6ff; }"
        "#flightControlBar QPushButton#playButton:pressed { background:#2f8fe0; }"
        // loop button turns green + glows when active
        "#flightControlBar QPushButton#loopButton:checked { background:#19e3b1; border-color:#19e3b1; color:#08131f; }"
        "#flightControlBar QPushButton#loopButton:checked:hover { background:#3ff0c4; }"
        // slider styling
        "#flightControlBar QSlider::groove:horizontal { height:6px; background:#4a5068; border-radius:3px; }"
        "#flightControlBar QSlider::sub-page:horizontal {"
        " background:qlineargradient(x1:0,y1:0,x2:1,y2:0, stop:0 #3fa7ff, stop:1 #6ad0ff);"
        " border-radius:3px; }"
        "#flightControlBar QSlider::handle:horizontal { width:14px; margin:-5px 0; background:#ffffff;"
        " border:2px solid #3fa7ff; border-radius:8px; }"
        "#flightControlBar QSlider::handle:horizontal:hover { background:#eaf6ff; }"
        // progress label
        "#flightControlBar QLabel { color:#ffffff; font:600 11px 'monospace'; }"
    ));

    // Guarantee the dock always has a usable size so a dock-area splitter can
    // never collapse it to zero height/width (which would make it "not appear").
    bar->setMinimumSize(240, 92);

    QVBoxLayout *layout = new QVBoxLayout(bar);
    layout->setContentsMargins(12, 8, 12, 8);
    layout->setSpacing(8);

    m_btnPrev = new QPushButton(bar);
    m_btnPlay = new QPushButton(bar);
    m_btnStop = new QPushButton(bar);
    m_btnNext = new QPushButton(bar);
    m_btnLoop = new QPushButton(bar);

    QStyle *s = style();
    m_btnPrev->setIcon(s->standardIcon(QStyle::SP_MediaSkipBackward));
    m_btnStop->setIcon(s->standardIcon(QStyle::SP_MediaStop));
    m_btnNext->setIcon(s->standardIcon(QStyle::SP_MediaSkipForward));
    m_btnLoop->setIcon(makeRepeatIcon(QColor("#ffffff")));   // media-player repeat icon
    m_btnLoop->setCheckable(true);                            // toggle: loop until stopped
    m_btnLoop->setObjectName(QStringLiteral("loopButton"));
    // m_btnPlay icon is set by updatePlayButton() based on flight state.

    // Uniform pill-style toolbar; play is the accent-filled focal control.
    m_btnPlay->setObjectName(QStringLiteral("playButton"));
    for (QPushButton *b : { m_btnPrev, m_btnPlay, m_btnStop, m_btnNext, m_btnLoop }) {
        b->setFixedSize(40, 36);            // all buttons the same size
        b->setIconSize(QSize(22, 22));
        b->setCursor(Qt::PointingHandCursor);
        b->setFlat(true);
    }

    m_btnPrev->setToolTip(tr("Previous waypoint"));
    m_btnPlay->setToolTip(tr("Play / Pause flight"));
    m_btnStop->setToolTip(tr("Stop and reset to start"));
    m_btnNext->setToolTip(tr("Next waypoint"));
    m_btnLoop->setToolTip(tr("On Repeat"));

    m_progressSlider = new QSlider(Qt::Horizontal, bar);
    m_progressSlider->setRange(0, 1000); // 0.1% resolution over 0..100%
    m_progressSlider->setToolTip(tr("Seek along flight path"));

    m_progressLabel = new QLabel(QStringLiteral("0%"), bar);
    m_progressLabel->setMinimumWidth(40);
    m_progressLabel->setAlignment(Qt::AlignCenter);

    // Row 1: progress (kept ABOVE the buttons)
    QHBoxLayout *progRow = new QHBoxLayout();
    progRow->setSpacing(8);
    progRow->addWidget(m_progressSlider, 1);
    progRow->addWidget(m_progressLabel);

    // Row 2: transport buttons, centered
    QHBoxLayout *btnRow = new QHBoxLayout();
    btnRow->setSpacing(8);
    btnRow->addStretch();
    btnRow->addWidget(m_btnPrev);
    btnRow->addWidget(m_btnPlay);
    btnRow->addWidget(m_btnStop);
    btnRow->addWidget(m_btnNext);
    btnRow->addWidget(m_btnLoop);
    btnRow->addStretch();

    layout->addLayout(progRow);
    layout->addLayout(btnRow);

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
        if (!m_controller) return;
        m_btnLoop->setChecked(false);     // Stop cancels looping (also calls setLoop(false))
        m_controller->resetFlight();
    });
    connect(m_btnPrev, &QPushButton::clicked, this, [this]() {
        if (m_controller) m_controller->prevWaypoint();
    });
    connect(m_btnNext, &QPushButton::clicked, this, [this]() {
        if (m_controller) m_controller->nextWaypoint();
    });
    // Loop toggle: enable looping and (re)start the flight; it keeps running
    // lap after lap until Stop is pressed.
    connect(m_btnLoop, &QPushButton::toggled, this, [this](bool on) {
        if (!m_controller) return;
        m_controller->setLoop(on);
        if (on && !m_controller->isFlying())
            m_controller->startFlight();
    });

    // sliderMoved fires only on user interaction, so programmatic value
    // updates in onProgressChanged() never feed back into a seek.
    connect(m_progressSlider, &QSlider::sliderMoved, this, [this](int value) {
        if (m_controller) m_controller->seekToPercent(value / 10.0);
    });

    // Small "press pop" animation on every button click.
    for (QPushButton *b : { m_btnPrev, m_btnPlay, m_btnStop, m_btnNext, m_btnLoop }) {
        connect(b, &QPushButton::clicked, this, [b]() { animateButtonPress(b); });
    }
}

/*!
 *  \fn     void CDP_FlightPlaybackControl::setController(CDP_FlightController *in_pcController)
 *  \brief  Binds (or rebinds) the transport bar to a flight controller:
 *          disconnects the previous one, connects the new one's state signals,
 *          enables/disables the controls and refreshes the play button + slider.
 *
 *  \param [in] in_pcController : Controller to bind, or nullptr to detach.
 *
 *  \author Sriram J
 *  \date   03 July 2026
 *
 *  \retval : NA
 */
void CDP_FlightPlaybackControl::setController(CDP_FlightController *in_pcController)
{
    /// - Nothing to do if the same controller is already bound
    if (m_controller == in_pcController)
        return;

    /// - Drop all connections to the previously bound controller
    if (m_controller)
        disconnect(m_controller, nullptr, this, nullptr);

    /// - Store the new controller
    m_controller = in_pcController;

    /// - Reflect the controller's state changes in the UI
    if (m_controller) {
        connect(m_controller, &CDP_FlightController::isFlyingChanged,
                this, &CDP_FlightPlaybackControl::updatePlayButton);
        connect(m_controller, &CDP_FlightController::progressPercentChanged,
                this, &CDP_FlightPlaybackControl::onProgressChanged);
    }

    /// - Enable the controls only when a controller is bound
    const bool enabled = (m_controller != nullptr);
    m_btnPrev->setEnabled(enabled);
    m_btnPlay->setEnabled(enabled);
    m_btnStop->setEnabled(enabled);
    m_btnNext->setEnabled(enabled);
    m_progressSlider->setEnabled(enabled);

    /// - Sync the play button icon and progress display with the new state
    updatePlayButton();
    onProgressChanged();
}

/*!
 *  \fn     void CDP_FlightPlaybackControl::updatePlayButton()
 *  \brief  Syncs the play/pause button icon with the controller's flying state.
 *
 *  \author Sriram J
 *  \date   03 July 2026
 *
 *  \retval : NA
 */
void CDP_FlightPlaybackControl::updatePlayButton()
{
    /// - Show the pause icon while flying, the play icon otherwise
    const bool flying = m_controller && m_controller->isFlying();
    m_btnPlay->setIcon(style()->standardIcon(
        flying ? QStyle::SP_MediaPause : QStyle::SP_MediaPlay));
}

/*!
 *  \fn     void CDP_FlightPlaybackControl::onProgressChanged()
 *  \brief  Reflects the controller's flight progress on the seek slider and the
 *          percentage label (without fighting a user drag).
 *
 *  \author Sriram J
 *  \date   03 July 2026
 *
 *  \retval : NA
 */
void CDP_FlightPlaybackControl::onProgressChanged()
{
    /// - Current progress percentage (0 when no controller is bound)
    const double pct = m_controller ? m_controller->progressPercent() : 0.0;

    /// - Update the slider only when the user is not dragging the handle
    if (!m_progressSlider->isSliderDown()) {
        m_progressSlider->blockSignals(true);                 // avoid feedback into seek
        m_progressSlider->setValue(static_cast<int>(pct * 10.0));
        m_progressSlider->blockSignals(false);
    }

    /// - Update the percentage label
    m_progressLabel->setText(QStringLiteral("%1%").arg((int)pct));
}
