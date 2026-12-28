#include "statistics_window.h"
#include "ui_statistics_window.h"
#include "statistics_handler.hpp"
#include "database_handler.hpp"

namespace
{
double convert_ms(long long ms_time, int unit_c = 1)
{
    const double value_ms = static_cast<double>(ms_time);

    switch (unit_c)
    {
    case 0:
        return value_ms / 1000.0; // seconds
    case 1:
        return value_ms / (1000.0 * 60.0); // minutes
    case 2:
        return value_ms / (1000.0 * 60.0 * 60.0); // hours
    case 3:
        return value_ms / (1000.0 * 60.0 * 60.0 * 24.0); // days
    case 4:
        return value_ms / (1000.0 * 60.0 * 60.0 * 24.0 * 30.417); // months
    case 5:
        return value_ms / (1000.0 * 60.0 * 60.0 * 24.0 * 30.417 * 12.0); // years
    default:
        return value_ms / (1000.0 * 60.0); // minutes
    }
}

QString format_two_digits(int value)
{
    return QStringLiteral("%1").arg(value, 2, 10, QLatin1Char('0'));
}
}

void statistics_window::setupDisplay(statistics_handler *handler)
{
    if (handler == nullptr)
    {
        return;
    }

    const statistics stats = handler->get_current_statistics();
    const int unit = ui->unit_combo->currentIndex();

    const double c_total_listen_time = convert_ms(stats.total_listening_time, unit);
    const double c_highest_session_time = convert_ms(stats.highest_session_time, unit);
    const double c_most_active_day_time = convert_ms(stats.most_active_day_time, unit);
    const double c_current_session_time = convert_ms(stats.current_session, unit);
    qDebug() << "UI stats ms:" << stats.total_listening_time
             << "DB stats ms:" << get_statistics().total_listening_time;
    ui->current_session_time->setText(QString::number(c_current_session_time, 'f', 2));
    ui->total_listening_time->setText(QString::number(c_total_listen_time, 'f', 2));
    ui->highest_session_time->setText(QString::number(c_highest_session_time, 'f', 2));
    ui->most_active_day_listen_time->setText(QString::number(c_most_active_day_time, 'f', 2));

    const QString install_date_str =
        format_two_digits(stats.install_day) + QLatin1Char('/') +
        format_two_digits(stats.install_month) + QLatin1Char('/') +
        QString::number(stats.install_year);

    ui->install_date->setText(install_date_str);
    ui->highest_session_date->setText(QString::fromStdString(stats.highest_session_date));
    ui->most_active_day->setText(QString::fromStdString(stats.most_active_day));
    ui->total_playlists->setText(QString::number(stats.total_playlists));
    ui->total_tracks_in_playlists->setText(QString::number(stats.total_tracks_in_playlists));
    ui->total_tracks->setText(QString::number(stats.total_tracks));
    ui->most_listened_song_artist->setText(QString::fromStdString(stats.most_listened_song_artist));
    ui->most_listened_song_plays->setText(QString::number(stats.most_listened_song_plays));
    ui->most_listened_song_title->setText(QString::fromStdString(stats.most_listened_song_title));
    ui->total_listened_tracks->setText(QString::number(stats.total_listened_tracks));
}

statistics_window::statistics_window(QWidget *parent, statistics_handler *handler)
    : QWidget(parent)
    , ui(new Ui::statistics_window)
    , m_handler(handler)
{
    ui->setupUi(this);
    setWindowFlags(Qt::Window);
    setWindowFlag(Qt::CustomizeWindowHint, true);
    setWindowFlag(Qt::WindowMaximizeButtonHint, false);
    connect(ui->unit_combo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, [this](int) { setupDisplay(m_handler); });

    setupDisplay(m_handler);
}

statistics_window::~statistics_window()
{
    delete ui;
    ui = nullptr;
}

void statistics_window::on_refresh_btn_clicked()
{
    setupDisplay(m_handler);
}