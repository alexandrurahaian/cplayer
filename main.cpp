#include "main_window.h"
#include "database_handler.hpp"

#include <QApplication>
#include <QDebug>
#include <QCoreApplication>
#include <QStandardPaths>
#include <QDir>
#include <QFileInfo>
#include <QPalette>
#include <QColor>
#include <QFont>
#include <QFontDatabase>
#include <QStyleHints>
#include <vlc/vlc.h>
#include <QStyle>
#include <stdlib.h>

namespace {
bool loadBundledFont(const QStringList &resourcePaths, int pointSize = 10)
{
    for (const QString &path : resourcePaths) {
        const int fontId = QFontDatabase::addApplicationFont(path);
        if (fontId == -1) {
            continue;
        }
        const QStringList families = QFontDatabase::applicationFontFamilies(fontId);
        if (!families.isEmpty()) {
            QFont appFont(families.first(), pointSize);
            appFont.setStyleHint(QFont::Monospace);
            QApplication::setFont(appFont);
            qInfo() << "Loaded bundled font:" << families.first() << "from" << path;
            return true;
        }
    }
    return false;
}

void applyTheme(QApplication &app)
{
    QApplication::setStyle("Fusion");

    QPalette darkPalette;
    darkPalette.setColor(QPalette::Window, QColor(30, 30, 30));
    darkPalette.setColor(QPalette::WindowText, QColor(224, 224, 224));
    darkPalette.setColor(QPalette::Base, QColor(20, 20, 20));
    darkPalette.setColor(QPalette::AlternateBase, QColor(38, 38, 38));
    darkPalette.setColor(QPalette::ToolTipBase, QColor(45, 45, 45));
    darkPalette.setColor(QPalette::ToolTipText, QColor(235, 235, 235));
    darkPalette.setColor(QPalette::Text, QColor(224, 224, 224));
    darkPalette.setColor(QPalette::Button, QColor(45, 45, 45));
    darkPalette.setColor(QPalette::ButtonText, QColor(224, 224, 224));
    darkPalette.setColor(QPalette::BrightText, Qt::red);
    darkPalette.setColor(QPalette::Link, QColor(90, 165, 250));
    darkPalette.setColor(QPalette::Highlight, QColor(65, 125, 205));
    darkPalette.setColor(QPalette::HighlightedText, Qt::white);
    darkPalette.setColor(QPalette::Disabled, QPalette::Text, QColor(120, 120, 120));
    darkPalette.setColor(QPalette::Disabled, QPalette::ButtonText, QColor(120, 120, 120));

    const auto applyForScheme = [&app, darkPalette](Qt::ColorScheme scheme) {
        if (scheme == Qt::ColorScheme::Light) {
            app.setPalette(app.style()->standardPalette());
        } else {
            app.setPalette(darkPalette);
        }
    };

    applyForScheme(QGuiApplication::styleHints()->colorScheme());
    QObject::connect(QGuiApplication::styleHints(), &QStyleHints::colorSchemeChanged,
                     &app, applyForScheme);
}
} // namespace

int main(int argc, char *argv[])
{
    if (argc > 0 && argv[0] != nullptr) {
        const QString exeDir = QFileInfo(QString::fromLocal8Bit(argv[0])).absolutePath();
        if (!exeDir.isEmpty()) {
            QCoreApplication::addLibraryPath(exeDir);
        }
    }

    QApplication a(argc, argv);

    const QString app_dir = QCoreApplication::applicationDirPath();
    QStringList candidates;

#ifdef Q_OS_WIN
    candidates << app_dir + "/plugins"
               << app_dir + "/libs/vlc/plugins"
               << "C:/Program Files/VideoLAN/VLC/plugins";
#else
    const QByteArray appDirEnv = qgetenv("APPDIR");
    if (!appDirEnv.isEmpty()) {
        const QString appRoot = QString::fromLocal8Bit(appDirEnv);
        candidates << appRoot + "/usr/lib/x86-64-linux-gnu/vlc/plugins"
                   << appRoot + "/usr/lib/vlc/plugins";
    }

    candidates << app_dir + "/../lib/x86-64-linux-gnu/vlc/plugins"
               << app_dir + "/../lib/vlc/plugins"
               << app_dir + "/libs/vlc/plugins";
#endif

    QString plugin_path;
    for (const QString &candidate : std::as_const(candidates)) {
        const QDir dir(candidate);
        if (dir.exists()) {
            const QString canon = dir.canonicalPath();
            plugin_path = canon.isEmpty() ? QDir::cleanPath(candidate) : canon;
            break;
        }
    }

    if (!plugin_path.isEmpty()) {
        qputenv("VLC_PLUGIN_PATH", QDir::toNativeSeparators(plugin_path).toLocal8Bit());
    }
    qInfo() << "VLC_PLUGIN_PATH set to:" << qgetenv("VLC_PLUGIN_PATH");

    const QStringList fontCandidates = {
        ":/fonts/Fonts/ModernDOS8x16.ttf",
        ":/fonts/fonts/Inter-Regular.ttf"
    };
    if (!loadBundledFont(fontCandidates, 10)) {
        qWarning() << "Failed to load bundled font from resources";
    }

    applyTheme(a);

    MainWindow w;
    QIcon icon(":/icons/Icons/icon.png");
    a.setWindowIcon(icon);
    w.show();
    return QApplication::exec();
}