/********************************************************************************
** Form generated from reading UI file 'preferences_window.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_PREFERENCES_WINDOW_H
#define UI_PREFERENCES_WINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_preferences_window
{
public:
    QPushButton *confirm_btn;
    QPushButton *cancel_btn;
    QPushButton *reset_to_default_btn;
    QWidget *verticalLayoutWidget;
    QVBoxLayout *verticalLayout;
    QCheckBox *minimize_to_sidebar_box;
    QCheckBox *compact_mode_cbox;
    QCheckBox *track_statistics_box;
    QCheckBox *drp_box;
    QCheckBox *check_for_updates_on_startup_box;
    QCheckBox *silent_update_box;
    QCheckBox *auto_create_backup_box;
    QCheckBox *auto_remove_backup_box;
    QCheckBox *compact_mode_box;
    QCheckBox *compact_mode_always_on_top_box;
    QWidget *backup_days_widget;
    QWidget *horizontalLayoutWidget;
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QSpinBox *backup_age_spinb;
    QWidget *backup_location_widget;
    QWidget *horizontalLayoutWidget_2;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label_2;
    QLineEdit *backup_folder_path_box;
    QPushButton *open_backup_folder_btn;
    QWidget *backup_location_widget_2;
    QWidget *horizontalLayoutWidget_3;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_3;
    QLineEdit *db_path_text;
    QPushButton *db_path_btn;

    void setupUi(QWidget *preferences_window)
    {
        if (preferences_window->objectName().isEmpty())
            preferences_window->setObjectName("preferences_window");
        preferences_window->resize(380, 440);
        QSizePolicy sizePolicy(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(preferences_window->sizePolicy().hasHeightForWidth());
        preferences_window->setSizePolicy(sizePolicy);
        preferences_window->setMinimumSize(QSize(380, 440));
        preferences_window->setMaximumSize(QSize(380, 440));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/icons/Icons/icon.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        preferences_window->setWindowIcon(icon);
        confirm_btn = new QPushButton(preferences_window);
        confirm_btn->setObjectName("confirm_btn");
        confirm_btn->setGeometry(QRect(90, 373, 201, 31));
        cancel_btn = new QPushButton(preferences_window);
        cancel_btn->setObjectName("cancel_btn");
        cancel_btn->setGeometry(QRect(90, 406, 201, 23));
        reset_to_default_btn = new QPushButton(preferences_window);
        reset_to_default_btn->setObjectName("reset_to_default_btn");
        reset_to_default_btn->setGeometry(QRect(320, 420, 61, 21));
        verticalLayoutWidget = new QWidget(preferences_window);
        verticalLayoutWidget->setObjectName("verticalLayoutWidget");
        verticalLayoutWidget->setGeometry(QRect(1, 10, 563, 361));
        verticalLayout = new QVBoxLayout(verticalLayoutWidget);
        verticalLayout->setSpacing(3);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        minimize_to_sidebar_box = new QCheckBox(verticalLayoutWidget);
        minimize_to_sidebar_box->setObjectName("minimize_to_sidebar_box");

        verticalLayout->addWidget(minimize_to_sidebar_box);

        compact_mode_cbox = new QCheckBox(verticalLayoutWidget);
        compact_mode_cbox->setObjectName("compact_mode_cbox");
        compact_mode_cbox->setEnabled(false);

        verticalLayout->addWidget(compact_mode_cbox);

        track_statistics_box = new QCheckBox(verticalLayoutWidget);
        track_statistics_box->setObjectName("track_statistics_box");
        track_statistics_box->setChecked(true);
        track_statistics_box->setTristate(false);

        verticalLayout->addWidget(track_statistics_box);

        drp_box = new QCheckBox(verticalLayoutWidget);
        drp_box->setObjectName("drp_box");
        drp_box->setEnabled(false);

        verticalLayout->addWidget(drp_box);

        check_for_updates_on_startup_box = new QCheckBox(verticalLayoutWidget);
        check_for_updates_on_startup_box->setObjectName("check_for_updates_on_startup_box");

        verticalLayout->addWidget(check_for_updates_on_startup_box);

        silent_update_box = new QCheckBox(verticalLayoutWidget);
        silent_update_box->setObjectName("silent_update_box");
        silent_update_box->setEnabled(false);

        verticalLayout->addWidget(silent_update_box);

        auto_create_backup_box = new QCheckBox(verticalLayoutWidget);
        auto_create_backup_box->setObjectName("auto_create_backup_box");

        verticalLayout->addWidget(auto_create_backup_box);

        auto_remove_backup_box = new QCheckBox(verticalLayoutWidget);
        auto_remove_backup_box->setObjectName("auto_remove_backup_box");

        verticalLayout->addWidget(auto_remove_backup_box);

        compact_mode_box = new QCheckBox(verticalLayoutWidget);
        compact_mode_box->setObjectName("compact_mode_box");

        verticalLayout->addWidget(compact_mode_box);

        compact_mode_always_on_top_box = new QCheckBox(verticalLayoutWidget);
        compact_mode_always_on_top_box->setObjectName("compact_mode_always_on_top_box");
        compact_mode_always_on_top_box->setEnabled(false);

        verticalLayout->addWidget(compact_mode_always_on_top_box);

        backup_days_widget = new QWidget(verticalLayoutWidget);
        backup_days_widget->setObjectName("backup_days_widget");
        sizePolicy.setHeightForWidth(backup_days_widget->sizePolicy().hasHeightForWidth());
        backup_days_widget->setSizePolicy(sizePolicy);
        backup_days_widget->setMinimumSize(QSize(370, 33));
        backup_days_widget->setMaximumSize(QSize(380, 16777215));
        horizontalLayoutWidget = new QWidget(backup_days_widget);
        horizontalLayoutWidget->setObjectName("horizontalLayoutWidget");
        horizontalLayoutWidget->setGeometry(QRect(0, 0, 371, 31));
        horizontalLayout = new QHBoxLayout(horizontalLayoutWidget);
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        label = new QLabel(horizontalLayoutWidget);
        label->setObjectName("label");

        horizontalLayout->addWidget(label);

        backup_age_spinb = new QSpinBox(horizontalLayoutWidget);
        backup_age_spinb->setObjectName("backup_age_spinb");
        backup_age_spinb->setMinimum(0);
        backup_age_spinb->setMaximum(3652);
        backup_age_spinb->setValue(30);
        backup_age_spinb->setDisplayIntegerBase(10);

        horizontalLayout->addWidget(backup_age_spinb);


        verticalLayout->addWidget(backup_days_widget);

        backup_location_widget = new QWidget(verticalLayoutWidget);
        backup_location_widget->setObjectName("backup_location_widget");
        sizePolicy.setHeightForWidth(backup_location_widget->sizePolicy().hasHeightForWidth());
        backup_location_widget->setSizePolicy(sizePolicy);
        backup_location_widget->setMinimumSize(QSize(370, 33));
        horizontalLayoutWidget_2 = new QWidget(backup_location_widget);
        horizontalLayoutWidget_2->setObjectName("horizontalLayoutWidget_2");
        horizontalLayoutWidget_2->setGeometry(QRect(0, 0, 362, 25));
        horizontalLayout_2 = new QHBoxLayout(horizontalLayoutWidget_2);
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        horizontalLayout_2->setContentsMargins(0, 0, 0, 0);
        label_2 = new QLabel(horizontalLayoutWidget_2);
        label_2->setObjectName("label_2");

        horizontalLayout_2->addWidget(label_2);

        backup_folder_path_box = new QLineEdit(horizontalLayoutWidget_2);
        backup_folder_path_box->setObjectName("backup_folder_path_box");

        horizontalLayout_2->addWidget(backup_folder_path_box);

        open_backup_folder_btn = new QPushButton(horizontalLayoutWidget_2);
        open_backup_folder_btn->setObjectName("open_backup_folder_btn");
        sizePolicy.setHeightForWidth(open_backup_folder_btn->sizePolicy().hasHeightForWidth());
        open_backup_folder_btn->setSizePolicy(sizePolicy);
        open_backup_folder_btn->setMinimumSize(QSize(45, 0));

        horizontalLayout_2->addWidget(open_backup_folder_btn);


        verticalLayout->addWidget(backup_location_widget);

        backup_location_widget_2 = new QWidget(verticalLayoutWidget);
        backup_location_widget_2->setObjectName("backup_location_widget_2");
        sizePolicy.setHeightForWidth(backup_location_widget_2->sizePolicy().hasHeightForWidth());
        backup_location_widget_2->setSizePolicy(sizePolicy);
        backup_location_widget_2->setMinimumSize(QSize(370, 33));
        horizontalLayoutWidget_3 = new QWidget(backup_location_widget_2);
        horizontalLayoutWidget_3->setObjectName("horizontalLayoutWidget_3");
        horizontalLayoutWidget_3->setGeometry(QRect(0, 0, 362, 25));
        horizontalLayout_3 = new QHBoxLayout(horizontalLayoutWidget_3);
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        horizontalLayout_3->setContentsMargins(0, 0, 0, 0);
        label_3 = new QLabel(horizontalLayoutWidget_3);
        label_3->setObjectName("label_3");

        horizontalLayout_3->addWidget(label_3);

        db_path_text = new QLineEdit(horizontalLayoutWidget_3);
        db_path_text->setObjectName("db_path_text");

        horizontalLayout_3->addWidget(db_path_text);

        db_path_btn = new QPushButton(horizontalLayoutWidget_3);
        db_path_btn->setObjectName("db_path_btn");
        sizePolicy.setHeightForWidth(db_path_btn->sizePolicy().hasHeightForWidth());
        db_path_btn->setSizePolicy(sizePolicy);
        db_path_btn->setMinimumSize(QSize(45, 0));

        horizontalLayout_3->addWidget(db_path_btn);


        verticalLayout->addWidget(backup_location_widget_2);


        retranslateUi(preferences_window);

        QMetaObject::connectSlotsByName(preferences_window);
    } // setupUi

    void retranslateUi(QWidget *preferences_window)
    {
        preferences_window->setWindowTitle(QCoreApplication::translate("preferences_window", "Options", nullptr));
        confirm_btn->setText(QCoreApplication::translate("preferences_window", "Confirm and exit", nullptr));
        cancel_btn->setText(QCoreApplication::translate("preferences_window", "Cancel", nullptr));
        reset_to_default_btn->setText(QCoreApplication::translate("preferences_window", "Reset", nullptr));
        minimize_to_sidebar_box->setText(QCoreApplication::translate("preferences_window", "Minimize sidebar", nullptr));
        compact_mode_cbox->setText(QCoreApplication::translate("preferences_window", "Compact mode", nullptr));
        track_statistics_box->setText(QCoreApplication::translate("preferences_window", "Track statistics", nullptr));
        drp_box->setText(QCoreApplication::translate("preferences_window", "Discord Rich Presence", nullptr));
        check_for_updates_on_startup_box->setText(QCoreApplication::translate("preferences_window", "Check for updates on startup", nullptr));
        silent_update_box->setText(QCoreApplication::translate("preferences_window", "Silently apply updates", nullptr));
        auto_create_backup_box->setText(QCoreApplication::translate("preferences_window", "Automatically create backups", nullptr));
        auto_remove_backup_box->setText(QCoreApplication::translate("preferences_window", "Automatically remove old backups", nullptr));
        compact_mode_box->setText(QCoreApplication::translate("preferences_window", "Compact mode", nullptr));
        compact_mode_always_on_top_box->setText(QCoreApplication::translate("preferences_window", "Compact mode always on top", nullptr));
        label->setText(QCoreApplication::translate("preferences_window", "Time until backup deletion (days):", nullptr));
        label_2->setText(QCoreApplication::translate("preferences_window", "Backup folder:", nullptr));
        open_backup_folder_btn->setText(QCoreApplication::translate("preferences_window", "Open folder", nullptr));
        label_3->setText(QCoreApplication::translate("preferences_window", "Database location:", nullptr));
        db_path_btn->setText(QCoreApplication::translate("preferences_window", "Choose", nullptr));
    } // retranslateUi

};

namespace Ui {
    class preferences_window: public Ui_preferences_window {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_PREFERENCES_WINDOW_H
