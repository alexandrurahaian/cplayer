#include "help_window.h"
#include "ui_help_window.h"
#include "versions.h"
#include "network_handler.hpp"
#include "database_handler.hpp"

void help_window::init_versions()
{
    auto a = [](const char* n)
    {
        return QString::fromStdString(n);
    };

    ui->vlc_version->setText(a(VLC_VERSION));
    ui->sqlite_version->setText(a(SQLITE_VERSION));
    ui->cpp_version->setText("C++" + a(CPP_VERSION));
    ui->qt_version->setText(a(APP_QT_VERSION));
    ui->version_info->setText("cplayer version: " + a(CPLAYER_VERSION));
    ui->version_info_2->setText("latest version: " + QString::fromStdString(NEWEST_CPLAYER_VERSION));

    if (CPLAYER_VERSION == NEWEST_CPLAYER_VERSION)
        ui->version_info->setStyleSheet("color: rgb(0, 150, 0)");
    else ui->version_info->setStyleSheet("color: rgb(255, 140, 0)");
}

help_window::help_window(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::help_window)
{
    ui->setupUi(this);
    ui->credits_frame->setVisible(false);
    ui->db_path_debug->setVisible(false);
    ui->db_path_debug->setText(QString::fromStdString(get_db_path()));
    init_versions();
}

help_window::~help_window()
{
    delete ui;
}

void help_window::on_credits_btn_clicked()
{
    if (ui->credits_frame->isVisible())
    {
        ui->credits_btn->setText("View credits");
        ui->credits_frame->setVisible(false);
        ui->versions_frame->setVisible(true);
    }
    else
    {
        ui->credits_btn->setText("Hide credits");
        ui->credits_frame->setVisible(true);
        ui->versions_frame->setVisible(false);
    }
}


void help_window::on_check_latest_ver_btn_clicked()
{
    ui->check_latest_ver_btn->setText("Checking...");
    ui->check_latest_ver_btn->setEnabled(false);
    get_latest_version_nr(this, [this](std::string new_ver) {
    ui->version_info_2->setText("latest version: " + QString::fromStdString(new_ver));
        if (CPLAYER_VERSION != new_ver)
        {
            NEWEST_CPLAYER_VERSION = std::move(new_ver);
            ui->version_info->setStyleSheet("color: rgb(255, 140, 0)");
        }
        else ui->version_info->setStyleSheet("color: rgb(0, 150, 0)");

        ui->check_latest_ver_btn->setText("Check");
        ui->check_latest_ver_btn->setEnabled(true);
    });
}


void help_window::on_debug_info_btn_clicked()
{
    if (ui->db_path_debug->isVisible())
    {
        ui->db_path_debug->setVisible(false);
        ui->debug_info_btn->setText("View DB location");
    }
    else
    {
        ui->db_path_debug->setVisible(true);
        ui->debug_info_btn->setText("Hide DB location");
    }
}

