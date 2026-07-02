#include "dp_aspj_comm.h"
#include "dp_aspj_structures.h"
#include "dp_aspj_macros.h"
#include <QtMath>
#include <QDebug>

CDP_FlightController::CDP_FlightController(QObject *parent)
    : QObject(parent)
    , m_aircraftBearing(0.0)
    , m_isFlying(false)
    , m_currentSegment(0)
    , m_segmentProgress(0.0)
    , m_speed(20000.0)
    , m_totalDistance(0.0)
    , m_completedDistance(0.0)
{
    m_timer = new QTimer(this);
    m_timer->setInterval(50);
    connect(m_timer, &QTimer::timeout, this, &CDP_FlightController::updatePosition);
}

void CDP_FlightController::initAircraftPosition(double lat, double lng)
{
    m_aircraftPosition = QGeoCoordinate(lat, lng);
    emit aircraftPositionChanged();
}

QVariantList CDP_FlightController::flightPath() const
{
    QVariantList list;
    for (const auto &coord : m_flightPath)
        list.append(QVariant::fromValue(coord));
    return list;
}

QVariantList CDP_FlightController::completedPath() const
{
    return m_completedPath;
}

QVariantList CDP_FlightController::remainingPath() const
{
    return m_remainingPath;
}

QGeoCoordinate CDP_FlightController::aircraftPosition() const
{
    return m_aircraftPosition;
}

double CDP_FlightController::aircraftBearing() const
{
    return m_aircraftBearing;
}

bool CDP_FlightController::isFlying() const
{
    return m_isFlying;
}

double CDP_FlightController::progressPercent() const
{
    if (m_totalDistance <= 0)
        return 0.0;
    return (m_completedDistance / m_totalDistance) * 100.0;
}

double CDP_FlightController::totalDistance() const
{
    return m_totalDistance;
}

void CDP_FlightController::setSpeed(double speed)
{
    if (speed > 0) {
        m_speed = speed;
        emit speedChanged();
    }
}

void CDP_FlightController::startFlight()
{
    if (m_flightPath.isEmpty()) {
        qDebug() << "startFlight: NO waypoints! count=" << m_flightPath.size();
        return;
    }

    if (m_isFlying) {
        qDebug() << "startFlight: Already flying!";
        return;
    }

    // Start fresh only when at the very beginning or when the previous flight
    // already finished; otherwise RESUME from the current (paused) position so
    // Stop -> Start continues from where it left off without losing live values.
    bool atStart   = (m_currentSegment == 0 && m_segmentProgress <= 0.0);
    bool completed = (progressPercent() >= 99.9);

    if (atStart || completed) {
        m_currentSegment = 0;
        m_segmentProgress = 0.0;
        m_completedDistance = 0.0;
        m_aircraftPosition = m_flightPath.first();
        emit currentSegmentChanged();
        emit aircraftPositionChanged();
        emit progressPercentChanged();
    }

    m_isFlying = true;
    emit isFlyingChanged();
    m_timer->start();
}

void CDP_FlightController::stopFlight()
{
    m_isFlying = false;
    emit isFlyingChanged();
    m_timer->stop();
    qDebug() << "Flight stopped";
}

void CDP_FlightController::resetFlight()
{
    stopFlight();
    m_currentSegment = 0;
    emit currentSegmentChanged();
    m_segmentProgress = 0.0;
    m_completedDistance = 0.0;
    m_aircraftBearing = 0.0;
    emit aircraftBearingChanged();
    rebuildPathSegments();
    emit progressPercentChanged();
    qDebug() << "Flight reset";
}

void CDP_FlightController::clearWaypoints()
{
    m_isFlying = false;
    m_timer->stop();
    m_flightPath.clear();
    m_segmentDistances.clear();
    m_completedPath.clear();
    m_remainingPath.clear();
    m_currentSegment = 0;
    m_segmentProgress = 0.0;
    m_totalDistance = 0.0;
    m_completedDistance = 0.0;
    emit isFlyingChanged();
    emit flightPathChanged();
    emit completedPathChanged();
    emit remainingPathChanged();
    emit totalDistanceChanged();
    qDebug() << "Waypoints cleared";
}

void CDP_FlightController::addWaypoint(double lat, double lng)
{
    m_flightPath.append(QGeoCoordinate(lat, lng));
}

void CDP_FlightController::flushWaypoints()
{
    rebuildPathSegments();
    emit flightPathChanged();

#ifdef DP_ASPJ_DEBUG_PRINTS
    qDebug() << "flushWaypoints: flightPath.size=" << m_flightPath.size()
             << "completedPath.size=" << m_completedPath.size()
             << "remainingPath.size=" << m_remainingPath.size();
#endif
}


void CDP_FlightController::addWaypoints(const QList<QGeoCoordinate> &waypoints)
{
    for (const auto &wp : waypoints) {
        m_flightPath.append(wp);
    }
}

void CDP_FlightController::rebuildPathSegments()
{
    m_segmentDistances.clear();
    for (int i = 0; i < m_flightPath.size() - 1; ++i) {
        double d = m_flightPath[i].distanceTo(m_flightPath[i + 1]);
        m_segmentDistances.append(d);
    }
    m_totalDistance = computeTotalDistance();
    emit totalDistanceChanged();

    m_completedPath.clear();
    m_remainingPath.clear();
    if (!m_flightPath.isEmpty()) {
        for (const auto &c : m_flightPath)
            m_remainingPath.append(QVariant::fromValue(c));
    }
    emit completedPathChanged();
    emit remainingPathChanged();
}

double CDP_FlightController::computeTotalDistance() const
{
    double total = 0.0;
    for (double d : m_segmentDistances)
        total += d;
    return total;
}

double CDP_FlightController::computeCompletedDistance() const
{
    double completed = 0.0;
    for (int i = 0; i < m_currentSegment && i < (int)m_segmentDistances.size(); ++i)
        completed += m_segmentDistances[i];
    if (m_currentSegment >= 0 && m_currentSegment < (int)m_segmentDistances.size()) {
        // m_segmentProgress is in meters along the segment
        completed += m_segmentProgress;
    }
    return completed;
}

void CDP_FlightController::updatePosition()
{
    if (!m_isFlying)
    {
        return;
    }

    if (m_flightPath.isEmpty())
    {
        stopFlight();
        return;
    }

    if (m_currentSegment >= m_flightPath.size() - 1)
    {
        stopFlight();
        return;
    }

    // Set initial position at first waypoint on first frame
    if (m_segmentProgress == 0.0 && m_completedDistance == 0.0)
    {
        m_aircraftPosition = m_flightPath.first();
        emit aircraftPositionChanged();
    }

    QGeoCoordinate from = m_flightPath[m_currentSegment];
    QGeoCoordinate to = m_flightPath[m_currentSegment + 1];
    double segDist = m_segmentDistances.value(m_currentSegment, 0.0);

    // Advance progress by speed * time_step (m/s * s = m)
    double delta = m_speed * 0.05; // 50ms interval

    if (segDist < 1.0) {
        // Segment too short, skip to next
        m_currentSegment++;
        emit currentSegmentChanged();
        if (m_currentSegment >= m_flightPath.size() - 1) {
            m_aircraftPosition = m_flightPath.last();
            m_completedDistance = m_totalDistance;
            rebuildPathSegments();
            emit aircraftPositionChanged();
            emit progressPercentChanged();
            stopFlight();
            return;
        }
        from = m_flightPath[m_currentSegment];
        to = m_flightPath[m_currentSegment + 1];
        segDist = m_segmentDistances.value(m_currentSegment, 0.0);
        calculateBearing(from, to);
        m_aircraftPosition = from;
    } else {
        m_segmentProgress += delta;

        if (m_segmentProgress >= segDist) {
            // Reached end of this segment
            m_aircraftPosition = to;
            m_segmentProgress = 0.0;
            m_currentSegment++;
            emit currentSegmentChanged();

            if (m_currentSegment >= m_flightPath.size() - 1) {
                m_completedDistance = m_totalDistance;
                rebuildPathSegments();
                emit aircraftPositionChanged();
                emit progressPercentChanged();
                stopFlight();
                return;
            }

            from = m_flightPath[m_currentSegment];
            to = m_flightPath[m_currentSegment + 1];
            segDist = m_segmentDistances.value(m_currentSegment, 0.0);
            calculateBearing(from, to);
        } else {
            m_aircraftPosition = from.atDistanceAndAzimuth(m_segmentProgress, from.azimuthTo(to));
            calculateBearing(from, to);
        }
    }

    m_completedDistance = computeCompletedDistance();

    // Rebuild path splits every frame for smooth animation
    m_completedPath.clear();
    for (int i = 0; i <= m_currentSegment; ++i)
        m_completedPath.append(QVariant::fromValue(m_flightPath[i]));
    m_completedPath.append(QVariant::fromValue(m_aircraftPosition));

    m_remainingPath.clear();
    m_remainingPath.append(QVariant::fromValue(m_aircraftPosition));
    for (int i = m_currentSegment + 1; i < m_flightPath.size(); ++i)
        m_remainingPath.append(QVariant::fromValue(m_flightPath[i]));

    emit aircraftPositionChanged();
    emit completedPathChanged();
    emit remainingPathChanged();
    emit progressPercentChanged();
    emit totalDistanceChanged();
}

void CDP_FlightController::calculateBearing(const QGeoCoordinate &from, const QGeoCoordinate &to)
{
    m_aircraftBearing = from.azimuthTo(to);
    emit aircraftBearingChanged();
}

// Calculate bounding center and zoom level to fit all waypoints on map
void CDP_FlightController::autoFitMapToPath(QGeoCoordinate &outCenter, double &outZoom)
{
    if (m_flightPath.isEmpty()) {
        outCenter = QGeoCoordinate(0.0, 0.0);
        outZoom = 6.0;
        return;
    }

    // Find min/max lat/lng
    double minLat = 90.0, maxLat = -90.0;
    double minLng = 180.0, maxLng = -180.0;
    for (const auto &c : m_flightPath) {
        if (c.latitude() < minLat) minLat = c.latitude();
        if (c.latitude() > maxLat) maxLat = c.latitude();
        if (c.longitude() < minLng) minLng = c.longitude();
        if (c.longitude() > maxLng) maxLng = c.longitude();
    }

    // Center of bounding box
    double centerLat = (minLat + maxLat) / 2.0;
    double centerLng = (minLng + maxLng) / 2.0;

    // Calculate zoom based on the lat/lng span
    double latSpan = maxLat - minLat;
    double lngSpan = maxLng - minLng;
    double span = qMax(latSpan, lngSpan);

    // Zoom = 6 - log2(span / 5) — at zoom 6, ~5° spans the screen
    if (span <= 5.0)
        outZoom = 6.0 + (5.0 - span) * 0.5;
    else
        outZoom = 6.0 - qLn(span / 5.0) / qLn(2.0);

    // Clamp zoom
    if (outZoom < 3.0) outZoom = 3.0;
    if (outZoom > 18.0) outZoom = 18.0;

    outCenter = QGeoCoordinate(centerLat, centerLng);
}

QVariant CDP_FlightController::autoFitMapToPathQml() const
{
    if (m_flightPath.isEmpty()) {
        return QVariant::fromValue(QJsonObject{{"lat", 0.0}, {"lng", 0.0}, {"zoom", 6.0}});
    }
    double minLat = 90.0, maxLat = -90.0;
    double minLng = 180.0, maxLng = -180.0;
    for (const auto &c : m_flightPath) {
        if (c.latitude() < minLat) minLat = c.latitude();
        if (c.latitude() > maxLat) maxLat = c.latitude();
        if (c.longitude() < minLng) minLng = c.longitude();
        if (c.longitude() > maxLng) maxLng = c.longitude();
    }
    double centerLat = (minLat + maxLat) / 2.0;
    double centerLng = (minLng + maxLng) / 2.0;
    double latSpan = maxLat - minLat;
    double lngSpan = maxLng - minLng;
    double span = qMax(latSpan, lngSpan);
    double outZoom = 6.0;
    if (span <= 5.0)
        outZoom = 6.0 + (5.0 - span) * 0.5;
    else
        outZoom = 6.0 - qLn(span / 5.0) / qLn(2.0);
    if (outZoom < 3.0) outZoom = 3.0;
    if (outZoom > 18.0) outZoom = 18.0;
    return QVariant::fromValue(QJsonObject{{"lat", centerLat}, {"lng", centerLng}, {"zoom", outZoom}});
}

bool CDP_FlightController::isEmitterDetected(double emitterLat, double emitterLng)
{
    QString qsTemp = "";

    /// - Only check the current waypoint segment — rings enable/disable live as aircraft moves
    int waypointCnt = qMin((int)g_SDP_ASPJ_Handle.m_sEmitDetWithinRange.m_u16WayPointCnt, DP_MAX_WAYPOINT_LAT_LONG);

    if (m_currentSegment < 0 || m_currentSegment >= waypointCnt)
    {
        return false;
    }

    const auto &wpData = g_SDP_ASPJ_Handle.m_sEmitDetWithinRange.m_SEmttrRange[m_currentSegment];

    qsTemp.sprintf("Latitude : %0.2f, Longitude : %0.2f, Distance : %0.2f, Angle : %0.2f", emitterLat, emitterLng, wpData.m_SEmtrRelParam->m_fdEmitterDist, wpData.m_SEmtrRelParam->m_fdEmitterAngle);

    int emitterCount = qMin((int)wpData.m_u16TotalEmtCnt, DP_MAX_EMITTER_LAT_LONG);
    if (emitterCount == 0)
        return false;

    m_bResult = false;
    for (int i = 0; i < emitterCount; ++i)
    {
        const auto &emitter = wpData.m_SEmtrRelParam[i];
        double latDiff = qAbs(emitter.m_fdEmitLat - emitterLat);
        double lngDiff = qAbs(emitter.m_fdEmitLon - emitterLng);
        if (latDiff < 0.001 && lngDiff < 0.001)
        {
            m_bResult = true;
//            g_SDP_ASPJ_Handle.pm_cobj_flightCockPitDisplay->m_S_RWRThreatList.arrS_RWRThreatSymbolInfo[i].fAngle = g_SDP_ASPJ_Handle.m_sEmitDetWithinRange.m_SEmttrRange[m_currentSegment].m_SEmtrRelParam->m_fdEmitterAngle;
//            g_SDP_ASPJ_Handle.pm_cobj_flightCockPitDisplay->m_S_RWRThreatList.arrS_RWRThreatSymbolInfo[i].fRange =  g_SDP_ASPJ_Handle.m_sEmitDetWithinRange.m_SEmttrRange[m_currentSegment].m_SEmtrRelParam->m_fdEmitterDist;
//            g_SDP_ASPJ_Handle.pm_cobj_flightCockPitDisplay->m_S_RWRThreatList.arrS_RWRThreatSymbolInfo[i].fDOA_Deg = 9.9f;
//            g_SDP_ASPJ_Handle.pm_cobj_flightCockPitDisplay->m_S_RWRThreatList.arrS_RWRThreatSymbolInfo[i].ucBG_Colour = 0;
//            g_SDP_ASPJ_Handle.pm_cobj_flightCockPitDisplay->m_S_RWRThreatList.arrS_RWRThreatSymbolInfo[i].ucFG_Colour = 1;
//            g_SDP_ASPJ_Handle.pm_cobj_flightCockPitDisplay->m_S_RWRThreatList.arrS_RWRThreatSymbolInfo[i].dThreatX_Pos = 0.0f;
//            g_SDP_ASPJ_Handle.pm_cobj_flightCockPitDisplay->m_S_RWRThreatList.arrS_RWRThreatSymbolInfo[i].dThreatY_Pos = 0.0f;
//            g_SDP_ASPJ_Handle.pm_cobj_flightCockPitDisplay->m_S_RWRThreatList.arrS_RWRThreatSymbolInfo[i].usSymbolCode = DP_THREAT_SYMBOL_CODE_43 + i;
//            g_SDP_ASPJ_Handle.pm_cobj_flightCockPitDisplay->m_S_RWRThreatList.arrS_RWRThreatSymbolInfo[i].fAmplitude_dBm = -60.0f;
//            g_SDP_ASPJ_Handle.pm_cobj_flightCockPitDisplay->m_S_RWRThreatList.arrS_RWRThreatSymbolInfo[i].ucDispPriority = 255;
//            g_SDP_ASPJ_Handle.pm_cobj_flightCockPitDisplay->m_S_RWRThreatList.arrS_RWRThreatSymbolInfo[i].ucThreatScanStat = 1;
//            //strncpy(m_S_RWRThreatList.arrS_RWRThreatSymbolInfo[ulThreatCount].arrcThreatSymbolName, "U\0", (DP_RWR_EMITTER_SYMBOL_NAME_LEN - 1));

//            g_SDP_ASPJ_Handle.pm_cobj_flightCockPitDisplay->DP_RWR_Bitmap_Draw_Threat_Details(g_SDP_ASPJ_Handle.pm_cobj_flightCockPitDisplay->m_S_RWRThreatList.arrS_RWRThreatSymbolInfo[i]);
            Sig_updateEmitterDetailsToTable(&g_SDP_ASPJ_Handle.m_sEmitDetWithinRange.m_SEmttrRange[m_currentSegment], emitterCount, i);
        }
    }

    /// - Emit log only when at least one match found
    if (m_bResult)
    {
//        Sig_PrintLog(qsTemp, DP_ASPJ_SUCCESS);
    }

    return m_bResult;
}

double CDP_FlightController::emitterDistance(double emitterLat, double emitterLng) const
{
    QGeoCoordinate coord(emitterLat, emitterLng);
    QGeoCoordinate aircraftPos = m_aircraftPosition;
    return aircraftPos.distanceTo(coord) / 1000.0; // return km
}

double CDP_FlightController::emitterBearing(double emitterLat, double emitterLng) const
{
    QGeoCoordinate coord(emitterLat, emitterLng);
    return m_aircraftPosition.azimuthTo(coord);
}

// ============================================================
// Shared state refresh — recompute aircraft position, bearing and
// completed/remaining paths from m_currentSegment + m_segmentProgress.
// Used by the transport controls (next/prev/seek) so they behave
// exactly like the timer-driven updatePosition().
// ============================================================
void CDP_FlightController::refreshFromSegment()
{
    if (m_flightPath.size() < 2)
        return;

    // Clamp the segment into the valid range [0, lastSegment].
    const int lastSegment = m_flightPath.size() - 2;
    if (m_currentSegment < 0) {
        m_currentSegment = 0;
        m_segmentProgress = 0.0;
    } else if (m_currentSegment > lastSegment) {
        m_currentSegment = lastSegment;
        m_segmentProgress = 1.0;
    }
    m_segmentProgress = qBound(0.0, m_segmentProgress, 1.0);

    QGeoCoordinate from = m_flightPath[m_currentSegment];
    QGeoCoordinate to   = m_flightPath[m_currentSegment + 1];
    double segmentDistance = m_segmentDistances.value(m_currentSegment, 0.0);

    double distanceAlongSegment = segmentDistance * m_segmentProgress;
    double azimuth = from.azimuthTo(to);
    m_aircraftPosition = (segmentDistance > 0.0)
        ? from.atDistanceAndAzimuth(distanceAlongSegment, azimuth)
        : from;

    calculateBearing(from, to);

    // Rebuild completed / remaining paths around the aircraft.
    m_completedPath.clear();
    for (int i = 0; i <= m_currentSegment; ++i)
        m_completedPath.append(QVariant::fromValue(m_flightPath[i]));
    m_completedPath.append(QVariant::fromValue(m_aircraftPosition));

    m_remainingPath.clear();
    m_remainingPath.append(QVariant::fromValue(m_aircraftPosition));
    for (int i = m_currentSegment + 1; i < m_flightPath.size(); ++i)
        m_remainingPath.append(QVariant::fromValue(m_flightPath[i]));

    m_completedDistance = computeCompletedDistance();

    emit aircraftPositionChanged();
    emit completedPathChanged();
    emit remainingPathChanged();
    emit progressPercentChanged();
}

void CDP_FlightController::snapToWaypoint(int waypointIndex)
{
    if (m_flightPath.size() < 2)
        return;

    waypointIndex = qBound(0, waypointIndex, m_flightPath.size() - 1);

    if (waypointIndex >= m_flightPath.size() - 1) {
        // Last waypoint: sit at the very end of the final segment.
        m_currentSegment  = m_flightPath.size() - 2;
        m_segmentProgress = 1.0;
    } else {
        m_currentSegment  = waypointIndex;
        m_segmentProgress = 0.0;
    }
    refreshFromSegment();
}

void CDP_FlightController::nextWaypoint()
{
    // Aircraft sits between m_currentSegment and m_currentSegment+1, so the
    // waypoint ahead is m_currentSegment+1 (or +2 if already parked on it).
    int target = m_currentSegment + 1;
    if (m_segmentProgress >= 1.0)
        target = m_currentSegment + 2;
    snapToWaypoint(target);
}

void CDP_FlightController::prevWaypoint()
{
    // Like a media player: jump to the start of the current leg, or to the
    // previous waypoint if we're already (near) the start of this one.
    int target = m_currentSegment;
    if (m_segmentProgress <= 0.05)
        target = m_currentSegment - 1;
    snapToWaypoint(target);
}

void CDP_FlightController::seekToPercent(double percent)
{
    if (m_flightPath.size() < 2 || m_totalDistance <= 0.0)
        return;

    percent = qBound(0.0, percent, 100.0);
    double targetDistance = (percent / 100.0) * m_totalDistance;

    // Walk the cached segment distances to find where targetDistance lands.
    double accumulated = 0.0;
    int seg = 0;
    for (; seg < m_segmentDistances.size() - 1; ++seg) {
        if (accumulated + m_segmentDistances[seg] >= targetDistance)
            break;
        accumulated += m_segmentDistances[seg];
    }

    double segDist = m_segmentDistances.value(seg, 0.0);
    m_currentSegment  = seg;
    m_segmentProgress = (segDist > 0.0)
        ? qBound(0.0, (targetDistance - accumulated) / segDist, 1.0)
        : 0.0;

    refreshFromSegment();
}
