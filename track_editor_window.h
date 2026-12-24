#ifndef TRACK_EDITOR_WINDOW_H
#define TRACK_EDITOR_WINDOW_H

#include <QStandardItemModel>
#include <QMainWindow>

namespace Ui {
class TrackEditor;
}

class TrackEditor : public QMainWindow
{
    Q_OBJECT

public:
    explicit TrackEditor(QWidget *parent = nullptr);
    ~TrackEditor();

private slots:
    void on_delete_selected_btn_clicked();

    void on_undo_changes_btn_clicked();

    void on_save_btn_clicked();

    void on_view_album_art_clicked();

    void on_tracks_view_clicked(const QModelIndex &index);

    void on_start_edit_btn_clicked();

    void on_apply_changes_btn_clicked();

private:
    Ui::TrackEditor *ui;
    QStandardItemModel *model;
};

#endif // TRACK_EDITOR_WINDOW_H
