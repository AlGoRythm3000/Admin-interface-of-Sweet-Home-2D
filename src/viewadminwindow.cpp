#include "headers/viewadminswindow.h"
#include <QTableWidgetItem>
#include <QMessageBox>
#include <QHeaderView>

ViewAdminsWindow::ViewAdminsWindow(Client *client, QWidget *parent) : QWidget(nullptr), client(client) {
    setWindowTitle("Liste des administrateurs");
    resize(600, 400);
    setWindowFlags(Qt::Window); // Ajoutez cette ligne
    QVBoxLayout *layout = new QVBoxLayout(this);

    adminsTable = new QTableWidget(this);
    adminsTable->setColumnCount(4); // checkbox, username, password, is_admin
    adminsTable->setHorizontalHeaderLabels(QStringList()
                                           << "Sélectionner"
                                           << "Nom d'utilisateur"
                                           << "Mot de passe"
                                           << "Admin");
    adminsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    adminsTable->horizontalHeader()->setStretchLastSection(true);

    showPasswordsCheckBox = new QCheckBox("Afficher les mots de passe", this);
    deleteButton = new QPushButton("Supprimer les administrateurs sélectionnés", this);

    connect(showPasswordsCheckBox, &QCheckBox::toggled, this, &ViewAdminsWindow::togglePasswordVisibility);
    connect(deleteButton, &QPushButton::clicked, this, &ViewAdminsWindow::deleteSelectedAdmins);

    layout->addWidget(adminsTable);
    layout->addWidget(showPasswordsCheckBox);
    layout->addWidget(deleteButton);
    setLayout(layout);

    refreshTable();
}

void ViewAdminsWindow::refreshTable() {
    currentUsers = client->getUsers();
    updateTable();
}

void ViewAdminsWindow::updateTable() {
    qDebug() << "Updating table...";

    currentUsers = client->getUsers();
    qDebug() << "Current users:" << currentUsers;

    adminsTable->clearContents(); // Clear existing content
    adminsTable->setRowCount(currentUsers.size());

    for (int row = 0; row < currentUsers.size(); ++row) {
        // Checkbox column
        QTableWidgetItem *checkItem = new QTableWidgetItem();
        checkItem->setCheckState(Qt::Unchecked);
        adminsTable->setItem(row, 0, checkItem);

        // Username column
        auto* usernameItem = new QTableWidgetItem(currentUsers[row].first);
        adminsTable->setItem(row, 1, usernameItem);

        // Password column (masked)
        auto* passwordItem = new QTableWidgetItem("********");
        adminsTable->setItem(row, 2, passwordItem);

        // Admin status column
        auto* adminItem = new QTableWidgetItem();
        adminItem->setCheckState(currentUsers[row].second ? Qt::Checked : Qt::Unchecked);
        adminItem->setFlags(adminItem->flags() & ~Qt::ItemIsUserCheckable);
        adminsTable->setItem(row, 3, adminItem);
    }

    // Adjust column widths
    adminsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    adminsTable->resizeRowsToContents();
}

void ViewAdminsWindow::togglePasswordVisibility(bool checked) {
    for (int row = 0; row < adminsTable->rowCount(); ++row) {
        QTableWidgetItem *item = adminsTable->item(row, 2);
        if (checked) {
            // Note: Dans un cas réel, vous devriez probablement récupérer
            // le hash du mot de passe depuis le serveur
            item->setText("[Hash du mot de passe]");
        } else {
            item->setText(QString("*").repeated(8));
        }
    }
}

void ViewAdminsWindow::deleteSelectedAdmins() {
    QList<QString> adminsToDelete;

    for (int row = 0; row < adminsTable->rowCount(); ++row) {
        if (adminsTable->item(row, 0)->checkState() == Qt::Checked) {
            QString username = adminsTable->item(row, 1)->text();
            // Empêcher la suppression de l'admin principal
            if (username == "admin") {
                QMessageBox::warning(this, "Attention",
                                     "L'administrateur principal ne peut pas être supprimé.");
                return;
            }
            adminsToDelete.append(username);
        }
    }

    for (int row = 0; row < adminsTable->rowCount(); ++row) {
        if (adminsTable->item(row, 0)->checkState() == Qt::Checked) {
            adminsToDelete.append(adminsTable->item(row, 1)->text());
        }
    }

    if (adminsToDelete.isEmpty()) {
        QMessageBox::warning(this, "Attention", "Veuillez sélectionner au moins un administrateur à supprimer.");
        return;
    }

    if (QMessageBox::question(this, "Confirmation",
                              "Êtes-vous sûr de vouloir supprimer ces administrateurs ?",
                              QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) {

        bool success = true;
        QString errorMessage;

        for (const QString &username : adminsToDelete) {
            if (!client->deleteUser(username)) {
                success = false;
                errorMessage += username + "\n";
            }
        }

        if (success) {
            QMessageBox::information(this, "Succès", "Administrateurs supprimés avec succès.");
            refreshTable();
        } else {
            QMessageBox::critical(this, "Erreur",
                                  "Erreur lors de la suppression des administrateurs suivants:\n" + errorMessage);
        }
    }
}

bool ViewAdminsWindow::canDeleteAdmin(const QList<QString> &adminsToDelete) {
    int remainingAdmins = 0;
    for (const auto &user : currentUsers) {
        if (user.second && !adminsToDelete.contains(user.first)) {
            remainingAdmins++;
        }
    }
    return remainingAdmins > 0;
}

ViewAdminsWindow::~ViewAdminsWindow() {
    // Nettoyage des ressources si nécessaire
}
