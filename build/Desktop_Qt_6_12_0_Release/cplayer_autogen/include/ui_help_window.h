/********************************************************************************
** Form generated from reading UI file 'help_window.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_HELP_WINDOW_H
#define UI_HELP_WINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_help_window
{
public:
    QLabel *label;
    QLabel *version_info;
    QLabel *version_info_2;
    QPushButton *check_latest_ver_btn;
    QLabel *cright_display;
    QLabel *cright_display_2;
    QFrame *credits_frame;
    QLabel *label_7;
    QLabel *label_2;
    QLabel *label_3;
    QLabel *label_4;
    QPushButton *credits_btn;
    QLabel *label_10;
    QLabel *label_11;
    QLabel *label_12;
    QLabel *label_13;
    QLabel *label_14;
    QPushButton *debug_info_btn;
    QFrame *versions_frame;
    QWidget *verticalLayoutWidget;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout;
    QLabel *label_5;
    QLabel *qt_version;
    QHBoxLayout *horizontalLayout_4;
    QLabel *label_6;
    QLabel *vlc_version;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_8;
    QLabel *sqlite_version;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label_9;
    QLabel *cpp_version;
    QLabel *db_path_debug;

    void setupUi(QWidget *help_window)
    {
        if (help_window->objectName().isEmpty())
            help_window->setObjectName("help_window");
        help_window->setWindowModality(Qt::WindowModality::ApplicationModal);
        help_window->resize(380, 550);
        QSizePolicy sizePolicy(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(help_window->sizePolicy().hasHeightForWidth());
        help_window->setSizePolicy(sizePolicy);
        help_window->setMinimumSize(QSize(380, 550));
        help_window->setMaximumSize(QSize(380, 550));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/icons/Icons/icon.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        help_window->setWindowIcon(icon);
        label = new QLabel(help_window);
        label->setObjectName("label");
        label->setGeometry(QRect(20, 20, 80, 80));
        label->setPixmap(QPixmap(QString::fromUtf8(":/icons/Icons/icon.png")));
        label->setScaledContents(true);
        version_info = new QLabel(help_window);
        version_info->setObjectName("version_info");
        version_info->setGeometry(QRect(110, 40, 251, 21));
        QFont font;
        font.setPointSize(13);
        font.setBold(true);
        version_info->setFont(font);
        version_info->setStyleSheet(QString::fromUtf8("color: rgb(0, 150, 0)"));
        version_info->setScaledContents(false);
        version_info_2 = new QLabel(help_window);
        version_info_2->setObjectName("version_info_2");
        version_info_2->setGeometry(QRect(110, 70, 171, 21));
        QFont font1;
        font1.setPointSize(11);
        font1.setBold(false);
        version_info_2->setFont(font1);
        version_info_2->setScaledContents(false);
        check_latest_ver_btn = new QPushButton(help_window);
        check_latest_ver_btn->setObjectName("check_latest_ver_btn");
        check_latest_ver_btn->setGeometry(QRect(293, 70, 81, 23));
        cright_display = new QLabel(help_window);
        cright_display->setObjectName("cright_display");
        cright_display->setGeometry(QRect(13, 493, 351, 16));
        QFont font2;
        font2.setFamilies({QString::fromUtf8("Liberation Mono")});
        font2.setItalic(true);
        cright_display->setFont(font2);
        cright_display->setStyleSheet(QString::fromUtf8("color: rgba(255, 255, 255, 184);"));
        cright_display->setAlignment(Qt::AlignmentFlag::AlignCenter);
        cright_display_2 = new QLabel(help_window);
        cright_display_2->setObjectName("cright_display_2");
        cright_display_2->setGeometry(QRect(13, 520, 351, 16));
        QFont font3;
        font3.setFamilies({QString::fromUtf8("Liberation Mono")});
        font3.setPointSize(8);
        font3.setItalic(true);
        cright_display_2->setFont(font3);
        cright_display_2->setStyleSheet(QString::fromUtf8("color: rgba(255, 255, 255, 184);"));
        cright_display_2->setTextFormat(Qt::TextFormat::RichText);
        cright_display_2->setAlignment(Qt::AlignmentFlag::AlignCenter);
        credits_frame = new QFrame(help_window);
        credits_frame->setObjectName("credits_frame");
        credits_frame->setGeometry(QRect(10, 110, 361, 231));
        credits_frame->setFrameShape(QFrame::Shape::NoFrame);
        credits_frame->setFrameShadow(QFrame::Shadow::Plain);
        label_7 = new QLabel(credits_frame);
        label_7->setObjectName("label_7");
        label_7->setGeometry(QRect(0, 4, 361, 20));
        label_7->setFont(font);
        label_7->setAlignment(Qt::AlignmentFlag::AlignCenter);
        label_2 = new QLabel(credits_frame);
        label_2->setObjectName("label_2");
        label_2->setGeometry(QRect(10, 30, 341, 16));
        label_3 = new QLabel(credits_frame);
        label_3->setObjectName("label_3");
        label_3->setGeometry(QRect(10, 60, 341, 16));
        label_4 = new QLabel(credits_frame);
        label_4->setObjectName("label_4");
        label_4->setGeometry(QRect(10, 90, 341, 16));
        credits_btn = new QPushButton(help_window);
        credits_btn->setObjectName("credits_btn");
        credits_btn->setGeometry(QRect(40, 345, 151, 23));
        label_10 = new QLabel(help_window);
        label_10->setObjectName("label_10");
        label_10->setGeometry(QRect(10, 390, 111, 16));
        label_10->setFont(font);
        label_11 = new QLabel(help_window);
        label_11->setObjectName("label_11");
        label_11->setGeometry(QRect(10, 410, 61, 16));
        label_11->setTextFormat(Qt::TextFormat::RichText);
        label_12 = new QLabel(help_window);
        label_12->setObjectName("label_12");
        label_12->setGeometry(QRect(10, 430, 31, 16));
        label_12->setTextFormat(Qt::TextFormat::RichText);
        label_13 = new QLabel(help_window);
        label_13->setObjectName("label_13");
        label_13->setGeometry(QRect(10, 450, 51, 16));
        label_13->setTextFormat(Qt::TextFormat::RichText);
        label_14 = new QLabel(help_window);
        label_14->setObjectName("label_14");
        label_14->setGeometry(QRect(10, 470, 72, 15));
        label_14->setTextFormat(Qt::TextFormat::RichText);
        debug_info_btn = new QPushButton(help_window);
        debug_info_btn->setObjectName("debug_info_btn");
        debug_info_btn->setGeometry(QRect(191, 345, 151, 23));
        versions_frame = new QFrame(help_window);
        versions_frame->setObjectName("versions_frame");
        versions_frame->setGeometry(QRect(10, 110, 361, 231));
        versions_frame->setFrameShape(QFrame::Shape::StyledPanel);
        versions_frame->setFrameShadow(QFrame::Shadow::Raised);
        verticalLayoutWidget = new QWidget(versions_frame);
        verticalLayoutWidget->setObjectName("verticalLayoutWidget");
        verticalLayoutWidget->setGeometry(QRect(0, 0, 361, 231));
        verticalLayout = new QVBoxLayout(verticalLayoutWidget);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        label_5 = new QLabel(verticalLayoutWidget);
        label_5->setObjectName("label_5");

        horizontalLayout->addWidget(label_5);

        qt_version = new QLabel(verticalLayoutWidget);
        qt_version->setObjectName("qt_version");
        qt_version->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);

        horizontalLayout->addWidget(qt_version);


        verticalLayout->addLayout(horizontalLayout);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName("horizontalLayout_4");
        label_6 = new QLabel(verticalLayoutWidget);
        label_6->setObjectName("label_6");

        horizontalLayout_4->addWidget(label_6);

        vlc_version = new QLabel(verticalLayoutWidget);
        vlc_version->setObjectName("vlc_version");
        vlc_version->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);

        horizontalLayout_4->addWidget(vlc_version);


        verticalLayout->addLayout(horizontalLayout_4);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        label_8 = new QLabel(verticalLayoutWidget);
        label_8->setObjectName("label_8");

        horizontalLayout_3->addWidget(label_8);

        sqlite_version = new QLabel(verticalLayoutWidget);
        sqlite_version->setObjectName("sqlite_version");
        sqlite_version->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);

        horizontalLayout_3->addWidget(sqlite_version);


        verticalLayout->addLayout(horizontalLayout_3);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        label_9 = new QLabel(verticalLayoutWidget);
        label_9->setObjectName("label_9");

        horizontalLayout_2->addWidget(label_9);

        cpp_version = new QLabel(verticalLayoutWidget);
        cpp_version->setObjectName("cpp_version");
        cpp_version->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);

        horizontalLayout_2->addWidget(cpp_version);


        verticalLayout->addLayout(horizontalLayout_2);

        db_path_debug = new QLabel(help_window);
        db_path_debug->setObjectName("db_path_debug");
        db_path_debug->setGeometry(QRect(10, 370, 361, 20));
        db_path_debug->setTextInteractionFlags(Qt::TextInteractionFlag::TextSelectableByMouse);
        credits_frame->raise();
        label->raise();
        version_info->raise();
        version_info_2->raise();
        check_latest_ver_btn->raise();
        cright_display->raise();
        cright_display_2->raise();
        credits_btn->raise();
        label_10->raise();
        label_11->raise();
        label_12->raise();
        label_13->raise();
        label_14->raise();
        debug_info_btn->raise();
        versions_frame->raise();
        db_path_debug->raise();

        retranslateUi(help_window);

        QMetaObject::connectSlotsByName(help_window);
    } // setupUi

    void retranslateUi(QWidget *help_window)
    {
        help_window->setWindowTitle(QCoreApplication::translate("help_window", "cplayer Help", nullptr));
        label->setText(QString());
        version_info->setText(QCoreApplication::translate("help_window", "cplayer version 0.1.1", nullptr));
        version_info_2->setText(QCoreApplication::translate("help_window", "latest version: 0.1.1", nullptr));
        check_latest_ver_btn->setText(QCoreApplication::translate("help_window", "Check", nullptr));
        cright_display->setText(QCoreApplication::translate("help_window", "\302\251 Alexandru R\304\203h\304\203ian 2026-", nullptr));
        cright_display_2->setText(QCoreApplication::translate("help_window", "<html><head/><body><p>made in <span style=\" font-weight:700; text-decoration: underline; color:#002b7f;\">Ro</span><span style=\" font-weight:700; text-decoration: underline; color:#fcd116;\">m\303\242n</span><span style=\" font-weight:700; text-decoration: underline; color:#ce1126;\">ia</span></p></body></html>", nullptr));
        label_7->setText(QCoreApplication::translate("help_window", "cplayer Credits", nullptr));
        label_2->setText(QCoreApplication::translate("help_window", "VideoLAN - libvlccore, libvlc, libvlcpp", nullptr));
        label_3->setText(QCoreApplication::translate("help_window", "SQLite developers - SQLite", nullptr));
        label_4->setText(QCoreApplication::translate("help_window", "Sebastien Rombatus - SQLiteCpp", nullptr));
        credits_btn->setText(QCoreApplication::translate("help_window", "View credits", nullptr));
        label_10->setText(QCoreApplication::translate("help_window", "Links:", nullptr));
        label_11->setText(QCoreApplication::translate("help_window", "<a href=\"https://github.com/alexandrurahaian/cplayer\">cplayer</a>", nullptr));
        label_12->setText(QCoreApplication::translate("help_window", "<a href=\"https://www.videolan.org/\">VLC</a>", nullptr));
        label_13->setText(QCoreApplication::translate("help_window", "<a href=\"https://www.sqlite.org/\">SQLite</a>", nullptr));
        label_14->setText(QCoreApplication::translate("help_window", "<a href=\"https://github.com/srombauts/sqlitecpp\">SQLiteCpp</a>", nullptr));
        debug_info_btn->setText(QCoreApplication::translate("help_window", "View DB location", nullptr));
        label_5->setText(QCoreApplication::translate("help_window", "Qt version:", nullptr));
        qt_version->setText(QCoreApplication::translate("help_window", "6.12.1", nullptr));
        label_6->setText(QCoreApplication::translate("help_window", "libVLC version:", nullptr));
        vlc_version->setText(QCoreApplication::translate("help_window", "3.0.24", nullptr));
        label_8->setText(QCoreApplication::translate("help_window", "SQLite version:", nullptr));
        sqlite_version->setText(QCoreApplication::translate("help_window", "3.53.4", nullptr));
        label_9->setText(QCoreApplication::translate("help_window", "C++ version:", nullptr));
        cpp_version->setText(QCoreApplication::translate("help_window", "C++17", nullptr));
        db_path_debug->setText(QCoreApplication::translate("help_window", "no path", nullptr));
    } // retranslateUi

};

namespace Ui {
    class help_window: public Ui_help_window {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_HELP_WINDOW_H
