#ifndef LOGINPAGE_H
#define LOGINPAGE_H

#include <QWidget>
#include "headers/client.h"

class QLineEdit;
class QPushButton;

class LoginPage : public QWidget {
    Q_OBJECT

public:
    explicit LoginPage(QWidget *parent = nullptr);
    ~LoginPage();

signals:
    void closeParent(); // Signal pour restaurer la fenêtre parent
    void logoutRequested();

private slots:
    void validateCredentials();
    void onLogout();


private:
    void setupUI();
    QLineEdit *usernameField;
    QLineEdit *passwordField;
    QPushButton *submitButton;
    Client *client;
};

#endif // LOGINPAGE_H
