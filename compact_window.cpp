#include "compact_window.h"
#include "ui_compact_window.h"
#include "vlc_handler.hpp"
#include <QRandomGenerator>
#include <QMessageBox>
#include  <QTimer>

void compact_window::refresh_ui()
{
    if (!vlc_p) return;

    ui->shuffle_triggered_frame->setVisible(vlc_p->is_shuffled);

    if (!vlc_p->is_repeating_all && vlc_p->is_repeating_1) {
        ui->loop_stage_1->setVisible(true);
        ui->loop_stage_2->setVisible(false);
    } else if (vlc_p->is_repeating_all) {
        ui->loop_stage_1->setVisible(true);
        ui->loop_stage_2->setVisible(true);
    } else {
        ui->loop_stage_1->setVisible(false);
        ui->loop_stage_2->setVisible(false);
    }

    ui->song_album->setText(QString::fromStdString(vlc_p->ui_album));
    ui->song_artist->setText(QString::fromStdString(vlc_p->ui_artist));
    ui->song_title_display->setText(QString::fromStdString(vlc_p->ui_title));
    ui->play_count->setText(QString::number(vlc_p->current_track_plays) + " plays");
    ui->playback_speed_combo->setCurrentText(QString::number(vlc_p->selected_playback_speed) + 'x');
    if (vlc_p->opened_outside_playlist) ui->play_count->setText("- plays");
}

compact_window::compact_window(QWidget *parent, vlc_player* vlc_player, bool always_on_top) :
    QMainWindow(parent),
    ui(new Ui::compact_window)
{
    ui->setupUi(this);
    setWindowFlag(Qt::WindowStaysOnTopHint, always_on_top);
    if (always_on_top) raise();
    vlc_p = vlc_player;
    ui->shuffle_triggered_frame->setVisible(false);
    refresh_ui();

    m_marquee_timer = new QTimer(this);
    m_marquee_timer->setInterval(250);
    connect(m_marquee_timer, &QTimer::timeout, this, [this]() {
        if (!vlc_p || !vlc_p->current_track) return;

        const QString title = QString::fromStdString(vlc_p->current_track->get_track_data().title).trimmed();
        constexpr int visible_len = 46;
        if (title.length() < visible_len) {
            ui->song_title_display->setText(title);
            return;
        }

        const QString padded = QStringLiteral("    ") + title + QStringLiteral("    ");
        const int len = static_cast<int>(padded.length());
        QString window;
        window.reserve(visible_len);
        for (int i = 0; i < visible_len; ++i) {
            window += padded[(m_marquee_offset + i) % len];
        }
        m_marquee_offset = (m_marquee_offset + 1) % len;
        ui->song_title_display->setText(window);
    });
    m_marquee_timer->start();

    ui->volume_dial->setValue(vlc_p->selected_volume);
}

compact_window::~compact_window()
{
    delete ui;
}

void compact_window::on_volume_dial_valueChanged(int value)
{
    ui->volume_display->setText(QString::number(value) + '%');
    vlc_p->set_volume(value);

    update();
}

void compact_window::on_repeat_btn_clicked()
{
    if (!vlc_p) return;
    if (!vlc_p->is_repeating_all && vlc_p->is_repeating_1)
    {
        vlc_p->is_repeating_1 = false;
        vlc_p->is_repeating_all = true;

        ui->loop_stage_1->setVisible(true);
        ui->loop_stage_2->setVisible(true);
    }
    else if (vlc_p->is_repeating_all)
    {
        vlc_p->is_repeating_1 = false;
        vlc_p->is_repeating_all = false;

        ui->loop_stage_1->setVisible(false);
        ui->loop_stage_2->setVisible(false);
    }
    else if (!vlc_p->is_repeating_1)
    {
        vlc_p->is_repeating_1 = true;
        vlc_p->is_repeating_all = false;

        ui->loop_stage_1->setVisible(true);
        ui->loop_stage_2->setVisible(false);
    }
}

void compact_window::on_shuffle_btn_clicked()
{
    vlc_p->is_shuffled = !vlc_p->is_shuffled;

    std::string active_path;
    std::string active_title;

    if (vlc_p->current_track != nullptr)
    {
        const track_data& active_data = vlc_p->current_track->get_track_data();
        active_path = active_data.song_path;
        active_title = active_data.title;
    }
    if (vlc_p->is_shuffled)
    {
        if (vlc_p->loaded_tracks.size() <= 1) return;

        vlc_p->original_loaded_tracks = vlc_p->loaded_tracks;
        for (qsizetype i = vlc_p->loaded_tracks.size() - 1; i > 0; --i)
        {
            const qsizetype j = QRandomGenerator::global()->bounded(static_cast<int>(i + 1));
            std::swap(vlc_p->loaded_tracks[i], vlc_p->loaded_tracks[j]);
        }
    }
    else
    {
        if (!vlc_p->original_loaded_tracks.empty())
        {
            vlc_p->loaded_tracks = vlc_p->original_loaded_tracks;
            vlc_p->original_loaded_tracks.clear();
        }
    }

    vlc_p->current_track = nullptr;
    for (int row = 0; row < static_cast<int>(vlc_p->loaded_tracks.size()); ++row)
    {
        track& _track = vlc_p->loaded_tracks[row];
        const track_data& data = _track.get_track_data();

        if (!active_path.empty() && data.song_path == active_path && data.title == active_title)
            vlc_p->current_track = &_track;
    }

    ui->shuffle_triggered_frame->setVisible(vlc_p->is_shuffled);
}

void compact_window::on_pause_play_btn_clicked()
{
    if (!vlc_p) return;
    if (vlc_p->current_track == nullptr)
    {
        if (vlc_p->loaded_tracks.empty())
            return;

        vlc_p->user_wants_paused = false;
        on_skip_btn_clicked();
        return;
    }

    vlc_p->user_wants_paused = !vlc_p->user_wants_paused;
    vlc_p->toggle_pause();

    if (!vlc_p->user_wants_paused)
    {
        vlc_p->increment_play();
        if (vlc_p->stat_handler)
            vlc_p->stat_handler->begin_tracking_listening_time();
    }
    else
    {
        if (vlc_p->stat_handler)
            vlc_p->stat_handler->stop_tracking_listening_time();
    }

    refresh_ui();
}

void compact_window::on_stop_btn_clicked()
{
    if (!vlc_p) return;
    vlc_p->user_wants_paused = true;
    vlc_p->stop();
    if (vlc_p->stat_handler)
        vlc_p->stat_handler->stop_tracking_listening_time();
    refresh_ui();
}

void compact_window::on_skip_btn_clicked()
{
    if (!vlc_p || vlc_p->loaded_tracks.empty()) return;

    const skip_prev_item it = vlc_p->skip();
    if (it.id == -1) return;

    const track_data& data = it._track.get_track_data();
    vlc_p->ui_title = data.title;
    vlc_p->ui_artist = data.artist;
    vlc_p->ui_album = data.album;
    vlc_p->current_track_plays = data.track_plays;
    refresh_ui();
}

void compact_window::on_prev_btn_clicked()
{
    if (!vlc_p || vlc_p->loaded_tracks.empty()) return;

    const skip_prev_item it = vlc_p->prev();
    if (it.id == -1) return;

    const track_data& data = it._track.get_track_data();
    vlc_p->ui_title = data.title;
    vlc_p->ui_artist = data.artist;
    vlc_p->ui_album = data.album;
    vlc_p->current_track_plays = data.track_plays;
    refresh_ui();
}
void compact_window::on_playback_speed_combo_currentIndexChanged(int index)
{
    vlc_p->selected_playback_speed = std::stof(ui->playback_speed_combo->currentText().mid(0, 4).toStdString());
    vlc_p->set_playback_speed(vlc_p->selected_playback_speed);
}

