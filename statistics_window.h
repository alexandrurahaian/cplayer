#ifndef STATISTICS_WINDOW_H
#define STATISTICS_WINDOW_H

#include <QWidget>
#include "statistics_handler.hpp"

namespace Ui {
class statistics_window;
}

class statistics_window : public QWidget
{
    Q_OBJECT

public:
    explicit statistics_window(QWidget *parent = nullptr, statistics_handler *handler = nullptr);
    ~statistics_window();

private slots:
    void on_refresh_btn_clicked();

private:
    Ui::statistics_window *ui;
    statistics_handler *m_handler;
    void setupDisplay(statistics_handler *handler);
};

#endif // STATISTICS_WINDOW_H
