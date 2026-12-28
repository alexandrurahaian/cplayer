#include "compact_window.h"
#include "ui_compact_window.h"
#include "vlc_handler.hpp"

void compact_window::update()
{
    if (!vlc_p) return;
    if (!vlc_p->is_repeating_all && vlc_p->is_repeating_1)
    {
        ui->loop_stage_1->setVisible(true);
        ui->loop_stage_2->setVisible(true);
    }
    else if (vlc_p->is_repeating_all)
    {
        ui->loop_stage_1->setVisible(false);
        ui->loop_stage_2->setVisible(false);
    }
    else if (!vlc_p->is_repeating_1)
    {

        ui->loop_stage_1->setVisible(true);
        ui->loop_stage_2->setVisible(false);
    }

    if (vlc_p->is_muted()) ui->volume_dial->setValue(0);
    else ui->volume_dial->setValue(vlc_p->get_volume());

    ui->song_album->setText(QString::fromStdString(vlc_p->ui_album));
    ui->song_artist->setText(QString::fromStdString(vlc_p->ui_artist));
    ui->song_title_display->setText(QString::fromStdString(vlc_p->ui_title));
}

compact_window::compact_window(QWidget *parent, vlc_player* vlc_player) :
    QMainWindow(parent),
    ui(new Ui::compact_window)
{
    ui->setupUi(this);
    vlc_p = vlc_player;
    update();
}

compact_window::~compact_window()
{
    delete ui;
}

void compact_window::on_volume_dial_valueChanged(int value)
{
    ui->volume_display->setText(QString::number(value) + '%');
    vlc_p->set_volume(value);
}

