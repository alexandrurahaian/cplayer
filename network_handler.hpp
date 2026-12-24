#ifndef NETWORK_HANDLER_H
#define NETWORK_HANDLER_H

#include <string>
#include <functional>
#include <QObject>
void get_latest_version_nr(QObject *parent, std::function<void(std::string new_ver)> on_finish);

#endif // NETWORK_HANDLER_H
