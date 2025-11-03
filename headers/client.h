#ifndef CLIENT_H
#define CLIENT_H

#include <QObject>
#include <QTcpSocket>
#include <QJsonDocument>
#include <QJsonObject>
#include <QString>
#include <QVector>
#include <QPair>
#include <QJsonArray>

class Client : public QObject {
    Q_OBJECT

public:
    explicit Client(const QString& host = "231.138.30.194", quint16 port = 8080, QObject *parent = nullptr);
    ~Client();

    QJsonObject sendRequest(const QJsonObject& request);
    bool authenticate(const QString& username, const QString& password);
    bool isConnected() const;
    bool addUser(const QString& username, const QString& password, bool isAdmin);
    bool deleteUser(const QString& username);
    QVector<QPair<QString, bool>> getUsers();

private:
    QTcpSocket* socket;
    bool connected;
};

#endif // CLIENT_H
