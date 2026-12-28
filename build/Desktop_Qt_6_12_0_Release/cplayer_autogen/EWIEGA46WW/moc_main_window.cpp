/****************************************************************************
** Meta object code from reading C++ file 'main_window.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.12.0)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../main_window.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'main_window.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 69
#error "This file was generated using the moc from 6.12.0. It"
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
struct qt_meta_tag_ZN10MainWindowE_t {};
} // unnamed namespace

template <> constexpr inline auto MainWindow::qt_create_metaobjectdata<qt_meta_tag_ZN10MainWindowE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "MainWindow",
        "on_playlist_display_btn_clicked",
        "",
        "checked",
        "on_volume_dial_valueChanged",
        "value",
        "on_edit_playlists_triggered",
        "on_edit_tracks_triggered",
        "on_add_tracks_triggered",
        "on_open_folder_triggered",
        "on_new_playlist_triggered",
        "on_open_files_triggered",
        "on_quit_mbtn_triggered",
        "on_clear_opened_mbtn_triggered",
        "on_playback_speed_combo_currentIndexChanged",
        "index",
        "on_pause_play_btn_clicked",
        "on_stop_btn_clicked",
        "on_prev_btn_clicked",
        "on_shuffle_btn_clicked",
        "on_repeat_btn_clicked",
        "on_skip_btn_clicked",
        "on_search_btn_clicked",
        "on_search_line_edit_returnPressed",
        "on_edit_preferences_triggered",
        "on_view_playlists_mbtn_triggered",
        "on_view_statistics_triggered",
        "on_search_line_edit_textChanged",
        "arg1",
        "on_sidebar_list_clicked",
        "QModelIndex",
        "on_help_mbtn_triggered",
        "on_track_ended",
        "on_title_box_textChanged",
        "on_import_backup_mbtn_triggered",
        "on_create_backup_mbtn_triggered",
        "on_create_track_backup_mbtn_triggered",
        "on_create_playlist_backup_mbtn_triggered",
        "on_create_statistics_backup_mbtn_triggered",
        "on_create_settings_backup_mbtn_triggered",
        "on_actionPlay_Pause_triggered",
        "on_actionStop_triggered",
        "on_actionNext_track_triggered",
        "on_actionPrevious_Track_triggered",
        "on_actionShuffle_triggered",
        "on_actionall_triggerd",
        "on_actioncurrent_triggered",
        "on_actionNone_triggered",
        "on_seek_slider_sliderPressed",
        "on_seek_slider_sliderReleased",
        "on_mute_unmute_btn_clicked",
        "on_open_bkp_folder_mbtn_triggered",
        "on_start_compact_mode_mbtn_triggered"
    };

    QtMocHelpers::UintData qt_methods {
        // Slot 'on_playlist_display_btn_clicked'
        QtMocHelpers::SlotData<void(bool)>(1, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Bool, 3 },
        }}),
        // Slot 'on_volume_dial_valueChanged'
        QtMocHelpers::SlotData<void(int)>(4, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 5 },
        }}),
        // Slot 'on_edit_playlists_triggered'
        QtMocHelpers::SlotData<void()>(6, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_edit_tracks_triggered'
        QtMocHelpers::SlotData<void()>(7, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_add_tracks_triggered'
        QtMocHelpers::SlotData<void()>(8, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_open_folder_triggered'
        QtMocHelpers::SlotData<void()>(9, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_new_playlist_triggered'
        QtMocHelpers::SlotData<void()>(10, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_open_files_triggered'
        QtMocHelpers::SlotData<void()>(11, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_quit_mbtn_triggered'
        QtMocHelpers::SlotData<void()>(12, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_clear_opened_mbtn_triggered'
        QtMocHelpers::SlotData<bool()>(13, 2, QMC::AccessPrivate, QMetaType::Bool),
        // Slot 'on_playback_speed_combo_currentIndexChanged'
        QtMocHelpers::SlotData<void(int)>(14, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 15 },
        }}),
        // Slot 'on_pause_play_btn_clicked'
        QtMocHelpers::SlotData<void()>(16, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_stop_btn_clicked'
        QtMocHelpers::SlotData<void()>(17, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_prev_btn_clicked'
        QtMocHelpers::SlotData<void()>(18, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_shuffle_btn_clicked'
        QtMocHelpers::SlotData<void()>(19, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_repeat_btn_clicked'
        QtMocHelpers::SlotData<void()>(20, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_skip_btn_clicked'
        QtMocHelpers::SlotData<void()>(21, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_search_btn_clicked'
        QtMocHelpers::SlotData<void()>(22, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_search_line_edit_returnPressed'
        QtMocHelpers::SlotData<void()>(23, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_edit_preferences_triggered'
        QtMocHelpers::SlotData<void()>(24, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_view_playlists_mbtn_triggered'
        QtMocHelpers::SlotData<void()>(25, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_view_statistics_triggered'
        QtMocHelpers::SlotData<void()>(26, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_search_line_edit_textChanged'
        QtMocHelpers::SlotData<void(const QString &)>(27, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::QString, 28 },
        }}),
        // Slot 'on_sidebar_list_clicked'
        QtMocHelpers::SlotData<void(const QModelIndex &)>(29, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 30, 15 },
        }}),
        // Slot 'on_help_mbtn_triggered'
        QtMocHelpers::SlotData<void()>(31, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_track_ended'
        QtMocHelpers::SlotData<void()>(32, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_title_box_textChanged'
        QtMocHelpers::SlotData<void(const QString &)>(33, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::QString, 28 },
        }}),
        // Slot 'on_import_backup_mbtn_triggered'
        QtMocHelpers::SlotData<void()>(34, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_create_backup_mbtn_triggered'
        QtMocHelpers::SlotData<void()>(35, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_create_track_backup_mbtn_triggered'
        QtMocHelpers::SlotData<void()>(36, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_create_playlist_backup_mbtn_triggered'
        QtMocHelpers::SlotData<void()>(37, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_create_statistics_backup_mbtn_triggered'
        QtMocHelpers::SlotData<void()>(38, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_create_settings_backup_mbtn_triggered'
        QtMocHelpers::SlotData<void()>(39, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_actionPlay_Pause_triggered'
        QtMocHelpers::SlotData<void()>(40, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_actionStop_triggered'
        QtMocHelpers::SlotData<void()>(41, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_actionNext_track_triggered'
        QtMocHelpers::SlotData<void()>(42, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_actionPrevious_Track_triggered'
        QtMocHelpers::SlotData<void()>(43, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_actionShuffle_triggered'
        QtMocHelpers::SlotData<void()>(44, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_actionall_triggerd'
        QtMocHelpers::SlotData<void()>(45, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_actioncurrent_triggered'
        QtMocHelpers::SlotData<void()>(46, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_actionNone_triggered'
        QtMocHelpers::SlotData<void()>(47, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_seek_slider_sliderPressed'
        QtMocHelpers::SlotData<void()>(48, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_seek_slider_sliderReleased'
        QtMocHelpers::SlotData<void()>(49, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_mute_unmute_btn_clicked'
        QtMocHelpers::SlotData<void()>(50, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_open_bkp_folder_mbtn_triggered'
        QtMocHelpers::SlotData<void()>(51, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_start_compact_mode_mbtn_triggered'
        QtMocHelpers::SlotData<void()>(52, 2, QMC::AccessPrivate, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<MainWindow, qt_meta_tag_ZN10MainWindowE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject MainWindow::staticMetaObject = { {
    QMetaObject::SuperData::link<QMainWindow::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN10MainWindowE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN10MainWindowE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN10MainWindowE_t>.metaTypes,
    nullptr
} };

void MainWindow::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<MainWindow *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->on_playlist_display_btn_clicked((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 1: _t->on_volume_dial_valueChanged((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 2: _t->on_edit_playlists_triggered(); break;
        case 3: _t->on_edit_tracks_triggered(); break;
        case 4: _t->on_add_tracks_triggered(); break;
        case 5: _t->on_open_folder_triggered(); break;
        case 6: _t->on_new_playlist_triggered(); break;
        case 7: _t->on_open_files_triggered(); break;
        case 8: _t->on_quit_mbtn_triggered(); break;
        case 9: { bool _r = _t->on_clear_opened_mbtn_triggered();
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 10: _t->on_playback_speed_combo_currentIndexChanged((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 11: _t->on_pause_play_btn_clicked(); break;
        case 12: _t->on_stop_btn_clicked(); break;
        case 13: _t->on_prev_btn_clicked(); break;
        case 14: _t->on_shuffle_btn_clicked(); break;
        case 15: _t->on_repeat_btn_clicked(); break;
        case 16: _t->on_skip_btn_clicked(); break;
        case 17: _t->on_search_btn_clicked(); break;
        case 18: _t->on_search_line_edit_returnPressed(); break;
        case 19: _t->on_edit_preferences_triggered(); break;
        case 20: _t->on_view_playlists_mbtn_triggered(); break;
        case 21: _t->on_view_statistics_triggered(); break;
        case 22: _t->on_search_line_edit_textChanged((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 23: _t->on_sidebar_list_clicked((*reinterpret_cast<std::add_pointer_t<QModelIndex>>(_a[1]))); break;
        case 24: _t->on_help_mbtn_triggered(); break;
        case 25: _t->on_track_ended(); break;
        case 26: _t->on_title_box_textChanged((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 27: _t->on_import_backup_mbtn_triggered(); break;
        case 28: _t->on_create_backup_mbtn_triggered(); break;
        case 29: _t->on_create_track_backup_mbtn_triggered(); break;
        case 30: _t->on_create_playlist_backup_mbtn_triggered(); break;
        case 31: _t->on_create_statistics_backup_mbtn_triggered(); break;
        case 32: _t->on_create_settings_backup_mbtn_triggered(); break;
        case 33: _t->on_actionPlay_Pause_triggered(); break;
        case 34: _t->on_actionStop_triggered(); break;
        case 35: _t->on_actionNext_track_triggered(); break;
        case 36: _t->on_actionPrevious_Track_triggered(); break;
        case 37: _t->on_actionShuffle_triggered(); break;
        case 38: _t->on_actionall_triggerd(); break;
        case 39: _t->on_actioncurrent_triggered(); break;
        case 40: _t->on_actionNone_triggered(); break;
        case 41: _t->on_seek_slider_sliderPressed(); break;
        case 42: _t->on_seek_slider_sliderReleased(); break;
        case 43: _t->on_mute_unmute_btn_clicked(); break;
        case 44: _t->on_open_bkp_folder_mbtn_triggered(); break;
        case 45: _t->on_start_compact_mode_mbtn_triggered(); break;
        default: ;
        }
    }
}

const QMetaObject *MainWindow::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *MainWindow::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN10MainWindowE_t>.strings))
        return static_cast<void*>(this);
    return QMainWindow::qt_metacast(_clname);
}

int MainWindow::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QMainWindow::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 46)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 46;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 46)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 46;
    }
    return _id;
}
QT_WARNING_POP
