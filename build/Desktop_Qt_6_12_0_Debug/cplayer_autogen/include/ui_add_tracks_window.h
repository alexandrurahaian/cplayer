/********************************************************************************
** Form generated from reading UI file 'add_tracks_window.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ADD_TRACKS_WINDOW_H
#define UI_ADD_TRACKS_WINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListView>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_add_tracks_window
{
public:
    QListView *tracks_display;
    QLabel *added_tracks_display;
    QPushButton *open_file;
    QPushButton *open_directory;
    QListView *files_display;
    QLabel *files_count_display;
    QPushButton *remove_selected_files;
    QPushButton *remove_selected_tracks;
    QGroupBox *track_info_box;
    QLabel *label_3;
    QLineEdit *artist_edit;
    QLineEdit *image_edit;
    QLineEdit *title_edit;
    QLabel *label_4;
    QLabel *label_5;
    QLabel *label_6;
    QLineEdit *album_edit;
    QLabel *label_7;
    QLineEdit *file_path_edit;
    QPushButton *pushButton;
    QPushButton *add_track;
    QPushButton *save_and_exit;
    QPushButton *add_all_tracks;
    QLabel *error_display;
    QPushButton *remove_all;

    void setupUi(QWidget *add_tracks_window)
    {
        if (add_tracks_window->objectName().isEmpty())
            add_tracks_window->setObjectName("add_tracks_window");
        add_tracks_window->resize(770, 325);
        add_tracks_window->setMinimumSize(QSize(770, 325));
        add_tracks_window->setMaximumSize(QSize(770, 350));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/icons/Icons/icon.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        add_tracks_window->setWindowIcon(icon);
        tracks_display = new QListView(add_tracks_window);
        tracks_display->setObjectName("tracks_display");
        tracks_display->setGeometry(QRect(10, 170, 291, 121));
        tracks_display->setEditTriggers(QAbstractItemView::EditTrigger::NoEditTriggers);
        tracks_display->setSelectionMode(QAbstractItemView::SelectionMode::SingleSelection);
        tracks_display->setItemAlignment(Qt::AlignmentFlag::AlignHCenter);
        added_tracks_display = new QLabel(add_tracks_window);
        added_tracks_display->setObjectName("added_tracks_display");
        added_tracks_display->setGeometry(QRect(10, 150, 161, 16));
        open_file = new QPushButton(add_tracks_window);
        open_file->setObjectName("open_file");
        open_file->setGeometry(QRect(310, 30, 451, 21));
        open_directory = new QPushButton(add_tracks_window);
        open_directory->setObjectName("open_directory");
        open_directory->setGeometry(QRect(310, 50, 451, 21));
        files_display = new QListView(add_tracks_window);
        files_display->setObjectName("files_display");
        files_display->setGeometry(QRect(10, 30, 291, 111));
        files_display->setEditTriggers(QAbstractItemView::EditTrigger::NoEditTriggers);
        files_display->setItemAlignment(Qt::AlignmentFlag::AlignHCenter);
        files_count_display = new QLabel(add_tracks_window);
        files_count_display->setObjectName("files_count_display");
        files_count_display->setGeometry(QRect(10, 10, 161, 16));
        remove_selected_files = new QPushButton(add_tracks_window);
        remove_selected_files->setObjectName("remove_selected_files");
        remove_selected_files->setGeometry(QRect(180, 4, 121, 23));
        remove_selected_tracks = new QPushButton(add_tracks_window);
        remove_selected_tracks->setObjectName("remove_selected_tracks");
        remove_selected_tracks->setGeometry(QRect(170, 144, 131, 23));
        track_info_box = new QGroupBox(add_tracks_window);
        track_info_box->setObjectName("track_info_box");
        track_info_box->setGeometry(QRect(310, 70, 451, 221));
        label_3 = new QLabel(track_info_box);
        label_3->setObjectName("label_3");
        label_3->setGeometry(QRect(4, 46, 61, 16));
        artist_edit = new QLineEdit(track_info_box);
        artist_edit->setObjectName("artist_edit");
        artist_edit->setGeometry(QRect(64, 44, 381, 23));
        artist_edit->setMaxLength(40);
        image_edit = new QLineEdit(track_info_box);
        image_edit->setObjectName("image_edit");
        image_edit->setGeometry(QRect(4, 165, 441, 23));
        title_edit = new QLineEdit(track_info_box);
        title_edit->setObjectName("title_edit");
        title_edit->setGeometry(QRect(64, 20, 381, 23));
        title_edit->setMaxLength(40);
        label_4 = new QLabel(track_info_box);
        label_4->setObjectName("label_4");
        label_4->setGeometry(QRect(4, 23, 51, 16));
        label_5 = new QLabel(track_info_box);
        label_5->setObjectName("label_5");
        label_5->setGeometry(QRect(4, 145, 131, 16));
        label_6 = new QLabel(track_info_box);
        label_6->setObjectName("label_6");
        label_6->setGeometry(QRect(4, 100, 81, 16));
        album_edit = new QLineEdit(track_info_box);
        album_edit->setObjectName("album_edit");
        album_edit->setGeometry(QRect(64, 68, 381, 23));
        album_edit->setMaxLength(40);
        label_7 = new QLabel(track_info_box);
        label_7->setObjectName("label_7");
        label_7->setGeometry(QRect(4, 70, 61, 16));
        file_path_edit = new QLineEdit(track_info_box);
        file_path_edit->setObjectName("file_path_edit");
        file_path_edit->setGeometry(QRect(4, 120, 441, 23));
        file_path_edit->setReadOnly(true);
        pushButton = new QPushButton(track_info_box);
        pushButton->setObjectName("pushButton");
        pushButton->setGeometry(QRect(294, 144, 151, 20));
        add_track = new QPushButton(track_info_box);
        add_track->setObjectName("add_track");
        add_track->setGeometry(QRect(140, 190, 111, 31));
        save_and_exit = new QPushButton(track_info_box);
        save_and_exit->setObjectName("save_and_exit");
        save_and_exit->setGeometry(QRect(260, 190, 181, 31));
        add_all_tracks = new QPushButton(track_info_box);
        add_all_tracks->setObjectName("add_all_tracks");
        add_all_tracks->setGeometry(QRect(0, 190, 131, 31));
        error_display = new QLabel(add_tracks_window);
        error_display->setObjectName("error_display");
        error_display->setGeometry(QRect(11, 300, 751, 20));
        error_display->setStyleSheet(QString::fromUtf8("color: rgb(255, 120, 0)"));
        error_display->setTextFormat(Qt::TextFormat::PlainText);
        error_display->setScaledContents(false);
        error_display->setWordWrap(false);
        error_display->setIndent(0);
        remove_all = new QPushButton(add_tracks_window);
        remove_all->setObjectName("remove_all");
        remove_all->setGeometry(QRect(303, 5, 131, 23));

        retranslateUi(add_tracks_window);

        QMetaObject::connectSlotsByName(add_tracks_window);
    } // setupUi

    void retranslateUi(QWidget *add_tracks_window)
    {
        add_tracks_window->setWindowTitle(QCoreApplication::translate("add_tracks_window", "Form", nullptr));
        added_tracks_display->setText(QCoreApplication::translate("add_tracks_window", "Added tracks (0):", nullptr));
        open_file->setText(QCoreApplication::translate("add_tracks_window", "Open file (s)", nullptr));
        open_directory->setText(QCoreApplication::translate("add_tracks_window", "Open directory", nullptr));
        files_count_display->setText(QCoreApplication::translate("add_tracks_window", "Opened files (0):", nullptr));
        remove_selected_files->setText(QCoreApplication::translate("add_tracks_window", "Remove selected", nullptr));
        remove_selected_tracks->setText(QCoreApplication::translate("add_tracks_window", "Remove selected", nullptr));
        track_info_box->setTitle(QCoreApplication::translate("add_tracks_window", "Track information", nullptr));
        label_3->setText(QCoreApplication::translate("add_tracks_window", "Artist:", nullptr));
        artist_edit->setText(QString());
        title_edit->setText(QString());
        label_4->setText(QCoreApplication::translate("add_tracks_window", "Title:", nullptr));
        label_5->setText(QCoreApplication::translate("add_tracks_window", "Album art path:", nullptr));
        label_6->setText(QCoreApplication::translate("add_tracks_window", "File path:", nullptr));
        album_edit->setText(QString());
        label_7->setText(QCoreApplication::translate("add_tracks_window", "Album:", nullptr));
        pushButton->setText(QCoreApplication::translate("add_tracks_window", "Open file", nullptr));
        add_track->setText(QCoreApplication::translate("add_tracks_window", "Add track", nullptr));
        save_and_exit->setText(QCoreApplication::translate("add_tracks_window", "Save and exit", nullptr));
        add_all_tracks->setText(QCoreApplication::translate("add_tracks_window", "Add all tracks", nullptr));
        error_display->setText(QString());
        remove_all->setText(QCoreApplication::translate("add_tracks_window", "Remove all", nullptr));
    } // retranslateUi

};

namespace Ui {
    class add_tracks_window: public Ui_add_tracks_window {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ADD_TRACKS_WINDOW_H
