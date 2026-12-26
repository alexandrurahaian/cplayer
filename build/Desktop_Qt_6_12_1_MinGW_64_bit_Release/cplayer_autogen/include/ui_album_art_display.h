/********************************************************************************
** Form generated from reading UI file 'album_art_display.ui'
**
** Created by: Qt User Interface Compiler version 6.12.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ALBUM_ART_DISPLAY_H
#define UI_ALBUM_ART_DISPLAY_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_AlbumArtDisplay
{
public:
    QLabel *album_image_display;
    QPushButton *close_btn;

    void setupUi(QWidget *AlbumArtDisplay)
    {
        if (AlbumArtDisplay->objectName().isEmpty())
            AlbumArtDisplay->setObjectName("AlbumArtDisplay");
        AlbumArtDisplay->resize(600, 600);
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/icons/Icons/icon.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        AlbumArtDisplay->setWindowIcon(icon);
        album_image_display = new QLabel(AlbumArtDisplay);
        album_image_display->setObjectName("album_image_display");
        album_image_display->setGeometry(QRect(0, 0, 600, 600));
        album_image_display->setMinimumSize(QSize(600, 600));
        album_image_display->setMaximumSize(QSize(600, 600));
        album_image_display->setScaledContents(true);
        close_btn = new QPushButton(AlbumArtDisplay);
        close_btn->setObjectName("close_btn");
        close_btn->setGeometry(QRect(0, 0, 21, 21));
        QFont font;
        font.setPointSize(15);
        close_btn->setFont(font);

        retranslateUi(AlbumArtDisplay);

        QMetaObject::connectSlotsByName(AlbumArtDisplay);
    } // setupUi

    void retranslateUi(QWidget *AlbumArtDisplay)
    {
        AlbumArtDisplay->setWindowTitle(QCoreApplication::translate("AlbumArtDisplay", "Form", nullptr));
        album_image_display->setText(QString());
        close_btn->setText(QCoreApplication::translate("AlbumArtDisplay", "X", nullptr));
    } // retranslateUi

};

namespace Ui {
    class AlbumArtDisplay: public Ui_AlbumArtDisplay {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ALBUM_ART_DISPLAY_H
