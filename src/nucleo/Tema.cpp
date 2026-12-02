#include "Tema.h"
#include "Assets.h"
#include "GestorImagenes.h"
#include "RutasApp.h"

#include <QDir>
#include <QFontDatabase>
#include <QGraphicsDropShadowEffect>
#include <QImage>
#include <QLabel>
#include <QPainter>
#include <QPixmap>
#include <QPushButton>

#include <algorithm>

namespace Tema {

namespace {

QString familiaPersonalizada;   // vacía si no se cargó una fuente propia
double factorEscala = 1.0;      // 1.0 = tamaño original de 800x600

/** Letras sucesivas de un título usan estos colores, en orden. */
const QColor COLORES_TITULO[] = {QColor("#F7A8C8"), QColor("#FFE38A"), QColor("#A8E6B8"),
                                 QColor("#8ED8F7"), QColor("#D9C6FF")};

QStringList familias()
{
    QStringList lista;
    if (!familiaPersonalizada.isEmpty())
        lista << familiaPersonalizada;
    lista << "Comic Sans MS" << "Segoe Print" << "Trebuchet MS";
    return lista;
}

}

void configurarEscala(double factor)
{
    factorEscala = std::clamp(factor, 0.5, 4.0);
}

double escala()
{
    return factorEscala;
}

int px(double valorDiseno)
{
    return std::max(1, qRound(valorDiseno * factorEscala));
}

namespace {

/** Parte central de la imagen que, estirada al destino, lo cubre sin deformarse. */
QRectF recorteCubriendo(const QRectF &destino, const QSizeF &tamanoImagen)
{
    const double proporcionDestino = destino.width() / destino.height();
    QRectF origen(QPointF(0, 0), tamanoImagen);
    if (origen.width() / origen.height() > proporcionDestino) {
        const double anchoUtil = origen.height() * proporcionDestino;
        origen.setX((origen.width() - anchoUtil) / 2);
        origen.setWidth(anchoUtil);
    } else {
        const double altoUtil = origen.width() / proporcionDestino;
        origen.setY((origen.height() - altoUtil) / 2);
        origen.setHeight(altoUtil);
    }
    return origen;
}

}

void dibujarCubriendo(QPainter *pintor, const QRectF &destino, const QPixmap &imagen)
{
    if (imagen.isNull() || destino.isEmpty())
        return;
    pintor->setRenderHint(QPainter::SmoothPixmapTransform);
    pintor->drawPixmap(destino, imagen, recorteCubriendo(destino, imagen.size()));
}

void dibujarCubriendo(QPainter *pintor, const QRectF &destino, const QImage &imagen)
{
    if (imagen.isNull() || destino.isEmpty())
        return;
    pintor->setRenderHint(QPainter::SmoothPixmapTransform);
    pintor->drawImage(destino, imagen, recorteCubriendo(destino, imagen.size()));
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
        .arg(px(pixeles))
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
    sombra->setOffset(px(3), px(4));
    sombra->setColor(CONTORNO);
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
    logo->setPixmap(imagen.scaled(px(520), px(140), Qt::KeepAspectRatio, Qt::SmoothTransformation));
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
    boton->setFixedSize(px(ancho), px(alto));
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
        const int borde = px(std::min(16, alto / 4));   // en botones bajos el borde se reduce para que quepa el texto
        boton->setStyleSheet(QString("QPushButton { border-image: url(\"%1\") 16 16 16 16 stretch stretch;"
                                     " border-width: %5px; color: %6; %4 }"
                                     "QPushButton:hover { border-image: url(\"%2\") 16 16 16 16 stretch stretch; }"
                                     "QPushButton:pressed { border-image: url(\"%3\") 16 16 16 16 stretch stretch; }")
                                 .arg(rutaNormal, rutaHover, rutaPresionado, fuenteCss(pixelesFuente)).arg(borde).arg(TEXTO_BOTON.name()));
        return boton;
    }

    // Sin imagen: botón pastel con contorno oscuro y "relieve" (borde inferior más grueso)
    // que se hunde al pulsarlo, al estilo de los juegos caricaturescos.
    boton->setStyleSheet(QString("QPushButton { background-color: %1; color: %5; %2"
                                 " border: %6px solid %7; border-bottom: %8px solid %7; border-radius: %9px; }"
                                 "QPushButton:hover { background-color: %4; }"
                                 "QPushButton:pressed { background-color: %3; border-bottom: %6px solid %7;"
                                 " padding-top: %10px; }")
                             .arg(base.name(), fuenteCss(pixelesFuente), base.darker(115).name(), hover.name(),
                                  TEXTO_BOTON.name())
                             .arg(px(3)).arg(CONTORNO.name()).arg(px(7)).arg(px(18)).arg(px(4)));
    return boton;
}

QString estiloCampoTexto()
{
    return QString("QLineEdit { background-color: white; color: %4; %1 padding: %5px %6px;"
                   " border: %7px solid %2; border-radius: %8px; }"
                   "QLineEdit:focus { border: %7px solid %3; }")
        .arg(fuenteCss(18, false), CONTORNO.name(), ROSA.name(), CONTORNO.name())
        .arg(px(8)).arg(px(16)).arg(px(3)).arg(px(16));
}

QString estiloMensaje(const QColor &color)
{
    return QString("color: %1; %2").arg(color.name(), fuenteCss(15));
}

}
