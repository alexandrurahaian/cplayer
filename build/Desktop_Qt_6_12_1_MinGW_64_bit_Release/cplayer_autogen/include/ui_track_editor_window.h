/********************************************************************************
** Form generated from reading UI file 'track_editor_window.ui'
**
** Created by: Qt User Interface Compiler version 6.12.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_TRACK_EDITOR_WINDOW_H
#define UI_TRACK_EDITOR_WINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListView>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_TrackEditor
{
public:
    QWidget *centralwidget;
    QListView *tracks_view;
    QPushButton *delete_selected_btn;
    QGroupBox *track_details_box;
    QLabel *label;
    QLineEdit *title_edit;
    QLabel *label_2;
    QLineEdit *artist_edit;
    QLabel *label_3;
    QLineEdit *album_edit;
    QLabel *label_4;
    QLineEdit *file_path_edit;
    QLabel *label_5;
    QLineEdit *image_edit;
    QPushButton *view_album_art;
    QPushButton *save_btn;
    QPushButton *undo_changes_btn;
    QLabel *total_tracks_display;
    QPushButton *start_edit_btn;
    QPushButton *apply_changes_btn;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *TrackEditor)
    {
        if (TrackEditor->objectName().isEmpty())
            TrackEditor->setObjectName("TrackEditor");
        TrackEditor->resize(770, 300);
        TrackEditor->setMinimumSize(QSize(770, 300));
        TrackEditor->setMaximumSize(QSize(770, 300));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/icons/Icons/icon.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        TrackEditor->setWindowIcon(icon);
        centralwidget = new QWidget(TrackEditor);
        centralwidget->setObjectName("centralwidget");
        tracks_view = new QListView(centralwidget);
        tracks_view->setObjectName("tracks_view");
        tracks_view->setGeometry(QRect(10, 30, 341, 191));
        tracks_view->setEditTriggers(QAbstractItemView::EditTrigger::NoEditTriggers);
        delete_selected_btn = new QPushButton(centralwidget);
        delete_selected_btn->setObjectName("delete_selected_btn");
        delete_selected_btn->setGeometry(QRect(10, 232, 211, 31));
        delete_selected_btn->setStyleSheet(QString::fromUtf8("background-color: rgb(204, 0, 0);"));
        track_details_box = new QGroupBox(centralwidget);
        track_details_box->setObjectName("track_details_box");
        track_details_box->setEnabled(false);
        track_details_box->setGeometry(QRect(360, 10, 401, 221));
        label = new QLabel(track_details_box);
        label->setObjectName("label");
        label->setGeometry(QRect(0, 23, 51, 16));
        title_edit = new QLineEdit(track_details_box);
        title_edit->setObjectName("title_edit");
        title_edit->setGeometry(QRect(60, 20, 331, 23));
        title_edit->setMaxLength(40);
        label_2 = new QLabel(track_details_box);
        label_2->setObjectName("label_2");
        label_2->setGeometry(QRect(0, 46, 61, 16));
        artist_edit = new QLineEdit(track_details_box);
        artist_edit->setObjectName("artist_edit");
        artist_edit->setGeometry(QRect(60, 44, 331, 23));
        artist_edit->setMaxLength(40);
        label_3 = new QLabel(track_details_box);
        label_3->setObjectName("label_3");
        label_3->setGeometry(QRect(0, 70, 61, 16));
        album_edit = new QLineEdit(track_details_box);
        album_edit->setObjectName("album_edit");
        album_edit->setGeometry(QRect(60, 68, 331, 23));
        album_edit->setMaxLength(40);
        label_4 = new QLabel(track_details_box);
        label_4->setObjectName("label_4");
        label_4->setGeometry(QRect(0, 100, 81, 16));
        file_path_edit = new QLineEdit(track_details_box);
        file_path_edit->setObjectName("file_path_edit");
        file_path_edit->setGeometry(QRect(0, 120, 391, 23));
        label_5 = new QLabel(track_details_box);
        label_5->setObjectName("label_5");
        label_5->setGeometry(QRect(0, 145, 131, 16));
        image_edit = new QLineEdit(track_details_box);
        image_edit->setObjectName("image_edit");
        image_edit->setGeometry(QRect(0, 165, 391, 23));
        view_album_art = new QPushButton(track_details_box);
        view_album_art->setObjectName("view_album_art");
        view_album_art->setEnabled(false);
        view_album_art->setGeometry(QRect(3, 190, 391, 23));
        save_btn = new QPushButton(centralwidget);
        save_btn->setObjectName("save_btn");
        save_btn->setGeometry(QRect(630, 232, 131, 31));
        save_btn->setStyleSheet(QString::fromUtf8("background-color: rgb(0, 184, 11)"));
        undo_changes_btn = new QPushButton(centralwidget);
        undo_changes_btn->setObjectName("undo_changes_btn");
        undo_changes_btn->setEnabled(false);
        undo_changes_btn->setGeometry(QRect(360, 232, 131, 31));
        undo_changes_btn->setStyleSheet(QString::fromUtf8("background-color: rgb(230, 97, 0);"));
        total_tracks_display = new QLabel(centralwidget);
        total_tracks_display->setObjectName("total_tracks_display");
        total_tracks_display->setGeometry(QRect(12, 10, 331, 16));
        start_edit_btn = new QPushButton(centralwidget);
        start_edit_btn->setObjectName("start_edit_btn");
        start_edit_btn->setEnabled(true);
        start_edit_btn->setGeometry(QRect(230, 232, 121, 31));
        start_edit_btn->setStyleSheet(QString::fromUtf8("background-color: rgb(28, 113, 216);"));
        apply_changes_btn = new QPushButton(centralwidget);
        apply_changes_btn->setObjectName("apply_changes_btn");
        apply_changes_btn->setEnabled(false);
        apply_changes_btn->setGeometry(QRect(500, 232, 121, 31));
        apply_changes_btn->setStyleSheet(QString::fromUtf8("background-color: rgb(0, 184, 11)"));
        TrackEditor->setCentralWidget(centralwidget);
        statusbar = new QStatusBar(TrackEditor);
        statusbar->setObjectName("statusbar");
        TrackEditor->setStatusBar(statusbar);

        retranslateUi(TrackEditor);

        QMetaObject::connectSlotsByName(TrackEditor);
    } // setupUi

    void retranslateUi(QMainWindow *TrackEditor)
    {
        TrackEditor->setWindowTitle(QCoreApplication::translate("TrackEditor", "MainWindow", nullptr));
        delete_selected_btn->setText(QCoreApplication::translate("TrackEditor", "Delete selected", nullptr));
        track_details_box->setTitle(QCoreApplication::translate("TrackEditor", "Track details", nullptr));
        label->setText(QCoreApplication::translate("TrackEditor", "Title:", nullptr));
        title_edit->setText(QString());
        label_2->setText(QCoreApplication::translate("TrackEditor", "Artist:", nullptr));
        artist_edit->setText(QString());
        label_3->setText(QCoreApplication::translate("TrackEditor", "Album:", nullptr));
        album_edit->setText(QString());
        label_4->setText(QCoreApplication::translate("TrackEditor", "File path:", nullptr));
        label_5->setText(QCoreApplication::translate("TrackEditor", "Album art path:", nullptr));
        view_album_art->setText(QCoreApplication::translate("TrackEditor", "View album art", nullptr));
        save_btn->setText(QCoreApplication::translate("TrackEditor", "Save", nullptr));
        undo_changes_btn->setText(QCoreApplication::translate("TrackEditor", "Undo changes", nullptr));
        total_tracks_display->setText(QCoreApplication::translate("TrackEditor", "Total tracks: 0", nullptr));
        start_edit_btn->setText(QCoreApplication::translate("TrackEditor", "Edit", nullptr));
        apply_changes_btn->setText(QCoreApplication::translate("TrackEditor", "Apply changes", nullptr));
    } // retranslateUi

};

namespace Ui {
    class TrackEditor: public Ui_TrackEditor {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_TRACK_EDITOR_WINDOW_H
