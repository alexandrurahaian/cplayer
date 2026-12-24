#include "playlist_select_window.h"
#include "ui_playlist_select_window.h"

#include "playlist.hpp"
#include "database_handler.hpp"

#include <vector>
#include <QMessageBox>


playlist_select_window::playlist_select_window(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::playlist_select_window)
{
    ui->setupUi(this);
    playlists = std::move(get_playlists());

    int index = 0;
    for (const playlist& p_list : playlists)
    {
        ui->selected_combo->addItem(QString::fromStdString(p_list.p_name()), index);
        index++;
    }

    ui->selected_combo->setCurrentIndex(0);
}

playlist_select_window::~playlist_select_window()
{
    delete ui;
}

void playlist_select_window::on_load_btn_clicked()
{
    int selected_index = ui->selected_combo->currentIndex();
    playlist selected_plist;
    try
    {
        selected_plist = playlists.at(selected_index);
    }
    catch (const std::out_of_range& e)
    {
        QMessageBox box(this);
        box.setInformativeText("Invalid selected index: " + QString::fromStdString(std::to_string(selected_index)) + " (Out of range = " + QString::fromStdString(std::to_string(selected_index)) + ")");
        box.setText("Out of range");
        box.setIcon(QMessageBox::Critical);
        box.setStandardButtons(QMessageBox::Ok);
        box.setDefaultButton(QMessageBox::Ok);
        box.exec();
        return;
    }

    selected_playlist = std::move(selected_plist);
    accept();
}


void playlist_select_window::on_cancel_btn_clicked()
{
    this->close();
}

