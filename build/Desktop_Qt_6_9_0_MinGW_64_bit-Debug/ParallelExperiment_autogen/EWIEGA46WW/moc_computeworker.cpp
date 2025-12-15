/****************************************************************************
** Meta object code from reading C++ file 'computeworker.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.9.0)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../computeworker.h"
#include <QtCore/qmetatype.h>
#include <QtCore/QList>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'computeworker.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 69
#error "This file was generated using the moc from 6.9.0. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {
struct qt_meta_tag_ZN13ComputeWorkerE_t {};
} // unnamed namespace

template <> constexpr inline auto ComputeWorker::qt_create_metaobjectdata<qt_meta_tag_ZN13ComputeWorkerE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "ComputeWorker",
        "renderTileStarted",
        "",
        "rect",
        "renderTileFinished",
        "renderTileImageReady",
        "tile",
        "renderFinished",
        "image",
        "RenderStats",
        "stats",
        "renderCanceled",
        "benchmarkProgress",
        "label",
        "current",
        "total",
        "benchmarkFinished",
        "QList<BenchmarkPoint>",
        "points",
        "baselineMs",
        "benchmarkCanceled",
        "statusMessage",
        "message",
        "render",
        "RenderRequest",
        "request",
        "benchmark",
        "BenchmarkRequest",
        "cancel"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'renderTileStarted'
        QtMocHelpers::SignalData<void(const QRect &)>(1, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QRect, 3 },
        }}),
        // Signal 'renderTileFinished'
        QtMocHelpers::SignalData<void(const QRect &)>(4, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QRect, 3 },
        }}),
        // Signal 'renderTileImageReady'
        QtMocHelpers::SignalData<void(const QRect &, const QImage &)>(5, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QRect, 3 }, { QMetaType::QImage, 6 },
        }}),
        // Signal 'renderFinished'
        QtMocHelpers::SignalData<void(const QImage &, const RenderStats &)>(7, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QImage, 8 }, { 0x80000000 | 9, 10 },
        }}),
        // Signal 'renderCanceled'
        QtMocHelpers::SignalData<void()>(11, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'benchmarkProgress'
        QtMocHelpers::SignalData<void(const QString &, int, int)>(12, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 13 }, { QMetaType::Int, 14 }, { QMetaType::Int, 15 },
        }}),
        // Signal 'benchmarkFinished'
        QtMocHelpers::SignalData<void(const QVector<BenchmarkPoint> &, qint64)>(16, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 17, 18 }, { QMetaType::LongLong, 19 },
        }}),
        // Signal 'benchmarkCanceled'
        QtMocHelpers::SignalData<void()>(20, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'statusMessage'
        QtMocHelpers::SignalData<void(const QString &)>(21, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 22 },
        }}),
        // Slot 'render'
        QtMocHelpers::SlotData<void(RenderRequest)>(23, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 24, 25 },
        }}),
        // Slot 'benchmark'
        QtMocHelpers::SlotData<void(BenchmarkRequest)>(26, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 27, 25 },
        }}),
        // Slot 'cancel'
        QtMocHelpers::SlotData<void()>(28, 2, QMC::AccessPublic, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<ComputeWorker, qt_meta_tag_ZN13ComputeWorkerE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject ComputeWorker::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN13ComputeWorkerE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN13ComputeWorkerE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN13ComputeWorkerE_t>.metaTypes,
    nullptr
} };

void ComputeWorker::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<ComputeWorker *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->renderTileStarted((*reinterpret_cast< std::add_pointer_t<QRect>>(_a[1]))); break;
        case 1: _t->renderTileFinished((*reinterpret_cast< std::add_pointer_t<QRect>>(_a[1]))); break;
        case 2: _t->renderTileImageReady((*reinterpret_cast< std::add_pointer_t<QRect>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QImage>>(_a[2]))); break;
        case 3: _t->renderFinished((*reinterpret_cast< std::add_pointer_t<QImage>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<RenderStats>>(_a[2]))); break;
        case 4: _t->renderCanceled(); break;
        case 5: _t->benchmarkProgress((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[3]))); break;
        case 6: _t->benchmarkFinished((*reinterpret_cast< std::add_pointer_t<QList<BenchmarkPoint>>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<qint64>>(_a[2]))); break;
        case 7: _t->benchmarkCanceled(); break;
        case 8: _t->statusMessage((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 9: _t->render((*reinterpret_cast< std::add_pointer_t<RenderRequest>>(_a[1]))); break;
        case 10: _t->benchmark((*reinterpret_cast< std::add_pointer_t<BenchmarkRequest>>(_a[1]))); break;
        case 11: _t->cancel(); break;
        default: ;
        }
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
        case 3:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 1:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< RenderStats >(); break;
            }
            break;
        case 6:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< QList<BenchmarkPoint> >(); break;
            }
            break;
        case 9:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< RenderRequest >(); break;
            }
            break;
        case 10:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< BenchmarkRequest >(); break;
            }
            break;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (ComputeWorker::*)(const QRect & )>(_a, &ComputeWorker::renderTileStarted, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (ComputeWorker::*)(const QRect & )>(_a, &ComputeWorker::renderTileFinished, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (ComputeWorker::*)(const QRect & , const QImage & )>(_a, &ComputeWorker::renderTileImageReady, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (ComputeWorker::*)(const QImage & , const RenderStats & )>(_a, &ComputeWorker::renderFinished, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (ComputeWorker::*)()>(_a, &ComputeWorker::renderCanceled, 4))
            return;
        if (QtMocHelpers::indexOfMethod<void (ComputeWorker::*)(const QString & , int , int )>(_a, &ComputeWorker::benchmarkProgress, 5))
            return;
        if (QtMocHelpers::indexOfMethod<void (ComputeWorker::*)(const QVector<BenchmarkPoint> & , qint64 )>(_a, &ComputeWorker::benchmarkFinished, 6))
            return;
        if (QtMocHelpers::indexOfMethod<void (ComputeWorker::*)()>(_a, &ComputeWorker::benchmarkCanceled, 7))
            return;
        if (QtMocHelpers::indexOfMethod<void (ComputeWorker::*)(const QString & )>(_a, &ComputeWorker::statusMessage, 8))
            return;
    }
}

const QMetaObject *ComputeWorker::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *ComputeWorker::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN13ComputeWorkerE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int ComputeWorker::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 12)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 12;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 12)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 12;
    }
    return _id;
}

// SIGNAL 0
void ComputeWorker::renderTileStarted(const QRect & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 0, nullptr, _t1);
}

// SIGNAL 1
void ComputeWorker::renderTileFinished(const QRect & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 1, nullptr, _t1);
}

// SIGNAL 2
void ComputeWorker::renderTileImageReady(const QRect & _t1, const QImage & _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 2, nullptr, _t1, _t2);
}

// SIGNAL 3
void ComputeWorker::renderFinished(const QImage & _t1, const RenderStats & _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 3, nullptr, _t1, _t2);
}

// SIGNAL 4
void ComputeWorker::renderCanceled()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void ComputeWorker::benchmarkProgress(const QString & _t1, int _t2, int _t3)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 5, nullptr, _t1, _t2, _t3);
}

// SIGNAL 6
void ComputeWorker::benchmarkFinished(const QVector<BenchmarkPoint> & _t1, qint64 _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 6, nullptr, _t1, _t2);
}

// SIGNAL 7
void ComputeWorker::benchmarkCanceled()
{
    QMetaObject::activate(this, &staticMetaObject, 7, nullptr);
}

// SIGNAL 8
void ComputeWorker::statusMessage(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 8, nullptr, _t1);
}
QT_WARNING_POP
