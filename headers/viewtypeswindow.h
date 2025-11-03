#ifndef VIEWTYPESWINDOW_H
#define VIEWTYPESWINDOW_H

#include <QWidget>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QPushButton>
#include "headers/client.h"

class ViewTypesWindow : public QWidget {
    Q_OBJECT

public:
    explicit ViewTypesWindow(Client *client, QWidget *parent = nullptr);
    ~ViewTypesWindow();

private slots:
    void addTypes();
    void deleteSelectedTypes();
    void refreshTable();

private:
    void updateTable();
    QTableWidget *typesTable;
    QPushButton *addButton;
    QPushButton *deleteButton;
    Client *client;
};

#endif // VIEWTYPESWINDOW_H
