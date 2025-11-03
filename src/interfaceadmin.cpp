#include "headers/interfaceadmin.h"
#include "headers/addadminwindow.h"
#include "headers/loginwindow.h"
#include "headers/viewadminswindow.h"
#include "headers/addfurniturewindow.h"
#include "headers/viewfurniturewindow.h"
#include "headers/backgroundwidget.h"
#include "headers/simplecrypt.h"
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QVBoxLayout>
#include <QMessageBox>
#include <QFile>
#include <QTextStream>
#include <QDebug>
#include <QLabel>
#include <QPainter>
#include <QPixmap>
#include <headers/viewcolorswindow.h>
#include <headers/viewfurniturewindow.h>
#include "headers/viewroomswindow.h"
#include "headers/viewtypeswindow.h"

#include <QInputDialog>

/* liste des trucs à ajouter
 * rendre la partie visu de piece plus friendly
 * faire une barre pour se déconnecter et la placer à droite
 * faire une barre pour les gestion des admins
 * ajouter la possibilité de modifier depuis la page un admin ou une fourniture déjà existante (pour éviter de supprimer puis recréer)
 */

InterfaceAdmin::InterfaceAdmin(QWidget *parent) : QWidget(parent) {
    setWindowTitle("Interface Admin");
    resize(500, 400);
    setFixedSize(size()); // Empêche le redimensionnement

    // /home/user/Téléchargements/interface_connexionv5.3f/resources/plan_maison.png
    m_backgroundImage = QPixmap("/home/gs/ssd/temp2/interface_connexionv5.3f/resources/plan_maison.png");
    if (m_backgroundImage.isNull()) {
        qDebug() << "Failed to load background image!";
    }

    // Initialisation de la liste des admins
    //adminList["user"] = "123456"; // Admin par défaut
    loadUsersFromFile();
    // Menu et action
    QMenuBar *menuBar = new QMenuBar(this);
    QMenu *menuPieces = new QMenu("Gestion des pièces", this); // Nouveau menu pour les pièces.
    QMenu *menuAutre = new QMenu("Autre", this);
    showColorsAction = new QAction("Gérer les couleurs", this);
    showTypesAction = new QAction("Gérer les types de fournitures", this);
    showRoomsAction = new QAction("Gérer les pièces", this);
    menuPieces->addAction(showColorsAction);
    menuPieces->addAction(showTypesAction);
    menuPieces->addAction(showRoomsAction);

    // barre "Autres"
    addAdminAction = new QAction("Ajouter un nouvel administrateur", this);
    showAdminsAction = new QAction("Afficher les admins", this);
    logoutAction = new QAction("Se déconnecter", this);

    // barre
    addFurnitureAction = new QAction("Ajouter une fourniture", this); // Nouvelle action pour les pièces.
    //showFurnitureAction = new QAction("Voir les fournitures existantes",this);

    // Ajouter l'action au menu
    menuAutre->addAction(addAdminAction);
    menuBar->addMenu(menuAutre);
    menuBar->addMenu(menuPieces);
    menuAutre->addAction(showAdminsAction);
    menuAutre->addAction(logoutAction);
    menuPieces->addAction(addFurnitureAction);
    //menuPieces->addAction(showFurnitureAction);
    menuPieces->addAction(showColorsAction);
    menuPieces->addAction(showTypesAction);


    // Connecter les actions aux slots
    connect(addAdminAction, &QAction::triggered, this, &InterfaceAdmin::openAddAdminWindow);
    connect(addFurnitureAction, &QAction::triggered, this, &InterfaceAdmin::openAddFurnitureWindow); // Connecter l'action à un nouveau slot.
    connect(showAdminsAction, &QAction::triggered, this, &InterfaceAdmin::onShowAdminsClicked);
    connect(logoutAction, &QAction::triggered, this, &InterfaceAdmin::onLogoutClicked);
    // connect(showFurnitureAction, &QAction::triggered, this, &InterfaceAdmin::onShowFurnitureClicked);
    connect(showColorsAction, &QAction::triggered, this, &InterfaceAdmin::onShowColorsClicked);
    connect(showTypesAction, &QAction::triggered, this, &InterfaceAdmin::onShowTypesClicked);
    connect(showRoomsAction, &QAction::triggered, this, &InterfaceAdmin::onShowRoomsClicked);


    QLabel *welcomeLabel = new QLabel("Bienvenue dans l'espace admin", this);
    welcomeLabel->setAlignment(Qt::AlignCenter);
    welcomeLabel->setStyleSheet("font-size: 18px; font-weight: bold;color: black");

    // Mise en page avec la barre de menu
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setMenuBar(menuBar);
    layout->addWidget(welcomeLabel);
    setLayout(layout);

    client = new Client();
        if (!client->isConnected()) {
            QMessageBox::critical(this, "Erreur", "Impossible de se connecter au serveur");
            return;
        }
}

void InterfaceAdmin::openAddAdminWindow() {
    AddAdminWindow *addAdminWindow = new AddAdminWindow(client, this);
    connect(addAdminWindow, &AddAdminWindow::adminAdded, this, &InterfaceAdmin::loadUsersFromFile);
    addAdminWindow->show();
}

void InterfaceAdmin::addNewAdmin(const QString &username, const QString &password) {
    if (adminList.contains(username)) {
        QMessageBox::warning(this, "Erreur", "Cet utilisateur existe déjà !");
    } else {
        SimpleCrypt crypto(CRYPTO_KEY);
        QString encryptedPassword = crypto.encryptToString(password);

        adminList[username] = encryptedPassword;
        saveUserToFile(username, encryptedPassword); // Sauvegarder le mot de passe encrypté.
        QMessageBox::information(this, "Succès", "Nouvel administrateur ajouté avec succès !");
    }
}


void InterfaceAdmin::onLogoutClicked() {
    // Fermer la fenêtre actuelle
    emit logout(); // Émet le signal
    this->close();

    // Créer et afficher la fenêtre de connexion (LoginWindow)
    LoginWindow *loginWindow = new LoginWindow();
    loginWindow->show();
}

void InterfaceAdmin::loadUsersFromFile() {
    QDir appDir = QCoreApplication::applicationDirPath();
    QString filePath = appDir.filePath("/home/gs/ssd/temp2/interface_connexionv5.3f/data/users.txt");

    QFile file(filePath);
    if (!file.exists()) {
        qWarning() << "Le fichier users.txt n'existe pas:" << filePath;
        return;
    }

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Impossible d'ouvrir le fichier:" << filePath;
        return;
    }

    // Réinitialiser la liste des admins avant de charger les nouvelles données
    adminList.clear();

    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine();
        QStringList parts = line.split(" ");
        if (parts.size() == 2) {
            adminList[parts[0]] = parts[1]; // Charger l'admin dans la liste
        }
    }
    file.close();
}

void InterfaceAdmin::saveUserToFile(const QString &username, const QString &password) {
    QDir appDir = QCoreApplication::applicationDirPath();
    QString filePath = appDir.filePath("/home/user/permanent/GL_GF/interface_connexionv5.3f/data/users.txt");

    QFile file(filePath);
    if (!file.open(QIODevice::Append | QIODevice::Text)) {
        QMessageBox::warning(this, "Erreur", "Impossible d'ouvrir le fichier users.txt pour écrire.");
        return;
    }

    QTextStream out(&file);
    out << username << " " << password << "\n";
    file.close();
}

// Dans InterfaceAdmin.cpp
void InterfaceAdmin::onShowAdminsClicked() {
    if (client && client->isConnected()) {
        ViewAdminsWindow *viewAdminsWindow = new ViewAdminsWindow(client, this);
        viewAdminsWindow->show();
    } else {
        QMessageBox::critical(this, "Erreur", "Non connecté au serveur");
    }
}

void InterfaceAdmin::loadFurnitureFromFile() {
    QDir appDir = QCoreApplication::applicationDirPath();
    QString filePath = appDir.filePath("/home/user/permanent/GL_GF/interface_connexionv5.3f/data/plan.txt");
    QFile file(filePath);
    if (!file.exists()) {
        qWarning() << "Le fichier plan.txt n'existe pas:" << filePath;
        return;
    }
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Impossible d'ouvrir le fichier:" << filePath;
        return;
    }
    // Réinitialiser la liste des meubles avant de charger les nouvelles données
    FurnitureList.clear();
    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine();
        QStringList parts = line.split("|"); // Découper en fonction du séparateur '|'
        if (parts.size() == 5) {
            QString furnitureInfo = QString("%1|%2|%3|%4")
            .arg(parts[1]) // Type de pièce
                .arg(parts[2]) // Type de fourniture
                .arg(parts[3]) // Longueur
                .arg(parts[4]); // Largeur
            FurnitureList[parts[0]] = furnitureInfo; // Nom : informations sur la fourniture
        } else {
            qWarning() << "Format incorrect dans le fichier plan.txt :" << line;
        }
    }
    file.close();
}

void InterfaceAdmin::onShowFurnitureClicked() {
    loadFurnitureFromFile(); // Charger les meubles depuis le fichier

    // Crée et affiche la fenêtre
    ViewFurnitureWindow *viewFurnitureWindow = new ViewFurnitureWindow(FurnitureList, this);
    viewFurnitureWindow->setWindowModality(Qt::NonModal);
    viewFurnitureWindow->setAttribute(Qt::WA_DeleteOnClose);
    viewFurnitureWindow->setWindowFlag(Qt::Window);
    viewFurnitureWindow->show();
}

// Remplacez la fonction existante
void InterfaceAdmin::openAddFurnitureWindow() {
    AddFurnitureWindow *addFurnitureWindow = new AddFurnitureWindow(client, this);
    addFurnitureWindow->exec();
}


void InterfaceAdmin::onRoomAdded(const QString &roomName) {
    // Exemple d'action après l'ajout
    qDebug() << "Nouvelle pièce ajoutée :" << roomName;

    // partie inutile ?
    QDir appDir = QCoreApplication::applicationDirPath();
    QString filePath = appDir.filePath("/home/user/permanent/GL_GF/interface_connexionv5.3f/data/rooms.txt");

    QFile file(filePath);
    if (!file.open(QIODevice::Append | QIODevice::Text)) {
        QMessageBox::warning(this, "Erreur", "Impossible d'ouvrir le fichier rooms.txt pour écrire.");
        return;
    }
    //
    QTextStream out(&file);
    out << roomName << "\n";
    file.close();

    QMessageBox::information(this, "Succès", QString("La pièce \"%1\" a été ajoutée.").arg(roomName));
}

void InterfaceAdmin::removePieceFromFile(const QString& pieceName) {
    QDir appDir = QCoreApplication::applicationDirPath();
    QString filePath = appDir.filePath("/home/user/permanent/GL_GF/interface_connexionv5.3f/data/plan.txt");
    QFile file(filePath);

    if (!file.exists()) {
        qWarning() << "Le fichier plan.txt n'existe pas :" << filePath;
        return;
    }

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Impossible d'ouvrir le fichier en lecture :" << filePath;
        return;
    }

    // Lire toutes les lignes du fichier
    QStringList lines;
    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (!line.isEmpty()) {
            QStringList parts = line.split("|", Qt::SkipEmptyParts);
            if (parts.size() == 5 && parts[0] != pieceName) {
                lines.append(line); // Garder la ligne si elle ne correspond pas à la pièce à supprimer
            }
        }
    }
    file.close();

    // Réécrire le fichier avec les lignes restantes
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
        qWarning() << "Impossible d'ouvrir le fichier en écriture :" << filePath;
        return;
    }

    QTextStream out(&file);
    for (const QString& line : lines) {
        out << line << "\n"; // Réécrire chaque ligne avec un retour à la ligne correct
    }
    file.close();
}

void InterfaceAdmin::onDeleteButtonClicked() {
    QString pieceName = QInputDialog::getText(this, "Supprimer une pièce", "Nom de la pièce :");
    if (!pieceName.isEmpty()) {
        removePieceFromFile(pieceName);
        QMessageBox::information(this, "Succès", "La pièce a été supprimée.");
    } else {
        QMessageBox::warning(this, "Erreur", "Veuillez entrer un nom de pièce valide.");
    }
}

void InterfaceAdmin::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    // Dessine l'image redimensionnée pour s'adapter à la taille de la fenêtre
    painter.drawPixmap(0, 0, width(), height(), m_backgroundImage.scaled(width(), height(), Qt::KeepAspectRatioByExpanding));
}

void InterfaceAdmin::onShowColorsClicked() {
    ViewColorsWindow *viewColorsWindow = new ViewColorsWindow(client, this);
    viewColorsWindow->show();
}

void InterfaceAdmin::onShowTypesClicked() {
    ViewTypesWindow *viewTypesWindow = new ViewTypesWindow(client, this);
    viewTypesWindow->show();
}

void InterfaceAdmin::onShowRoomsClicked() {
    ViewRoomsWindow *viewRoomsWindow = new ViewRoomsWindow(client, this);
    viewRoomsWindow->show();
}

InterfaceAdmin::~InterfaceAdmin() {
    // Rien à nettoyer ici
    delete client;
}


