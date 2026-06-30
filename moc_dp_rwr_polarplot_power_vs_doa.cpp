/****************************************************************************
** Meta object code from reading C++ file 'dp_rwr_polarplot_power_vs_doa.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.13)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "dp_rwr_polarplot_power_vs_doa.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'dp_rwr_polarplot_power_vs_doa.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.13. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_dp_rwr_polarplot_power_vs_doa_t {
    QByteArrayData data[17];
    char stringdata0[344];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_dp_rwr_polarplot_power_vs_doa_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_dp_rwr_polarplot_power_vs_doa_t qt_meta_stringdata_dp_rwr_polarplot_power_vs_doa = {
    {
QT_MOC_LITERAL(0, 0, 29), // "dp_rwr_polarplot_power_vs_doa"
QT_MOC_LITERAL(1, 30, 8), // "PrintLog"
QT_MOC_LITERAL(2, 39, 0), // ""
QT_MOC_LITERAL(3, 40, 10), // "paintEvent"
QT_MOC_LITERAL(4, 51, 12), // "QPaintEvent*"
QT_MOC_LITERAL(5, 64, 5), // "event"
QT_MOC_LITERAL(6, 70, 47), // "DP_POLAR_PLOT_SLOT_UpdateValu..."
QT_MOC_LITERAL(7, 118, 37), // "DP_POLAR_PLOT_SLOT_CallPaintE..."
QT_MOC_LITERAL(8, 156, 33), // "DP_POLAR_PLOT_SLOT_LoadThreat..."
QT_MOC_LITERAL(9, 190, 17), // "S_RWR_THREAT_LIST"
QT_MOC_LITERAL(10, 208, 11), // "pInputParam"
QT_MOC_LITERAL(11, 220, 13), // "SetPolarRange"
QT_MOC_LITERAL(12, 234, 16), // "in_fMinFrequency"
QT_MOC_LITERAL(13, 251, 16), // "in_fMaxFrequency"
QT_MOC_LITERAL(14, 268, 33), // "on_obj_psh_btn_PlotSymbol_cli..."
QT_MOC_LITERAL(15, 302, 25), // "DP_RWR_SLOT_StartRotation"
QT_MOC_LITERAL(16, 328, 15) // "in_iTrueHeading"

    },
    "dp_rwr_polarplot_power_vs_doa\0PrintLog\0"
    "\0paintEvent\0QPaintEvent*\0event\0"
    "DP_POLAR_PLOT_SLOT_UpdateValueForCircleRotation\0"
    "DP_POLAR_PLOT_SLOT_CallPaintEventFunc\0"
    "DP_POLAR_PLOT_SLOT_LoadThreatList\0"
    "S_RWR_THREAT_LIST\0pInputParam\0"
    "SetPolarRange\0in_fMinFrequency\0"
    "in_fMaxFrequency\0on_obj_psh_btn_PlotSymbol_clicked\0"
    "DP_RWR_SLOT_StartRotation\0in_iTrueHeading"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_dp_rwr_polarplot_power_vs_doa[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       8,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       1,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    2,   54,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       3,    1,   59,    2, 0x0a /* Public */,
       6,    0,   62,    2, 0x0a /* Public */,
       7,    0,   63,    2, 0x0a /* Public */,
       8,    1,   64,    2, 0x0a /* Public */,
      11,    2,   67,    2, 0x0a /* Public */,
      14,    0,   72,    2, 0x08 /* Private */,
      15,    1,   73,    2, 0x08 /* Private */,

 // signals: parameters
    QMetaType::Void, QMetaType::QString, QMetaType::Int,    2,    2,

 // slots: parameters
    QMetaType::Void, 0x80000000 | 4,    5,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 9,   10,
    QMetaType::Void, QMetaType::Float, QMetaType::Float,   12,   13,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   16,

       0        // eod
};

void dp_rwr_polarplot_power_vs_doa::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<dp_rwr_polarplot_power_vs_doa *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->PrintLog((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2]))); break;
        case 1: _t->paintEvent((*reinterpret_cast< QPaintEvent*(*)>(_a[1]))); break;
        case 2: _t->DP_POLAR_PLOT_SLOT_UpdateValueForCircleRotation(); break;
        case 3: _t->DP_POLAR_PLOT_SLOT_CallPaintEventFunc(); break;
        case 4: _t->DP_POLAR_PLOT_SLOT_LoadThreatList((*reinterpret_cast< S_RWR_THREAT_LIST(*)>(_a[1]))); break;
        case 5: _t->SetPolarRange((*reinterpret_cast< float(*)>(_a[1])),(*reinterpret_cast< float(*)>(_a[2]))); break;
        case 6: _t->on_obj_psh_btn_PlotSymbol_clicked(); break;
        case 7: _t->DP_RWR_SLOT_StartRotation((*reinterpret_cast< int(*)>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (dp_rwr_polarplot_power_vs_doa::*)(QString , int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&dp_rwr_polarplot_power_vs_doa::PrintLog)) {
                *result = 0;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject dp_rwr_polarplot_power_vs_doa::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_dp_rwr_polarplot_power_vs_doa.data,
    qt_meta_data_dp_rwr_polarplot_power_vs_doa,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *dp_rwr_polarplot_power_vs_doa::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *dp_rwr_polarplot_power_vs_doa::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_dp_rwr_polarplot_power_vs_doa.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int dp_rwr_polarplot_power_vs_doa::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 8)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 8;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 8)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 8;
    }
    return _id;
}

// SIGNAL 0
void dp_rwr_polarplot_power_vs_doa::PrintLog(QString _t1, int _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
