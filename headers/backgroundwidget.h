#ifndef BACKGROUND_WIDGET_H
#define BACKGROUND_WIDGET_H

#include <QWidget>
#include <QPixmap>

class BackgroundWidget : public QWidget
{
    Q_OBJECT

public:
    explicit BackgroundWidget(QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QPixmap m_backgroundImage;
};

#endif // BACKGROUND_WIDGET_H
