#include "compact_window.h"
#include "ui_compact_window.h"
#include "vlc_handler.hpp"

void compact_window::update()
{
    if (!vlc_p) return;
    if (vlc_p->is_repeating_1 && !vlc_p->is_repeating_all)
    {
        ui->loop_stage_1->setVisible(true);
        ui->loop_stage_2->setVisible(true);
    }
    else if (vlc_p->is_repeating_all)
    {
        ui->loop_stage_1->setVisible(false);
        ui->loop_stage_2->setVisible(false);
    }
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
