#include "headers/viewcolorswindow.h"
#include <QTableWidgetItem>
#include <QMessageBox>
#include <QInputDialog>
#include <QHeaderView>
#include <headers/interfaceadmin.h>

ViewColorsWindow::ViewColorsWindow(Client *client, QWidget *parent)
    : QWidget(nullptr), client(client)
{
    setWindowTitle("Gestion des Couleurs");
    resize(400, 300);
    setWindowFlags(Qt::Window);

    QVBoxLayout *layout = new QVBoxLayout(this);

    // Table initialization
    colorsTable = new QTableWidget(this);
    colorsTable->setColumnCount(2);
    colorsTable->setHorizontalHeaderLabels(QStringList() << "Sélectionner" << "Nom de la couleur");
    colorsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    colorsTable->horizontalHeader()->setStretchLastSection(true);

    // Buttons
    addButton = new QPushButton("Ajouter une couleur", this);
    deleteButton = new QPushButton("Supprimer les couleurs sélectionnées", this);

    connect(addButton, &QPushButton::clicked, this, &ViewColorsWindow::addColor);
    connect(deleteButton, &QPushButton::clicked, this, &ViewColorsWindow::deleteSelectedColors);

    layout->addWidget(colorsTable);
    layout->addWidget(addButton);
    layout->addWidget(deleteButton);
    setLayout(layout);

    refreshTable();
}

void ViewColorsWindow::addColor() {
    // Authentification d'abord
    QJsonObject authRequest{
        {"command", "AUTHENTICATE"},
        {"username", "admin"},
        {"password", "admin"}
    };
    client->sendRequest(authRequest);

    // Puis ajout de la couleur
    bool ok;
    QString colorName = QInputDialog::getText(this, "Nouvelle Couleur",
                                              "Nom de la couleur:", QLineEdit::Normal,
                                              "", &ok);
    if (ok && !colorName.isEmpty()) {
        QJsonObject request{
            {"command", "SET"},
            {"table", "colors"},
            {"name", colorName}
        };

        QJsonObject response = client->sendRequest(request);
        if (response["MESSAGE"].toString() == "Color added successfully") {
            QMessageBox::information(this, "Succès", "Couleur ajoutée avec succès!");
            refreshTable();
        } else {
            QMessageBox::warning(this, "Erreur", response["MESSAGE"].toString());
        }
    }
}
void ViewColorsWindow::deleteSelectedColors() {

    QJsonObject authRequest{
        {"command", "AUTHENTICATE"},
        {"username", "admin"},
        {"password", "admin"}
    };
    client->sendRequest(authRequest);
    QList<int> selectedRows;
    for (int row = 0; row < colorsTable->rowCount(); ++row) {
        if (colorsTable->item(row, 0)->checkState() == Qt::Checked) {
            QString colorName = colorsTable->item(row, 1)->text();
            QJsonObject request{
                {"command", "DELETE"},
                {"table", "colors"},
                {"name", colorName}
            };

            client->sendRequest(request);
        }
    }
    refreshTable();
}

void ViewColorsWindow::refreshTable() {
    QJsonObject request{
        {"command", "GET"},
        {"table", "colors"}
    };

    QJsonObject response = client->sendRequest(request);
    updateTable();
}

void ViewColorsWindow::updateTable() {
    QJsonObject request{
        {"command", "GET"},
        {"table", "colors"}
    };

    QJsonObject response = client->sendRequest(request);
    QJsonArray colors;

    // Gérer correctement le type de réponse
    if (response.contains("colors")) {
        colors = response["colors"].toArray();
    } else if (response.contains("users")) {
        colors = response["users"].toArray();
    }

    colorsTable->setRowCount(colors.size());

    for (int row = 0; row < colors.size(); ++row) {
        QJsonObject color = colors[row].toObject();

        // Case à cocher
        QTableWidgetItem *checkItem = new QTableWidgetItem();
        checkItem->setFlags(Qt::ItemIsUserCheckable | Qt::ItemIsEnabled);
        checkItem->setCheckState(Qt::Unchecked);
        colorsTable->setItem(row, 0, checkItem);

        // Nom de la couleur
        QTableWidgetItem *nameItem = new QTableWidgetItem(color["name"].toString());
        colorsTable->setItem(row, 1, nameItem);
    }

    colorsTable->resizeColumnsToContents();
}
ViewColorsWindow::~ViewColorsWindow() {}
