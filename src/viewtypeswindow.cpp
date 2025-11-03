#include "headers/viewtypeswindow.h"
#include <QTableWidgetItem>
#include <QMessageBox>
#include <QInputDialog>
#include <QHeaderView>
#include <headers/interfaceadmin.h>

ViewTypesWindow::ViewTypesWindow(Client *client, QWidget *parent)
    : QWidget(nullptr), client(client)
{
    setWindowTitle("Gestion des types de fourniture");
    resize(400, 300);
    setWindowFlags(Qt::Window);

    QVBoxLayout *layout = new QVBoxLayout(this);

    // Table initialization
    typesTable = new QTableWidget(this);
    typesTable->setColumnCount(2);
    typesTable->setHorizontalHeaderLabels(QStringList() << "Sélectionner" << "Types de fourniture");
    typesTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    typesTable->horizontalHeader()->setStretchLastSection(true);

    // Buttons
    addButton = new QPushButton("Ajouter un type de fourniture", this);
    deleteButton = new QPushButton("Supprimer les types sélectionnées", this);

    connect(addButton, &QPushButton::clicked, this, &ViewTypesWindow::addTypes);
    connect(deleteButton, &QPushButton::clicked, this, &ViewTypesWindow::deleteSelectedTypes);

    layout->addWidget(typesTable);
    layout->addWidget(addButton);
    layout->addWidget(deleteButton);
    setLayout(layout);

    refreshTable();
}

void ViewTypesWindow::addTypes() {
    // Authentification d'abord
    QJsonObject authRequest{
        {"command", "AUTHENTICATE"},
        {"username", "admin"},
        {"password", "admin"}
    };
    client->sendRequest(authRequest);

    // Puis ajout de la couleur
    bool ok;
    QString typeName = QInputDialog::getText(this, "Nouveau type",
                                              "Nom du type:", QLineEdit::Normal,
                                              "", &ok);
    if (ok && !typeName.isEmpty()) {
        QJsonObject request{
            {"command", "SET"},
            {"table", "types"},
            {"name", typeName}
        };

        QJsonObject response = client->sendRequest(request);
        if (response["MESSAGE"].toString() == "Type added successfully") {
            QMessageBox::information(this, "Succès", "Type ajouté avec succès!");
            refreshTable();
        } else {
            QMessageBox::warning(this, "Erreur", response["MESSAGE"].toString());
        }
    }
}
void ViewTypesWindow::deleteSelectedTypes() {

    QJsonObject authRequest{
        {"command", "AUTHENTICATE"},
        {"username", "admin"},
        {"password", "admin"}
    };
    client->sendRequest(authRequest);
    QList<int> selectedRows;
    for (int row = 0; row < typesTable->rowCount(); ++row) {
        if (typesTable->item(row, 0)->checkState() == Qt::Checked) {
            QString typeName = typesTable->item(row, 1)->text();
            QJsonObject request{
                {"command", "DELETE"},
                {"table", "types"},
                {"name", typeName}
            };

            client->sendRequest(request);
        }
    }
    refreshTable();
}

void ViewTypesWindow::refreshTable() {
    QJsonObject request{
        {"command", "GET"},
        {"table", "types"}
    };

    QJsonObject response = client->sendRequest(request);
    updateTable();
}

void ViewTypesWindow::updateTable() {
    QJsonObject request{
        {"command", "GET"},
        {"table", "types"}
    };

    QJsonObject response = client->sendRequest(request);
    QJsonArray types;

    // Gérer correctement le type de réponse
    if (response.contains("types")) {
        types = response["types"].toArray();
    } else if (response.contains("users")) {
        types = response["users"].toArray();
    }

    typesTable->setRowCount(types.size());

    for (int row = 0; row < types.size(); ++row) {
        QJsonObject type = types[row].toObject();

        // Case à cocher
        QTableWidgetItem *checkItem = new QTableWidgetItem();
        checkItem->setFlags(Qt::ItemIsUserCheckable | Qt::ItemIsEnabled);
        checkItem->setCheckState(Qt::Unchecked);
        typesTable->setItem(row, 0, checkItem);

        // Nom de la couleur
        QTableWidgetItem *nameItem = new QTableWidgetItem(type["name"].toString());
        typesTable->setItem(row, 1, nameItem);
    }

    typesTable->resizeColumnsToContents();
}
ViewTypesWindow::~ViewTypesWindow() {}
