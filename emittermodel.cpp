#include "dp_aspj_comm.h"
#include "dp_spline_interpolation.h"
#include <QDebug>

CDP_EmitterModel::CDP_EmitterModel(QObject *parent)
    : QAbstractListModel(parent)
    , m_flightController(nullptr)
    , m_emitterPathVisible(true)
{
}

void CDP_EmitterModel::setFlightController(CDP_FlightController *fc)
{
    m_flightController = fc;
}

int CDP_EmitterModel::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent)
    return m_emitters.count();
}

QVariant CDP_EmitterModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_emitters.count())
        return QVariant();

    const EmitterInfo &emitter = m_emitters.at(index.row());
    switch (role) {
    case NameRole:
        return emitter.name;
    case CoordinateRole:
        return QVariant::fromValue(emitter.coordinate);
    case LatRole:
        return emitter.coordinate.latitude();
    case LngRole:
        return emitter.coordinate.longitude();
    case RangeRole:
        return emitter.range;
    default:
        return QVariant();
    }
}

QHash<int, QByteArray> CDP_EmitterModel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[NameRole] = "name";
    roles[CoordinateRole] = "coordinate";
    roles[LatRole] = "lat";
    roles[LngRole] = "lng";
    roles[RangeRole] = "range";
    return roles;
}

void CDP_EmitterModel::addEmitter(const QString &name, double lat, double lng, double power, double frequency, double range)
{
    beginInsertRows(QModelIndex(), m_emitters.count(), m_emitters.count());
    EmitterInfo info;
    info.name = name;
    info.coordinate = QGeoCoordinate(lat, lng);
    info.power = power;
    info.frequency = frequency;
    info.range = range;
    m_emitters.append(info);
    endInsertRows();
    recalculateBoundingCircle();
}

void CDP_EmitterModel::clear()
{
    beginResetModel();
    m_emitters.clear();
    endResetModel();
    if (m_flightController) {
        //m_flightController->clearWaypoints();
    }
    recalculateBoundingCircle();
}

void CDP_EmitterModel::recalculateBoundingCircle()
{
    if (m_emitters.isEmpty()) {
        m_boundingCenter = QGeoCoordinate();
        m_boundingRadius = 0.0;
        emit boundingCircleChanged();
        return;
    }

    double minLat = 90.0, maxLat = -90.0;
    double minLng = 180.0, maxLng = -180.0;
    for (const auto &e : m_emitters) {
        double lat = e.coordinate.latitude();
        double lng = e.coordinate.longitude();
        if (lat < minLat) minLat = lat;
        if (lat > maxLat) maxLat = lat;
        if (lng < minLng) minLng = lng;
        if (lng > maxLng) maxLng = lng;
    }

    m_boundingCenter = QGeoCoordinate((minLat + maxLat) / 2.0, (minLng + maxLng) / 2.0);

    double maxDist = 0.0;
    for (const auto &e : m_emitters) {
        double d = m_boundingCenter.distanceTo(e.coordinate);
        if (d > maxDist) maxDist = d;
    }
    m_boundingRadius = maxDist + 5000; // +5km padding
    emit boundingCircleChanged();
}

QGeoCoordinate CDP_EmitterModel::boundingCenter() const
{
    return m_boundingCenter;
}

double CDP_EmitterModel::boundingRadius() const
{
    return m_boundingRadius;
}

// ============================================================
// Emitter CSV Loading
// ============================================================

void CDP_EmitterModel::loadEmittersLocFromCSV(const QString &filePath)
{

    // Clear existing data
    clear();
    clearEmitterPath();

    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        qDebug() << "File open error";
        return;
    }

    QTextStream in(&file);
    // Skip header
    in.readLine();

    int count = 0;
    while (!in.atEnd() && count < DP_MAX_ROWS) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;

        QStringList fields = line.split(',');
        if (fields.size() < 2) continue;

        bool okLat, okLng;
        double lat = fields[0].toDouble(&okLat);
        double lng = fields[1].toDouble(&okLng);
        unsigned short usRange_km = fields[2].toShort();

        if (!okLat || !okLng)
        {
            continue;
        }
        else
        {
           g_SDP_ASPJ_Handle.m_sEmitterLatLon[count].m_fdEmitLat = lat;
           g_SDP_ASPJ_Handle.m_sEmitterLatLon[count].m_fdEmitLon = lng;
           g_SDP_ASPJ_Handle.m_sEmitterLatLon[count].m_u16RdrRange_km  = usRange_km;
        }

        QString name = QString("Emitter_%1").arg(count + 1);
        addEmitter(name, lat, lng, 0.0, 0.0, (double)usRange_km);
        count++;
    }

    g_SDP_ASPJ_Handle.m_sEmitterLatLon[0].m_u16EmtLatLongCnt = count;

#ifdef DP_ASPJ_DEBUG_PRINTS
    qDebug() << "EMITTER MODEL: loaded" << count << "emitters";
    for (int i = 0; i < count; ++i) {
        qDebug() << "  Emitter" << i << ":" << m_emitters[i].name
                 << "lat=" << m_emitters[i].coordinate.latitude()
                 << "lng=" << m_emitters[i].coordinate.longitude();
    }
#endif

    emit emitterPathChanged();
    emit emitterDataLoaded();

    file.close();
    emit emitterPathChanged();
    emit emitterDataLoaded();

#ifdef DP_ASPJ_DEBUG_PRINTS
    qDebug() << "Loaded" << count << "emitters from" << filePath;
#endif

    return;
}

void CDP_EmitterModel::loadWayPointsFromCSV(const QString &filePath)
{
    // Clear existing waypoints
    clearEmitterPath();

    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return;
    }

    memset(&g_SDP_ASPJ_Handle.m_sWaypointsLatLon, 0, sizeof(g_SDP_ASPJ_Handle.m_sWaypointsLatLon));

    QTextStream in(&file);
    // Skip header
    in.readLine();

    int count = 0;
    while (!in.atEnd() && count < DP_MAX_ROWS) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;

        QStringList fields = line.split(',');
        if (fields.size() < 2) continue;

        bool okLat, okLng;
        double lat = fields[0].toDouble(&okLat);
        double lng = fields[1].toDouble(&okLng);

        if (!okLat || !okLng)
        {
            continue;
        }

        g_SDP_ASPJ_Handle.m_sWaypointsLatLon.m_arrfdLat[count] = lat;
        g_SDP_ASPJ_Handle.m_sWaypointsLatLon.m_arrfdLon[count] = lng;
        addEmitterPathPoint(lat, lng);
        count++;
    }

    g_SDP_ASPJ_Handle.m_sWaypointsLatLon.m_u32LatLongCnt = count;
    file.close();
    emit emitterPathChanged();
    emit emitterDataLoaded();

#ifdef DP_ASPJ_DEBUG_PRINTS
    qDebug() << "Loaded" << count << "waypoints, waypointCnt in struct=" << g_SDP_ASPJ_Handle.m_sWaypointsLatLon.m_u32LatLongCnt;
#endif

    // Recalculate emitter detection for new waypoints
    memset(&g_SDP_ASPJ_Handle.m_sEmitDetWithinRange, 0, sizeof(g_SDP_ASPJ_Handle.m_sEmitDetWithinRange));
    GetEmitterRelativeParameters(&g_SDP_ASPJ_Handle.m_sWaypointsLatLon, g_SDP_ASPJ_Handle.m_sEmitterLatLon, &g_SDP_ASPJ_Handle.m_sEmitDetWithinRange);


#ifdef DP_ASPJ_DEBUG_PRINTS
    qDebug() << "GetEmitterRelativeParameters: waypointCnt=" << (int)g_SDP_ASPJ_Handle.m_sEmitDetWithinRange.m_u16WayPointCnt;
    for (int w = 0; w < g_SDP_ASPJ_Handle.m_sEmitDetWithinRange.m_u16WayPointCnt; ++w) {
        qDebug() << "  Waypoint" << w << "detected emitters:" << (int)g_SDP_ASPJ_Handle.m_sEmitDetWithinRange.m_SEmttrRange[w].m_u16TotalEmtCnt;
    }
#endif
}

QVariantList CDP_EmitterModel::emitterPath() const
{
    QVariantList list;
    for (const auto &coord : m_emitterPath)
        list.append(QVariant::fromValue(coord));
    return list;
}

void CDP_EmitterModel::setEmitterPathVisible(bool visible)
{
    if (m_emitterPathVisible != visible) {
        m_emitterPathVisible = visible;
        emit emitterPathChanged();
    }
}

bool CDP_EmitterModel::emitterPathVisible() const
{
    return m_emitterPathVisible;
}

void CDP_EmitterModel::addEmitterPathPoint(double lat, double lng)
{
    m_emitterPath.append(QGeoCoordinate(lat, lng));
}

void CDP_EmitterModel::clearEmitterPath()
{
    m_emitterPath.clear();
}

// ============================================================
// Spline Interpolated Emitter Path
// ============================================================

void CDP_EmitterModel::interpolateEmitterPath(int pointsPerSegment)
{
    // Always use the original emitter coordinates (not the interpolated output)
    int n = m_emitters.size();
    if (n < 3 || pointsPerSegment <= 0)
        return;

    // Extract raw lat/lng arrays from emitter coordinates
    double *latIn = new double[n];
    double *lngIn = new double[n];
    for (int i = 0; i < n; i++) {
        latIn[i] = m_emitters.at(i).coordinate.latitude();
        lngIn[i] = m_emitters.at(i).coordinate.longitude();
    }

    int numSegments = n - 1;
    int outCount = (numSegments * pointsPerSegment) + 1;
    double *latOut = new double[outCount];
    double *lngOut = new double[outCount];

    S32BIT result = ParametricSplineInterpolate(
        latIn, lngIn, (U32BIT)n, (U32BIT)pointsPerSegment,
        latOut, lngOut
    );

    delete[] latIn;
    delete[] lngIn;

    if (result != ERR_SPLINE_SUCCESS) {
        qDebug() << "Spline error:" << result;
        delete[] latOut;
        delete[] lngOut;
        return;
    }

    // Replace the path with the interpolated points
    clearEmitterPath();
    for (int i = 0; i < outCount; i++) {
        addEmitterPathPoint(latOut[i], lngOut[i]);
    }


#ifdef DP_ASPJ_DEBUG_PRINTS
    qDebug() << "Interpolated path points:" << m_emitterPath.size();
#endif

    delete[] latOut;
    delete[] lngOut;

    emit emitterPathChanged();
}

void CDP_EmitterModel::drawSplineInterpolatedPath()
{
    // Interpolate the emitter path (blue line on map)
    interpolateEmitterPath(50);
}

void CDP_EmitterModel::drawInterpolatedFlightPath()
{
    if (!m_flightController || m_emitterPath.isEmpty()) return;

    int n = m_emitterPath.size();

    if (n < 2)
    {
        return;
    }

    double *latIn = new double[n];
    double *lngIn = new double[n];
    for (int i = 0; i < n; i++) {
        latIn[i] = m_emitterPath.at(i).latitude();
        lngIn[i] = m_emitterPath.at(i).longitude();
    }

    int pointsPerSegment = 50;
    int numSegments = n - 1;
    int outCount = (numSegments * pointsPerSegment) + 1;
    double *latOut = new double[outCount];
    double *lngOut = new double[outCount];

    S32BIT result = ParametricSplineInterpolate(
        latIn, lngIn, (U32BIT)n, (U32BIT)pointsPerSegment,
        latOut, lngOut
    );


    delete[] latIn;
    delete[] lngIn;

    if (result != ERR_SPLINE_SUCCESS) {
        qDebug() << "Interpolated flight path error:" << result;
        delete[] latOut;
        delete[] lngOut;
        return;
    }

    // Build waypoints array first, then add all at once + flush
    QList<QGeoCoordinate> wpList;
    wpList.reserve(outCount);
    for (int i = 0; i < outCount; i++)
    {
        /// - fill the interpolated waypoints into global structure
        g_SDP_ASPJ_Handle.m_sWaypointsLatLon.m_arrfdLat[i]   = latOut[i];
        g_SDP_ASPJ_Handle.m_sWaypointsLatLon.m_arrfdLon[i]   = lngOut[i];

        wpList.append(QGeoCoordinate(latOut[i], lngOut[i]));
    }


    g_SDP_ASPJ_Handle.m_sWaypointsLatLon.m_u32LatLongCnt = outCount;
    g_SDP_ASPJ_Handle.m_sWaypointsLatLon.m_u16BinFlag    = false;
    g_SDP_ASPJ_Handle.m_sWaypointsLatLon.m_u16BinningCnt = pointsPerSegment;

    delete[] latOut;
    delete[] lngOut;

    // Clear and add batch, then flush once
    m_flightController->clearWaypoints();
    m_flightController->addWaypoints(wpList);
    m_flightController->flushWaypoints();


#ifdef DP_ASPJ_DEBUG_PRINTS
    qDebug() << "Interpolated flight path waypoints:" << outCount;
#endif

    // Position aircraft at first waypoint (initial lat/lng)
    m_flightController->resetFlight();
    m_flightController->initAircraftPosition(
        m_emitterPath.first().latitude(),
        m_emitterPath.first().longitude()
    );
}

// ============================================================
// Auto-load initial data on application startup
// ============================================================
void CDP_EmitterModel::autoLoadInitialData(const QString &waypointsFile, const QString &emittersFile)
{
    if (!m_flightController)
        return;

    // Step 1: Load emitters CSV
    if (!emittersFile.isEmpty())
    {
        loadEmittersLocFromCSV(emittersFile);
    }

    // Step 2: Load waypoints CSV
    if (!waypointsFile.isEmpty())
    {
        loadWayPointsFromCSV(waypointsFile);
    }

    // Step 3: Run interpolation — blue emitter path + green/blue flight paths
    if (!waypointsFile.isEmpty())
    {
        drawInterpolatedFlightPath();
    }


    // ============================================================
    // Do Location fixing  on application startup
    // ============================================================

    /// - Calculate the Emitter Relative Parameters
    memset(&g_SDP_ASPJ_Handle.m_sEmitDetWithinRange, 0, sizeof(g_SDP_ASPJ_Handle.m_sEmitDetWithinRange));
//    GetEmitterRelativeParameters(&g_SDP_ASPJ_Handle.m_sWaypointsLatLon, g_SDP_ASPJ_Handle.m_sEmitterLatLon, &g_SDP_ASPJ_Handle.m_sEmitDetWithinRange);

    Calculate_TotalDistance_And_RelParam(&g_SDP_ASPJ_Handle.m_sWaypointsLatLon, g_SDP_ASPJ_Handle.m_sEmitterLatLon, &g_SDP_ASPJ_Handle.m_sEmitDetWithinRange);


#ifdef DP_ASPJ_DEBUG_PRINTS
    qDebug() << "GetEmitterRelativeParameters: waypointCnt=" << (int)g_SDP_ASPJ_Handle.m_sEmitDetWithinRange.m_u16WayPointCnt;
    for (int w = 0; w < (int)g_SDP_ASPJ_Handle.m_sEmitDetWithinRange.m_u16WayPointCnt; ++w) {
        qDebug() << "  Waypoint" << w << "detected emitters:" << (int)g_SDP_ASPJ_Handle.m_sEmitDetWithinRange.m_SEmttrRange[w].m_u16TotalEmtCnt;
    }
#endif

    WriteWayPointEmitterLatLong(g_SDP_ASPJ_Handle.m_sEmitDetWithinRange.m_u16WayPointCnt,  g_SDP_ASPJ_Handle.m_sEmitterLatLon->m_u16EmtLatLongCnt, &g_SDP_ASPJ_Handle.m_sEmitDetWithinRange);


    // Step 4: Stop flight
    m_flightController->stopFlight();

}

