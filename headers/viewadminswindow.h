#ifndef VIEWADMINSWINDOW_H
#define VIEWADMINSWINDOW_H

#include <QWidget>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QCheckBox>
#include <QPushButton>
#include "headers/client.h"

class ViewAdminsWindow : public QWidget {
    Q_OBJECT

public:
    explicit ViewAdminsWindow(Client *client, QWidget *parent = nullptr);
    ~ViewAdminsWindow();

private slots:
    void togglePasswordVisibility(bool checked);
    void deleteSelectedAdmins();
    void refreshTable();

private:
    void updateTable();
    QTableWidget *adminsTable;
    QCheckBox *showPasswordsCheckBox;
    QPushButton *deleteButton;
    Client *client;
    QVector<QPair<QString, bool>> currentUsers;

    bool canDeleteAdmin(const QList<QString> &adminsToDelete);
};

#endif // VIEWADMINSWINDOW_H
