/********************************************************************************
** Form generated from reading UI file 'missing_tracks_window.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MISSING_TRACKS_WINDOW_H
#define UI_MISSING_TRACKS_WINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_missing_tracks_window
{
public:
    QLabel *label;
    QLabel *playlist_found_label;
    QListWidget *list;
    QPushButton *close_btn;
    QLabel *missing_count;

    void setupUi(QWidget *missing_tracks_window)
    {
        if (missing_tracks_window->objectName().isEmpty())
            missing_tracks_window->setObjectName("missing_tracks_window");
        missing_tracks_window->setWindowModality(Qt::WindowModality::ApplicationModal);
        missing_tracks_window->resize(400, 200);
        QSizePolicy sizePolicy(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(missing_tracks_window->sizePolicy().hasHeightForWidth());
        missing_tracks_window->setSizePolicy(sizePolicy);
        missing_tracks_window->setMinimumSize(QSize(400, 200));
        missing_tracks_window->setMaximumSize(QSize(400, 200));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/icons/Icons/icon.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        missing_tracks_window->setWindowIcon(icon);
        missing_tracks_window->setAutoFillBackground(true);
        label = new QLabel(missing_tracks_window);
        label->setObjectName("label");
        label->setGeometry(QRect(10, 10, 381, 31));
        QFont font;
        font.setPointSize(19);
        font.setBold(false);
        label->setFont(font);
        label->setStyleSheet(QString::fromUtf8("color: rgb(255, 120, 0);"));
        label->setTextFormat(Qt::TextFormat::RichText);
        label->setAlignment(Qt::AlignmentFlag::AlignCenter);
        label->setTextInteractionFlags(Qt::TextInteractionFlag::NoTextInteraction);
        playlist_found_label = new QLabel(missing_tracks_window);
        playlist_found_label->setObjectName("playlist_found_label");
        playlist_found_label->setGeometry(QRect(10, 50, 391, 20));
        playlist_found_label->setTextInteractionFlags(Qt::TextInteractionFlag::NoTextInteraction);
        list = new QListWidget(missing_tracks_window);
        list->setObjectName("list");
        list->setGeometry(QRect(5, 80, 391, 91));
        list->setEditTriggers(QAbstractItemView::EditTrigger::NoEditTriggers);
        list->setItemAlignment(Qt::AlignmentFlag::AlignLeading);
        list->setSortingEnabled(true);
        close_btn = new QPushButton(missing_tracks_window);
        close_btn->setObjectName("close_btn");
        close_btn->setGeometry(QRect(4, 173, 241, 23));
        missing_count = new QLabel(missing_tracks_window);
        missing_count->setObjectName("missing_count");
        missing_count->setGeometry(QRect(253, 175, 141, 20));
        missing_count->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);
        missing_count->setTextInteractionFlags(Qt::TextInteractionFlag::NoTextInteraction);

        retranslateUi(missing_tracks_window);

        QMetaObject::connectSlotsByName(missing_tracks_window);
    } // setupUi

    void retranslateUi(QWidget *missing_tracks_window)
    {
        missing_tracks_window->setWindowTitle(QCoreApplication::translate("missing_tracks_window", "Missing tracks found!", nullptr));
        label->setText(QCoreApplication::translate("missing_tracks_window", "<u>MISSING TRACKS FOUND", nullptr));
        playlist_found_label->setText(QCoreApplication::translate("missing_tracks_window", "found in playlist:", nullptr));
        close_btn->setText(QCoreApplication::translate("missing_tracks_window", "Continue", nullptr));
        missing_count->setText(QCoreApplication::translate("missing_tracks_window", "0 missing", nullptr));
    } // retranslateUi

};

namespace Ui {
    class missing_tracks_window: public Ui_missing_tracks_window {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MISSING_TRACKS_WINDOW_H
