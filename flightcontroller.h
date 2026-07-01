#ifndef FLIGHTCONTROLLER_H
#define FLIGHTCONTROLLER_H

#include <QObject>
#include <QGeoCoordinate>
#include <QTimer>
#include <QVariantList>
#include <QJsonObject>
#include "dp_aspj_comm.h"

class CDP_FlightController : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QVariantList flightPath READ flightPath NOTIFY flightPathChanged)
    Q_PROPERTY(QVariantList completedPath READ completedPath NOTIFY completedPathChanged)
    Q_PROPERTY(QVariantList remainingPath READ remainingPath NOTIFY remainingPathChanged)
    Q_PROPERTY(QGeoCoordinate aircraftPosition READ aircraftPosition NOTIFY aircraftPositionChanged)
    Q_PROPERTY(double aircraftBearing READ aircraftBearing NOTIFY aircraftBearingChanged)
    Q_PROPERTY(bool isFlying READ isFlying NOTIFY isFlyingChanged)
    Q_PROPERTY(double progressPercent READ progressPercent NOTIFY progressPercentChanged)
    Q_PROPERTY(double totalDistance READ totalDistance NOTIFY totalDistanceChanged)
    Q_PROPERTY(int currentSegment READ currentSegment NOTIFY currentSegmentChanged)
    Q_PROPERTY(double speed READ speed NOTIFY speedChanged)

public:
    explicit CDP_FlightController(QObject *parent = nullptr);
    Q_INVOKABLE void initAircraftPosition(double lat, double lng);

    QVariantList flightPath() const;
    QVariantList completedPath() const;
    QVariantList remainingPath() const;
    QGeoCoordinate aircraftPosition() const;
    double aircraftBearing() const;
    bool isFlying() const;
    double progressPercent() const;
    double totalDistance() const;
    Q_INVOKABLE void startFlight();
    Q_INVOKABLE void stopFlight();
    Q_INVOKABLE void resetFlight();
    Q_INVOKABLE void addWaypoint(double lat, double lng);
    Q_INVOKABLE void addWaypoints(const QList<QGeoCoordinate> &waypoints);
    Q_INVOKABLE void flushWaypoints();
    Q_INVOKABLE void clearWaypoints();
    Q_INVOKABLE void setSpeed(double speed);
    Q_INVOKABLE void autoFitMapToPath(QGeoCoordinate &outCenter, double &outZoom);
    Q_INVOKABLE QVariant autoFitMapToPathQml() const;
    Q_INVOKABLE bool isEmitterDetected(double emitterLat, double emitterLng);
    Q_INVOKABLE double emitterDistance(double emitterLat, double emitterLng) const;
    Q_INVOKABLE double emitterBearing(double emitterLat, double emitterLng) const;
    // Media-player style transport controls
    Q_INVOKABLE void nextWaypoint();         // skip aircraft to the next waypoint
    Q_INVOKABLE void prevWaypoint();         // skip aircraft to the previous waypoint
    Q_INVOKABLE void seekToPercent(double percent); // scrub along the path, 0..100


    int currentSegment() const { return m_currentSegment; }
    double speed() const { return m_speed; }

    int m_currentSegment;

signals:
    void flightPathChanged();
    void completedPathChanged();
    void remainingPathChanged();
    void currentSegmentChanged();
    void aircraftPositionChanged();
    void aircraftBearingChanged();
    void isFlyingChanged();
    void progressPercentChanged();
    void totalDistanceChanged();
    void speedChanged();

    void Sig_PrintLog(QString in_qsMessage, short in_sStatus);
    void Sig_updateEmitterDetailsToTable(S_DP_ASPJ_EMIT_WITHIN_RANGE *in_sEmiDetWithinRange, int in_iCurrentSegment, int in_iCurrEmitterCnt);

private slots:
    void updatePosition();

private:
    void calculateBearing(const QGeoCoordinate &from, const QGeoCoordinate &to);
    void rebuildPathSegments();
    double computeTotalDistance() const;
    double computeCompletedDistance() const;
    void refreshFromSegment();               // recompute position/paths from m_currentSegment + m_segmentProgress
    void snapToWaypoint(int waypointIndex);  // place the aircraft exactly on a waypoint


    QList<QGeoCoordinate> m_flightPath;
    QList<double> m_segmentDistances;
    QVariantList m_completedPath;
    QVariantList m_remainingPath;
    QGeoCoordinate m_aircraftPosition;
    double m_aircraftBearing;
    bool m_isFlying;
    bool m_bResult;

    QTimer *m_timer;

    double m_segmentProgress;
    double m_speed;
    double m_totalDistance;
    double m_completedDistance;
};

#endif // FLIGHTCONTROLLER_H
