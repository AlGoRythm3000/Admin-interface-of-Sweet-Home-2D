#include "headers/addfurniturewindow.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QValidator>

AddFurnitureWindow::AddFurnitureWindow(Client *client, QWidget *parent)
    : QDialog(parent), client(client)
{
    setWindowTitle("Ajouter un meuble");
    resize(400, 500);
    initializeUI();
    refreshComboBoxes();
}

void AddFurnitureWindow::initializeUI() {
    QVBoxLayout *layout = new QVBoxLayout(this);

    nameInput = new QLineEdit(this);
    nameInput->setPlaceholderText("Nom du meuble");

    roomComboBox = new QComboBox(this);
    typeComboBox = new QComboBox(this);
    colorComboBox = new QComboBox(this);

    xDimensionInput = new QLineEdit(this);
    xDimensionInput->setPlaceholderText("Longueur (cm)");
    xDimensionInput->setValidator(new QIntValidator(0, 1000, this));

    yDimensionInput = new QLineEdit(this);
    yDimensionInput->setPlaceholderText("Largeur (cm)");
    yDimensionInput->setValidator(new QIntValidator(0, 1000, this));

    priceInput = new QLineEdit(this);
    priceInput->setPlaceholderText("Prix (€)");
    priceInput->setValidator(new QIntValidator(0, 1000000, this));

    submitButton = new QPushButton("Ajouter", this);

    layout->addWidget(new QLabel("Nom:"));
    layout->addWidget(nameInput);
    layout->addWidget(new QLabel("Pièce:"));
    layout->addWidget(roomComboBox);
    layout->addWidget(new QLabel("Type:"));
    layout->addWidget(typeComboBox);
    layout->addWidget(new QLabel("Couleur:"));
    layout->addWidget(colorComboBox);
    layout->addWidget(new QLabel("Dimensions:"));
    layout->addWidget(xDimensionInput);
    layout->addWidget(yDimensionInput);
    layout->addWidget(new QLabel("Prix:"));
    layout->addWidget(priceInput);
    layout->addWidget(submitButton);

    connect(submitButton, &QPushButton::clicked, this, &AddFurnitureWindow::onAddFurnitureClicked);
}

void AddFurnitureWindow::refreshComboBoxes() {
    // Authentification
    QJsonObject authRequest{
        {"command", "AUTHENTICATE"},
        {"username", "admin"},
        {"password", "admin"}
    };
    client->sendRequest(authRequest);
    loadTypes();
    loadRooms();
    loadColors();
}

void AddFurnitureWindow::loadRooms() {
    QJsonObject request{{"command", "GET"}, {"table", "rooms"}};
    QJsonObject response = client->sendRequest(request);

    roomComboBox->clear();
    if (response.contains("users")) {
        QJsonArray rooms = response["users"].toArray();
        for (const QJsonValue &value : rooms) {
            roomComboBox->addItem(value.toObject()["name"].toString());
        }
    }
}

void AddFurnitureWindow::loadTypes() {
    QJsonObject request{{"command", "GET"}, {"table", "types"}};
    QJsonObject response = client->sendRequest(request);

    typeComboBox->clear();
    if (response.contains("users")) {
        QJsonArray types = response["users"].toArray();
        for (const QJsonValue &value : types) {
            typeComboBox->addItem(value.toObject()["name"].toString());
        }
    }
}

void AddFurnitureWindow::loadColors() {
    QJsonObject request{{"command", "GET"}, {"table", "colors"}};
    QJsonObject response = client->sendRequest(request);

    colorComboBox->clear();
    if (response.contains("users")) {
        QJsonArray colors = response["users"].toArray();
        for (const QJsonValue &value : colors) {
            colorComboBox->addItem(value.toObject()["name"].toString());
        }
    }
}

void AddFurnitureWindow::onAddFurnitureClicked() {
    QJsonObject authRequest{
        {"command", "AUTHENTICATE"},
        {"username", "admin"},
        {"password", "admin"}
    };
    client->sendRequest(authRequest);

    QJsonObject request{
        {"command", "SET"},
        {"table", "fournitures"},
        {"name", nameInput->text()},
        {"room", roomComboBox->currentText()},
        {"type", typeComboBox->currentText()},
        {"color", colorComboBox->currentText()},
        {"x_dimension", xDimensionInput->text().toInt()},
        {"y_dimension", yDimensionInput->text().toInt()},
        {"image_path", "None"},
        {"price", priceInput->text().toInt()}
    };

    QJsonObject response = client->sendRequest(request);
    if (response["MESSAGE"].toString().contains("successfully")) {
        QMessageBox::information(this, "Succès", "Meuble ajouté avec succès!");
        accept();
    } else {
        QMessageBox::warning(this, "Erreur", response["MESSAGE"].toString());
    }
}

AddFurnitureWindow::~AddFurnitureWindow() {}
