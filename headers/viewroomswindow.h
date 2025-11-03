#ifndef VIEWROOMSWINDOW_H
#define VIEWROOMSWINDOW_H

#include <QWidget>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QPushButton>
#include "headers/client.h"

class ViewRoomsWindow : public QWidget {
    Q_OBJECT

public:
    explicit ViewRoomsWindow(Client *client, QWidget *parent = nullptr);
    ~ViewRoomsWindow();

private slots:
    void addRoom();
    void deleteSelectedRooms();
    void refreshTable();

private:
    void updateTable();
    QTableWidget *roomsTable;
    QPushButton *addButton;
    QPushButton *deleteButton;
    Client *client;
};

#endif
