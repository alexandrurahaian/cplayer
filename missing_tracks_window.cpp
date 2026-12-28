#include "missing_tracks_window.h"
#include "ui_missing_tracks_window.h"
#include <string>
#include <vector>

missing_tracks_window::missing_tracks_window(QWidget *parent, std::string playlist_name, std::vector<std::string> tracks)
    : QWidget(parent)
    , ui(new Ui::missing_tracks_window)
{
    ui->setupUi(this);
    setAttribute(Qt::WA_StyledBackground, true);
    if (playlist_name.empty())
        ui->playlist_found_label->setVisible(false);
    else ui->playlist_found_label->setText("found in playlist: " + QString::fromStdString(playlist_name));

    int count = 0;
    for (const std::string& t : tracks)
    {
        ui->list->addItem(QString::fromStdString(t));
        count++;
    }

    ui->missing_count->setText(QString::number(count) + " missing");
}

missing_tracks_window::~missing_tracks_window()
{
    delete ui;
}

void missing_tracks_window::on_close_btn_clicked()
{
    this->close();
}

