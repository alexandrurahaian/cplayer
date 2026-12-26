#ifndef HELP_WINDOW_H
#define HELP_WINDOW_H

#include <QWidget>

namespace Ui {
class help_window;
}

class help_window : public QWidget
{
    Q_OBJECT

public:
    explicit help_window(QWidget *parent = nullptr);
    ~help_window();

private slots:
    void on_credits_btn_clicked();

    void on_check_latest_ver_btn_clicked();

    void on_debug_info_btn_clicked();

private:
    Ui::help_window *ui;
    void init_versions();
};

#endif // HELP_WINDOW_H
