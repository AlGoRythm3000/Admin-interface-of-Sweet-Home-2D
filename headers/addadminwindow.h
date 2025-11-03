#ifndef ADDADMINWINDOW_H
#define ADDADMINWINDOW_H

#include <QWidget>
#include "headers/client.h"

class QLineEdit;
class QPushButton;
class QCheckBox;
#include <QDialog>

class AddAdminWindow : public QWidget {
    Q_OBJECT

public:
    explicit AddAdminWindow(Client *client, QWidget *parent = nullptr);
    ~AddAdminWindow();

signals:
    void adminAdded(); // Signal modifié pour indiquer juste qu'un admin a été ajouté

private slots:
    void validateAndSend(); // Valider les données

private:
    QPushButton *cancelButton;  // Nouveau bouton Annuler
    void setupUI();
    QLineEdit *usernameField;
    QLineEdit *passwordField;
    QPushButton *submitButton;
    QCheckBox *isAdminCheckBox;
    Client *client;
};

#endif // ADDADMINWINDOW_H
