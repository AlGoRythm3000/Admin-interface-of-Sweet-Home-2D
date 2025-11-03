#include "headers/client.h"
#include <QDebug>
#include <QCryptographicHash>

Client::Client(const QString& host, quint16 port, QObject *parent)
    : QObject(parent), socket(new QTcpSocket(this)), connected(false)
{
    socket->connectToHost(host, port);
    if (!socket->waitForConnected(5000)) {
        qCritical() << "Failed to connect to server:" << socket->errorString();
        return;
    }
    connected = true;
}

Client::~Client() {
    if (socket->state() == QAbstractSocket::ConnectedState) {
        socket->disconnectFromHost();
        socket->waitForDisconnected();
    }
}

QJsonObject Client::sendRequest(const QJsonObject& request) {
    if (!connected) {
        return QJsonObject{{"error", "Not connected to server"}};
    }

    QJsonDocument doc(request);
    QByteArray data = doc.toJson();
    socket->write(data);
    socket->flush();

    if (!socket->waitForReadyRead(5000)) {
        qCritical() << "No response from server:" << socket->errorString();
        return QJsonObject{{"error", "No response from server"}};
    }

    QByteArray response = socket->readAll();
    QJsonDocument responseDoc = QJsonDocument::fromJson(response);

    // Les réponses peuvent être soit un objet soit un tableau
    if (responseDoc.isObject()) {
        return responseDoc.object();
    } else if (responseDoc.isArray()) {
        // Si c'est un tableau, on le convertit en objet avec une clé "users"
        return QJsonObject{{"users", responseDoc.array()}};
    }

    return QJsonObject{{"error", "Invalid response format"}};
}

bool Client::authenticate(const QString& username, const QString& password) {
    QJsonObject request{
        {"command", "AUTHENTICATE"},
        {"username", username},
        {"password", password}
    };

    QJsonObject response = sendRequest(request);
    return response["MESSAGE"].toString() == "Authentication successful";
}

// bool Client::authenticate(const QString& username, const QString& password) {
//    // Hash le mot de passe avant envoi
//    QByteArray hashedPassword = QCryptographicHash::hash(
//        password.toUtf8(),
//        QCryptographicHash::Sha256
//    ).toHex();

//    QJsonObject request{
//        {"command", "AUTHENTICATE"},
//        {"username", username},
//        {"password", QString::fromLatin1(hashedPassword)}
//    };

//    QJsonObject response = sendRequest(request);
//    return response["MESSAGE"].toString() == "Authentication successful";
// }

bool Client::isConnected() const {
    return connected;
}
bool Client::addUser(const QString& username, const QString& password, bool isAdmin) {
    QJsonObject request{
        {"command", "SET"},
        {"table", "users"},
        {"username", username},
        {"password", password},
        {"is_admin", isAdmin}
    };

    QJsonObject response = sendRequest(request);
    return response["MESSAGE"].toString() == "User added successfully";
}

bool Client::deleteUser(const QString& username) {
    QJsonObject request{
        {"command", "DELETE"},
        {"table", "users"},
        {"username", username}
    };

    QJsonObject response = sendRequest(request);
    return response["MESSAGE"].toString() == "User deleted successfully";
}


QVector<QPair<QString, bool>> Client::getUsers() {
    qDebug() << "Fetching users...";

    // Re-authenticate
    QJsonObject authRequest{
        {"command", "AUTHENTICATE"},
        {"username", "admin"},
        {"password", "admin"}
    };
    sendRequest(authRequest);

    // Request users list
    QJsonObject request{
        {"command", "GET"},
        {"table", "users"}
    };

    QJsonObject response = sendRequest(request);
    qDebug() << "Server response:" << response;

    QVector<QPair<QString, bool>> users;

    // Important: The server returns the users in an array
    QJsonArray userArray = response.value("users").toArray();
    qDebug() << "User array:" << userArray;

    for (const QJsonValue &value : userArray) {
        QJsonObject userObj = value.toObject();
        users.append({
            userObj.value("username").toString(),
            userObj.value("is_admin").toBool()
        });
    }

    qDebug() << "Parsed users:" << users;
    return users;
}
