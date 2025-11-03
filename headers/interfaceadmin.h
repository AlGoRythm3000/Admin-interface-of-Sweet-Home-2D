#ifndef INTERFACEADMIN_H
#define INTERFACEADMIN_H

#include <QPixmap>
#include <QWidget>
#include <QAction>
#include <QMenuBar>
#include <QMessageBox>
#include <QMap>
#include "headers/addadminwindow.h"
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QTextStream>
#include "headers/client.h"

const quint64 CRYPTO_KEY = Q_UINT64_C(0x0c2ad4a4acb9f023); // Remplacez par une clé unique.

class QAction;

class InterfaceAdmin : public QWidget
{
    Q_OBJECT

public:
    explicit InterfaceAdmin(QWidget *parent = nullptr);
    ~InterfaceAdmin();
    void removePieceFromFile(const QString& pieceName);

public slots:
    void onRoomAdded(const QString &roomName);

private slots:
    void openAddAdminWindow(); // Ouvre la fenêtre pour ajouter un administrateur
    void addNewAdmin(const QString &username, const QString &password); // Ajoute un nouvel admin
    void onLogoutClicked(); // Slot pour la déconnexion
    void onShowAdminsClicked();
    void openAddFurnitureWindow(); // Slot pour ouvrir la fenêtre d'ajout de pièces
    void onShowFurnitureClicked(); // Slot pour afficher les meubles
    void onShowColorsClicked();
    void onShowTypesClicked();
    void onShowRoomsClicked();

protected:
    void paintEvent(QPaintEvent *event) override; // Pour dessiner l'image de fond

private:
    void loadUsersFromFile();
    void saveUserToFile(const QString &username, const QString &password); // Sauvegarde un utilisateur dans le fichier
    void loadFurnitureFromFile(); // Déclaration de la méthode
    void onDeleteButtonClicked();
    QAction *showRoomsAction;

    QAction *showColorsAction;
    QAction *showTypesAction;
    QAction *addFurnitureAction; // Action pour ajouter une pièce
    QMap<QString, QString> adminList; // Liste des administrateurs (ID, mot de passe)
    QMap<QString, QString> FurnitureList; // Liste des meubles (nom : caractéristiques)
    QAction *addAdminAction; // Action pour ajouter un admin
    QAction *logoutAction; // Action pour se déconnecter
    QAction *showAdminsAction; // Action visualisation des admins
    QAction *showFurnitureAction;
    QPixmap m_backgroundImage; // Déclare la variable m_backgroundImage ici
    Client *client;

signals:
    void logout();
    void roomAdded(const QString &roomName);
};

#endif // INTERFACEADMIN_H
