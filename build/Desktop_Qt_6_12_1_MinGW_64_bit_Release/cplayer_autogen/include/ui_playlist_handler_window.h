/********************************************************************************
** Form generated from reading UI file 'playlist_handler_window.ui'
**
** Created by: Qt User Interface Compiler version 6.12.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_PLAYLIST_HANDLER_WINDOW_H
#define UI_PLAYLIST_HANDLER_WINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListView>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_PlaylistHandlerWindow
{
public:
    QAction *actionOpen_file_s;
    QAction *actionOpen_folder;
    QAction *actionClear_opened;
    QWidget *centralwidget;
    QListView *playlist_list;
    QLabel *label;
    QLineEdit *playlist_search_box;
    QPushButton *search_btn;
    QPushButton *load_playlist_btn;
    QPushButton *pushButton_2;
    QListView *playlist_tracks_list;
    QWidget *horizontalLayoutWidget;
    QHBoxLayout *horizontalLayout;
    QPushButton *add_selected_btn;
    QPushButton *delete_selected_btn;
    QLabel *playlists_count_display;
    QLabel *label_3;
    QListView *tracks_list;
    QLabel *label_4;
    QWidget *verticalLayoutWidget;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label_2;
    QLineEdit *playlist_name_box;
    QHBoxLayout *horizontalLayout_3;
    QCheckBox *add_playlist_cover_check;
    QWidget *playlist_image_cover_widget;
    QWidget *horizontalLayoutWidget_4;
    QHBoxLayout *hor;
    QLabel *label_5;
    QLineEdit *cover_image_path;
    QPushButton *cover_image_file_btn;
    QLineEdit *tracks_search_box;
    QLineEdit *playlist_items_search_box;
    QPushButton *unload_playlist_btn;
    QPushButton *delete_playlist_btn;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *PlaylistHandlerWindow)
    {
        if (PlaylistHandlerWindow->objectName().isEmpty())
            PlaylistHandlerWindow->setObjectName("PlaylistHandlerWindow");
        PlaylistHandlerWindow->resize(1090, 485);
        PlaylistHandlerWindow->setMinimumSize(QSize(1090, 485));
        PlaylistHandlerWindow->setMaximumSize(QSize(1090, 485));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/icons/Icons/icon.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        PlaylistHandlerWindow->setWindowIcon(icon);
        actionOpen_file_s = new QAction(PlaylistHandlerWindow);
        actionOpen_file_s->setObjectName("actionOpen_file_s");
        actionOpen_folder = new QAction(PlaylistHandlerWindow);
        actionOpen_folder->setObjectName("actionOpen_folder");
        actionClear_opened = new QAction(PlaylistHandlerWindow);
        actionClear_opened->setObjectName("actionClear_opened");
        centralwidget = new QWidget(PlaylistHandlerWindow);
        centralwidget->setObjectName("centralwidget");
        playlist_list = new QListView(centralwidget);
        playlist_list->setObjectName("playlist_list");
        playlist_list->setGeometry(QRect(813, 30, 261, 351));
        label = new QLabel(centralwidget);
        label->setObjectName("label");
        label->setGeometry(QRect(819, 8, 251, 20));
        QFont font;
        font.setPointSize(14);
        label->setFont(font);
        label->setAlignment(Qt::AlignmentFlag::AlignCenter);
        playlist_search_box = new QLineEdit(centralwidget);
        playlist_search_box->setObjectName("playlist_search_box");
        playlist_search_box->setGeometry(QRect(840, 383, 231, 23));
        search_btn = new QPushButton(centralwidget);
        search_btn->setObjectName("search_btn");
        search_btn->setGeometry(QRect(814, 383, 20, 20));
        QFont font1;
        font1.setPointSize(9);
        search_btn->setFont(font1);
        load_playlist_btn = new QPushButton(centralwidget);
        load_playlist_btn->setObjectName("load_playlist_btn");
        load_playlist_btn->setEnabled(true);
        load_playlist_btn->setGeometry(QRect(656, 172, 141, 41));
        pushButton_2 = new QPushButton(centralwidget);
        pushButton_2->setObjectName("pushButton_2");
        pushButton_2->setEnabled(false);
        pushButton_2->setGeometry(QRect(656, 339, 141, 41));
        playlist_tracks_list = new QListView(centralwidget);
        playlist_tracks_list->setObjectName("playlist_tracks_list");
        playlist_tracks_list->setGeometry(QRect(340, 60, 301, 231));
        playlist_tracks_list->setSelectionMode(QAbstractItemView::SelectionMode::MultiSelection);
        playlist_tracks_list->setWordWrap(true);
        playlist_tracks_list->setItemAlignment(Qt::AlignmentFlag::AlignHCenter);
        horizontalLayoutWidget = new QWidget(centralwidget);
        horizontalLayoutWidget->setObjectName("horizontalLayoutWidget");
        horizontalLayoutWidget->setGeometry(QRect(20, 300, 621, 31));
        horizontalLayout = new QHBoxLayout(horizontalLayoutWidget);
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        add_selected_btn = new QPushButton(horizontalLayoutWidget);
        add_selected_btn->setObjectName("add_selected_btn");

        horizontalLayout->addWidget(add_selected_btn);

        delete_selected_btn = new QPushButton(horizontalLayoutWidget);
        delete_selected_btn->setObjectName("delete_selected_btn");

        horizontalLayout->addWidget(delete_selected_btn);

        playlists_count_display = new QLabel(centralwidget);
        playlists_count_display->setObjectName("playlists_count_display");
        playlists_count_display->setGeometry(QRect(810, 413, 271, 16));
        playlists_count_display->setAlignment(Qt::AlignmentFlag::AlignCenter);
        label_3 = new QLabel(centralwidget);
        label_3->setObjectName("label_3");
        label_3->setGeometry(QRect(366, 10, 251, 20));
        label_3->setFont(font);
        label_3->setAlignment(Qt::AlignmentFlag::AlignCenter);
        tracks_list = new QListView(centralwidget);
        tracks_list->setObjectName("tracks_list");
        tracks_list->setGeometry(QRect(21, 60, 301, 231));
        tracks_list->setSelectionMode(QAbstractItemView::SelectionMode::MultiSelection);
        tracks_list->setWordWrap(true);
        tracks_list->setItemAlignment(Qt::AlignmentFlag::AlignHCenter);
        label_4 = new QLabel(centralwidget);
        label_4->setObjectName("label_4");
        label_4->setGeometry(QRect(47, 10, 251, 20));
        label_4->setFont(font);
        label_4->setAlignment(Qt::AlignmentFlag::AlignCenter);
        verticalLayoutWidget = new QWidget(centralwidget);
        verticalLayoutWidget->setObjectName("verticalLayoutWidget");
        verticalLayoutWidget->setGeometry(QRect(20, 330, 621, 101));
        verticalLayout = new QVBoxLayout(verticalLayoutWidget);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        label_2 = new QLabel(verticalLayoutWidget);
        label_2->setObjectName("label_2");

        horizontalLayout_2->addWidget(label_2);

        playlist_name_box = new QLineEdit(verticalLayoutWidget);
        playlist_name_box->setObjectName("playlist_name_box");

        horizontalLayout_2->addWidget(playlist_name_box);


        verticalLayout->addLayout(horizontalLayout_2);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        add_playlist_cover_check = new QCheckBox(verticalLayoutWidget);
        add_playlist_cover_check->setObjectName("add_playlist_cover_check");

        horizontalLayout_3->addWidget(add_playlist_cover_check);


        verticalLayout->addLayout(horizontalLayout_3);

        playlist_image_cover_widget = new QWidget(verticalLayoutWidget);
        playlist_image_cover_widget->setObjectName("playlist_image_cover_widget");
        horizontalLayoutWidget_4 = new QWidget(playlist_image_cover_widget);
        horizontalLayoutWidget_4->setObjectName("horizontalLayoutWidget_4");
        horizontalLayoutWidget_4->setGeometry(QRect(0, 0, 619, 29));
        hor = new QHBoxLayout(horizontalLayoutWidget_4);
        hor->setObjectName("hor");
        hor->setContentsMargins(0, 0, 0, 0);
        label_5 = new QLabel(horizontalLayoutWidget_4);
        label_5->setObjectName("label_5");

        hor->addWidget(label_5);

        cover_image_path = new QLineEdit(horizontalLayoutWidget_4);
        cover_image_path->setObjectName("cover_image_path");

        hor->addWidget(cover_image_path);

        cover_image_file_btn = new QPushButton(horizontalLayoutWidget_4);
        cover_image_file_btn->setObjectName("cover_image_file_btn");

        hor->addWidget(cover_image_file_btn);


        verticalLayout->addWidget(playlist_image_cover_widget);

        tracks_search_box = new QLineEdit(centralwidget);
        tracks_search_box->setObjectName("tracks_search_box");
        tracks_search_box->setGeometry(QRect(21, 35, 301, 23));
        playlist_items_search_box = new QLineEdit(centralwidget);
        playlist_items_search_box->setObjectName("playlist_items_search_box");
        playlist_items_search_box->setGeometry(QRect(340, 35, 301, 23));
        unload_playlist_btn = new QPushButton(centralwidget);
        unload_playlist_btn->setObjectName("unload_playlist_btn");
        unload_playlist_btn->setEnabled(false);
        unload_playlist_btn->setGeometry(QRect(656, 252, 141, 41));
        delete_playlist_btn = new QPushButton(centralwidget);
        delete_playlist_btn->setObjectName("delete_playlist_btn");
        delete_playlist_btn->setEnabled(false);
        delete_playlist_btn->setGeometry(QRect(656, 212, 141, 41));
        QFont font2;
        font2.setPointSize(10);
        delete_playlist_btn->setFont(font2);
        PlaylistHandlerWindow->setCentralWidget(centralwidget);
        statusbar = new QStatusBar(PlaylistHandlerWindow);
        statusbar->setObjectName("statusbar");
        PlaylistHandlerWindow->setStatusBar(statusbar);

        retranslateUi(PlaylistHandlerWindow);

        QMetaObject::connectSlotsByName(PlaylistHandlerWindow);
    } // setupUi

    void retranslateUi(QMainWindow *PlaylistHandlerWindow)
    {
        PlaylistHandlerWindow->setWindowTitle(QCoreApplication::translate("PlaylistHandlerWindow", "Playlist Editor", nullptr));
        actionOpen_file_s->setText(QCoreApplication::translate("PlaylistHandlerWindow", "Open file(s)", nullptr));
        actionOpen_folder->setText(QCoreApplication::translate("PlaylistHandlerWindow", "Open tracks", nullptr));
        actionClear_opened->setText(QCoreApplication::translate("PlaylistHandlerWindow", "Clear opened", nullptr));
        label->setText(QCoreApplication::translate("PlaylistHandlerWindow", "Playlists", nullptr));
        playlist_search_box->setPlaceholderText(QCoreApplication::translate("PlaylistHandlerWindow", "search...", nullptr));
        search_btn->setText(QCoreApplication::translate("PlaylistHandlerWindow", "\360\237\224\216", nullptr));
        load_playlist_btn->setText(QCoreApplication::translate("PlaylistHandlerWindow", "\342\227\200 Load selected", nullptr));
        pushButton_2->setText(QCoreApplication::translate("PlaylistHandlerWindow", "Save changes \342\226\266", nullptr));
        add_selected_btn->setText(QCoreApplication::translate("PlaylistHandlerWindow", "Add selected tracks to playlist", nullptr));
        delete_selected_btn->setText(QCoreApplication::translate("PlaylistHandlerWindow", "Delete selected tracks from playlist", nullptr));
        playlists_count_display->setText(QCoreApplication::translate("PlaylistHandlerWindow", "no playlists", nullptr));
        label_3->setText(QCoreApplication::translate("PlaylistHandlerWindow", "Playlist items", nullptr));
        label_4->setText(QCoreApplication::translate("PlaylistHandlerWindow", "Tracks", nullptr));
        label_2->setText(QCoreApplication::translate("PlaylistHandlerWindow", "Playlist name:", nullptr));
        playlist_name_box->setPlaceholderText(QCoreApplication::translate("PlaylistHandlerWindow", "name...", nullptr));
        add_playlist_cover_check->setText(QCoreApplication::translate("PlaylistHandlerWindow", "Add playlist cover image", nullptr));
        label_5->setText(QCoreApplication::translate("PlaylistHandlerWindow", "Cover image (512x512 recommended):", nullptr));
        cover_image_file_btn->setText(QCoreApplication::translate("PlaylistHandlerWindow", "Open file", nullptr));
        tracks_search_box->setPlaceholderText(QCoreApplication::translate("PlaylistHandlerWindow", "search...", nullptr));
        playlist_items_search_box->setPlaceholderText(QCoreApplication::translate("PlaylistHandlerWindow", "search...", nullptr));
        unload_playlist_btn->setText(QCoreApplication::translate("PlaylistHandlerWindow", "Unload selected \342\226\266", nullptr));
        delete_playlist_btn->setText(QCoreApplication::translate("PlaylistHandlerWindow", "\342\224\201 Delete selected \342\224\201", nullptr));
    } // retranslateUi

};

namespace Ui {
    class PlaylistHandlerWindow: public Ui_PlaylistHandlerWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_PLAYLIST_HANDLER_WINDOW_H
