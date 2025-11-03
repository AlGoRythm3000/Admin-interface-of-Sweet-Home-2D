#include "headers/loginpage.h"
#include "headers/interfaceadmin.h"
#include "headers/loginwindow.h"
#include "headers/simplecrypt.h"
#include "headers/client.h"
#include <QLineEdit>
#include <QPushButton>
#include <QMessageBox>
#include <QVBoxLayout>
#include <QTextStream>
#include <QFile>

LoginPage::LoginPage(QWidget *parent) : QWidget(parent) {
    setWindowTitle("Connexion");
    setWindowFlag(Qt::Window); // Faire de cette fenêtre une fenêtre indépendante
    resize(300, 200);
    setFixedSize(300,200);
    const quint64 CRYPTO_KEY = Q_UINT64_C(0x0c2ad4a4acb9f023);

    usernameField = new QLineEdit(this);
    usernameField->setPlaceholderText("Nom d'utilisateur");

    passwordField = new QLineEdit(this);
    passwordField->setPlaceholderText("Mot de passe");
    passwordField->setEchoMode(QLineEdit::Password);

    submitButton = new QPushButton("Valider", this);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(usernameField);
    layout->addWidget(passwordField);
    layout->addWidget(submitButton);
    setLayout(layout);

    connect(submitButton, &QPushButton::clicked, this, &LoginPage::validateCredentials);

    client = new Client();  // Créez l'instance du client
    if (!client->isConnected()) {
        QMessageBox::critical(this, "Erreur", "Impossible de se connecter au serveur");
        return;
    }
}

void LoginPage::validateCredentials() {
    QString username = usernameField->text();
    QString password = passwordField->text();

    if (username.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez remplir tous les champs !");
        return;
    }

    if (client->authenticate(username, password)) {
        this->close();
        InterfaceAdmin *interfaceAdmin = new InterfaceAdmin();
        interfaceAdmin->show();
    } else {
        QMessageBox::critical(this, "Erreur", "Nom d'utilisateur ou mot de passe incorrect !");
    }
}


void LoginPage::setupUI() {
    // Création des widgets (QLineEdit pour username, password, etc.)
    usernameField = new QLineEdit(this);
    passwordField = new QLineEdit(this);

    // Connexion du signal returnPressed à la validation de connexion
    connect(usernameField, &QLineEdit::returnPressed, this, &LoginPage::validateCredentials);
    connect(passwordField, &QLineEdit::returnPressed, this, &LoginPage::validateCredentials);
}

LoginPage::~LoginPage() {
    // Émettre le signal pour restaurer la fenêtre principale quand LoginPage est fermée
    delete client;
    emit closeParent();
}

void LoginPage::onLogout() {
    LoginWindow *loginWindow = new LoginWindow(); // Crée une nouvelle instance de l'interface de connexion
    loginWindow->show(); // Affiche l'interface
}

