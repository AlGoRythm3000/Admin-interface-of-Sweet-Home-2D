#ifndef VIEWFURNITUREWINDOW_H
#define VIEWFURNITUREWINDOW_H

#include <QWidget>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QPushButton>
#include <QCheckBox>
#include <QMap>
#include "headers/client.h"

class ViewFurnitureWindow : public QWidget {
    Q_OBJECT

public:
    explicit ViewFurnitureWindow(const QMap<QString, QString> &furniture, QWidget *parent = nullptr);
    ~ViewFurnitureWindow();

private slots:
    void deleteSelectedFurniture();

private:
    void updateTable(); // Met à jour la table après suppression
    void saveFurnitureToFile(); // Sauvegarde les modifications dans le fichier

    QTableWidget *furnitureTable;
    QPushButton *deleteButton;
    QMap<QString, QString> furnitureList; // Liste des pièces et leurs caractéristiques
};

#endif // VIEWFURNITUREWINDOW_H
