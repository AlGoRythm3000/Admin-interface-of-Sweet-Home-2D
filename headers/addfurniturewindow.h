#ifndef ADDFURNITUREWINDOW_H
#define ADDFURNITUREWINDOW_H

#include <QDialog>
#include <QComboBox>
#include <QLineEdit>
#include <QPushButton>
#include "headers/client.h"

class AddFurnitureWindow : public QDialog {
    Q_OBJECT

public:
    explicit AddFurnitureWindow(Client *client, QWidget *parent = nullptr);
    ~AddFurnitureWindow();

private slots:
    void onAddFurnitureClicked();
    void refreshComboBoxes();

private:
    void initializeUI();
    void loadRooms();
    void loadTypes();
    void loadColors();

    QLineEdit *nameInput;
    QComboBox *roomComboBox;
    QComboBox *typeComboBox;
    QComboBox *colorComboBox;
    QLineEdit *xDimensionInput;
    QLineEdit *yDimensionInput;
    QLineEdit *priceInput;
    QPushButton *submitButton;
    Client *client;
};

#endif
