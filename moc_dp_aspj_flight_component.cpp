/****************************************************************************
** Meta object code from reading C++ file 'dp_aspj_flight_component.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.13)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "dp_aspj_flight_component.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#include <QtCore/QList>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'dp_aspj_flight_component.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.13. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_CDP_FlightController_t {
    QByteArrayData data[63];
    char stringdata0[961];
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
QT_MOC_LITERAL(11, 211, 12), // "speedChanged"
QT_MOC_LITERAL(12, 224, 12), // "Sig_PrintLog"
QT_MOC_LITERAL(13, 237, 12), // "in_qsMessage"
QT_MOC_LITERAL(14, 250, 10), // "in_sStatus"
QT_MOC_LITERAL(15, 261, 31), // "Sig_updateEmitterDetailsToTable"
QT_MOC_LITERAL(16, 293, 28), // "S_DP_ASPJ_EMIT_WITHIN_RANGE*"
QT_MOC_LITERAL(17, 322, 21), // "in_sEmiDetWithinRange"
QT_MOC_LITERAL(18, 344, 18), // "in_iCurrentSegment"
QT_MOC_LITERAL(19, 363, 18), // "in_iCurrEmitterCnt"
QT_MOC_LITERAL(20, 382, 14), // "updatePosition"
QT_MOC_LITERAL(21, 397, 20), // "initAircraftPosition"
QT_MOC_LITERAL(22, 418, 7), // "in_dLat"
QT_MOC_LITERAL(23, 426, 7), // "in_dLng"
QT_MOC_LITERAL(24, 434, 11), // "startFlight"
QT_MOC_LITERAL(25, 446, 10), // "stopFlight"
QT_MOC_LITERAL(26, 457, 11), // "resetFlight"
QT_MOC_LITERAL(27, 469, 11), // "addWaypoint"
QT_MOC_LITERAL(28, 481, 12), // "addWaypoints"
QT_MOC_LITERAL(29, 494, 21), // "QList<QGeoCoordinate>"
QT_MOC_LITERAL(30, 516, 15), // "in_lstWaypoints"
QT_MOC_LITERAL(31, 532, 14), // "flushWaypoints"
QT_MOC_LITERAL(32, 547, 14), // "clearWaypoints"
QT_MOC_LITERAL(33, 562, 8), // "setSpeed"
QT_MOC_LITERAL(34, 571, 9), // "in_dSpeed"
QT_MOC_LITERAL(35, 581, 7), // "setLoop"
QT_MOC_LITERAL(36, 589, 8), // "in_bLoop"
QT_MOC_LITERAL(37, 598, 16), // "autoFitMapToPath"
QT_MOC_LITERAL(38, 615, 15), // "QGeoCoordinate&"
QT_MOC_LITERAL(39, 631, 13), // "out_qgcCenter"
QT_MOC_LITERAL(40, 645, 7), // "double&"
QT_MOC_LITERAL(41, 653, 9), // "out_dZoom"
QT_MOC_LITERAL(42, 663, 19), // "autoFitMapToPathQml"
QT_MOC_LITERAL(43, 683, 17), // "isEmitterDetected"
QT_MOC_LITERAL(44, 701, 14), // "in_dEmitterLat"
QT_MOC_LITERAL(45, 716, 14), // "in_dEmitterLng"
QT_MOC_LITERAL(46, 731, 15), // "emitterDistance"
QT_MOC_LITERAL(47, 747, 14), // "emitterBearing"
QT_MOC_LITERAL(48, 762, 12), // "nextWaypoint"
QT_MOC_LITERAL(49, 775, 12), // "prevWaypoint"
QT_MOC_LITERAL(50, 788, 13), // "seekToPercent"
QT_MOC_LITERAL(51, 802, 11), // "in_dPercent"
QT_MOC_LITERAL(52, 814, 10), // "flightPath"
QT_MOC_LITERAL(53, 825, 13), // "completedPath"
QT_MOC_LITERAL(54, 839, 13), // "remainingPath"
QT_MOC_LITERAL(55, 853, 16), // "aircraftPosition"
QT_MOC_LITERAL(56, 870, 14), // "QGeoCoordinate"
QT_MOC_LITERAL(57, 885, 15), // "aircraftBearing"
QT_MOC_LITERAL(58, 901, 8), // "isFlying"
QT_MOC_LITERAL(59, 910, 15), // "progressPercent"
QT_MOC_LITERAL(60, 926, 13), // "totalDistance"
QT_MOC_LITERAL(61, 940, 14), // "currentSegment"
QT_MOC_LITERAL(62, 955, 5) // "speed"

    },
    "CDP_FlightController\0flightPathChanged\0"
    "\0completedPathChanged\0remainingPathChanged\0"
    "currentSegmentChanged\0aircraftPositionChanged\0"
    "aircraftBearingChanged\0isFlyingChanged\0"
    "progressPercentChanged\0totalDistanceChanged\0"
    "speedChanged\0Sig_PrintLog\0in_qsMessage\0"
    "in_sStatus\0Sig_updateEmitterDetailsToTable\0"
    "S_DP_ASPJ_EMIT_WITHIN_RANGE*\0"
    "in_sEmiDetWithinRange\0in_iCurrentSegment\0"
    "in_iCurrEmitterCnt\0updatePosition\0"
    "initAircraftPosition\0in_dLat\0in_dLng\0"
    "startFlight\0stopFlight\0resetFlight\0"
    "addWaypoint\0addWaypoints\0QList<QGeoCoordinate>\0"
    "in_lstWaypoints\0flushWaypoints\0"
    "clearWaypoints\0setSpeed\0in_dSpeed\0"
    "setLoop\0in_bLoop\0autoFitMapToPath\0"
    "QGeoCoordinate&\0out_qgcCenter\0double&\0"
    "out_dZoom\0autoFitMapToPathQml\0"
    "isEmitterDetected\0in_dEmitterLat\0"
    "in_dEmitterLng\0emitterDistance\0"
    "emitterBearing\0nextWaypoint\0prevWaypoint\0"
    "seekToPercent\0in_dPercent\0flightPath\0"
    "completedPath\0remainingPath\0"
    "aircraftPosition\0QGeoCoordinate\0"
    "aircraftBearing\0isFlying\0progressPercent\0"
    "totalDistance\0currentSegment\0speed"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_CDP_FlightController[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      31,   14, // methods
      10,  242, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
      12,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,  169,    2, 0x06 /* Public */,
       3,    0,  170,    2, 0x06 /* Public */,
       4,    0,  171,    2, 0x06 /* Public */,
       5,    0,  172,    2, 0x06 /* Public */,
       6,    0,  173,    2, 0x06 /* Public */,
       7,    0,  174,    2, 0x06 /* Public */,
       8,    0,  175,    2, 0x06 /* Public */,
       9,    0,  176,    2, 0x06 /* Public */,
      10,    0,  177,    2, 0x06 /* Public */,
      11,    0,  178,    2, 0x06 /* Public */,
      12,    2,  179,    2, 0x06 /* Public */,
      15,    3,  184,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
      20,    0,  191,    2, 0x08 /* Private */,

 // methods: name, argc, parameters, tag, flags
      21,    2,  192,    2, 0x02 /* Public */,
      24,    0,  197,    2, 0x02 /* Public */,
      25,    0,  198,    2, 0x02 /* Public */,
      26,    0,  199,    2, 0x02 /* Public */,
      27,    2,  200,    2, 0x02 /* Public */,
      28,    1,  205,    2, 0x02 /* Public */,
      31,    0,  208,    2, 0x02 /* Public */,
      32,    0,  209,    2, 0x02 /* Public */,
      33,    1,  210,    2, 0x02 /* Public */,
      35,    1,  213,    2, 0x02 /* Public */,
      37,    2,  216,    2, 0x02 /* Public */,
      42,    0,  221,    2, 0x02 /* Public */,
      43,    2,  222,    2, 0x02 /* Public */,
      46,    2,  227,    2, 0x02 /* Public */,
      47,    2,  232,    2, 0x02 /* Public */,
      48,    0,  237,    2, 0x02 /* Public */,
      49,    0,  238,    2, 0x02 /* Public */,
      50,    1,  239,    2, 0x02 /* Public */,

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
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString, QMetaType::Short,   13,   14,
    QMetaType::Void, 0x80000000 | 16, QMetaType::Int, QMetaType::Int,   17,   18,   19,

 // slots: parameters
    QMetaType::Void,

 // methods: parameters
    QMetaType::Void, QMetaType::Double, QMetaType::Double,   22,   23,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Double, QMetaType::Double,   22,   23,
    QMetaType::Void, 0x80000000 | 29,   30,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Double,   34,
    QMetaType::Void, QMetaType::Bool,   36,
    QMetaType::Void, 0x80000000 | 38, 0x80000000 | 40,   39,   41,
    QMetaType::QVariant,
    QMetaType::Bool, QMetaType::Double, QMetaType::Double,   44,   45,
    QMetaType::Double, QMetaType::Double, QMetaType::Double,   44,   45,
    QMetaType::Double, QMetaType::Double, QMetaType::Double,   44,   45,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Double,   51,

 // properties: name, type, flags
      52, QMetaType::QVariantList, 0x00495001,
      53, QMetaType::QVariantList, 0x00495001,
      54, QMetaType::QVariantList, 0x00495001,
      55, 0x80000000 | 56, 0x00495009,
      57, QMetaType::Double, 0x00495001,
      58, QMetaType::Bool, 0x00495001,
      59, QMetaType::Double, 0x00495001,
      60, QMetaType::Double, 0x00495001,
      61, QMetaType::Int, 0x00495001,
      62, QMetaType::Double, 0x00495001,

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
       9,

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
        case 9: _t->speedChanged(); break;
        case 10: _t->Sig_PrintLog((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< short(*)>(_a[2]))); break;
        case 11: _t->Sig_updateEmitterDetailsToTable((*reinterpret_cast< S_DP_ASPJ_EMIT_WITHIN_RANGE*(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2])),(*reinterpret_cast< int(*)>(_a[3]))); break;
        case 12: _t->updatePosition(); break;
        case 13: _t->initAircraftPosition((*reinterpret_cast< double(*)>(_a[1])),(*reinterpret_cast< double(*)>(_a[2]))); break;
        case 14: _t->startFlight(); break;
        case 15: _t->stopFlight(); break;
        case 16: _t->resetFlight(); break;
        case 17: _t->addWaypoint((*reinterpret_cast< double(*)>(_a[1])),(*reinterpret_cast< double(*)>(_a[2]))); break;
        case 18: _t->addWaypoints((*reinterpret_cast< const QList<QGeoCoordinate>(*)>(_a[1]))); break;
        case 19: _t->flushWaypoints(); break;
        case 20: _t->clearWaypoints(); break;
        case 21: _t->setSpeed((*reinterpret_cast< double(*)>(_a[1]))); break;
        case 22: _t->setLoop((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 23: _t->autoFitMapToPath((*reinterpret_cast< QGeoCoordinate(*)>(_a[1])),(*reinterpret_cast< double(*)>(_a[2]))); break;
        case 24: { QVariant _r = _t->autoFitMapToPathQml();
            if (_a[0]) *reinterpret_cast< QVariant*>(_a[0]) = std::move(_r); }  break;
        case 25: { bool _r = _t->isEmitterDetected((*reinterpret_cast< double(*)>(_a[1])),(*reinterpret_cast< double(*)>(_a[2])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        case 26: { double _r = _t->emitterDistance((*reinterpret_cast< double(*)>(_a[1])),(*reinterpret_cast< double(*)>(_a[2])));
            if (_a[0]) *reinterpret_cast< double*>(_a[0]) = std::move(_r); }  break;
        case 27: { double _r = _t->emitterBearing((*reinterpret_cast< double(*)>(_a[1])),(*reinterpret_cast< double(*)>(_a[2])));
            if (_a[0]) *reinterpret_cast< double*>(_a[0]) = std::move(_r); }  break;
        case 28: _t->nextWaypoint(); break;
        case 29: _t->prevWaypoint(); break;
        case 30: _t->seekToPercent((*reinterpret_cast< double(*)>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<int*>(_a[0]) = -1; break;
        case 18:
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
            using _t = void (CDP_FlightController::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CDP_FlightController::speedChanged)) {
                *result = 9;
                return;
            }
        }
        {
            using _t = void (CDP_FlightController::*)(QString , short );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CDP_FlightController::Sig_PrintLog)) {
                *result = 10;
                return;
            }
        }
        {
            using _t = void (CDP_FlightController::*)(S_DP_ASPJ_EMIT_WITHIN_RANGE * , int , int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CDP_FlightController::Sig_updateEmitterDetailsToTable)) {
                *result = 11;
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
        case 9: *reinterpret_cast< double*>(_v) = _t->speed(); break;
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
        if (_id < 31)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 31;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 31)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 31;
    }
#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 10;
    } else if (_c == QMetaObject::QueryPropertyDesignable) {
        _id -= 10;
    } else if (_c == QMetaObject::QueryPropertyScriptable) {
        _id -= 10;
    } else if (_c == QMetaObject::QueryPropertyStored) {
        _id -= 10;
    } else if (_c == QMetaObject::QueryPropertyEditable) {
        _id -= 10;
    } else if (_c == QMetaObject::QueryPropertyUser) {
        _id -= 10;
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
void CDP_FlightController::speedChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 9, nullptr);
}

// SIGNAL 10
void CDP_FlightController::Sig_PrintLog(QString _t1, short _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 10, _a);
}

// SIGNAL 11
void CDP_FlightController::Sig_updateEmitterDetailsToTable(S_DP_ASPJ_EMIT_WITHIN_RANGE * _t1, int _t2, int _t3)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t3))) };
    QMetaObject::activate(this, &staticMetaObject, 11, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
