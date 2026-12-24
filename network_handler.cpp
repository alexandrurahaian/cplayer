#include "network_handler.hpp"
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QObject>
#include <QUrl>
#include <functional>
#include <string>

void get_latest_version_nr(QObject *parent, std::function<void(std::string new_ver)> on_finish)
{
    std::string ver = "?.?.?";
    QNetworkAccessManager *net = new QNetworkAccessManager(parent);
    QUrl url(QString("https://api.github.com/repos/%1/%2/releases/latest").arg("alexandrurahaian", "cplayer"));
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::UserAgentHeader, "cplayer-ver-fetcher");
    request.setRawHeader("Accept", "application/vnd.github+json");

    QNetworkReply *reply = net->get(request);
    QObject::connect(reply, &QNetworkReply::finished, [reply, on_finish, ver]()
    {
        reply->deleteLater();

        if (reply->error() != QNetworkReply::NoError)
        {
            on_finish(ver);
            return;
        }

        const QJsonDocument doc = QJsonDocument::fromJson(reply->readAll());
        if (!doc.isObject())
        {
            on_finish(ver);
            return;
        }

        const QJsonObject obj = doc.object();
        const QString latest_tag = obj.value("tag_name").toString();

        on_finish(latest_tag.toStdString());
    });
}
