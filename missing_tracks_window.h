#ifndef MISSING_TRACKS_WINDOW_H
#define MISSING_TRACKS_WINDOW_H

#include <QWidget>
#include <string>

namespace Ui {
class missing_tracks_window;
}

class missing_tracks_window : public QWidget
{
    Q_OBJECT

public:
    explicit missing_tracks_window(QWidget *parent = nullptr, std::string playlist_name = "", std::vector<std::string> tracks = {});
    ~missing_tracks_window();

private slots:
    void on_close_btn_clicked();

private:
    Ui::missing_tracks_window *ui;
};

#endif // MISSING_TRACKS_WINDOW_H
