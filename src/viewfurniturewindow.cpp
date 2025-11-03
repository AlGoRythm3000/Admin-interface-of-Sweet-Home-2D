#include "headers/viewfurniturewindow.h"
#include <QTableWidgetItem>
#include <QMessageBox>
#include <QFile>
#include <QDir>
#include <QCoreApplication>
#include <QDebug>
#include <QHeaderView>

ViewFurnitureWindow::ViewFurnitureWindow(const QMap<QString, QString> &furniture, QWidget *parent) : QWidget(parent), furnitureList(furniture) {
    setWindowTitle("Liste des pièces");
    resize(500, 300);

    QVBoxLayout *layout = new QVBoxLayout(this);

    // Initialisation de la table
    furnitureTable = new QTableWidget(this);
    furnitureTable->setColumnCount(5); // Deux colonnes : nom de la pièce, caractéristiques
    furnitureTable->setHorizontalHeaderLabels(QStringList() << "Nom de la pièce" << "Type de pièce associé"<<"Type de fourniture"<<"Longueur"<<"Largeur");
    furnitureTable->setRowCount(furniture.size());
    furnitureTable->setEditTriggers(QAbstractItemView::NoEditTriggers); // Empêcher l'édition
    furnitureTable->horizontalHeader()->setStretchLastSection(true);

    // Remplir la table
    int row = 0;
    for (auto it = furnitureList.begin(); it != furnitureList.end(); ++it) {
        furnitureTable->setItem(row, 0, new QTableWidgetItem(it.key())); // Nom de la pièce
        furnitureTable->setItem(row, 1, new QTableWidgetItem(it.value())); // Caractéristiques
        ++row;
    }

    // Bouton pour supprimer des pièces
    deleteButton = new QPushButton("Supprimer les pièces sélectionnées", this);
    connect(deleteButton, &QPushButton::clicked, this, &ViewFurnitureWindow::deleteSelectedFurniture);

    // Ajouter des widgets à la mise en page
    layout->addWidget(furnitureTable);
    layout->addWidget(deleteButton);

    setLayout(layout);
}

ViewFurnitureWindow::~ViewFurnitureWindow() {
    // Rien à nettoyer explicitement
}

void ViewFurnitureWindow::deleteSelectedFurniture() {
    QList<QString> furnitureToDelete;

    // Récupérer les lignes sélectionnées dans la table
    QList<QTableWidgetItem *> selectedItems = furnitureTable->selectedItems();
    for (QTableWidgetItem *item : selectedItems) {
        QString furnitureName = furnitureTable->item(item->row(), 0)->text();
        furnitureToDelete.append(furnitureName);
    }

    // Supprimer les pièces de la liste et mettre à jour la table
    for (const QString &furnitureName : furnitureToDelete) {
        furnitureList.remove(furnitureName);
    }

    saveFurnitureToFile(); // Sauvegarder les modifications
    updateTable(); // Rafraîchir la table
}

void ViewFurnitureWindow::updateTable() {
    furnitureTable->setRowCount(furnitureList.size());
    int row = 0;
    for (auto it = furnitureList.begin(); it != furnitureList.end(); ++it) {
        furnitureTable->setItem(row, 0, new QTableWidgetItem(it.key()));
        furnitureTable->setItem(row, 1, new QTableWidgetItem(it.value()));
        ++row;
    }
}

void ViewFurnitureWindow::saveFurnitureToFile() {
    QDir appDir = QCoreApplication::applicationDirPath();
    QFileInfo fileInfo(appDir.absoluteFilePath("../data.plan.txt"));
    QString filePath = fileInfo.absoluteFilePath();

    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Erreur", "Impossible d'ouvrir le fichier pour écrire.");
        return;
    }

    QTextStream out(&file);
    for (auto it = furnitureList.begin(); it != furnitureList.end(); ++it) {
        out << it.key() << ":" << it.value() << "\n";
    }

    file.close();
}

