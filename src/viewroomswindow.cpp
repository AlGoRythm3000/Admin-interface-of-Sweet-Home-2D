#include "headers/viewroomswindow.h"
#include <QTableWidgetItem>
#include <QMessageBox>
#include <QInputDialog>
#include <QHeaderView>
#include "headers/interfaceadmin.h"

ViewRoomsWindow::ViewRoomsWindow(Client *client, QWidget *parent)
    : QWidget(nullptr), client(client)
{
    setWindowTitle("Gestion des Pièces");
    resize(400, 300);
    setWindowFlags(Qt::Window);

    QVBoxLayout *layout = new QVBoxLayout(this);

    roomsTable = new QTableWidget(this);
    roomsTable->setColumnCount(2);
    roomsTable->setHorizontalHeaderLabels(QStringList() << "Sélectionner" << "Nom de la pièce");
    roomsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    roomsTable->horizontalHeader()->setStretchLastSection(true);

    addButton = new QPushButton("Ajouter une pièce", this);
    deleteButton = new QPushButton("Supprimer les pièces sélectionnées", this);

    connect(addButton, &QPushButton::clicked, this, &ViewRoomsWindow::addRoom);
    connect(deleteButton, &QPushButton::clicked, this, &ViewRoomsWindow::deleteSelectedRooms);

    layout->addWidget(roomsTable);
    layout->addWidget(addButton);
    layout->addWidget(deleteButton);
    setLayout(layout);

    refreshTable();
}

void ViewRoomsWindow::addRoom() {
    QJsonObject authRequest{
        {"command", "AUTHENTICATE"},
        {"username", "admin"},
        {"password", "admin"}
    };
    client->sendRequest(authRequest);

    bool ok;
    QString roomName = QInputDialog::getText(this, "Nouvelle Pièce",
                                             "Nom de la pièce:", QLineEdit::Normal,
                                             "", &ok);
    if (ok && !roomName.isEmpty()) {
        QJsonObject request{
            {"command", "SET"},
            {"table", "rooms"},
            {"name", roomName}
        };

        QJsonObject response = client->sendRequest(request);
        if (response["MESSAGE"].toString() == "Room added successfully") {
            QMessageBox::information(this, "Succès", "Pièce ajoutée avec succès!");
            refreshTable();
        } else {
            QMessageBox::warning(this, "Erreur", response["MESSAGE"].toString());
        }
    }
}

void ViewRoomsWindow::deleteSelectedRooms() {
    QJsonObject authRequest{
        {"command", "AUTHENTICATE"},
        {"username", "admin"},
        {"password", "admin"}
    };
    client->sendRequest(authRequest);

    for (int row = 0; row < roomsTable->rowCount(); ++row) {
        if (roomsTable->item(row, 0)->checkState() == Qt::Checked) {
            QString roomName = roomsTable->item(row, 1)->text();
            QJsonObject request{
                {"command", "DELETE"},
                {"table", "rooms"},
                {"name", roomName}
            };

            client->sendRequest(request);
        }
    }
    refreshTable();
}

void ViewRoomsWindow::refreshTable() {
    QJsonObject request{
        {"command", "GET"},
        {"table", "rooms"}
    };

    QJsonObject response = client->sendRequest(request);
    updateTable();
}

void ViewRoomsWindow::updateTable() {
    QJsonObject request{
        {"command", "GET"},
        {"table", "rooms"}
    };

    QJsonObject response = client->sendRequest(request);
    QJsonArray rooms;

    if (response.contains("rooms")) {
        rooms = response["rooms"].toArray();
    } else if (response.contains("users")) {  // Le serveur renvoie "users" au lieu de "rooms"
        QJsonArray users = response["users"].toArray();
        rooms = QJsonArray();
        for (const QJsonValue &value : users) {
            QJsonObject room;
            room["name"] = value.toObject()["name"];
            rooms.append(room);
        }
    }

    roomsTable->setRowCount(rooms.size());

    for (int row = 0; row < rooms.size(); ++row) {
        QJsonObject room = rooms[row].toObject();

        QTableWidgetItem *checkItem = new QTableWidgetItem();
        checkItem->setFlags(Qt::ItemIsUserCheckable | Qt::ItemIsEnabled);
        checkItem->setCheckState(Qt::Unchecked);
        roomsTable->setItem(row, 0, checkItem);

        QTableWidgetItem *nameItem = new QTableWidgetItem(room["name"].toString());
        roomsTable->setItem(row, 1, nameItem);
    }

    roomsTable->resizeColumnsToContents();
}

ViewRoomsWindow::~ViewRoomsWindow() {}
