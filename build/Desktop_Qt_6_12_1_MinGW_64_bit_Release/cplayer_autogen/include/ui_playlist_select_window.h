/********************************************************************************
** Form generated from reading UI file 'playlist_select_window.ui'
**
** Created by: Qt User Interface Compiler version 6.12.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_PLAYLIST_SELECT_WINDOW_H
#define UI_PLAYLIST_SELECT_WINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>

QT_BEGIN_NAMESPACE

class Ui_playlist_select_window
{
public:
    QLabel *label;
    QComboBox *selected_combo;
    QPushButton *load_btn;
    QPushButton *cancel_btn;

    void setupUi(QDialog *playlist_select_window)
    {
        if (playlist_select_window->objectName().isEmpty())
            playlist_select_window->setObjectName("playlist_select_window");
        playlist_select_window->setWindowModality(Qt::WindowModality::ApplicationModal);
        playlist_select_window->resize(400, 210);
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/icons/Icons/icon.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        playlist_select_window->setWindowIcon(icon);
        playlist_select_window->setModal(true);
        label = new QLabel(playlist_select_window);
        label->setObjectName("label");
        label->setGeometry(QRect(60, 30, 281, 41));
        QFont font;
        font.setPointSize(15);
        label->setFont(font);
        label->setAlignment(Qt::AlignmentFlag::AlignCenter);
        selected_combo = new QComboBox(playlist_select_window);
        selected_combo->setObjectName("selected_combo");
        selected_combo->setGeometry(QRect(40, 80, 321, 41));
        selected_combo->setEditable(false);
        selected_combo->setMaxVisibleItems(999);
        load_btn = new QPushButton(playlist_select_window);
        load_btn->setObjectName("load_btn");
        load_btn->setGeometry(QRect(70, 130, 261, 31));
        load_btn->setFont(font);
        cancel_btn = new QPushButton(playlist_select_window);
        cancel_btn->setObjectName("cancel_btn");
        cancel_btn->setGeometry(QRect(70, 163, 261, 21));
        QFont font1;
        font1.setPointSize(12);
        cancel_btn->setFont(font1);

        retranslateUi(playlist_select_window);

        QMetaObject::connectSlotsByName(playlist_select_window);
    } // setupUi

    void retranslateUi(QDialog *playlist_select_window)
    {
        playlist_select_window->setWindowTitle(QCoreApplication::translate("playlist_select_window", "Select a playlist...", nullptr));
        label->setText(QCoreApplication::translate("playlist_select_window", "Select a playlist...", nullptr));
        load_btn->setText(QCoreApplication::translate("playlist_select_window", "Load", nullptr));
        cancel_btn->setText(QCoreApplication::translate("playlist_select_window", "Cancel", nullptr));
    } // retranslateUi

};

namespace Ui {
    class playlist_select_window: public Ui_playlist_select_window {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_PLAYLIST_SELECT_WINDOW_H
