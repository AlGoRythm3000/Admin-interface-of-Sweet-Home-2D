#ifndef LOGINPAGE_H
#define LOGINPAGE_H

#include <QWidget>

class QLineEdit;
class QPushButton;

class LoginPage : public QWidget {
    Q_OBJECT

public:
    explicit LoginPage(QWidget *parent = nullptr);
    ~LoginPage();

private slots:
    void validateCredentials(); // Vérifier les identifiants

private:
    QLineEdit *usernameField; // Champ pour le nom d'utilisateur
    QLineEdit *passwordField; // Champ pour le mot de passe
    QPushButton *submitButton; // Bouton pour valider
};

#endif // LOGINPAGE_H
