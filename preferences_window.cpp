#include "preferences_window.h"
#include "ui_preferences_window.h"
#include "main_window.h"
#include "database_handler.hpp"
#include <QMessageBox>
#include <filesystem>
#include <QFileDialog>
#include <QSettings>
#include <QStandardPaths>
#include "backup_handler.h"

namespace {
MainWindow* mother;
saved_settings g_settings;
} // namespace

void preferences_window::setupCheckboxes()
{
    ui->auto_create_backup_box->setChecked(g_settings.auto_create_backup);
    ui->auto_remove_backup_box->setChecked(g_settings.auto_remove_old_backups);
    ui->backup_days_widget->setVisible(g_settings.auto_remove_old_backups);
    ui->check_for_updates_on_startup_box->setChecked(g_settings.check_for_updates_on_startup);
    ui->drp_box->setChecked(g_settings.discord_rich_presence);
    ui->minimize_to_sidebar_box->setChecked(g_settings.sidebar_minimized);
    ui->silent_update_box->setChecked(g_settings.silent_update);
    ui->track_statistics_box->setChecked(g_settings.track_statistics);
    ui->backup_folder_path_box->setText(QString::fromStdString(g_settings.backup_dir_path));
    ui->backup_age_spinb->setValue(g_settings.backup_remove_time);
    ui->db_path_text->setText(QString::fromStdString(get_db_path()));
    if (mother)
    {
        ui->compact_mode_box->setChecked(mother->is_compact_mode);
        if (mother->is_compact_mode)
            ui->compact_mode_always_on_top_box->setChecked(mother->is_compact_mode);
    }
}

preferences_window::preferences_window(MainWindow *parent)
    : QWidget(parent)
    , ui(new Ui::preferences_window)
{
    ui->setupUi(this);
    g_settings = get_settings();
    setupCheckboxes();
    mother = parent;
}

preferences_window::~preferences_window()
{
    if (mother)
    {
        mother->is_compact_mode = ui->compact_mode_box->isChecked();
        mother->compact_always_on_top = ui->compact_mode_always_on_top_box->isChecked();
        mother->handle_compact_mode();
    }

    mother = nullptr;
    delete ui;
}

void preferences_window::on_confirm_btn_clicked()
{
    QMessageBox confirm(this);
    confirm.setInformativeText("Are you sure you wish to save changes?");
    confirm.setText("Saving changes...");
    confirm.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);
    confirm.setDefaultButton(QMessageBox::Cancel);
    confirm.setIcon(QMessageBox::Question);
    if (confirm.exec() != QMessageBox::Ok) return;

    QString chosenPath = ui->backup_folder_path_box->text().trimmed();
    QFileInfo info(chosenPath);

    if (chosenPath.isEmpty() || !info.exists() || !info.isDir() || !std::filesystem::exists(chosenPath.toStdString()))
    {
        QMessageBox er(this);
        er.setInformativeText(chosenPath + " does not exist! Continuing will prompt you to select a valid folder! Continue?");
        er.setText("Directory does not exist!");
        er.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);
        er.setDefaultButton(QMessageBox::Cancel);
        er.setIcon(QMessageBox::Question);
        if (er.exec() != QMessageBox::Ok)
        {
            setupCheckboxes();
            return;
        }

        QFileDialog dialog(this, "Select a valid directory to save your backups to...");
        dialog.setFileMode(QFileDialog::Directory);
        dialog.setOption(QFileDialog::ShowDirsOnly, true);
        dialog.setAcceptMode(QFileDialog::AcceptOpen);

        if (dialog.exec() != QDialog::Accepted || dialog.selectedFiles().isEmpty())
        {
            setupCheckboxes();
            return;
        }

        chosenPath = QDir::toNativeSeparators(dialog.selectedFiles().first());
        QFileInfo pickedInfo(chosenPath);
        if (chosenPath.isEmpty() || !pickedInfo.exists() || !pickedInfo.isDir())
        {
            QMessageBox::warning(this, "Invalid Folder", "Selected path is not a valid directory.");
            setupCheckboxes();
            return;
        }

        ui->backup_folder_path_box->setText(chosenPath);
    }

    g_settings.auto_create_backup = ui->auto_create_backup_box->isChecked();
    g_settings.auto_remove_old_backups = ui->auto_remove_backup_box->isChecked();
    g_settings.backup_dir_path = chosenPath.toStdString();
    g_settings.check_for_updates_on_startup = ui->check_for_updates_on_startup_box->isChecked();
    g_settings.discord_rich_presence = ui->drp_box->isChecked();
    g_settings.sidebar_minimized = ui->minimize_to_sidebar_box->isChecked();
    g_settings.track_statistics = ui->track_statistics_box->isChecked();
    g_settings.silent_update = ui->silent_update_box->isChecked();

    if (ui->backup_days_widget->isVisible() && ui->auto_remove_backup_box->isChecked())
        g_settings.backup_remove_time = ui->backup_age_spinb->value();

    if (g_settings.auto_create_backup)
        create_automatic_backup(g_settings.backup_dir_path);

    if (!save_settings(g_settings))
    {
        QMessageBox box(this);
        box.setInformativeText("Failed to save settings!");
        box.setText("Failed to save settings!");
        box.setStandardButtons(QMessageBox::Ok);
        box.setDefaultButton(QMessageBox::Ok);
        box.setIcon(QMessageBox::Critical);
        box.exec();
        return;
    }
    this->close();
}

void preferences_window::on_cancel_btn_clicked()
{
    QMessageBox confirm(this);
    confirm.setInformativeText("Are you sure you wish to cancel? All changes will be lost!");
    confirm.setText("Cancelling...");
    confirm.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);
    confirm.setDefaultButton(QMessageBox::Cancel);
    confirm.setIcon(QMessageBox::Question);
    if (confirm.exec() != QMessageBox::Ok) return;
    this->close();
}

void preferences_window::on_reset_to_default_btn_clicked()
{
    QMessageBox confirm(this);
    confirm.setInformativeText("Are you sure you want to reset all settings? This cannot be undone without a valid backup!");
    confirm.setText("Resetting to default...");
    confirm.setIcon(QMessageBox::Warning);
    confirm.setStandardButtons(QMessageBox::Yes | QMessageBox::Cancel);
    confirm.setDefaultButton(QMessageBox::Cancel);
    if (confirm.exec() != QMessageBox::Yes) return;

    const std::string backup_dir = ui->backup_folder_path_box->text().trimmed().isEmpty()
                                       ? g_settings.backup_dir_path
                                       : QDir::toNativeSeparators(ui->backup_folder_path_box->text().trimmed()).toStdString();

    g_settings = {};
    g_settings.backup_dir_path = backup_dir;
    bool success = save_settings(g_settings);
    if (!success)
    {
        QMessageBox box(this);
        box.setInformativeText("Failed to save settings!");
        box.setText("Failed to save settings!");
        box.setStandardButtons(QMessageBox::Ok);
        box.setDefaultButton(QMessageBox::Ok);
        box.setIcon(QMessageBox::Critical);
        box.exec();
        return;
    }
    setupCheckboxes();
    QMessageBox reset(this);
    reset.setInformativeText("All settings were successfully reset to their defaults.");
    reset.setText("Settings reset successful");
    reset.setIcon(QMessageBox::Information);
    reset.setStandardButtons(QMessageBox::Ok);
    reset.setDefaultButton(QMessageBox::Ok);
    reset.exec();

    if (mother)
    {
        mother->is_compact_mode = false;
        mother->compact_always_on_top = false;
        mother->handle_compact_mode();
    }
}

void preferences_window::on_auto_remove_backup_box_toggled(bool checked)
{
    Q_UNUSED(checked);
    ui->backup_days_widget->setVisible(ui->auto_remove_backup_box->isChecked());
}

void preferences_window::on_db_path_btn_clicked()
{
    QMessageBox choiceBox(this);
    choiceBox.setWindowTitle(tr("Database Location"));
    choiceBox.setText(tr("How would you like to change the database location?"));
    choiceBox.setInformativeText(
        tr("Open an existing database file to switch to it, or create a new database file.")
        );
    choiceBox.setIcon(QMessageBox::Question);

    QPushButton *openBtn = choiceBox.addButton(tr("Open Existing..."), QMessageBox::AcceptRole);
    QPushButton *createBtn = choiceBox.addButton(tr("Create New..."), QMessageBox::ActionRole);
    choiceBox.addButton(QMessageBox::Cancel);
    choiceBox.setDefaultButton(openBtn);

    choiceBox.exec();

    QAbstractButton *clicked = choiceBox.clickedButton();
    if (!clicked || clicked == choiceBox.button(QMessageBox::Cancel))
        return;

    const bool openingExisting = (clicked == openBtn);

    if (!openingExisting)
    {
        QMessageBox mbox(this);
        mbox.setInformativeText(
            "WARNING! CREATING A NEW DATABASE AT A NEW LOCATION WILL PERMANENTLY REMOVE YOUR OLD DATABASE FILE! "
            "PLEASE ENSURE YOU HAVE A BACKUP READY BEFORE CONTINUING! (CONTINUE ?)"
            );
        mbox.setText("CHANGING DATABASE LOCATION");
        mbox.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);
        mbox.setDefaultButton(QMessageBox::Cancel);
        mbox.setIcon(QMessageBox::Warning);
        if (mbox.exec() != QMessageBox::Ok)
            return;
    }

    const QString defaultDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(defaultDir);
    const QString filter = QObject::tr("SQLite Database (*.sqlite *.db);;All Files (*)");

    const QString chosenPath = openingExisting
                                   ? QFileDialog::getOpenFileName(
                                         this,
                                         QObject::tr("Open Existing Database"),
                                         defaultDir,
                                         filter
                                         )
                                   : QFileDialog::getSaveFileName(
                                         this,
                                         QObject::tr("Create New Database"),
                                         QDir(defaultDir).filePath(QStringLiteral("music_library.sqlite")),
                                         filter
                                         );

    if (chosenPath.isEmpty())
        return;

    const QString cleanPath = QDir::cleanPath(chosenPath);
    const std::string old_path = get_db_path();

    if (!openingExisting)
    {
        try
        {
            if (!old_path.empty() && cleanPath.toStdString() != old_path && std::filesystem::exists(old_path))
                std::filesystem::remove(old_path);
        }
        catch (const std::filesystem::filesystem_error&)
        {
            QMessageBox::warning(
                this,
                "Failed to remove old database!",
                "Could not remove old database, old one will be kept!"
                );
            return;
        }
    }

    ui->db_path_text->setText(cleanPath);
    set_db_name(cleanPath.toStdString());
    initialise();

    QSettings q_settings;
    q_settings.setValue(QStringLiteral("db/path"), cleanPath);
    q_settings.sync();
}

void preferences_window::on_open_backup_folder_btn_clicked()
{
    QString chosenPath;

    QFileDialog dialog(this, "Select a valid directory to save your backups to...");
    dialog.setFileMode(QFileDialog::Directory);
    dialog.setOption(QFileDialog::ShowDirsOnly, true);
    dialog.setAcceptMode(QFileDialog::AcceptOpen);

    if (dialog.exec() != QDialog::Accepted || dialog.selectedFiles().isEmpty())
    {
        setupCheckboxes();
        return;
    }

    chosenPath = QDir::toNativeSeparators(dialog.selectedFiles().first());
    QFileInfo pickedInfo(chosenPath);
    if (chosenPath.isEmpty() || !pickedInfo.exists() || !pickedInfo.isDir())
    {
        QMessageBox::warning(this, "Invalid Folder", "Selected path is not a valid directory.");
        setupCheckboxes();
        return;
    }

    ui->backup_folder_path_box->setText(chosenPath);
}
void preferences_window::on_compact_mode_box_toggled(bool checked)
{
    ui->compact_mode_always_on_top_box->setEnabled(checked);
}