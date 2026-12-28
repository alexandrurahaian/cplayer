#ifndef PREFERENCES_WINDOW_H
#define PREFERENCES_WINDOW_H

#include <QWidget>
#include "main_window.h"

namespace Ui {
class preferences_window;
}

class preferences_window : public QWidget
{
    Q_OBJECT

public:
    explicit preferences_window(MainWindow *parent = nullptr);
    ~preferences_window();

private slots:
    void on_confirm_btn_clicked();

    void on_cancel_btn_clicked();

    void on_reset_to_default_btn_clicked();

    void on_auto_remove_backup_box_toggled(bool checked);

    void on_db_path_btn_clicked();

    void on_open_backup_folder_btn_clicked();

    void on_compact_mode_box_toggled(bool checked);

private:
    Ui::preferences_window *ui;
    void setupCheckboxes();
};

#endif // PREFERENCES_WINDOW_H
