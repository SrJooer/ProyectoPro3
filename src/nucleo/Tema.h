#ifndef TEMA_H
#define TEMA_H

#include <QColor>
#include <QString>

class QLabel;
class QPushButton;
class QWidget;

/**
 * Apariencia compartida por todas las pantallas: colores, y funciones que
 * crean botones, títulos y campos con el mismo estilo. Así el estilo vive en
 * un solo lugar en vez de repetirse en cada ventana.
 */
namespace Tema {

// ---- Interfaz --------------------------------------------------------------
inline const QColor FONDO("#0D0D1A");
inline const QColor PANEL("#161A2E");
inline const QColor BORDE("#4A4E69");
inline const QColor ACENTO("#FFD2A8");
inline const QColor ROJO("#E63946");
inline const QColor ROJO_CLARO("#FF5A67");
inline const QColor AZUL("#1D3557");
inline const QColor AZUL_CLARO("#2B4C7E");
inline const QColor VERDE_AGUA("#2A9D8F");
inline const QColor VERDE_AGUA_CLARO("#3BB5A6");
inline const QColor GRIS("#2B2D42");
inline const QColor GRIS_CLARO("#4A4E69");
inline const QColor EXITO("#80ED99");
inline const QColor ERROR_TEXTO("#FF6B6B");

// ---- Juego -----------------------------------------------------------------
inline const QColor BLOQUE_SIMPLE("#FFFFFF");
inline const QColor BLOQUE_REFORZADO[3] = {QColor("#FFD2A8"), QColor("#FF8A2A"), QColor("#A8430A")}; // 1, 2 y 3 golpes restantes
inline const QColor BLOQUE_INDESTRUCTIBLE("#5A5F73");
inline const QColor BLOQUE_INDESTRUCTIBLE_BORDE("#9AA0B8");
inline const QColor PALETA("#FFD2A8");
inline const QColor PELOTA("#FFFFFF");
inline const QColor LASER("#FF5A67");
inline const QColor PARED("#4A4E69");

QString fuenteMono(int pixeles, bool negrita = true);

/** Pinta el fondo oscuro del juego en una pantalla. */
void aplicarFondo(QWidget *pantalla);

QLabel *crearTitulo(QWidget *padre, const QString &texto, int pixeles = 36);
QLabel *crearEtiqueta(QWidget *padre, const QString &texto, int pixeles = 15, const QColor &color = Qt::white);
QPushButton *crearBoton(QWidget *padre, const QString &texto, const QColor &base, const QColor &hover,
                        int ancho = 260, int alto = 50, int pixelesFuente = 19);
QString estiloCampoTexto();
QString estiloMensaje(const QColor &color);

}

#endif
