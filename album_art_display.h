#ifndef ALBUM_ART_DISPLAY_H
#define ALBUM_ART_DISPLAY_H

#include <QWidget>

namespace Ui {
class AlbumArtDisplay;
}

class album_art_display : public QWidget
{
    Q_OBJECT

public:
    explicit album_art_display(QWidget *parent = nullptr);
    ~album_art_display();

private slots:
    void on_close_btn_clicked();

private:
    Ui::AlbumArtDisplay *ui;
};

#endif // ALBUM_ART_DISPLAY_H
