/****************************************************************************
** Meta object code from reading C++ file 'dp_rwr_flight_display.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.13)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "dp_rwr_flight_display.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'dp_rwr_flight_display.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.13. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_dp_rwr_flight_display_t {
    QByteArrayData data[13];
    char stringdata0[211];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_dp_rwr_flight_display_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_dp_rwr_flight_display_t qt_meta_stringdata_dp_rwr_flight_display = {
    {
QT_MOC_LITERAL(0, 0, 21), // "dp_rwr_flight_display"
QT_MOC_LITERAL(1, 22, 8), // "PrintLog"
QT_MOC_LITERAL(2, 31, 0), // ""
QT_MOC_LITERAL(3, 32, 12), // "Sig_PrintLog"
QT_MOC_LITERAL(4, 45, 12), // "in_qsMessage"
QT_MOC_LITERAL(5, 58, 10), // "in_sStatus"
QT_MOC_LITERAL(6, 69, 10), // "paintEvent"
QT_MOC_LITERAL(7, 80, 12), // "QPaintEvent*"
QT_MOC_LITERAL(8, 93, 5), // "event"
QT_MOC_LITERAL(9, 99, 33), // "DP_POLAR_PLOT_SLOT_LoadThreat..."
QT_MOC_LITERAL(10, 133, 17), // "S_RWR_THREAT_LIST"
QT_MOC_LITERAL(11, 151, 14), // "in_SThreatList"
QT_MOC_LITERAL(12, 166, 44) // "DP_RWR_SLOT_FlightDisplay_Cal..."

    },
    "dp_rwr_flight_display\0PrintLog\0\0"
    "Sig_PrintLog\0in_qsMessage\0in_sStatus\0"
    "paintEvent\0QPaintEvent*\0event\0"
    "DP_POLAR_PLOT_SLOT_LoadThreatList\0"
    "S_RWR_THREAT_LIST\0in_SThreatList\0"
    "DP_RWR_SLOT_FlightDisplay_CallPaintEventFunc"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_dp_rwr_flight_display[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       5,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       2,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    2,   39,    2, 0x06 /* Public */,
       3,    2,   44,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       6,    1,   49,    2, 0x0a /* Public */,
       9,    1,   52,    2, 0x0a /* Public */,
      12,    0,   55,    2, 0x0a /* Public */,

 // signals: parameters
    QMetaType::Void, QMetaType::QString, QMetaType::Int,    2,    2,
    QMetaType::Void, QMetaType::QString, QMetaType::Short,    4,    5,

 // slots: parameters
    QMetaType::Void, 0x80000000 | 7,    8,
    QMetaType::Void, 0x80000000 | 10,   11,
    QMetaType::Void,

       0        // eod
};

void dp_rwr_flight_display::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<dp_rwr_flight_display *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->PrintLog((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2]))); break;
        case 1: _t->Sig_PrintLog((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< short(*)>(_a[2]))); break;
        case 2: _t->paintEvent((*reinterpret_cast< QPaintEvent*(*)>(_a[1]))); break;
        case 3: _t->DP_POLAR_PLOT_SLOT_LoadThreatList((*reinterpret_cast< S_RWR_THREAT_LIST(*)>(_a[1]))); break;
        case 4: _t->DP_RWR_SLOT_FlightDisplay_CallPaintEventFunc(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (dp_rwr_flight_display::*)(QString , int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&dp_rwr_flight_display::PrintLog)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (dp_rwr_flight_display::*)(QString , short );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&dp_rwr_flight_display::Sig_PrintLog)) {
                *result = 1;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject dp_rwr_flight_display::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_dp_rwr_flight_display.data,
    qt_meta_data_dp_rwr_flight_display,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *dp_rwr_flight_display::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *dp_rwr_flight_display::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_dp_rwr_flight_display.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int dp_rwr_flight_display::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 5)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 5;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 5)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 5;
    }
    return _id;
}

// SIGNAL 0
void dp_rwr_flight_display::PrintLog(QString _t1, int _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void dp_rwr_flight_display::Sig_PrintLog(QString _t1, short _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
