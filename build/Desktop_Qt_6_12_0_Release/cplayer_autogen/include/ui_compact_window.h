/********************************************************************************
** Form generated from reading UI file 'compact_window.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_COMPACT_WINDOW_H
#define UI_COMPACT_WINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDial>
#include <QtWidgets/QFrame>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_compact_window
{
public:
    QWidget *centralwidget;
    QPushButton *repeat_btn;
    QPushButton *prev_btn;
    QPushButton *pause_play_btn;
    QPushButton *shuffle_btn;
    QPushButton *skip_btn;
    QPushButton *stop_btn;
    QLabel *song_title_display;
    QLabel *song_artist;
    QLabel *song_album;
    QLabel *play_count;
    QComboBox *playback_speed_combo;
    QLabel *label;
    QDial *volume_dial;
    QLabel *volume_display;
    QFrame *shuffle_triggered_frame;
    QFrame *loop_stage_1;
    QFrame *loop_stage_2;
    QLabel *status_display;

    void setupUi(QMainWindow *compact_window)
    {
        if (compact_window->objectName().isEmpty())
            compact_window->setObjectName("compact_window");
        compact_window->resize(415, 85);
        centralwidget = new QWidget(compact_window);
        centralwidget->setObjectName("centralwidget");
        repeat_btn = new QPushButton(centralwidget);
        repeat_btn->setObjectName("repeat_btn");
        repeat_btn->setGeometry(QRect(160, 56, 20, 20));
        repeat_btn->setMaximumSize(QSize(20, 20));
        QFont font;
        font.setPointSize(25);
        repeat_btn->setFont(font);
        repeat_btn->setStyleSheet(QString::fromUtf8("border:none"));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/icons/Icons/repeat.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        repeat_btn->setIcon(icon);
        repeat_btn->setIconSize(QSize(20, 20));
        prev_btn = new QPushButton(centralwidget);
        prev_btn->setObjectName("prev_btn");
        prev_btn->setGeometry(QRect(10, 56, 20, 20));
        prev_btn->setMaximumSize(QSize(20, 20));
        prev_btn->setFont(font);
        prev_btn->setStyleSheet(QString::fromUtf8("border:none"));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/icons/Icons/previous.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        prev_btn->setIcon(icon1);
        prev_btn->setIconSize(QSize(20, 20));
        pause_play_btn = new QPushButton(centralwidget);
        pause_play_btn->setObjectName("pause_play_btn");
        pause_play_btn->setGeometry(QRect(70, 56, 20, 20));
        pause_play_btn->setMaximumSize(QSize(20, 20));
        QFont font1;
        font1.setPointSize(35);
        pause_play_btn->setFont(font1);
        pause_play_btn->setStyleSheet(QString::fromUtf8("border: none"));
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/icons/Icons/play_pause.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        pause_play_btn->setIcon(icon2);
        pause_play_btn->setIconSize(QSize(20, 20));
        shuffle_btn = new QPushButton(centralwidget);
        shuffle_btn->setObjectName("shuffle_btn");
        shuffle_btn->setGeometry(QRect(130, 56, 20, 20));
        shuffle_btn->setMaximumSize(QSize(20, 20));
        shuffle_btn->setFont(font);
        shuffle_btn->setStyleSheet(QString::fromUtf8("border:none"));
        QIcon icon3;
        icon3.addFile(QString::fromUtf8(":/icons/Icons/shuffle.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        shuffle_btn->setIcon(icon3);
        shuffle_btn->setIconSize(QSize(20, 20));
        skip_btn = new QPushButton(centralwidget);
        skip_btn->setObjectName("skip_btn");
        skip_btn->setGeometry(QRect(100, 56, 20, 20));
        skip_btn->setMaximumSize(QSize(20, 20));
        skip_btn->setFont(font);
        skip_btn->setStyleSheet(QString::fromUtf8("border:none"));
        QIcon icon4;
        icon4.addFile(QString::fromUtf8(":/icons/Icons/skip.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        skip_btn->setIcon(icon4);
        skip_btn->setIconSize(QSize(20, 20));
        stop_btn = new QPushButton(centralwidget);
        stop_btn->setObjectName("stop_btn");
        stop_btn->setGeometry(QRect(40, 56, 20, 20));
        stop_btn->setMaximumSize(QSize(20, 20));
        stop_btn->setFont(font);
        stop_btn->setStyleSheet(QString::fromUtf8("border:none"));
        QIcon icon5;
        icon5.addFile(QString::fromUtf8(":/icons/Icons/stop.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        stop_btn->setIcon(icon5);
        stop_btn->setIconSize(QSize(20, 20));
        song_title_display = new QLabel(centralwidget);
        song_title_display->setObjectName("song_title_display");
        song_title_display->setGeometry(QRect(10, 10, 271, 21));
        song_artist = new QLabel(centralwidget);
        song_artist->setObjectName("song_artist");
        song_artist->setGeometry(QRect(10, 36, 141, 16));
        QFont font2;
        font2.setPointSize(8);
        song_artist->setFont(font2);
        song_album = new QLabel(centralwidget);
        song_album->setObjectName("song_album");
        song_album->setGeometry(QRect(165, 36, 151, 16));
        song_album->setFont(font2);
        play_count = new QLabel(centralwidget);
        play_count->setObjectName("play_count");
        play_count->setGeometry(QRect(330, 36, 72, 16));
        play_count->setFont(font2);
        play_count->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);
        playback_speed_combo = new QComboBox(centralwidget);
        playback_speed_combo->addItem(QString());
        playback_speed_combo->addItem(QString());
        playback_speed_combo->addItem(QString());
        playback_speed_combo->addItem(QString());
        playback_speed_combo->addItem(QString());
        playback_speed_combo->addItem(QString());
        playback_speed_combo->addItem(QString());
        playback_speed_combo->addItem(QString());
        playback_speed_combo->setObjectName("playback_speed_combo");
        playback_speed_combo->setGeometry(QRect(189, 60, 61, 20));
        playback_speed_combo->setFont(font2);
        playback_speed_combo->setMaxCount(10);
        label = new QLabel(centralwidget);
        label->setObjectName("label");
        label->setGeometry(QRect(254, 63, 72, 15));
        QFont font3;
        font3.setPointSize(7);
        label->setFont(font3);
        volume_dial = new QDial(centralwidget);
        volume_dial->setObjectName("volume_dial");
        volume_dial->setGeometry(QRect(380, 50, 31, 31));
        volume_dial->setMaximum(125);
        volume_display = new QLabel(centralwidget);
        volume_display->setObjectName("volume_display");
        volume_display->setGeometry(QRect(330, 63, 51, 16));
        QFont font4;
        font4.setPointSize(10);
        volume_display->setFont(font4);
        volume_display->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);
        shuffle_triggered_frame = new QFrame(centralwidget);
        shuffle_triggered_frame->setObjectName("shuffle_triggered_frame");
        shuffle_triggered_frame->setGeometry(QRect(130, 77, 20, 4));
        QSizePolicy sizePolicy(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(shuffle_triggered_frame->sizePolicy().hasHeightForWidth());
        shuffle_triggered_frame->setSizePolicy(sizePolicy);
        shuffle_triggered_frame->setAutoFillBackground(false);
        shuffle_triggered_frame->setStyleSheet(QString::fromUtf8("background-color: white;\n"
"border: transparent"));
        shuffle_triggered_frame->setFrameShape(QFrame::Shape::StyledPanel);
        shuffle_triggered_frame->setFrameShadow(QFrame::Shadow::Raised);
        loop_stage_1 = new QFrame(centralwidget);
        loop_stage_1->setObjectName("loop_stage_1");
        loop_stage_1->setGeometry(QRect(160, 77, 20, 2));
        sizePolicy.setHeightForWidth(loop_stage_1->sizePolicy().hasHeightForWidth());
        loop_stage_1->setSizePolicy(sizePolicy);
        loop_stage_1->setAutoFillBackground(false);
        loop_stage_1->setStyleSheet(QString::fromUtf8("background-color: white;\n"
"border: transparent"));
        loop_stage_1->setFrameShape(QFrame::Shape::StyledPanel);
        loop_stage_1->setFrameShadow(QFrame::Shadow::Raised);
        loop_stage_2 = new QFrame(centralwidget);
        loop_stage_2->setObjectName("loop_stage_2");
        loop_stage_2->setGeometry(QRect(160, 81, 20, 2));
        sizePolicy.setHeightForWidth(loop_stage_2->sizePolicy().hasHeightForWidth());
        loop_stage_2->setSizePolicy(sizePolicy);
        loop_stage_2->setAutoFillBackground(false);
        loop_stage_2->setStyleSheet(QString::fromUtf8("background-color: white;\n"
"border: transparent"));
        loop_stage_2->setFrameShape(QFrame::Shape::StyledPanel);
        loop_stage_2->setFrameShadow(QFrame::Shadow::Raised);
        status_display = new QLabel(centralwidget);
        status_display->setObjectName("status_display");
        status_display->setGeometry(QRect(281, 10, 121, 21));
        status_display->setFont(font4);
        status_display->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);
        compact_window->setCentralWidget(centralwidget);

        retranslateUi(compact_window);

        playback_speed_combo->setCurrentIndex(3);


        QMetaObject::connectSlotsByName(compact_window);
    } // setupUi

    void retranslateUi(QMainWindow *compact_window)
    {
        compact_window->setWindowTitle(QCoreApplication::translate("compact_window", "MainWindow", nullptr));
        repeat_btn->setText(QString());
#if QT_CONFIG(shortcut)
        repeat_btn->setShortcut(QCoreApplication::translate("compact_window", "R", nullptr));
#endif // QT_CONFIG(shortcut)
        prev_btn->setText(QString());
#if QT_CONFIG(shortcut)
        prev_btn->setShortcut(QCoreApplication::translate("compact_window", "Left", nullptr));
#endif // QT_CONFIG(shortcut)
        pause_play_btn->setText(QString());
#if QT_CONFIG(shortcut)
        pause_play_btn->setShortcut(QCoreApplication::translate("compact_window", "Space", nullptr));
#endif // QT_CONFIG(shortcut)
        shuffle_btn->setText(QString());
#if QT_CONFIG(shortcut)
        shuffle_btn->setShortcut(QCoreApplication::translate("compact_window", "S", nullptr));
#endif // QT_CONFIG(shortcut)
        skip_btn->setText(QString());
#if QT_CONFIG(shortcut)
        skip_btn->setShortcut(QCoreApplication::translate("compact_window", "Right", nullptr));
#endif // QT_CONFIG(shortcut)
        stop_btn->setText(QString());
        song_title_display->setText(QCoreApplication::translate("compact_window", "Song title", nullptr));
        song_artist->setText(QCoreApplication::translate("compact_window", "Song artist", nullptr));
        song_album->setText(QCoreApplication::translate("compact_window", "Song album", nullptr));
        play_count->setText(QCoreApplication::translate("compact_window", "0 plays", nullptr));
        playback_speed_combo->setItemText(0, QCoreApplication::translate("compact_window", "0.25x", nullptr));
        playback_speed_combo->setItemText(1, QCoreApplication::translate("compact_window", "0.50x", nullptr));
        playback_speed_combo->setItemText(2, QCoreApplication::translate("compact_window", "0.75x", nullptr));
        playback_speed_combo->setItemText(3, QCoreApplication::translate("compact_window", "1.00x", nullptr));
        playback_speed_combo->setItemText(4, QCoreApplication::translate("compact_window", "1.25x", nullptr));
        playback_speed_combo->setItemText(5, QCoreApplication::translate("compact_window", "1.50x", nullptr));
        playback_speed_combo->setItemText(6, QCoreApplication::translate("compact_window", "1.75x", nullptr));
        playback_speed_combo->setItemText(7, QCoreApplication::translate("compact_window", "2.00x", nullptr));

        playback_speed_combo->setPlaceholderText(QCoreApplication::translate("compact_window", "1x", nullptr));
        label->setText(QCoreApplication::translate("compact_window", "playback speed", nullptr));
        volume_display->setText(QCoreApplication::translate("compact_window", "0%", nullptr));
        status_display->setText(QCoreApplication::translate("compact_window", "[ N O N E ]", nullptr));
    } // retranslateUi

};

namespace Ui {
    class compact_window: public Ui_compact_window {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_COMPACT_WINDOW_H
