#ifndef VIEWADMINSWINDOW_H
#define VIEWADMINSWINDOW_H

#include <QWidget>
#include <QTableWidget>
#include <QVBoxLayout>

class ViewAdminsWindow : public QWidget {
    Q_OBJECT

public:
    explicit ViewAdminsWindow(const QMap<QString, QString> &admins, QWidget *parent = nullptr);
    ~ViewAdminsWindow();

private:
    QTableWidget *adminsTable;
    QVBoxLayout *layout;
};

#endif // VIEWADMINSWINDOW_H
