#ifndef TEMA_H
#define TEMA_H

#include <QColor>
#include <QFont>
#include <QString>

class QLabel;
class QPushButton;
class QWidget;

/**
 * Apariencia compartida por todo el juego: colores, fuente de letra y funciones que
 * crean botones, títulos y campos con el mismo estilo. El estilo vive en un solo
 * lugar en vez de repetirse en cada pantalla.
 * Las imágenes opcionales (logo, botones) se piden con GestorImagenes / Assets.h.
 */
namespace Tema {

// ---- Interfaz: paleta alegre ---------------------------------------------------
inline const QColor FONDO("#2A1B5E");           // morado profundo
inline const QColor PANEL("#3A2A80");
inline const QColor BORDE("#7C69E0");
inline const QColor ACENTO("#FFD84D");          // amarillo sol (títulos)
inline const QColor ROSA("#FF5FA2");
inline const QColor ROSA_CLARO("#FF86B9");
inline const QColor AZUL("#3FA9F5");
inline const QColor AZUL_CLARO("#69BDF8");
inline const QColor VERDE_AGUA("#2FCB8D");
inline const QColor VERDE_AGUA_CLARO("#54DDA6");
inline const QColor MORADO("#8E6CFF");          // botones secundarios (volver, cerrar sesión)
inline const QColor MORADO_CLARO("#A98BFF");
inline const QColor EXITO("#7CFFB2");
inline const QColor ERROR_TEXTO("#FF8FA3");

// ---- Juego -----------------------------------------------------------------
/** Los bloques simples se pintan de un color distinto por fila (arcoíris). */
inline const QColor BLOQUE_SIMPLE_FILAS[5] = {QColor("#FF5FA2"), QColor("#4DD6FF"), QColor("#7CFF6B"),
                                              QColor("#B388FF"), QColor("#5B9DFF")};
inline const QColor BLOQUE_REFORZADO[3] = {QColor("#FFD9A8"), QColor("#FF9F43"), QColor("#D9480F")}; // 1, 2 y 3 golpes restantes
inline const QColor BLOQUE_INDESTRUCTIBLE("#6B7394");
inline const QColor BLOQUE_INDESTRUCTIBLE_BORDE("#C3CAE8");
inline const QColor PALETA("#FFD84D");
inline const QColor PALETA_BORDE("#FF9F1C");
inline const QColor PELOTA("#FFFFFF");
inline const QColor PELOTA_BORDE("#FF5FA2");
inline const QColor LASER("#FF86B9");
inline const QColor PARED("#5ED6FF");
inline const QColor FRANJA_HUD("#1E1347");

// ---- Fuente ----------------------------------------------------------------
/** Carga la fuente personalizada (Recursos/Fuentes/juego.ttf) si existe. Llamar una vez al iniciar. */
void cargarFuentePersonalizada();
/** Fuente del juego: la personalizada, o Comic Sans MS / Segoe Print / Trebuchet MS si no hay. */
QFont fuenteJuego(int pixeles, bool negrita = true);
/** Lo mismo en formato de hoja de estilo: "font-family: ...; font-size: ...px; font-weight: ...;". */
QString fuenteCss(int pixeles, bool negrita = true);

// ---- Piezas de interfaz ----------------------------------------------------
/** Título con cada letra de un color y una sombra dura, estilo dibujo animado. */
QLabel *crearTitulo(QWidget *padre, const QString &texto, int pixeles = 40);
/** Logo: la imagen de Assets::LOGO_TITULO si existe; si no, el título de colores. */
QLabel *crearLogo(QWidget *padre, const QString &texto, int pixeles = 54);
QLabel *crearEtiqueta(QWidget *padre, const QString &texto, int pixeles = 16, const QColor &color = Qt::white);
/** Botón grande y redondeado; con la imagen de Assets::BOTON_NORMAL si existe. */
QPushButton *crearBoton(QWidget *padre, const QString &texto, const QColor &base, const QColor &hover,
                        int ancho = 280, int alto = 58, int pixelesFuente = 21);
QString estiloCampoTexto();
QString estiloMensaje(const QColor &color);

}

#endif
