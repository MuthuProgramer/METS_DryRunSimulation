#ifndef EMITTERMODEL_H
#define EMITTERMODEL_H

#include <QAbstractListModel>
#include <QGeoCoordinate>
#include <QList>

class CDP_FlightController;

struct EmitterInfo {
    QString name;
    QGeoCoordinate coordinate;
    double power;
    double frequency;
    double range;   // radar range in km (from CSV)
};

class CDP_EmitterModel : public QAbstractListModel
{
    Q_OBJECT
public:
    enum Roles {
        NameRole = Qt::UserRole + 1,
        CoordinateRole,
        LatRole,
        LngRole,
        RangeRole
    };

    Q_PROPERTY(QGeoCoordinate boundingCenter READ boundingCenter NOTIFY boundingCircleChanged)
    Q_PROPERTY(double boundingRadius READ boundingRadius NOTIFY boundingCircleChanged)
    Q_PROPERTY(QVariantList emitterPath READ emitterPath NOTIFY emitterPathChanged)
    Q_PROPERTY(bool emitterPathVisible READ emitterPathVisible WRITE setEmitterPathVisible NOTIFY emitterPathChanged)

    explicit CDP_EmitterModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    void addEmitter(const QString &name, double lat, double lng, double power, double frequency, double range = 0.0);
    void clear();
    Q_INVOKABLE void loadEmittersLocFromCSV(const QString &filePath);
    Q_INVOKABLE void loadWayPointsFromCSV(const QString &filePath);
    bool loadCSVFile(const QString &filePath);
    void recalculateBoundingCircle();
    QGeoCoordinate boundingCenter() const;
    double boundingRadius() const;

    // Emitter path
    QVariantList emitterPath() const;
    void setEmitterPathVisible(bool visible);
    bool emitterPathVisible() const;
    void addEmitterPathPoint(double lat, double lng);
    void clearEmitterPath();

    // Spline interpolation
    Q_INVOKABLE void drawSplineInterpolatedPath();
    void interpolateEmitterPath(int pointsPerSegment);
    Q_INVOKABLE void drawInterpolatedFlightPath();

    Q_INVOKABLE void setFlightController(CDP_FlightController *fc);

    // Auto-load initial data from default CSVs on application startup
    Q_INVOKABLE void autoLoadInitialData(const QString &waypointsFile, const QString &emittersFile);

signals:
    void boundingCircleChanged();
    void emitterPathChanged();
    void emitterDataLoaded();
    void flightPathLoaded();

private:
    CDP_FlightController *m_flightController;
    QList<EmitterInfo> m_emitters;
    QGeoCoordinate m_boundingCenter;
    double m_boundingRadius;

    QList<QGeoCoordinate> m_emitterPath;
    bool m_emitterPathVisible;
};

#endif // EMITTERMODEL_H
