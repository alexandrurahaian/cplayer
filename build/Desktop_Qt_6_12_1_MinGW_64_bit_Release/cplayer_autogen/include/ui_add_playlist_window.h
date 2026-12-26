/********************************************************************************
** Form generated from reading UI file 'add_playlist_window.ui'
**
** Created by: Qt User Interface Compiler version 6.12.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ADD_PLAYLIST_WINDOW_H
#define UI_ADD_PLAYLIST_WINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListView>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_add_playlist_window
{
public:
    QListView *tracks_list;
    QListView *added_tracks_list;
    QLabel *label;
    QLabel *label_2;
    QWidget *verticalLayoutWidget;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout;
    QLabel *label_3;
    QLineEdit *playlist_name_box;
    QCheckBox *add_playlist_art_cover_check;
    QWidget *art_cover_widget;
    QWidget *horizontalLayoutWidget_2;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label_4;
    QLineEdit *playlist_art_cover_image_edit;
    QPushButton *open_file_btn;
    QPushButton *save_playlist_btn;
    QPushButton *add_selected_btn;
    QPushButton *remove_selected_btn;
    QLineEdit *tracks_search_edit;
    QLineEdit *added_tracks_search_edit;

    void setupUi(QWidget *add_playlist_window)
    {
        if (add_playlist_window->objectName().isEmpty())
            add_playlist_window->setObjectName("add_playlist_window");
        add_playlist_window->setWindowModality(Qt::WindowModality::NonModal);
        add_playlist_window->resize(861, 365);
        QSizePolicy sizePolicy(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(add_playlist_window->sizePolicy().hasHeightForWidth());
        add_playlist_window->setSizePolicy(sizePolicy);
        add_playlist_window->setMinimumSize(QSize(861, 365));
        add_playlist_window->setMaximumSize(QSize(861, 365));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/icons/Icons/icon.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        add_playlist_window->setWindowIcon(icon);
        tracks_list = new QListView(add_playlist_window);
        tracks_list->setObjectName("tracks_list");
        tracks_list->setGeometry(QRect(13, 60, 421, 141));
        tracks_list->setEditTriggers(QAbstractItemView::EditTrigger::NoEditTriggers);
        tracks_list->setSelectionMode(QAbstractItemView::SelectionMode::MultiSelection);
        added_tracks_list = new QListView(add_playlist_window);
        added_tracks_list->setObjectName("added_tracks_list");
        added_tracks_list->setGeometry(QRect(450, 60, 401, 141));
        added_tracks_list->setEditTriggers(QAbstractItemView::EditTrigger::NoEditTriggers);
        added_tracks_list->setSelectionMode(QAbstractItemView::SelectionMode::MultiSelection);
        label = new QLabel(add_playlist_window);
        label->setObjectName("label");
        label->setGeometry(QRect(14, 10, 191, 16));
        label_2 = new QLabel(add_playlist_window);
        label_2->setObjectName("label_2");
        label_2->setGeometry(QRect(451, 10, 191, 16));
        verticalLayoutWidget = new QWidget(add_playlist_window);
        verticalLayoutWidget->setObjectName("verticalLayoutWidget");
        verticalLayoutWidget->setGeometry(QRect(10, 232, 841, 101));
        verticalLayout = new QVBoxLayout(verticalLayoutWidget);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        label_3 = new QLabel(verticalLayoutWidget);
        label_3->setObjectName("label_3");

        horizontalLayout->addWidget(label_3);

        playlist_name_box = new QLineEdit(verticalLayoutWidget);
        playlist_name_box->setObjectName("playlist_name_box");

        horizontalLayout->addWidget(playlist_name_box);


        verticalLayout->addLayout(horizontalLayout);

        add_playlist_art_cover_check = new QCheckBox(verticalLayoutWidget);
        add_playlist_art_cover_check->setObjectName("add_playlist_art_cover_check");

        verticalLayout->addWidget(add_playlist_art_cover_check);

        art_cover_widget = new QWidget(verticalLayoutWidget);
        art_cover_widget->setObjectName("art_cover_widget");
        horizontalLayoutWidget_2 = new QWidget(art_cover_widget);
        horizontalLayoutWidget_2->setObjectName("horizontalLayoutWidget_2");
        horizontalLayoutWidget_2->setGeometry(QRect(0, 0, 839, 46));
        horizontalLayout_2 = new QHBoxLayout(horizontalLayoutWidget_2);
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        horizontalLayout_2->setContentsMargins(0, 0, 0, 0);
        label_4 = new QLabel(horizontalLayoutWidget_2);
        label_4->setObjectName("label_4");

        horizontalLayout_2->addWidget(label_4);

        playlist_art_cover_image_edit = new QLineEdit(horizontalLayoutWidget_2);
        playlist_art_cover_image_edit->setObjectName("playlist_art_cover_image_edit");

        horizontalLayout_2->addWidget(playlist_art_cover_image_edit);

        open_file_btn = new QPushButton(horizontalLayoutWidget_2);
        open_file_btn->setObjectName("open_file_btn");

        horizontalLayout_2->addWidget(open_file_btn);


        verticalLayout->addWidget(art_cover_widget);

        save_playlist_btn = new QPushButton(add_playlist_window);
        save_playlist_btn->setObjectName("save_playlist_btn");
        save_playlist_btn->setEnabled(false);
        save_playlist_btn->setGeometry(QRect(16, 336, 831, 23));
        save_playlist_btn->setStyleSheet(QString::fromUtf8("background-color: rgb(0, 184, 11);"));
        add_selected_btn = new QPushButton(add_playlist_window);
        add_selected_btn->setObjectName("add_selected_btn");
        add_selected_btn->setGeometry(QRect(16, 205, 411, 23));
        remove_selected_btn = new QPushButton(add_playlist_window);
        remove_selected_btn->setObjectName("remove_selected_btn");
        remove_selected_btn->setGeometry(QRect(452, 205, 391, 23));
        tracks_search_edit = new QLineEdit(add_playlist_window);
        tracks_search_edit->setObjectName("tracks_search_edit");
        tracks_search_edit->setGeometry(QRect(13, 35, 421, 23));
        added_tracks_search_edit = new QLineEdit(add_playlist_window);
        added_tracks_search_edit->setObjectName("added_tracks_search_edit");
        added_tracks_search_edit->setGeometry(QRect(450, 35, 401, 23));

        retranslateUi(add_playlist_window);

        QMetaObject::connectSlotsByName(add_playlist_window);
    } // setupUi

    void retranslateUi(QWidget *add_playlist_window)
    {
        add_playlist_window->setWindowTitle(QCoreApplication::translate("add_playlist_window", "Create a playlist", nullptr));
        label->setText(QCoreApplication::translate("add_playlist_window", "Tracks", nullptr));
        label_2->setText(QCoreApplication::translate("add_playlist_window", "Added tracks", nullptr));
        label_3->setText(QCoreApplication::translate("add_playlist_window", "Playlist name:", nullptr));
        playlist_name_box->setPlaceholderText(QCoreApplication::translate("add_playlist_window", "name...", nullptr));
        add_playlist_art_cover_check->setText(QCoreApplication::translate("add_playlist_window", "Add playlist art cover", nullptr));
        label_4->setText(QCoreApplication::translate("add_playlist_window", "Playlist art cover path:", nullptr));
        open_file_btn->setText(QCoreApplication::translate("add_playlist_window", "Open file", nullptr));
        save_playlist_btn->setText(QCoreApplication::translate("add_playlist_window", "Save playlist", nullptr));
        add_selected_btn->setText(QCoreApplication::translate("add_playlist_window", "Add selected", nullptr));
        remove_selected_btn->setText(QCoreApplication::translate("add_playlist_window", "Remove selected", nullptr));
        tracks_search_edit->setPlaceholderText(QCoreApplication::translate("add_playlist_window", "search", nullptr));
        added_tracks_search_edit->setPlaceholderText(QCoreApplication::translate("add_playlist_window", "search...", nullptr));
    } // retranslateUi

};

namespace Ui {
    class add_playlist_window: public Ui_add_playlist_window {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ADD_PLAYLIST_WINDOW_H
