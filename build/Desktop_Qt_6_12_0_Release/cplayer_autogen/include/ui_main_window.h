/********************************************************************************
** Form generated from reading UI file 'main_window.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAIN_WINDOW_H
#define UI_MAIN_WINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDial>
#include <QtWidgets/QFrame>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListView>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QProgressBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSlider>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QAction *actionPlaylists;
    QAction *actionOptions;
    QAction *open_folder;
    QAction *open_files;
    QAction *actioncurrent_queue;
    QAction *actionplaylist;
    QAction *quit_mbtn;
    QAction *actionPlay_Pause;
    QAction *actionStop;
    QAction *actionNext_track;
    QAction *actionPrevious_Track;
    QAction *actionShuffle;
    QAction *actionall;
    QAction *actioncurrent;
    QAction *view_statistics;
    QAction *view_playlists_mbtn;
    QAction *edit_playlists;
    QAction *edit_preferences;
    QAction *edit_tracks;
    QAction *add_tracks;
    QAction *play_from_playlist;
    QAction *new_playlist;
    QAction *clear_opened_mbtn;
    QAction *create_backup_mbtn;
    QAction *import_backup_mbtn;
    QAction *create_statistics_backup_mbtn;
    QAction *create_track_backup_mbtn;
    QAction *create_playlist_backup_mbtn;
    QAction *create_settings_backup_mbtn;
    QAction *actionNone;
    QAction *help_mbtn;
    QAction *open_bkp_folder_mbtn;
    QAction *start_compact_mode_mbtn;
    QWidget *centralwidget;
    QLabel *label_3;
    QComboBox *playback_speed_combo;
    QLabel *label_4;
    QLabel *media_plays;
    QProgressBar *volume_bar;
    QDial *volume_dial;
    QListView *sidebar_list;
    QLineEdit *search_line_edit;
    QPushButton *search_btn;
    QPushButton *playlist_display_btn;
    QLabel *search_result_status;
    QFrame *frame;
    QSlider *seek_slider;
    QLabel *total_track_length;
    QLabel *artist_box;
    QWidget *horizontalLayoutWidget;
    QHBoxLayout *horizontalLayout_2;
    QPushButton *prev_btn;
    QPushButton *stop_btn;
    QPushButton *pause_play_btn;
    QPushButton *skip_btn;
    QPushButton *shuffle_btn;
    QPushButton *repeat_btn;
    QLabel *current_track_pos;
    QLabel *player_status_display;
    QLineEdit *title_box;
    QFrame *shuffle_status_display;
    QFrame *loop_status_display;
    QFrame *loop_status_display2;
    QPushButton *mute_unmute_btn;
    QMenuBar *menubar;
    QMenu *menuFile;
    QMenu *menuPlayback;
    QMenu *menuRepeat;
    QMenu *menuView;
    QMenu *menuEdit_playlists;
    QMenu *menuBackups;
    QMenu *helpMenu;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1150, 320);
        MainWindow->setMinimumSize(QSize(770, 320));
        MainWindow->setMaximumSize(QSize(1150, 320));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/icons/Icons/icon.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        MainWindow->setWindowIcon(icon);
        actionPlaylists = new QAction(MainWindow);
        actionPlaylists->setObjectName("actionPlaylists");
        actionOptions = new QAction(MainWindow);
        actionOptions->setObjectName("actionOptions");
        open_folder = new QAction(MainWindow);
        open_folder->setObjectName("open_folder");
        open_files = new QAction(MainWindow);
        open_files->setObjectName("open_files");
        actioncurrent_queue = new QAction(MainWindow);
        actioncurrent_queue->setObjectName("actioncurrent_queue");
        actionplaylist = new QAction(MainWindow);
        actionplaylist->setObjectName("actionplaylist");
        quit_mbtn = new QAction(MainWindow);
        quit_mbtn->setObjectName("quit_mbtn");
        actionPlay_Pause = new QAction(MainWindow);
        actionPlay_Pause->setObjectName("actionPlay_Pause");
        actionStop = new QAction(MainWindow);
        actionStop->setObjectName("actionStop");
        actionNext_track = new QAction(MainWindow);
        actionNext_track->setObjectName("actionNext_track");
        actionPrevious_Track = new QAction(MainWindow);
        actionPrevious_Track->setObjectName("actionPrevious_Track");
        actionShuffle = new QAction(MainWindow);
        actionShuffle->setObjectName("actionShuffle");
        actionall = new QAction(MainWindow);
        actionall->setObjectName("actionall");
        actioncurrent = new QAction(MainWindow);
        actioncurrent->setObjectName("actioncurrent");
        view_statistics = new QAction(MainWindow);
        view_statistics->setObjectName("view_statistics");
        view_playlists_mbtn = new QAction(MainWindow);
        view_playlists_mbtn->setObjectName("view_playlists_mbtn");
        edit_playlists = new QAction(MainWindow);
        edit_playlists->setObjectName("edit_playlists");
        edit_preferences = new QAction(MainWindow);
        edit_preferences->setObjectName("edit_preferences");
        edit_tracks = new QAction(MainWindow);
        edit_tracks->setObjectName("edit_tracks");
        add_tracks = new QAction(MainWindow);
        add_tracks->setObjectName("add_tracks");
        play_from_playlist = new QAction(MainWindow);
        play_from_playlist->setObjectName("play_from_playlist");
        new_playlist = new QAction(MainWindow);
        new_playlist->setObjectName("new_playlist");
        clear_opened_mbtn = new QAction(MainWindow);
        clear_opened_mbtn->setObjectName("clear_opened_mbtn");
        create_backup_mbtn = new QAction(MainWindow);
        create_backup_mbtn->setObjectName("create_backup_mbtn");
        import_backup_mbtn = new QAction(MainWindow);
        import_backup_mbtn->setObjectName("import_backup_mbtn");
        create_statistics_backup_mbtn = new QAction(MainWindow);
        create_statistics_backup_mbtn->setObjectName("create_statistics_backup_mbtn");
        create_track_backup_mbtn = new QAction(MainWindow);
        create_track_backup_mbtn->setObjectName("create_track_backup_mbtn");
        create_playlist_backup_mbtn = new QAction(MainWindow);
        create_playlist_backup_mbtn->setObjectName("create_playlist_backup_mbtn");
        create_settings_backup_mbtn = new QAction(MainWindow);
        create_settings_backup_mbtn->setObjectName("create_settings_backup_mbtn");
        actionNone = new QAction(MainWindow);
        actionNone->setObjectName("actionNone");
        help_mbtn = new QAction(MainWindow);
        help_mbtn->setObjectName("help_mbtn");
        open_bkp_folder_mbtn = new QAction(MainWindow);
        open_bkp_folder_mbtn->setObjectName("open_bkp_folder_mbtn");
        open_bkp_folder_mbtn->setEnabled(false);
        start_compact_mode_mbtn = new QAction(MainWindow);
        start_compact_mode_mbtn->setObjectName("start_compact_mode_mbtn");
        start_compact_mode_mbtn->setEnabled(false);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        label_3 = new QLabel(centralwidget);
        label_3->setObjectName("label_3");
        label_3->setGeometry(QRect(46, 254, 72, 15));
        label_3->setAlignment(Qt::AlignmentFlag::AlignCenter);
        playback_speed_combo = new QComboBox(centralwidget);
        playback_speed_combo->addItem(QString());
        playback_speed_combo->addItem(QString());
        playback_speed_combo->addItem(QString());
        playback_speed_combo->addItem(QString());
        playback_speed_combo->addItem(QString());
        playback_speed_combo->addItem(QString());
        playback_speed_combo->addItem(QString());
        playback_speed_combo->addItem(QString());
        playback_speed_combo->setObjectName("playback_speed_combo");
        playback_speed_combo->setGeometry(QRect(606, 250, 71, 23));
        playback_speed_combo->setMaxCount(10);
        label_4 = new QLabel(centralwidget);
        label_4->setObjectName("label_4");
        label_4->setGeometry(QRect(486, 252, 121, 16));
        media_plays = new QLabel(centralwidget);
        media_plays->setObjectName("media_plays");
        media_plays->setGeometry(QRect(686, 254, 61, 16));
        volume_bar = new QProgressBar(centralwidget);
        volume_bar->setObjectName("volume_bar");
        volume_bar->setGeometry(QRect(120, 250, 311, 23));
        volume_bar->setMaximum(125);
        volume_bar->setValue(100);
        volume_dial = new QDial(centralwidget);
        volume_dial->setObjectName("volume_dial");
        volume_dial->setGeometry(QRect(0, 220, 50, 64));
        volume_dial->setCursor(QCursor(Qt::CursorShape::OpenHandCursor));
        volume_dial->setMaximum(125);
        volume_dial->setValue(100);
        volume_dial->setSliderPosition(100);
        sidebar_list = new QListView(centralwidget);
        sidebar_list->setObjectName("sidebar_list");
        sidebar_list->setGeometry(QRect(795, 0, 341, 191));
        sidebar_list->setEditTriggers(QAbstractItemView::EditTrigger::NoEditTriggers);
        search_line_edit = new QLineEdit(centralwidget);
        search_line_edit->setObjectName("search_line_edit");
        search_line_edit->setGeometry(QRect(840, 200, 296, 23));
        search_line_edit->setMaxLength(60);
        search_btn = new QPushButton(centralwidget);
        search_btn->setObjectName("search_btn");
        search_btn->setGeometry(QRect(795, 200, 41, 23));
        playlist_display_btn = new QPushButton(centralwidget);
        playlist_display_btn->setObjectName("playlist_display_btn");
        playlist_display_btn->setGeometry(QRect(776, 200, 20, 23));
        QFont font;
        font.setPointSize(15);
        playlist_display_btn->setFont(font);
        search_result_status = new QLabel(centralwidget);
        search_result_status->setObjectName("search_result_status");
        search_result_status->setEnabled(true);
        search_result_status->setGeometry(QRect(871, 230, 261, 16));
        search_result_status->setVisible(false);
        search_result_status->setStyleSheet(QString::fromUtf8(""));
        frame = new QFrame(centralwidget);
        frame->setObjectName("frame");
        frame->setGeometry(QRect(0, 0, 731, 231));
        frame->setFrameShape(QFrame::Shape::StyledPanel);
        frame->setFrameShadow(QFrame::Shadow::Raised);
        seek_slider = new QSlider(frame);
        seek_slider->setObjectName("seek_slider");
        seek_slider->setGeometry(QRect(49, 134, 671, 31));
        seek_slider->setAcceptDrops(true);
        seek_slider->setMaximum(1000);
        seek_slider->setTracking(true);
        seek_slider->setOrientation(Qt::Orientation::Horizontal);
        seek_slider->setTickPosition(QSlider::TickPosition::TicksBothSides);
        seek_slider->setTickInterval(5);
        total_track_length = new QLabel(frame);
        total_track_length->setObjectName("total_track_length");
        total_track_length->setGeometry(QRect(670, 164, 51, 16));
        total_track_length->setFont(font);
        artist_box = new QLabel(frame);
        artist_box->setObjectName("artist_box");
        artist_box->setGeometry(QRect(10, 110, 721, 20));
        QFont font1;
        font1.setPointSize(14);
        artist_box->setFont(font1);
        artist_box->setAlignment(Qt::AlignmentFlag::AlignCenter);
        horizontalLayoutWidget = new QWidget(frame);
        horizontalLayoutWidget->setObjectName("horizontalLayoutWidget");
        horizontalLayoutWidget->setGeometry(QRect(110, 160, 551, 42));
        horizontalLayout_2 = new QHBoxLayout(horizontalLayoutWidget);
        horizontalLayout_2->setSpacing(0);
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        horizontalLayout_2->setSizeConstraint(QLayout::SizeConstraint::SetDefaultConstraint);
        horizontalLayout_2->setContentsMargins(0, 0, 0, 0);
        prev_btn = new QPushButton(horizontalLayoutWidget);
        prev_btn->setObjectName("prev_btn");
        prev_btn->setMaximumSize(QSize(40, 40));
        QFont font2;
        font2.setPointSize(25);
        prev_btn->setFont(font2);
        prev_btn->setStyleSheet(QString::fromUtf8("border:none"));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/icons/Icons/previous.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        prev_btn->setIcon(icon1);
        prev_btn->setIconSize(QSize(40, 40));

        horizontalLayout_2->addWidget(prev_btn);

        stop_btn = new QPushButton(horizontalLayoutWidget);
        stop_btn->setObjectName("stop_btn");
        stop_btn->setMaximumSize(QSize(40, 40));
        stop_btn->setFont(font2);
        stop_btn->setStyleSheet(QString::fromUtf8("border:none"));
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/icons/Icons/stop.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        stop_btn->setIcon(icon2);
        stop_btn->setIconSize(QSize(40, 40));

        horizontalLayout_2->addWidget(stop_btn);

        pause_play_btn = new QPushButton(horizontalLayoutWidget);
        pause_play_btn->setObjectName("pause_play_btn");
        pause_play_btn->setMaximumSize(QSize(40, 40));
        QFont font3;
        font3.setPointSize(35);
        pause_play_btn->setFont(font3);
        pause_play_btn->setStyleSheet(QString::fromUtf8("border: none"));
        QIcon icon3;
        icon3.addFile(QString::fromUtf8(":/icons/Icons/play_pause.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        pause_play_btn->setIcon(icon3);
        pause_play_btn->setIconSize(QSize(40, 40));

        horizontalLayout_2->addWidget(pause_play_btn);

        skip_btn = new QPushButton(horizontalLayoutWidget);
        skip_btn->setObjectName("skip_btn");
        skip_btn->setMaximumSize(QSize(40, 40));
        skip_btn->setFont(font2);
        skip_btn->setStyleSheet(QString::fromUtf8("border:none"));
        QIcon icon4;
        icon4.addFile(QString::fromUtf8(":/icons/Icons/skip.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        skip_btn->setIcon(icon4);
        skip_btn->setIconSize(QSize(40, 40));

        horizontalLayout_2->addWidget(skip_btn);

        shuffle_btn = new QPushButton(horizontalLayoutWidget);
        shuffle_btn->setObjectName("shuffle_btn");
        shuffle_btn->setMaximumSize(QSize(40, 40));
        shuffle_btn->setFont(font2);
        shuffle_btn->setStyleSheet(QString::fromUtf8("border:none"));
        QIcon icon5;
        icon5.addFile(QString::fromUtf8(":/icons/Icons/shuffle.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        shuffle_btn->setIcon(icon5);
        shuffle_btn->setIconSize(QSize(40, 40));

        horizontalLayout_2->addWidget(shuffle_btn);

        repeat_btn = new QPushButton(horizontalLayoutWidget);
        repeat_btn->setObjectName("repeat_btn");
        repeat_btn->setMaximumSize(QSize(40, 40));
        repeat_btn->setFont(font2);
        repeat_btn->setStyleSheet(QString::fromUtf8("border:none"));
        QIcon icon6;
        icon6.addFile(QString::fromUtf8(":/icons/Icons/repeat.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        repeat_btn->setIcon(icon6);
        repeat_btn->setIconSize(QSize(40, 40));

        horizontalLayout_2->addWidget(repeat_btn);

        current_track_pos = new QLabel(frame);
        current_track_pos->setObjectName("current_track_pos");
        current_track_pos->setGeometry(QRect(50, 164, 51, 16));
        current_track_pos->setFont(font);
        player_status_display = new QLabel(frame);
        player_status_display->setObjectName("player_status_display");
        player_status_display->setGeometry(QRect(0, 3, 731, 16));
        player_status_display->setAlignment(Qt::AlignmentFlag::AlignCenter);
        title_box = new QLineEdit(frame);
        title_box->setObjectName("title_box");
        title_box->setGeometry(QRect(10, 50, 721, 51));
        QFont font4;
        font4.setPointSize(24);
        title_box->setFont(font4);
        title_box->setAcceptDrops(false);
        title_box->setAutoFillBackground(false);
        title_box->setStyleSheet(QString::fromUtf8("background-color: transparent;\n"
"gridline-color: transparent;\n"
"selection-color: transparent;"));
        title_box->setReadOnly(true);
        shuffle_status_display = new QFrame(frame);
        shuffle_status_display->setObjectName("shuffle_status_display");
        shuffle_status_display->setGeometry(QRect(491, 205, 40, 8));
        shuffle_status_display->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 255, 255);"));
        shuffle_status_display->setFrameShape(QFrame::Shape::StyledPanel);
        shuffle_status_display->setFrameShadow(QFrame::Shadow::Plain);
        loop_status_display = new QFrame(frame);
        loop_status_display->setObjectName("loop_status_display");
        loop_status_display->setGeometry(QRect(574, 205, 40, 8));
        loop_status_display->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 255, 255);"));
        loop_status_display->setFrameShape(QFrame::Shape::StyledPanel);
        loop_status_display->setFrameShadow(QFrame::Shadow::Plain);
        loop_status_display2 = new QFrame(frame);
        loop_status_display2->setObjectName("loop_status_display2");
        loop_status_display2->setGeometry(QRect(574, 215, 40, 8));
        loop_status_display2->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 255, 255);"));
        loop_status_display2->setFrameShape(QFrame::Shape::StyledPanel);
        loop_status_display2->setFrameShadow(QFrame::Shadow::Plain);
        mute_unmute_btn = new QPushButton(centralwidget);
        mute_unmute_btn->setObjectName("mute_unmute_btn");
        mute_unmute_btn->setGeometry(QRect(440, 250, 40, 23));
        mute_unmute_btn->setStyleSheet(QString::fromUtf8("border: none"));
        QIcon icon7;
        icon7.addFile(QString::fromUtf8(":/icons/Icons/speaker.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        mute_unmute_btn->setIcon(icon7);
        mute_unmute_btn->setIconSize(QSize(40, 23));
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 1150, 20));
        menuFile = new QMenu(menubar);
        menuFile->setObjectName("menuFile");
        menuPlayback = new QMenu(menubar);
        menuPlayback->setObjectName("menuPlayback");
        menuRepeat = new QMenu(menuPlayback);
        menuRepeat->setObjectName("menuRepeat");
        menuView = new QMenu(menubar);
        menuView->setObjectName("menuView");
        menuEdit_playlists = new QMenu(menubar);
        menuEdit_playlists->setObjectName("menuEdit_playlists");
        menuBackups = new QMenu(menubar);
        menuBackups->setObjectName("menuBackups");
        helpMenu = new QMenu(menubar);
        helpMenu->setObjectName("helpMenu");
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        menubar->addAction(menuFile->menuAction());
        menubar->addAction(menuPlayback->menuAction());
        menubar->addAction(menuView->menuAction());
        menubar->addAction(menuEdit_playlists->menuAction());
        menubar->addAction(menuBackups->menuAction());
        menubar->addAction(helpMenu->menuAction());
        menuFile->addAction(add_tracks);
        menuFile->addAction(new_playlist);
        menuFile->addAction(open_folder);
        menuFile->addAction(open_files);
        menuFile->addAction(clear_opened_mbtn);
        menuFile->addSeparator();
        menuFile->addAction(open_bkp_folder_mbtn);
        menuFile->addAction(quit_mbtn);
        menuPlayback->addSeparator();
        menuPlayback->addAction(actionPlay_Pause);
        menuPlayback->addAction(actionStop);
        menuPlayback->addAction(actionNext_track);
        menuPlayback->addAction(actionPrevious_Track);
        menuPlayback->addAction(actionShuffle);
        menuPlayback->addAction(menuRepeat->menuAction());
        menuRepeat->addAction(actionall);
        menuRepeat->addAction(actioncurrent);
        menuRepeat->addAction(actionNone);
        menuView->addAction(view_playlists_mbtn);
        menuView->addAction(view_statistics);
        menuView->addAction(start_compact_mode_mbtn);
        menuEdit_playlists->addAction(edit_playlists);
        menuEdit_playlists->addAction(edit_tracks);
        menuEdit_playlists->addAction(edit_preferences);
        menuBackups->addAction(import_backup_mbtn);
        menuBackups->addAction(create_backup_mbtn);
        menuBackups->addAction(create_track_backup_mbtn);
        menuBackups->addAction(create_playlist_backup_mbtn);
        menuBackups->addAction(create_statistics_backup_mbtn);
        menuBackups->addAction(create_settings_backup_mbtn);
        helpMenu->addAction(help_mbtn);

        retranslateUi(MainWindow);

        playback_speed_combo->setCurrentIndex(3);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "cplayer", nullptr));
        actionPlaylists->setText(QCoreApplication::translate("MainWindow", "Playlists", nullptr));
        actionOptions->setText(QCoreApplication::translate("MainWindow", "Options", nullptr));
        open_folder->setText(QCoreApplication::translate("MainWindow", "Open folder", nullptr));
        open_files->setText(QCoreApplication::translate("MainWindow", "Open file(s)", nullptr));
        actioncurrent_queue->setText(QCoreApplication::translate("MainWindow", "current queue", nullptr));
        actionplaylist->setText(QCoreApplication::translate("MainWindow", "playlist", nullptr));
        quit_mbtn->setText(QCoreApplication::translate("MainWindow", "Quit", nullptr));
        actionPlay_Pause->setText(QCoreApplication::translate("MainWindow", "Play/Pause", nullptr));
        actionStop->setText(QCoreApplication::translate("MainWindow", "Stop", nullptr));
        actionNext_track->setText(QCoreApplication::translate("MainWindow", "Next Track", nullptr));
        actionPrevious_Track->setText(QCoreApplication::translate("MainWindow", "Previous Track", nullptr));
        actionShuffle->setText(QCoreApplication::translate("MainWindow", "Toggle shuffle", nullptr));
        actionall->setText(QCoreApplication::translate("MainWindow", "All", nullptr));
        actioncurrent->setText(QCoreApplication::translate("MainWindow", "Current", nullptr));
        view_statistics->setText(QCoreApplication::translate("MainWindow", "Statistics", nullptr));
        view_playlists_mbtn->setText(QCoreApplication::translate("MainWindow", "Playlists", nullptr));
        edit_playlists->setText(QCoreApplication::translate("MainWindow", "Playlists", nullptr));
        edit_preferences->setText(QCoreApplication::translate("MainWindow", "Preferences", nullptr));
        edit_tracks->setText(QCoreApplication::translate("MainWindow", "Tracks", nullptr));
        add_tracks->setText(QCoreApplication::translate("MainWindow", "Add tracks", nullptr));
        play_from_playlist->setText(QCoreApplication::translate("MainWindow", "Playlist", nullptr));
        new_playlist->setText(QCoreApplication::translate("MainWindow", "Add playlist", nullptr));
        clear_opened_mbtn->setText(QCoreApplication::translate("MainWindow", "Clear opened tracks/files", nullptr));
        create_backup_mbtn->setText(QCoreApplication::translate("MainWindow", "Create full backup", nullptr));
        import_backup_mbtn->setText(QCoreApplication::translate("MainWindow", "Import backup", nullptr));
        create_statistics_backup_mbtn->setText(QCoreApplication::translate("MainWindow", "Create statistics backup", nullptr));
        create_track_backup_mbtn->setText(QCoreApplication::translate("MainWindow", "Create tracks backup", nullptr));
        create_playlist_backup_mbtn->setText(QCoreApplication::translate("MainWindow", "Create playlist backup", nullptr));
        create_settings_backup_mbtn->setText(QCoreApplication::translate("MainWindow", "Create settings backup", nullptr));
        actionNone->setText(QCoreApplication::translate("MainWindow", "None", nullptr));
        help_mbtn->setText(QCoreApplication::translate("MainWindow", "View help", nullptr));
        open_bkp_folder_mbtn->setText(QCoreApplication::translate("MainWindow", "Open backups folder", nullptr));
        start_compact_mode_mbtn->setText(QCoreApplication::translate("MainWindow", "Compact mode", nullptr));
        label_3->setText(QCoreApplication::translate("MainWindow", "volume", nullptr));
        playback_speed_combo->setItemText(0, QCoreApplication::translate("MainWindow", "0.25x", nullptr));
        playback_speed_combo->setItemText(1, QCoreApplication::translate("MainWindow", "0.50x", nullptr));
        playback_speed_combo->setItemText(2, QCoreApplication::translate("MainWindow", "0.75x", nullptr));
        playback_speed_combo->setItemText(3, QCoreApplication::translate("MainWindow", "1.00x", nullptr));
        playback_speed_combo->setItemText(4, QCoreApplication::translate("MainWindow", "1.25x", nullptr));
        playback_speed_combo->setItemText(5, QCoreApplication::translate("MainWindow", "1.50x", nullptr));
        playback_speed_combo->setItemText(6, QCoreApplication::translate("MainWindow", "1.75x", nullptr));
        playback_speed_combo->setItemText(7, QCoreApplication::translate("MainWindow", "2.00x", nullptr));

        playback_speed_combo->setPlaceholderText(QCoreApplication::translate("MainWindow", "1x", nullptr));
        label_4->setText(QCoreApplication::translate("MainWindow", "playback speed", nullptr));
        media_plays->setText(QCoreApplication::translate("MainWindow", "0 plays", nullptr));
        volume_bar->setFormat(QCoreApplication::translate("MainWindow", "%v%", nullptr));
        search_line_edit->setPlaceholderText(QCoreApplication::translate("MainWindow", "search...", nullptr));
        search_btn->setText(QCoreApplication::translate("MainWindow", "\360\237\224\216", nullptr));
        playlist_display_btn->setText(QCoreApplication::translate("MainWindow", "\342\227\200", nullptr));
        search_result_status->setText(QCoreApplication::translate("MainWindow", "TextLabel", nullptr));
        total_track_length->setText(QCoreApplication::translate("MainWindow", "99:59", nullptr));
        artist_box->setText(QCoreApplication::translate("MainWindow", "[ artist ]", nullptr));
        prev_btn->setText(QString());
#if QT_CONFIG(shortcut)
        prev_btn->setShortcut(QCoreApplication::translate("MainWindow", "Left", nullptr));
#endif // QT_CONFIG(shortcut)
        stop_btn->setText(QString());
        pause_play_btn->setText(QString());
#if QT_CONFIG(shortcut)
        pause_play_btn->setShortcut(QCoreApplication::translate("MainWindow", "Space", nullptr));
#endif // QT_CONFIG(shortcut)
        skip_btn->setText(QString());
#if QT_CONFIG(shortcut)
        skip_btn->setShortcut(QCoreApplication::translate("MainWindow", "Right", nullptr));
#endif // QT_CONFIG(shortcut)
        shuffle_btn->setText(QString());
#if QT_CONFIG(shortcut)
        shuffle_btn->setShortcut(QCoreApplication::translate("MainWindow", "S", nullptr));
#endif // QT_CONFIG(shortcut)
        repeat_btn->setText(QString());
#if QT_CONFIG(shortcut)
        repeat_btn->setShortcut(QCoreApplication::translate("MainWindow", "R", nullptr));
#endif // QT_CONFIG(shortcut)
        current_track_pos->setText(QCoreApplication::translate("MainWindow", "00:00", nullptr));
        player_status_display->setText(QString());
        title_box->setText(QString());
        mute_unmute_btn->setText(QString());
        menuFile->setTitle(QCoreApplication::translate("MainWindow", "File", nullptr));
        menuPlayback->setTitle(QCoreApplication::translate("MainWindow", "Playback", nullptr));
        menuRepeat->setTitle(QCoreApplication::translate("MainWindow", "Toggle repeat", nullptr));
        menuView->setTitle(QCoreApplication::translate("MainWindow", "View", nullptr));
        menuEdit_playlists->setTitle(QCoreApplication::translate("MainWindow", "Edit", nullptr));
        menuBackups->setTitle(QCoreApplication::translate("MainWindow", "Backups", nullptr));
        helpMenu->setTitle(QCoreApplication::translate("MainWindow", "Help", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAIN_WINDOW_H
