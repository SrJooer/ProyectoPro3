#ifndef TEMA_H
#define TEMA_H

#include <QColor>
#include <QFont>
#include <QString>

class QImage;
class QLabel;
class QPainter;
class QPixmap;
class QRectF;
class QPushButton;
class QWidget;

/**
 * Apariencia compartida por todo el juego: colores, fuente de letra y funciones que
 * crean botones, títulos y campos con el mismo estilo. El estilo vive en un solo
 * lugar en vez de repetirse en cada pantalla.
 * Las imágenes opcionales (logo, botones) se piden con GestorImagenes / Assets.h.
 */
namespace Tema {

// ---- Interfaz: paleta pastel mágica ---------------------------------------------
inline const QColor FONDO("#6B5CA5");           // lavanda crepúsculo (fondo de menús y juego)
inline const QColor PANEL("#5A4C94");           // paneles y tablas (un poco más oscuro que el fondo)
inline const QColor BORDE("#C9B8FF");
inline const QColor ACENTO("#FFE38A");          // amarillo mantequilla (títulos y destacados)
inline const QColor CONTORNO("#3D2F5C");        // contorno oscuro suave, estilo caricatura
inline const QColor TEXTO_BOTON("#3D2F5C");     // texto oscuro sobre botones pastel (buen contraste)
inline const QColor VELO_VIDEO(107, 92, 165, 70); // tinte lavanda sobre el video de fondo (unifica colores y ayuda a leer)
inline const QColor VELO(61, 47, 92, 200);      // velo semitransparente de los menús en partida
inline const QColor ROSA("#F7A8C8");
inline const QColor ROSA_CLARO("#FBC4DA");
inline const QColor AZUL("#8ED8F7");
inline const QColor AZUL_CLARO("#B5E6FA");
inline const QColor VERDE_AGUA("#8EE0C4");
inline const QColor VERDE_AGUA_CLARO("#B4EED9");
inline const QColor MORADO("#C7B4F0");          // botones secundarios (volver, cerrar sesión)
inline const QColor MORADO_CLARO("#DCCFF7");
inline const QColor EXITO("#C8F7A8");
inline const QColor ERROR_TEXTO("#FFB3C1");

// ---- Juego -----------------------------------------------------------------
/** Los bloques simples se pintan de un color distinto por fila (arcoíris pastel). */
inline const QColor BLOQUE_SIMPLE_FILAS[5] = {QColor("#B0DF8A"), QColor("#8CD9A0"), QColor("#6EC59A"),
                                              QColor("#52B67E"), QColor("#4CBBA2")};   // verdes (de lima a jade)
inline const QColor BLOQUE_REFORZADO[3] = {QColor("#BEDCA0"), QColor("#84CC80"), QColor("#56BE78")}; // 1, 2 y 3 golpes restantes
inline const QColor BLOQUE_INDESTRUCTIBLE("#8E9AA0");           // acero
inline const QColor BLOQUE_INDESTRUCTIBLE_BORDE("#D4DDE0");
inline const QColor BLOQUE_CONTORNO("#2E4A3A");                 // contorno verde bosque de los bloques
inline const QColor PALETA("#FFE38A");
inline const QColor PALETA_BORDE("#3D2F5C");
inline const QColor PELOTA("#FFFFFF");
inline const QColor PELOTA_BORDE("#3D2F5C");
inline const QColor LASER("#FBC4DA");
inline const QColor PARED("#B5E6FA");
inline const QColor FRANJA_HUD("#3D2F5C");
/** Power-ups que no comparten color con la interfaz. */
inline const QColor POWERUP_PELOTAS("#9EC9FF");
inline const QColor POWERUP_PUNTOS("#FFC46B");
inline const QColor POWERUP_VELOCIDAD("#FFAD9E");
inline const QColor POWERUP_BOMBA("#B9A3F0");      // lila
inline const QColor POWERUP_ESCUDO("#9FEAF0");     // aguamarina
inline const QColor POWERUP_HIELO("#E3F4FF");      // hielo
inline const QColor POWERUP_FUEGO("#FF9A6B");      // naranja
/** Elementos del modo libre. */
inline const QColor PELOTA_FUEGO("#FF8A5C");       // aura de la pelota de fuego
inline const QColor ESCUDO("#9FEAF0");             // piso temporal
inline const QColor LINEA_PELIGRO("#FF8FB1");      // línea que los bloques no deben cruzar
inline const QColor CAOS("#FF7FA8");               // tinte que late durante el modo caos

// ---- Escala (pantalla completa) ------------------------------------------------
/**
 * Toda la interfaz se diseñó para 800x600. En pantalla completa se multiplica por un
 * factor para que se vea del mismo tamaño relativo en cualquier monitor.
 * El juego (QGraphicsView) se escala solo; esto es para los menús y botones.
 */
void configurarEscala(double factor);
double escala();
/** Convierte una medida de diseño (pensada para 800x600) a píxeles reales. */
int px(double valorDiseno);
/** Dibuja la imagen cubriendo todo el rectángulo sin deformarla (recorta lo que sobra). */
void dibujarCubriendo(QPainter *pintor, const QRectF &destino, const QPixmap &imagen);
/** Lo mismo con un fotograma de video. */
void dibujarCubriendo(QPainter *pintor, const QRectF &destino, const QImage &imagen);

// ---- Fuente ----------------------------------------------------------------
/** Carga la fuente personalizada (Recursos/Fuentes/juego.ttf) si existe. Llamar una vez al iniciar. */
void cargarFuentePersonalizada();
/** Fuente del juego: la personalizada, o Comic Sans MS / Segoe Print / Trebuchet MS si no hay.
 *  SIN escala: se usa dentro de la escena del juego, que ya se escala completa. */
QFont fuenteJuego(int pixeles, bool negrita = true);
/** Lo mismo en formato de hoja de estilo, CON escala (para widgets de los menús). */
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
