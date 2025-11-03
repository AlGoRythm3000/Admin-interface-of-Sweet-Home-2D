#ifndef LOGINWINDOW_H
#define LOGINWINDOW_H

#include <QWidget>

class QPushButton;

class LoginWindow : public QWidget {
    Q_OBJECT

public:
    explicit LoginWindow(QWidget *parent = nullptr);
    ~LoginWindow();

private slots:
    void openLoginPage(); // Slot pour ouvrir la page de connexion

private:
    QPushButton *loginButton;
};

#endif // LOGINWINDOW_H
