#ifndef DP_ASPJ_MAP_H
#define DP_ASPJ_MAP_H

#include <QWidget>
#include <QMainWindow>
#include <QStackedWidget>
#include <QQuickWidget>
#include <QQmlContext>
#include <QGeoCoordinate>
#include <QVBoxLayout>
#include <QQuickView>
#include <QDockWidget>

#include "dp_aspj_comm.h"

namespace Ui {
class dp_aspj_map;
}

class dp_aspj_map : public QWidget
{
    Q_OBJECT

public:
    explicit dp_aspj_map(QWidget *parent = nullptr);
    ~dp_aspj_map();

    void setupQmlContext();

    void DP_BindMapModelToQML(CDP_EmitterModel *model, CDP_FlightController *fc);

private slots:


protected:
    void showEvent(QShowEvent *event) override;

private:
    Ui::dp_aspj_map *ui;

    // Map widget
    QQuickWidget *m_mapWidget;

    // Emitter toolbar
    QToolBar *m_emitterToolBar = nullptr;
};

#endif // DP_ASPJ_MAP_H
