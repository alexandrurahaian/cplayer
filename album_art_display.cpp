#include "album_art_display.h"
#include "ui_album_art_display.h"

album_art_display::album_art_display(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::AlbumArtDisplay)
{
    ui->setupUi(this);
}

album_art_display::~album_art_display()
{
    delete ui;
}

void album_art_display::on_close_btn_clicked()
{
    this->close();
}