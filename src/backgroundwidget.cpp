#include "headers/backgroundwidget.h"
#include <QPainter>
#include <QResizeEvent>
#include <QFileDialog>
#include <QDebug>

BackgroundWidget::BackgroundWidget(QWidget *parent)
    : QWidget(parent)
{
    // Charge l'image de fond depuis un chemin direct
    m_backgroundImage = QPixmap("/home/gs/ssd/temp2/interface_connexionv5.3f/resources/plan_maison.png");  // Mets ici le chemin du fichier image
    if (m_backgroundImage.isNull()) {
        qDebug() << "Image failed to load!";
    }
}

void BackgroundWidget::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    // Dessine l'image redimensionnée pour s'adapter à la taille du widget
    painter.drawPixmap(0, 0, width(), height(), m_backgroundImage.scaled(width(), height(), Qt::KeepAspectRatioByExpanding));
}
