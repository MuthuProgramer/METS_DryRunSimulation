/****************************************************************************
** Meta object code from reading C++ file 'flightcontroller.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.13)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "flightcontroller.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#include <QtCore/QList>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'flightcontroller.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.13. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_CDP_FlightController_t {
    QByteArrayData data[59];
    char stringdata0[889];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_CDP_FlightController_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_CDP_FlightController_t qt_meta_stringdata_CDP_FlightController = {
    {
QT_MOC_LITERAL(0, 0, 20), // "CDP_FlightController"
QT_MOC_LITERAL(1, 21, 17), // "flightPathChanged"
QT_MOC_LITERAL(2, 39, 0), // ""
QT_MOC_LITERAL(3, 40, 20), // "completedPathChanged"
QT_MOC_LITERAL(4, 61, 20), // "remainingPathChanged"
QT_MOC_LITERAL(5, 82, 21), // "currentSegmentChanged"
QT_MOC_LITERAL(6, 104, 23), // "aircraftPositionChanged"
QT_MOC_LITERAL(7, 128, 22), // "aircraftBearingChanged"
QT_MOC_LITERAL(8, 151, 15), // "isFlyingChanged"
QT_MOC_LITERAL(9, 167, 22), // "progressPercentChanged"
QT_MOC_LITERAL(10, 190, 20), // "totalDistanceChanged"
QT_MOC_LITERAL(11, 211, 12), // "Sig_PrintLog"
QT_MOC_LITERAL(12, 224, 12), // "in_qsMessage"
QT_MOC_LITERAL(13, 237, 10), // "in_sStatus"
QT_MOC_LITERAL(14, 248, 31), // "Sig_updateEmitterDetailsToTable"
QT_MOC_LITERAL(15, 280, 28), // "S_DP_ASPJ_EMIT_WITHIN_RANGE*"
QT_MOC_LITERAL(16, 309, 21), // "in_sEmiDetWithinRange"
QT_MOC_LITERAL(17, 331, 18), // "in_iCurrentSegment"
QT_MOC_LITERAL(18, 350, 18), // "in_iCurrEmitterCnt"
QT_MOC_LITERAL(19, 369, 14), // "updatePosition"
QT_MOC_LITERAL(20, 384, 20), // "initAircraftPosition"
QT_MOC_LITERAL(21, 405, 3), // "lat"
QT_MOC_LITERAL(22, 409, 3), // "lng"
QT_MOC_LITERAL(23, 413, 11), // "startFlight"
QT_MOC_LITERAL(24, 425, 10), // "stopFlight"
QT_MOC_LITERAL(25, 436, 11), // "resetFlight"
QT_MOC_LITERAL(26, 448, 11), // "addWaypoint"
QT_MOC_LITERAL(27, 460, 12), // "addWaypoints"
QT_MOC_LITERAL(28, 473, 21), // "QList<QGeoCoordinate>"
QT_MOC_LITERAL(29, 495, 9), // "waypoints"
QT_MOC_LITERAL(30, 505, 14), // "flushWaypoints"
QT_MOC_LITERAL(31, 520, 14), // "clearWaypoints"
QT_MOC_LITERAL(32, 535, 8), // "setSpeed"
QT_MOC_LITERAL(33, 544, 5), // "speed"
QT_MOC_LITERAL(34, 550, 16), // "autoFitMapToPath"
QT_MOC_LITERAL(35, 567, 15), // "QGeoCoordinate&"
QT_MOC_LITERAL(36, 583, 9), // "outCenter"
QT_MOC_LITERAL(37, 593, 7), // "double&"
QT_MOC_LITERAL(38, 601, 7), // "outZoom"
QT_MOC_LITERAL(39, 609, 19), // "autoFitMapToPathQml"
QT_MOC_LITERAL(40, 629, 17), // "isEmitterDetected"
QT_MOC_LITERAL(41, 647, 10), // "emitterLat"
QT_MOC_LITERAL(42, 658, 10), // "emitterLng"
QT_MOC_LITERAL(43, 669, 15), // "emitterDistance"
QT_MOC_LITERAL(44, 685, 14), // "emitterBearing"
QT_MOC_LITERAL(45, 700, 12), // "nextWaypoint"
QT_MOC_LITERAL(46, 713, 12), // "prevWaypoint"
QT_MOC_LITERAL(47, 726, 13), // "seekToPercent"
QT_MOC_LITERAL(48, 740, 7), // "percent"
QT_MOC_LITERAL(49, 748, 10), // "flightPath"
QT_MOC_LITERAL(50, 759, 13), // "completedPath"
QT_MOC_LITERAL(51, 773, 13), // "remainingPath"
QT_MOC_LITERAL(52, 787, 16), // "aircraftPosition"
QT_MOC_LITERAL(53, 804, 14), // "QGeoCoordinate"
QT_MOC_LITERAL(54, 819, 15), // "aircraftBearing"
QT_MOC_LITERAL(55, 835, 8), // "isFlying"
QT_MOC_LITERAL(56, 844, 15), // "progressPercent"
QT_MOC_LITERAL(57, 860, 13), // "totalDistance"
QT_MOC_LITERAL(58, 874, 14) // "currentSegment"

    },
    "CDP_FlightController\0flightPathChanged\0"
    "\0completedPathChanged\0remainingPathChanged\0"
    "currentSegmentChanged\0aircraftPositionChanged\0"
    "aircraftBearingChanged\0isFlyingChanged\0"
    "progressPercentChanged\0totalDistanceChanged\0"
    "Sig_PrintLog\0in_qsMessage\0in_sStatus\0"
    "Sig_updateEmitterDetailsToTable\0"
    "S_DP_ASPJ_EMIT_WITHIN_RANGE*\0"
    "in_sEmiDetWithinRange\0in_iCurrentSegment\0"
    "in_iCurrEmitterCnt\0updatePosition\0"
    "initAircraftPosition\0lat\0lng\0startFlight\0"
    "stopFlight\0resetFlight\0addWaypoint\0"
    "addWaypoints\0QList<QGeoCoordinate>\0"
    "waypoints\0flushWaypoints\0clearWaypoints\0"
    "setSpeed\0speed\0autoFitMapToPath\0"
    "QGeoCoordinate&\0outCenter\0double&\0"
    "outZoom\0autoFitMapToPathQml\0"
    "isEmitterDetected\0emitterLat\0emitterLng\0"
    "emitterDistance\0emitterBearing\0"
    "nextWaypoint\0prevWaypoint\0seekToPercent\0"
    "percent\0flightPath\0completedPath\0"
    "remainingPath\0aircraftPosition\0"
    "QGeoCoordinate\0aircraftBearing\0isFlying\0"
    "progressPercent\0totalDistance\0"
    "currentSegment"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_CDP_FlightController[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      29,   14, // methods
       9,  228, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
      11,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,  159,    2, 0x06 /* Public */,
       3,    0,  160,    2, 0x06 /* Public */,
       4,    0,  161,    2, 0x06 /* Public */,
       5,    0,  162,    2, 0x06 /* Public */,
       6,    0,  163,    2, 0x06 /* Public */,
       7,    0,  164,    2, 0x06 /* Public */,
       8,    0,  165,    2, 0x06 /* Public */,
       9,    0,  166,    2, 0x06 /* Public */,
      10,    0,  167,    2, 0x06 /* Public */,
      11,    2,  168,    2, 0x06 /* Public */,
      14,    3,  173,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
      19,    0,  180,    2, 0x08 /* Private */,

 // methods: name, argc, parameters, tag, flags
      20,    2,  181,    2, 0x02 /* Public */,
      23,    0,  186,    2, 0x02 /* Public */,
      24,    0,  187,    2, 0x02 /* Public */,
      25,    0,  188,    2, 0x02 /* Public */,
      26,    2,  189,    2, 0x02 /* Public */,
      27,    1,  194,    2, 0x02 /* Public */,
      30,    0,  197,    2, 0x02 /* Public */,
      31,    0,  198,    2, 0x02 /* Public */,
      32,    1,  199,    2, 0x02 /* Public */,
      34,    2,  202,    2, 0x02 /* Public */,
      39,    0,  207,    2, 0x02 /* Public */,
      40,    2,  208,    2, 0x02 /* Public */,
      43,    2,  213,    2, 0x02 /* Public */,
      44,    2,  218,    2, 0x02 /* Public */,
      45,    0,  223,    2, 0x02 /* Public */,
      46,    0,  224,    2, 0x02 /* Public */,
      47,    1,  225,    2, 0x02 /* Public */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString, QMetaType::Short,   12,   13,
    QMetaType::Void, 0x80000000 | 15, QMetaType::Int, QMetaType::Int,   16,   17,   18,

 // slots: parameters
    QMetaType::Void,

 // methods: parameters
    QMetaType::Void, QMetaType::Double, QMetaType::Double,   21,   22,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Double, QMetaType::Double,   21,   22,
    QMetaType::Void, 0x80000000 | 28,   29,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Double,   33,
    QMetaType::Void, 0x80000000 | 35, 0x80000000 | 37,   36,   38,
    QMetaType::QVariant,
    QMetaType::Bool, QMetaType::Double, QMetaType::Double,   41,   42,
    QMetaType::Double, QMetaType::Double, QMetaType::Double,   41,   42,
    QMetaType::Double, QMetaType::Double, QMetaType::Double,   41,   42,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Double,   48,

 // properties: name, type, flags
      49, QMetaType::QVariantList, 0x00495001,
      50, QMetaType::QVariantList, 0x00495001,
      51, QMetaType::QVariantList, 0x00495001,
      52, 0x80000000 | 53, 0x00495009,
      54, QMetaType::Double, 0x00495001,
      55, QMetaType::Bool, 0x00495001,
      56, QMetaType::Double, 0x00495001,
      57, QMetaType::Double, 0x00495001,
      58, QMetaType::Int, 0x00495001,

 // properties: notify_signal_id
       0,
       1,
       2,
       4,
       5,
       6,
       7,
       8,
       3,

       0        // eod
};

void CDP_FlightController::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<CDP_FlightController *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->flightPathChanged(); break;
        case 1: _t->completedPathChanged(); break;
        case 2: _t->remainingPathChanged(); break;
        case 3: _t->currentSegmentChanged(); break;
        case 4: _t->aircraftPositionChanged(); break;
        case 5: _t->aircraftBearingChanged(); break;
        case 6: _t->isFlyingChanged(); break;
        case 7: _t->progressPercentChanged(); break;
        case 8: _t->totalDistanceChanged(); break;
        case 9: _t->Sig_PrintLog((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< short(*)>(_a[2]))); break;
        case 10: _t->Sig_updateEmitterDetailsToTable((*reinterpret_cast< S_DP_ASPJ_EMIT_WITHIN_RANGE*(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2])),(*reinterpret_cast< int(*)>(_a[3]))); break;
        case 11: _t->updatePosition(); break;
        case 12: _t->initAircraftPosition((*reinterpret_cast< double(*)>(_a[1])),(*reinterpret_cast< double(*)>(_a[2]))); break;
        case 13: _t->startFlight(); break;
        case 14: _t->stopFlight(); break;
        case 15: _t->resetFlight(); break;
        case 16: _t->addWaypoint((*reinterpret_cast< double(*)>(_a[1])),(*reinterpret_cast< double(*)>(_a[2]))); break;
        case 17: _t->addWaypoints((*reinterpret_cast< const QList<QGeoCoordinate>(*)>(_a[1]))); break;
        case 18: _t->flushWaypoints(); break;
        case 19: _t->clearWaypoints(); break;
        case 20: _t->setSpeed((*reinterpret_cast< double(*)>(_a[1]))); break;
        case 21: _t->autoFitMapToPath((*reinterpret_cast< QGeoCoordinate(*)>(_a[1])),(*reinterpret_cast< double(*)>(_a[2]))); break;
        case 22: { QVariant _r = _t->autoFitMapToPathQml();
            if (_a[0]) *reinterpret_cast< QVariant*>(_a[0]) = std::move(_r); }  break;
        case 23: { bool _r = _t->isEmitterDetected((*reinterpret_cast< double(*)>(_a[1])),(*reinterpret_cast< double(*)>(_a[2])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 24: { double _r = _t->emitterDistance((*reinterpret_cast< double(*)>(_a[1])),(*reinterpret_cast< double(*)>(_a[2])));
            if (_a[0]) *reinterpret_cast< double*>(_a[0]) = std::move(_r); }  break;
        case 25: { double _r = _t->emitterBearing((*reinterpret_cast< double(*)>(_a[1])),(*reinterpret_cast< double(*)>(_a[2])));
            if (_a[0]) *reinterpret_cast< double*>(_a[0]) = std::move(_r); }  break;
        case 26: _t->nextWaypoint(); break;
        case 27: _t->prevWaypoint(); break;
        case 28: _t->seekToPercent((*reinterpret_cast< double(*)>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<int*>(_a[0]) = -1; break;
        case 17:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 0:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QList<QGeoCoordinate> >(); break;
            }
            break;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (CDP_FlightController::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CDP_FlightController::flightPathChanged)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (CDP_FlightController::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CDP_FlightController::completedPathChanged)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (CDP_FlightController::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CDP_FlightController::remainingPathChanged)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (CDP_FlightController::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CDP_FlightController::currentSegmentChanged)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (CDP_FlightController::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CDP_FlightController::aircraftPositionChanged)) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (CDP_FlightController::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CDP_FlightController::aircraftBearingChanged)) {
                *result = 5;
                return;
            }
        }
        {
            using _t = void (CDP_FlightController::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CDP_FlightController::isFlyingChanged)) {
                *result = 6;
                return;
            }
        }
        {
            using _t = void (CDP_FlightController::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CDP_FlightController::progressPercentChanged)) {
                *result = 7;
                return;
            }
        }
        {
            using _t = void (CDP_FlightController::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CDP_FlightController::totalDistanceChanged)) {
                *result = 8;
                return;
            }
        }
        {
            using _t = void (CDP_FlightController::*)(QString , short );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CDP_FlightController::Sig_PrintLog)) {
                *result = 9;
                return;
            }
        }
        {
            using _t = void (CDP_FlightController::*)(S_DP_ASPJ_EMIT_WITHIN_RANGE * , int , int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CDP_FlightController::Sig_updateEmitterDetailsToTable)) {
                *result = 10;
                return;
            }
        }
    } else if (_c == QMetaObject::RegisterPropertyMetaType) {
        switch (_id) {
        default: *reinterpret_cast<int*>(_a[0]) = -1; break;
        case 3:
            *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QGeoCoordinate >(); break;
        }
    }

#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty) {
        auto *_t = static_cast<CDP_FlightController *>(_o);
        (void)_t;
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< QVariantList*>(_v) = _t->flightPath(); break;
        case 1: *reinterpret_cast< QVariantList*>(_v) = _t->completedPath(); break;
        case 2: *reinterpret_cast< QVariantList*>(_v) = _t->remainingPath(); break;
        case 3: *reinterpret_cast< QGeoCoordinate*>(_v) = _t->aircraftPosition(); break;
        case 4: *reinterpret_cast< double*>(_v) = _t->aircraftBearing(); break;
        case 5: *reinterpret_cast< bool*>(_v) = _t->isFlying(); break;
        case 6: *reinterpret_cast< double*>(_v) = _t->progressPercent(); break;
        case 7: *reinterpret_cast< double*>(_v) = _t->totalDistance(); break;
        case 8: *reinterpret_cast< int*>(_v) = _t->currentSegment(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
    } else if (_c == QMetaObject::ResetProperty) {
    }
#endif // QT_NO_PROPERTIES
}

QT_INIT_METAOBJECT const QMetaObject CDP_FlightController::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_CDP_FlightController.data,
    qt_meta_data_CDP_FlightController,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *CDP_FlightController::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *CDP_FlightController::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CDP_FlightController.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int CDP_FlightController::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 29)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 29;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 29)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 29;
    }
#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 9;
    } else if (_c == QMetaObject::QueryPropertyDesignable) {
        _id -= 9;
    } else if (_c == QMetaObject::QueryPropertyScriptable) {
        _id -= 9;
    } else if (_c == QMetaObject::QueryPropertyStored) {
        _id -= 9;
    } else if (_c == QMetaObject::QueryPropertyEditable) {
        _id -= 9;
    } else if (_c == QMetaObject::QueryPropertyUser) {
        _id -= 9;
    }
#endif // QT_NO_PROPERTIES
    return _id;
}

// SIGNAL 0
void CDP_FlightController::flightPathChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void CDP_FlightController::completedPathChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void CDP_FlightController::remainingPathChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void CDP_FlightController::currentSegmentChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void CDP_FlightController::aircraftPositionChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void CDP_FlightController::aircraftBearingChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 5, nullptr);
}

// SIGNAL 6
void CDP_FlightController::isFlyingChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 6, nullptr);
}

// SIGNAL 7
void CDP_FlightController::progressPercentChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 7, nullptr);
}

// SIGNAL 8
void CDP_FlightController::totalDistanceChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 8, nullptr);
}

// SIGNAL 9
void CDP_FlightController::Sig_PrintLog(QString _t1, short _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 9, _a);
}

// SIGNAL 10
void CDP_FlightController::Sig_updateEmitterDetailsToTable(S_DP_ASPJ_EMIT_WITHIN_RANGE * _t1, int _t2, int _t3)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t3))) };
    QMetaObject::activate(this, &staticMetaObject, 10, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
