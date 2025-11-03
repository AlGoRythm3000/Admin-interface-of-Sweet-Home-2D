#ifndef VIEWCOLORSWINDOW_H
#define VIEWCOLORSWINDOW_H

#include <QWidget>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QPushButton>
#include "headers/client.h"

class ViewColorsWindow : public QWidget {
    Q_OBJECT

public:
    explicit ViewColorsWindow(Client *client, QWidget *parent = nullptr);
    ~ViewColorsWindow();

private slots:
    void addColor();
    void deleteSelectedColors();
    void refreshTable();

private:
    void updateTable();
    QTableWidget *colorsTable;
    QPushButton *addButton;
    QPushButton *deleteButton;
    Client *client;
};

#endif
