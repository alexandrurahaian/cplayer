#ifndef COMPACT_WINDOW_H
#define COMPACT_WINDOW_

#include <QMainWindow>
#include "vlc_handler.hpp"

class MainWindow;

namespace Ui {
class compact_window;
}

class compact_window : public QMainWindow
{
    Q_OBJECT

public:
    explicit compact_window(QWidget *parent = nullptr, vlc_player* vlc_handler = nullptr);
    ~compact_window();
    void update();

private:
    Ui::compact_window *ui;
    vlc_player* vlc_p;
};

#endif // COMPACT_WINDOW_H
