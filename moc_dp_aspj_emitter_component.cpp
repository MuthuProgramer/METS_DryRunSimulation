/****************************************************************************
** Meta object code from reading C++ file 'dp_aspj_emitter_component.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.13)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "dp_aspj_emitter_component.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'dp_aspj_emitter_component.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.13. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_CDP_EmitterModel_t {
    QByteArrayData data[22];
    char stringdata0[403];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_CDP_EmitterModel_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_CDP_EmitterModel_t qt_meta_stringdata_CDP_EmitterModel = {
    {
QT_MOC_LITERAL(0, 0, 16), // "CDP_EmitterModel"
QT_MOC_LITERAL(1, 17, 21), // "boundingCircleChanged"
QT_MOC_LITERAL(2, 39, 0), // ""
QT_MOC_LITERAL(3, 40, 18), // "emitterPathChanged"
QT_MOC_LITERAL(4, 59, 17), // "emitterDataLoaded"
QT_MOC_LITERAL(5, 77, 16), // "flightPathLoaded"
QT_MOC_LITERAL(6, 94, 22), // "loadEmittersLocFromCSV"
QT_MOC_LITERAL(7, 117, 13), // "in_qsFilePath"
QT_MOC_LITERAL(8, 131, 20), // "loadWayPointsFromCSV"
QT_MOC_LITERAL(9, 152, 26), // "drawSplineInterpolatedPath"
QT_MOC_LITERAL(10, 179, 26), // "drawInterpolatedFlightPath"
QT_MOC_LITERAL(11, 206, 19), // "setFlightController"
QT_MOC_LITERAL(12, 226, 21), // "CDP_FlightController*"
QT_MOC_LITERAL(13, 248, 21), // "in_pcFlightController"
QT_MOC_LITERAL(14, 270, 19), // "autoLoadInitialData"
QT_MOC_LITERAL(15, 290, 18), // "in_qsWaypointsFile"
QT_MOC_LITERAL(16, 309, 17), // "in_qsEmittersFile"
QT_MOC_LITERAL(17, 327, 14), // "boundingCenter"
QT_MOC_LITERAL(18, 342, 14), // "QGeoCoordinate"
QT_MOC_LITERAL(19, 357, 14), // "boundingRadius"
QT_MOC_LITERAL(20, 372, 11), // "emitterPath"
QT_MOC_LITERAL(21, 384, 18) // "emitterPathVisible"

    },
    "CDP_EmitterModel\0boundingCircleChanged\0"
    "\0emitterPathChanged\0emitterDataLoaded\0"
    "flightPathLoaded\0loadEmittersLocFromCSV\0"
    "in_qsFilePath\0loadWayPointsFromCSV\0"
    "drawSplineInterpolatedPath\0"
    "drawInterpolatedFlightPath\0"
    "setFlightController\0CDP_FlightController*\0"
    "in_pcFlightController\0autoLoadInitialData\0"
    "in_qsWaypointsFile\0in_qsEmittersFile\0"
    "boundingCenter\0QGeoCoordinate\0"
    "boundingRadius\0emitterPath\0"
    "emitterPathVisible"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_CDP_EmitterModel[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      10,   14, // methods
       4,   84, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       4,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   64,    2, 0x06 /* Public */,
       3,    0,   65,    2, 0x06 /* Public */,
       4,    0,   66,    2, 0x06 /* Public */,
       5,    0,   67,    2, 0x06 /* Public */,

 // methods: name, argc, parameters, tag, flags
       6,    1,   68,    2, 0x02 /* Public */,
       8,    1,   71,    2, 0x02 /* Public */,
       9,    0,   74,    2, 0x02 /* Public */,
      10,    0,   75,    2, 0x02 /* Public */,
      11,    1,   76,    2, 0x02 /* Public */,
      14,    2,   79,    2, 0x02 /* Public */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

 // methods: parameters
    QMetaType::Void, QMetaType::QString,    7,
    QMetaType::Void, QMetaType::QString,    7,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 12,   13,
    QMetaType::Void, QMetaType::QString, QMetaType::QString,   15,   16,

 // properties: name, type, flags
      17, 0x80000000 | 18, 0x00495009,
      19, QMetaType::Double, 0x00495001,
      20, QMetaType::QVariantList, 0x00495001,
      21, QMetaType::Bool, 0x00495103,

 // properties: notify_signal_id
       0,
       0,
       1,
       1,

       0        // eod
};

void CDP_EmitterModel::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<CDP_EmitterModel *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->boundingCircleChanged(); break;
        case 1: _t->emitterPathChanged(); break;
        case 2: _t->emitterDataLoaded(); break;
        case 3: _t->flightPathLoaded(); break;
        case 4: _t->loadEmittersLocFromCSV((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 5: _t->loadWayPointsFromCSV((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 6: _t->drawSplineInterpolatedPath(); break;
        case 7: _t->drawInterpolatedFlightPath(); break;
        case 8: _t->setFlightController((*reinterpret_cast< CDP_FlightController*(*)>(_a[1]))); break;
        case 9: _t->autoLoadInitialData((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< const QString(*)>(_a[2]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (CDP_EmitterModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CDP_EmitterModel::boundingCircleChanged)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (CDP_EmitterModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CDP_EmitterModel::emitterPathChanged)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (CDP_EmitterModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CDP_EmitterModel::emitterDataLoaded)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (CDP_EmitterModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CDP_EmitterModel::flightPathLoaded)) {
                *result = 3;
                return;
            }
        }
    } else if (_c == QMetaObject::RegisterPropertyMetaType) {
        switch (_id) {
        default: *reinterpret_cast<int*>(_a[0]) = -1; break;
        case 0:
            *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QGeoCoordinate >(); break;
        }
    }

#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty) {
        auto *_t = static_cast<CDP_EmitterModel *>(_o);
        (void)_t;
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< QGeoCoordinate*>(_v) = _t->boundingCenter(); break;
        case 1: *reinterpret_cast< double*>(_v) = _t->boundingRadius(); break;
        case 2: *reinterpret_cast< QVariantList*>(_v) = _t->emitterPath(); break;
        case 3: *reinterpret_cast< bool*>(_v) = _t->emitterPathVisible(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
        auto *_t = static_cast<CDP_EmitterModel *>(_o);
        (void)_t;
        void *_v = _a[0];
        switch (_id) {
        case 3: _t->setEmitterPathVisible(*reinterpret_cast< bool*>(_v)); break;
        default: break;
        }
    } else if (_c == QMetaObject::ResetProperty) {
    }
#endif // QT_NO_PROPERTIES
}

QT_INIT_METAOBJECT const QMetaObject CDP_EmitterModel::staticMetaObject = { {
    QMetaObject::SuperData::link<QAbstractListModel::staticMetaObject>(),
    qt_meta_stringdata_CDP_EmitterModel.data,
    qt_meta_data_CDP_EmitterModel,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *CDP_EmitterModel::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *CDP_EmitterModel::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CDP_EmitterModel.stringdata0))
        return static_cast<void*>(this);
    return QAbstractListModel::qt_metacast(_clname);
}

int CDP_EmitterModel::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QAbstractListModel::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 10)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 10;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 10)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 10;
    }
#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 4;
    } else if (_c == QMetaObject::QueryPropertyDesignable) {
        _id -= 4;
    } else if (_c == QMetaObject::QueryPropertyScriptable) {
        _id -= 4;
    } else if (_c == QMetaObject::QueryPropertyStored) {
        _id -= 4;
    } else if (_c == QMetaObject::QueryPropertyEditable) {
        _id -= 4;
    } else if (_c == QMetaObject::QueryPropertyUser) {
        _id -= 4;
    }
#endif // QT_NO_PROPERTIES
    return _id;
}

// SIGNAL 0
void CDP_EmitterModel::boundingCircleChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void CDP_EmitterModel::emitterPathChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void CDP_EmitterModel::emitterDataLoaded()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void CDP_EmitterModel::flightPathLoaded()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
