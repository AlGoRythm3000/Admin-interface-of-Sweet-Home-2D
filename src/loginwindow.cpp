#include "headers/loginwindow.h"
#include "headers/loginpage.h" // Inclusion du header de la nouvelle page
#include <QPushButton>

LoginWindow::LoginWindow(QWidget *parent) : QWidget(parent) {
    setWindowTitle("Interface de connexion");
    resize(300, 200);
    setFixedSize(300,200);

    loginButton = new QPushButton("Se connecter", this);
    loginButton->setGeometry(50, 75, 200, 50);

    // Connecter le bouton au slot pour ouvrir la page de connexion
    connect(loginButton, &QPushButton::clicked, this, &LoginWindow::openLoginPage);
}

void LoginWindow::openLoginPage() {
    LoginPage *loginPage = new LoginPage(); // Création de la page de connexion
    loginPage->show(); // Afficher la page
    this->close();
}

LoginWindow::~LoginWindow() {
}
