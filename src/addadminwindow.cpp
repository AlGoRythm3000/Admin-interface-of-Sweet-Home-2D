#include "headers/addadminwindow.h"
#include "headers/client.h"
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QMessageBox>
#include <QCheckBox>
#include <QCryptographicHash>
#include <QHBoxLayout>

AddAdminWindow::AddAdminWindow(Client *client, QWidget *parent)
    : QWidget(parent)
    , client(client) {
    setWindowTitle("Ajouter un administrateur");
    resize(300, 250);
    setFixedSize(size());

    usernameField = new QLineEdit(this);
    usernameField->setPlaceholderText("Nom d'utilisateur");

    passwordField = new QLineEdit(this);
    passwordField->setPlaceholderText("Mot de passe");
    passwordField->setEchoMode(QLineEdit::Password);

    isAdminCheckBox = new QCheckBox("Droits administrateur", this);
    submitButton = new QPushButton("Ajouter", this);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(usernameField);
    layout->addWidget(passwordField);
    layout->addWidget(isAdminCheckBox);
    layout->addWidget(submitButton);
    setLayout(layout);

    connect(submitButton, &QPushButton::clicked, this, &AddAdminWindow::validateAndSend);
}

void AddAdminWindow::validateAndSend() {
    QString username = usernameField->text();
    QString password = passwordField->text();
    bool isAdmin = isAdminCheckBox->isChecked();

    if (username.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez remplir tous les champs!");
        return;
    }

    if (client->addUser(username, password, isAdmin)) {
        emit adminAdded();
        QMessageBox::information(this, "Succès", "Administrateur ajouté avec succès!");
        close();
    } else {
        QMessageBox::critical(this, "Erreur", "Impossible d'ajouter l'administrateur");
    }
}
void AddAdminWindow::setupUI() {
    // Création des widgets (QLineEdit pour username, password, etc.)
    usernameField = new QLineEdit(this);
    passwordField = new QLineEdit(this);

    // Connexion du signal returnPressed à la validation de l'ajout d'un administrateur
    connect(usernameField, &QLineEdit::returnPressed, this, &AddAdminWindow::validateAndSend);
    connect(passwordField, &QLineEdit::returnPressed, this, &AddAdminWindow::validateAndSend);

}
AddAdminWindow::~AddAdminWindow() {

}

