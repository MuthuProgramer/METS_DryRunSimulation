/****************************************************************************
** Meta object code from reading C++ file 'dp_aspj_loadsettings.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.13)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "dp_aspj_loadsettings.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'dp_aspj_loadsettings.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.13. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_CLoadSettings_t {
    QByteArrayData data[12];
    char stringdata0[220];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_CLoadSettings_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_CLoadSettings_t qt_meta_stringdata_CLoadSettings = {
    {
QT_MOC_LITERAL(0, 0, 13), // "CLoadSettings"
QT_MOC_LITERAL(1, 14, 19), // "waypointsFileLoaded"
QT_MOC_LITERAL(2, 34, 0), // ""
QT_MOC_LITERAL(3, 35, 8), // "filePath"
QT_MOC_LITERAL(4, 44, 18), // "emittersFileLoaded"
QT_MOC_LITERAL(5, 63, 17), // "speedValueChanged"
QT_MOC_LITERAL(6, 81, 5), // "speed"
QT_MOC_LITERAL(7, 87, 26), // "drawSplineInterpolatedPath"
QT_MOC_LITERAL(8, 114, 29), // "on_pbBrowse_waypoints_clicked"
QT_MOC_LITERAL(9, 144, 28), // "on_pbBrowse_emitters_clicked"
QT_MOC_LITERAL(10, 173, 26), // "on_pb_loadSettings_clicked"
QT_MOC_LITERAL(11, 200, 19) // "on_pb_close_clicked"

    },
    "CLoadSettings\0waypointsFileLoaded\0\0"
    "filePath\0emittersFileLoaded\0"
    "speedValueChanged\0speed\0"
    "drawSplineInterpolatedPath\0"
    "on_pbBrowse_waypoints_clicked\0"
    "on_pbBrowse_emitters_clicked\0"
    "on_pb_loadSettings_clicked\0"
    "on_pb_close_clicked"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_CLoadSettings[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       8,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       4,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    1,   54,    2, 0x06 /* Public */,
       4,    1,   57,    2, 0x06 /* Public */,
       5,    1,   60,    2, 0x06 /* Public */,
       7,    0,   63,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       8,    0,   64,    2, 0x08 /* Private */,
       9,    0,   65,    2, 0x08 /* Private */,
      10,    0,   66,    2, 0x08 /* Private */,
      11,    0,   67,    2, 0x08 /* Private */,

 // signals: parameters
    QMetaType::Void, QMetaType::QString,    3,
    QMetaType::Void, QMetaType::QString,    3,
    QMetaType::Void, QMetaType::Int,    6,
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void CLoadSettings::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<CLoadSettings *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->waypointsFileLoaded((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 1: _t->emittersFileLoaded((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 2: _t->speedValueChanged((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 3: _t->drawSplineInterpolatedPath(); break;
        case 4: _t->on_pbBrowse_waypoints_clicked(); break;
        case 5: _t->on_pbBrowse_emitters_clicked(); break;
        case 6: _t->on_pb_loadSettings_clicked(); break;
        case 7: _t->on_pb_close_clicked(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (CLoadSettings::*)(const QString & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CLoadSettings::waypointsFileLoaded)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (CLoadSettings::*)(const QString & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CLoadSettings::emittersFileLoaded)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (CLoadSettings::*)(int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CLoadSettings::speedValueChanged)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (CLoadSettings::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CLoadSettings::drawSplineInterpolatedPath)) {
                *result = 3;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject CLoadSettings::staticMetaObject = { {
    QMetaObject::SuperData::link<QDialog::staticMetaObject>(),
    qt_meta_stringdata_CLoadSettings.data,
    qt_meta_data_CLoadSettings,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *CLoadSettings::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *CLoadSettings::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLoadSettings.stringdata0))
        return static_cast<void*>(this);
    return QDialog::qt_metacast(_clname);
}

int CLoadSettings::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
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
void CLoadSettings::waypointsFileLoaded(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void CLoadSettings::emittersFileLoaded(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void CLoadSettings::speedValueChanged(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void CLoadSettings::drawSplineInterpolatedPath()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
