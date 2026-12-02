#include "Tema.h"

#include <QLabel>
#include <QPalette>
#include <QPushButton>

namespace Tema {

QString fuenteMono(int pixeles, bool negrita)
{
    return QString("font-family: 'Consolas'; font-size: %1px; font-weight: %2;")
        .arg(pixeles)
        .arg(negrita ? "bold" : "normal");
}

void aplicarFondo(QWidget *pantalla)
{
    QPalette paleta = pantalla->palette();
    paleta.setColor(QPalette::Window, FONDO);
    pantalla->setPalette(paleta);
    pantalla->setAutoFillBackground(true);
}

QLabel *crearTitulo(QWidget *padre, const QString &texto, int pixeles)
{
    auto *titulo = new QLabel(texto, padre);
    titulo->setAlignment(Qt::AlignCenter);
    titulo->setStyleSheet(QString("color: %1; %2 letter-spacing: 3px;")
                              .arg(ACENTO.name(), fuenteMono(pixeles)));
    return titulo;
}

QLabel *crearEtiqueta(QWidget *padre, const QString &texto, int pixeles, const QColor &color)
{
    auto *etiqueta = new QLabel(texto, padre);
    etiqueta->setStyleSheet(QString("color: %1; %2").arg(color.name(), fuenteMono(pixeles, false)));
    return etiqueta;
}

QPushButton *crearBoton(QWidget *padre, const QString &texto, const QColor &base, const QColor &hover,
                        int ancho, int alto, int pixelesFuente)
{
    auto *boton = new QPushButton(texto, padre);
    boton->setFixedSize(ancho, alto);
    boton->setCursor(Qt::PointingHandCursor);
    boton->setStyleSheet(QString("QPushButton { background-color: %1; color: #FFFFFF; %2"
                                 " border: 2px solid #FFFFFF; border-radius: 8px; }"
                                 "QPushButton:hover { background-color: %3; }"
                                 "QPushButton:pressed { padding-top: 3px; }")
                             .arg(base.name(), fuenteMono(pixelesFuente), hover.name()));
    return boton;
}

QString estiloCampoTexto()
{
    return QString("QLineEdit { background-color: %1; color: #FFFFFF; %2 padding: 10px 14px;"
                   " border: 2px solid %3; border-radius: 8px; }"
                   "QLineEdit:focus { border: 2px solid %4; }")
        .arg(PANEL.name(), fuenteMono(17, false), BORDE.name(), ACENTO.name());
}

QString estiloMensaje(const QColor &color)
{
    return QString("color: %1; %2").arg(color.name(), fuenteMono(14, false));
}

}
