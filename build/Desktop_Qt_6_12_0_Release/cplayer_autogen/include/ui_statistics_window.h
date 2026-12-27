/********************************************************************************
** Form generated from reading UI file 'statistics_window.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_STATISTICS_WINDOW_H
#define UI_STATISTICS_WINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_statistics_window
{
public:
    QLabel *label;
    QTabWidget *statistics_tab;
    QWidget *stat_tab_1;
    QWidget *verticalLayoutWidget;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout;
    QLabel *label_2;
    QLabel *install_date;
    QHBoxLayout *horizontalLayout_7;
    QLabel *label_4;
    QLabel *most_active_day;
    QHBoxLayout *horizontalLayout_6;
    QLabel *label_3;
    QLabel *most_active_day_listen_time;
    QHBoxLayout *horizontalLayout_5;
    QLabel *label_5;
    QLabel *total_playlists;
    QHBoxLayout *horizontalLayout_4;
    QLabel *label_6;
    QLabel *total_tracks_in_playlists;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_7;
    QLabel *total_tracks;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label_8;
    QLabel *most_listened_song_plays;
    QWidget *stat_tab_2;
    QWidget *verticalLayoutWidget_2;
    QVBoxLayout *verticalLayout_2;
    QHBoxLayout *horizontalLayout_13;
    QLabel *label_9;
    QLabel *most_listened_song_title;
    QHBoxLayout *horizontalLayout_12;
    QLabel *label_10;
    QLabel *most_listened_song_artist;
    QHBoxLayout *horizontalLayout_9;
    QLabel *label_11;
    QLabel *highest_session_time;
    QHBoxLayout *horizontalLayout_11;
    QLabel *label_12;
    QLabel *highest_session_date;
    QHBoxLayout *horizontalLayout_8;
    QLabel *label_13;
    QLabel *total_listening_time;
    QHBoxLayout *horizontalLayout_10;
    QLabel *label_14;
    QLabel *current_session_time;
    QHBoxLayout *horizontalLayout_14;
    QLabel *label_16;
    QLabel *total_listened_tracks;
    QPushButton *refresh_btn;
    QLabel *label_15;
    QComboBox *unit_combo;

    void setupUi(QWidget *statistics_window)
    {
        if (statistics_window->objectName().isEmpty())
            statistics_window->setObjectName("statistics_window");
        statistics_window->setWindowModality(Qt::WindowModality::ApplicationModal);
        statistics_window->resize(500, 260);
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/icons/Icons/icon.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        statistics_window->setWindowIcon(icon);
        label = new QLabel(statistics_window);
        label->setObjectName("label");
        label->setGeometry(QRect(20, 20, 211, 31));
        QFont font;
        font.setPointSize(19);
        font.setBold(false);
        font.setItalic(false);
        label->setFont(font);
        statistics_tab = new QTabWidget(statistics_window);
        statistics_tab->setObjectName("statistics_tab");
        statistics_tab->setGeometry(QRect(10, 50, 481, 201));
        statistics_tab->setTabPosition(QTabWidget::TabPosition::South);
        statistics_tab->setTabShape(QTabWidget::TabShape::Rounded);
        statistics_tab->setElideMode(Qt::TextElideMode::ElideNone);
        stat_tab_1 = new QWidget();
        stat_tab_1->setObjectName("stat_tab_1");
        verticalLayoutWidget = new QWidget(stat_tab_1);
        verticalLayoutWidget->setObjectName("verticalLayoutWidget");
        verticalLayoutWidget->setGeometry(QRect(3, 0, 471, 171));
        verticalLayout = new QVBoxLayout(verticalLayoutWidget);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        label_2 = new QLabel(verticalLayoutWidget);
        label_2->setObjectName("label_2");
        label_2->setScaledContents(false);
        label_2->setAlignment(Qt::AlignmentFlag::AlignCenter);

        horizontalLayout->addWidget(label_2);

        install_date = new QLabel(verticalLayoutWidget);
        install_date->setObjectName("install_date");
        install_date->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);

        horizontalLayout->addWidget(install_date);


        verticalLayout->addLayout(horizontalLayout);

        horizontalLayout_7 = new QHBoxLayout();
        horizontalLayout_7->setObjectName("horizontalLayout_7");
        label_4 = new QLabel(verticalLayoutWidget);
        label_4->setObjectName("label_4");
        label_4->setScaledContents(false);
        label_4->setAlignment(Qt::AlignmentFlag::AlignCenter);

        horizontalLayout_7->addWidget(label_4);

        most_active_day = new QLabel(verticalLayoutWidget);
        most_active_day->setObjectName("most_active_day");
        most_active_day->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);

        horizontalLayout_7->addWidget(most_active_day);


        verticalLayout->addLayout(horizontalLayout_7);

        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setObjectName("horizontalLayout_6");
        label_3 = new QLabel(verticalLayoutWidget);
        label_3->setObjectName("label_3");

        horizontalLayout_6->addWidget(label_3);

        most_active_day_listen_time = new QLabel(verticalLayoutWidget);
        most_active_day_listen_time->setObjectName("most_active_day_listen_time");
        most_active_day_listen_time->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);

        horizontalLayout_6->addWidget(most_active_day_listen_time);


        verticalLayout->addLayout(horizontalLayout_6);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName("horizontalLayout_5");
        label_5 = new QLabel(verticalLayoutWidget);
        label_5->setObjectName("label_5");
        label_5->setAlignment(Qt::AlignmentFlag::AlignCenter);

        horizontalLayout_5->addWidget(label_5);

        total_playlists = new QLabel(verticalLayoutWidget);
        total_playlists->setObjectName("total_playlists");
        total_playlists->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);

        horizontalLayout_5->addWidget(total_playlists);


        verticalLayout->addLayout(horizontalLayout_5);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName("horizontalLayout_4");
        label_6 = new QLabel(verticalLayoutWidget);
        label_6->setObjectName("label_6");
        label_6->setAlignment(Qt::AlignmentFlag::AlignCenter);

        horizontalLayout_4->addWidget(label_6);

        total_tracks_in_playlists = new QLabel(verticalLayoutWidget);
        total_tracks_in_playlists->setObjectName("total_tracks_in_playlists");
        total_tracks_in_playlists->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);

        horizontalLayout_4->addWidget(total_tracks_in_playlists);


        verticalLayout->addLayout(horizontalLayout_4);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        label_7 = new QLabel(verticalLayoutWidget);
        label_7->setObjectName("label_7");
        label_7->setAlignment(Qt::AlignmentFlag::AlignCenter);

        horizontalLayout_3->addWidget(label_7);

        total_tracks = new QLabel(verticalLayoutWidget);
        total_tracks->setObjectName("total_tracks");
        total_tracks->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);

        horizontalLayout_3->addWidget(total_tracks);


        verticalLayout->addLayout(horizontalLayout_3);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        label_8 = new QLabel(verticalLayoutWidget);
        label_8->setObjectName("label_8");
        label_8->setAlignment(Qt::AlignmentFlag::AlignCenter);

        horizontalLayout_2->addWidget(label_8);

        most_listened_song_plays = new QLabel(verticalLayoutWidget);
        most_listened_song_plays->setObjectName("most_listened_song_plays");
        most_listened_song_plays->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);

        horizontalLayout_2->addWidget(most_listened_song_plays);


        verticalLayout->addLayout(horizontalLayout_2);

        statistics_tab->addTab(stat_tab_1, QString());
        stat_tab_2 = new QWidget();
        stat_tab_2->setObjectName("stat_tab_2");
        verticalLayoutWidget_2 = new QWidget(stat_tab_2);
        verticalLayoutWidget_2->setObjectName("verticalLayoutWidget_2");
        verticalLayoutWidget_2->setGeometry(QRect(3, 0, 471, 171));
        verticalLayout_2 = new QVBoxLayout(verticalLayoutWidget_2);
        verticalLayout_2->setObjectName("verticalLayout_2");
        verticalLayout_2->setContentsMargins(0, 0, 0, 0);
        horizontalLayout_13 = new QHBoxLayout();
        horizontalLayout_13->setObjectName("horizontalLayout_13");
        label_9 = new QLabel(verticalLayoutWidget_2);
        label_9->setObjectName("label_9");
        label_9->setAlignment(Qt::AlignmentFlag::AlignCenter);

        horizontalLayout_13->addWidget(label_9);

        most_listened_song_title = new QLabel(verticalLayoutWidget_2);
        most_listened_song_title->setObjectName("most_listened_song_title");
        most_listened_song_title->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);

        horizontalLayout_13->addWidget(most_listened_song_title);


        verticalLayout_2->addLayout(horizontalLayout_13);

        horizontalLayout_12 = new QHBoxLayout();
        horizontalLayout_12->setObjectName("horizontalLayout_12");
        label_10 = new QLabel(verticalLayoutWidget_2);
        label_10->setObjectName("label_10");
        label_10->setAlignment(Qt::AlignmentFlag::AlignCenter);

        horizontalLayout_12->addWidget(label_10);

        most_listened_song_artist = new QLabel(verticalLayoutWidget_2);
        most_listened_song_artist->setObjectName("most_listened_song_artist");
        most_listened_song_artist->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);

        horizontalLayout_12->addWidget(most_listened_song_artist);


        verticalLayout_2->addLayout(horizontalLayout_12);

        horizontalLayout_9 = new QHBoxLayout();
        horizontalLayout_9->setObjectName("horizontalLayout_9");
        label_11 = new QLabel(verticalLayoutWidget_2);
        label_11->setObjectName("label_11");
        label_11->setAlignment(Qt::AlignmentFlag::AlignCenter);

        horizontalLayout_9->addWidget(label_11);

        highest_session_time = new QLabel(verticalLayoutWidget_2);
        highest_session_time->setObjectName("highest_session_time");
        highest_session_time->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);

        horizontalLayout_9->addWidget(highest_session_time);


        verticalLayout_2->addLayout(horizontalLayout_9);

        horizontalLayout_11 = new QHBoxLayout();
        horizontalLayout_11->setObjectName("horizontalLayout_11");
        label_12 = new QLabel(verticalLayoutWidget_2);
        label_12->setObjectName("label_12");
        label_12->setAlignment(Qt::AlignmentFlag::AlignCenter);

        horizontalLayout_11->addWidget(label_12);

        highest_session_date = new QLabel(verticalLayoutWidget_2);
        highest_session_date->setObjectName("highest_session_date");
        highest_session_date->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);

        horizontalLayout_11->addWidget(highest_session_date);


        verticalLayout_2->addLayout(horizontalLayout_11);

        horizontalLayout_8 = new QHBoxLayout();
        horizontalLayout_8->setObjectName("horizontalLayout_8");
        label_13 = new QLabel(verticalLayoutWidget_2);
        label_13->setObjectName("label_13");
        label_13->setAlignment(Qt::AlignmentFlag::AlignCenter);

        horizontalLayout_8->addWidget(label_13);

        total_listening_time = new QLabel(verticalLayoutWidget_2);
        total_listening_time->setObjectName("total_listening_time");
        total_listening_time->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);

        horizontalLayout_8->addWidget(total_listening_time);


        verticalLayout_2->addLayout(horizontalLayout_8);

        horizontalLayout_10 = new QHBoxLayout();
        horizontalLayout_10->setObjectName("horizontalLayout_10");
        label_14 = new QLabel(verticalLayoutWidget_2);
        label_14->setObjectName("label_14");
        label_14->setAlignment(Qt::AlignmentFlag::AlignCenter);

        horizontalLayout_10->addWidget(label_14);

        current_session_time = new QLabel(verticalLayoutWidget_2);
        current_session_time->setObjectName("current_session_time");
        current_session_time->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);

        horizontalLayout_10->addWidget(current_session_time);


        verticalLayout_2->addLayout(horizontalLayout_10);

        horizontalLayout_14 = new QHBoxLayout();
        horizontalLayout_14->setObjectName("horizontalLayout_14");
        label_16 = new QLabel(verticalLayoutWidget_2);
        label_16->setObjectName("label_16");
        label_16->setAlignment(Qt::AlignmentFlag::AlignCenter);

        horizontalLayout_14->addWidget(label_16);

        total_listened_tracks = new QLabel(verticalLayoutWidget_2);
        total_listened_tracks->setObjectName("total_listened_tracks");
        total_listened_tracks->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);

        horizontalLayout_14->addWidget(total_listened_tracks);


        verticalLayout_2->addLayout(horizontalLayout_14);

        statistics_tab->addTab(stat_tab_2, QString());
        refresh_btn = new QPushButton(statistics_window);
        refresh_btn->setObjectName("refresh_btn");
        refresh_btn->setGeometry(QRect(234, 27, 111, 21));
        QFont font1;
        font1.setPointSize(13);
        font1.setBold(true);
        refresh_btn->setFont(font1);
        label_15 = new QLabel(statistics_window);
        label_15->setObjectName("label_15");
        label_15->setGeometry(QRect(350, 33, 41, 16));
        unit_combo = new QComboBox(statistics_window);
        unit_combo->addItem(QString());
        unit_combo->addItem(QString());
        unit_combo->addItem(QString());
        unit_combo->addItem(QString());
        unit_combo->addItem(QString());
        unit_combo->addItem(QString());
        unit_combo->setObjectName("unit_combo");
        unit_combo->setGeometry(QRect(390, 26, 101, 23));

        retranslateUi(statistics_window);

        statistics_tab->setCurrentIndex(0);
        unit_combo->setCurrentIndex(1);


        QMetaObject::connectSlotsByName(statistics_window);
    } // setupUi

    void retranslateUi(QWidget *statistics_window)
    {
        statistics_window->setWindowTitle(QCoreApplication::translate("statistics_window", "Your statistics", nullptr));
        label->setText(QCoreApplication::translate("statistics_window", "Your statistics:", nullptr));
        label_2->setText(QCoreApplication::translate("statistics_window", "Installation date:", nullptr));
        install_date->setText(QCoreApplication::translate("statistics_window", "01/01/2000", nullptr));
        label_4->setText(QCoreApplication::translate("statistics_window", "Most active day:", nullptr));
        most_active_day->setText(QCoreApplication::translate("statistics_window", "unknown", nullptr));
        label_3->setText(QCoreApplication::translate("statistics_window", "Most active day listening time:", nullptr));
        most_active_day_listen_time->setText(QCoreApplication::translate("statistics_window", "0", nullptr));
        label_5->setText(QCoreApplication::translate("statistics_window", "Total playlists:", nullptr));
        total_playlists->setText(QCoreApplication::translate("statistics_window", "0", nullptr));
        label_6->setText(QCoreApplication::translate("statistics_window", "Total tracks in playlists:", nullptr));
        total_tracks_in_playlists->setText(QCoreApplication::translate("statistics_window", "0", nullptr));
        label_7->setText(QCoreApplication::translate("statistics_window", "Total tracks:", nullptr));
        total_tracks->setText(QCoreApplication::translate("statistics_window", "0", nullptr));
        label_8->setText(QCoreApplication::translate("statistics_window", "Most listened song plays:", nullptr));
        most_listened_song_plays->setText(QCoreApplication::translate("statistics_window", "0", nullptr));
        statistics_tab->setTabText(statistics_tab->indexOf(stat_tab_1), QCoreApplication::translate("statistics_window", "Page 1", nullptr));
        label_9->setText(QCoreApplication::translate("statistics_window", "Most listened song:", nullptr));
        most_listened_song_title->setText(QCoreApplication::translate("statistics_window", "unknown", nullptr));
        label_10->setText(QCoreApplication::translate("statistics_window", "Most listened song artist:", nullptr));
        most_listened_song_artist->setText(QCoreApplication::translate("statistics_window", "unknown", nullptr));
        label_11->setText(QCoreApplication::translate("statistics_window", "Highest session time: ", nullptr));
        highest_session_time->setText(QCoreApplication::translate("statistics_window", "0", nullptr));
        label_12->setText(QCoreApplication::translate("statistics_window", "Highest session time date:", nullptr));
        highest_session_date->setText(QCoreApplication::translate("statistics_window", "1/1/2000", nullptr));
        label_13->setText(QCoreApplication::translate("statistics_window", "Total listening time:", nullptr));
        total_listening_time->setText(QCoreApplication::translate("statistics_window", "0", nullptr));
        label_14->setText(QCoreApplication::translate("statistics_window", "Current session time:", nullptr));
        current_session_time->setText(QCoreApplication::translate("statistics_window", "0", nullptr));
        label_16->setText(QCoreApplication::translate("statistics_window", "Total listened tracks:", nullptr));
        total_listened_tracks->setText(QCoreApplication::translate("statistics_window", "0", nullptr));
        statistics_tab->setTabText(statistics_tab->indexOf(stat_tab_2), QCoreApplication::translate("statistics_window", "Page 2", nullptr));
        refresh_btn->setText(QCoreApplication::translate("statistics_window", "\342\237\263 Refresh", nullptr));
        label_15->setText(QCoreApplication::translate("statistics_window", "Unit:", nullptr));
        unit_combo->setItemText(0, QCoreApplication::translate("statistics_window", "seconds", nullptr));
        unit_combo->setItemText(1, QCoreApplication::translate("statistics_window", "minutes", nullptr));
        unit_combo->setItemText(2, QCoreApplication::translate("statistics_window", "hours", nullptr));
        unit_combo->setItemText(3, QCoreApplication::translate("statistics_window", "days", nullptr));
        unit_combo->setItemText(4, QCoreApplication::translate("statistics_window", "months", nullptr));
        unit_combo->setItemText(5, QCoreApplication::translate("statistics_window", "years", nullptr));

        unit_combo->setCurrentText(QCoreApplication::translate("statistics_window", "minutes", nullptr));
    } // retranslateUi

};

namespace Ui {
    class statistics_window: public Ui_statistics_window {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_STATISTICS_WINDOW_H
