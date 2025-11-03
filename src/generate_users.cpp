#include <QCoreApplication>
#include <QFile>
#include <QTextStream>
#include <QDebug>
#include "headers/simplecrypt.h"

const quint64 CRYPTO_KEY = Q_UINT64_C(0x0c2ad4a4acb9f023); // Remplacez par une clé unique.

int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);

    // Chemin vers le fichier users.txt
    QString filePath = "/home/gs/ssd/temp2/interface_connexionv5.3f/data/users.txt";

    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
        qWarning() << "Impossible d'ouvrir le fichier pour écrire.";
        return -1;
    }

    QTextStream out(&file);

    // Crypter et écrire des utilisateurs
    SimpleCrypt crypto(CRYPTO_KEY);

    QString username1 = "admin";
    QString password1 = "123456"; // Mot de passe à crypter
    out << username1 << " " << crypto.encryptToString(password1) << "\n";

    QString username2 = "user";
    QString password2 = "password"; // Mot de passe à crypter
    out << username2 << " " << crypto.encryptToString(password2) << "\n";

    file.close();
    qDebug() << "Fichier users.txt généré avec succès.";

    return 0;
}
