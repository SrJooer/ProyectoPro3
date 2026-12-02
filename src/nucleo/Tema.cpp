#include "Tema.h"
#include "Assets.h"
#include "GestorImagenes.h"
#include "RutasApp.h"

#include <QDir>
#include <QFontDatabase>
#include <QGraphicsDropShadowEffect>
#include <QLabel>
#include <QPushButton>

#include <algorithm>

namespace Tema {

namespace {

QString familiaPersonalizada;   // vacía si no se cargó una fuente propia

/** Letras sucesivas de un título usan estos colores, en orden. */
const QColor COLORES_TITULO[] = {QColor("#FF5FA2"), QColor("#FFD84D"), QColor("#7CFFB2"),
                                 QColor("#69BDF8"), QColor("#C39BFF")};

QStringList familias()
{
    QStringList lista;
    if (!familiaPersonalizada.isEmpty())
        lista << familiaPersonalizada;
    lista << "Comic Sans MS" << "Segoe Print" << "Trebuchet MS";
    return lista;
}

}

void cargarFuentePersonalizada()
{
    const QString ruta = QDir(RutasApp::carpetaFuentes()).filePath(Assets::FUENTE_ARCHIVO);
    const int identificador = QFontDatabase::addApplicationFont(ruta);   // -1 si no existe
    if (identificador < 0)
        return;
    const QStringList cargadas = QFontDatabase::applicationFontFamilies(identificador);
    if (!cargadas.isEmpty())
        familiaPersonalizada = cargadas.first();
}

QFont fuenteJuego(int pixeles, bool negrita)
{
    QFont fuente;
    fuente.setFamilies(familias());
    fuente.setPixelSize(pixeles);
    fuente.setBold(negrita);
    return fuente;
}

QString fuenteCss(int pixeles, bool negrita)
{
    QStringList entre_comillas;
    for (const QString &familia : familias())
        entre_comillas << QString("'%1'").arg(familia);
    return QString("font-family: %1, sans-serif; font-size: %2px; font-weight: %3;")
        .arg(entre_comillas.join(", "))
        .arg(pixeles)
        .arg(negrita ? "bold" : "normal");
}

QLabel *crearTitulo(QWidget *padre, const QString &texto, int pixeles)
{
    QString html;
    int indiceColor = 0;
    for (const QChar &letra : texto) {
        if (letra.isSpace()) {
            html += "&nbsp;";
            continue;
        }
        const QColor &color = COLORES_TITULO[indiceColor++ % (sizeof(COLORES_TITULO) / sizeof(COLORES_TITULO[0]))];
        html += QString("<span style='color:%1;'>%2</span>").arg(color.name(), QString(letra).toHtmlEscaped());
    }

    auto *titulo = new QLabel(html, padre);
    titulo->setTextFormat(Qt::RichText);
    titulo->setAlignment(Qt::AlignCenter);
    titulo->setStyleSheet(fuenteCss(pixeles));

    // Sombra sin desenfoque: un contorno oscuro desplazado, como en los dibujos animados.
    auto *sombra = new QGraphicsDropShadowEffect(titulo);
    sombra->setBlurRadius(0);
    sombra->setOffset(3, 4);
    sombra->setColor(QColor("#140B38"));
    titulo->setGraphicsEffect(sombra);
    return titulo;
}

QLabel *crearLogo(QWidget *padre, const QString &texto, int pixeles)
{
    const QPixmap imagen = GestorImagenes::cargar(Assets::LOGO_TITULO);
    if (imagen.isNull())
        return crearTitulo(padre, texto, pixeles);

    auto *logo = new QLabel(padre);
    logo->setAlignment(Qt::AlignCenter);
    logo->setPixmap(imagen.scaled(520, 140, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    return logo;
}

QLabel *crearEtiqueta(QWidget *padre, const QString &texto, int pixeles, const QColor &color)
{
    auto *etiqueta = new QLabel(texto, padre);
    etiqueta->setStyleSheet(QString("color: %1; %2").arg(color.name(), fuenteCss(pixeles, false)));
    return etiqueta;
}

QPushButton *crearBoton(QWidget *padre, const QString &texto, const QColor &base, const QColor &hover,
                        int ancho, int alto, int pixelesFuente)
{
    auto *boton = new QPushButton(texto, padre);
    boton->setFixedSize(ancho, alto);
    boton->setCursor(Qt::PointingHandCursor);

    const QString rutaNormal = GestorImagenes::rutaDeArchivo(Assets::BOTON_NORMAL);
    if (!rutaNormal.isEmpty()) {
        // Con imagen: las esquinas de 16 px no se estiran y el centro sí (border-image).
        QString rutaHover = GestorImagenes::rutaDeArchivo(Assets::BOTON_HOVER);
        QString rutaPresionado = GestorImagenes::rutaDeArchivo(Assets::BOTON_PRESIONADO);
        if (rutaHover.isEmpty())
            rutaHover = rutaNormal;
        if (rutaPresionado.isEmpty())
            rutaPresionado = rutaNormal;
        const int borde = std::min(16, alto / 4);   // en botones bajos el borde se reduce para que quepa el texto
        boton->setStyleSheet(QString("QPushButton { border-image: url(\"%1\") 16 16 16 16 stretch stretch;"
                                     " border-width: %5px; color: white; %4 }"
                                     "QPushButton:hover { border-image: url(\"%2\") 16 16 16 16 stretch stretch; }"
                                     "QPushButton:pressed { border-image: url(\"%3\") 16 16 16 16 stretch stretch; }")
                                 .arg(rutaNormal, rutaHover, rutaPresionado, fuenteCss(pixelesFuente)).arg(borde));
        return boton;
    }

    // Sin imagen: botón de colores con "relieve" (borde inferior más oscuro) que se hunde al pulsarlo.
    boton->setStyleSheet(QString("QPushButton { background-color: %1; color: white; %2 border: none;"
                                 " border-bottom: 6px solid %3; border-radius: 18px; }"
                                 "QPushButton:hover { background-color: %4; }"
                                 "QPushButton:pressed { border-bottom: 2px solid %3; padding-top: 4px; }")
                             .arg(base.name(), fuenteCss(pixelesFuente), base.darker(150).name(), hover.name()));
    return boton;
}

QString estiloCampoTexto()
{
    return QString("QLineEdit { background-color: white; color: #2A1B5E; %1 padding: 8px 16px;"
                   " border: 3px solid %2; border-radius: 16px; }"
                   "QLineEdit:focus { border: 3px solid %3; }")
        .arg(fuenteCss(18, false), BORDE.name(), ROSA.name());
}

QString estiloMensaje(const QColor &color)
{
    return QString("color: %1; %2").arg(color.name(), fuenteCss(15));
}

}
