#ifndef ASSETS_H
#define ASSETS_H

/**
 * ============================================================================
 *  ASSETS: dónde buscar cada imagen del juego
 * ============================================================================
 * Cada constante es la dirección de UNA imagen. Para cambiar el aspecto del
 * juego solo hay que guardar la imagen en esa dirección (o cambiar la constante).
 *
 * Si la imagen NO existe o no se puede abrir, el juego dibuja el gráfico por
 * defecto (formas y colores). Así se puede ir agregando imágenes de a poco.
 *
 * Formas válidas de escribir una dirección:
 *   - Relativa:  "juego/pelota.png"        -> carpeta  Recursos/Imagenes/  junto al .exe
 *   - Absoluta:  "C:/Users/yo/pelota.png"
 *   - Recurso:   "qrc:/imagenes/pelota.png" (si se agrega al archivo recursos.qrc)
 *
 * Recomendaciones para las imágenes:
 *   - Formato PNG con fondo transparente (los fondos de pantalla pueden ser JPG).
 *   - Se recomienda crearlas al DOBLE del tamaño en que se dibujan para que se vean nítidas.
 *   - Mantener la PROPORCIÓN indicada; si no coincide, la imagen se estira.
 *
 * Después de compilar, CMake copia Recursos/Imagenes junto al ejecutable.
 */
namespace Assets {

// ---------------------------------------------------------------------------
//  FONDOS DE PANTALLA  (800 x 600 px, proporción 4:3)
// ---------------------------------------------------------------------------
/** Fondo de todos los menús y pantallas (inicio de sesión, niveles, ranking...). 800x600, 4:3. */
inline constexpr const char *FONDO_MENU = "fondos/menu.png";
/** Fondo del juego cuando un nivel no tiene el suyo. 800x600, 4:3. La franja de arriba (48 px) la tapa el marcador. */
inline constexpr const char *FONDO_JUEGO = "fondos/juego.png";
/** Fondos propios de cada nivel (opcionales). 800x600, 4:3. */
inline constexpr const char *FONDO_NIVEL[3] = {
    "fondos/nivel1.png",
    "fondos/nivel2.png",
    "fondos/nivel3.png",
};

// ---------------------------------------------------------------------------
//  MENÚS
// ---------------------------------------------------------------------------
/** Logo del título del menú principal. Recomendado 1040x280 px (proporción 3.7:1); se muestra a 520x140 como máximo. */
inline constexpr const char *LOGO_TITULO = "menu/logo.png";
/** Botones: UN diseño para todos los botones, con el texto encima. Recomendado 560x116 px (≈4.8:1), se muestra a 280x58.
 *  Las esquinas (32 px de la imagen) no se estiran; el centro sí. */
inline constexpr const char *BOTON_NORMAL = "menu/boton.png";
inline constexpr const char *BOTON_HOVER = "menu/boton_hover.png";        // con el ratón encima (si falta se usa BOTON_NORMAL)
inline constexpr const char *BOTON_PRESIONADO = "menu/boton_presionado.png"; // al hacer clic (si falta se usa BOTON_NORMAL)

/** Video de fondo de los menús: MP4 en bucle y sin audio, dentro de Recursos/Videos/ (NO de Recursos/Imagenes/).
 *  Si falta o no se puede reproducir, los menús usan FONDO_MENU o las burbujas. */
inline constexpr const char *VIDEO_MENU = "bosque_menu.mp4";

// ---------------------------------------------------------------------------
//  OBJETOS DEL JUEGO
// ---------------------------------------------------------------------------
/** Pelota. Recomendado 64x64 px (1:1), fondo transparente; se dibuja a 14x14. */
inline constexpr const char *PELOTA = "juego/pelota.png";

/** Paleta. Recomendado 440x40 px (11:1); se dibuja de 110x10 y se estira cuando se alarga o se acorta. */
inline constexpr const char *PALETA = "juego/paleta.png";

/** Bloques. Recomendado 140x48 px (35:12) o el doble (280x96); se dibujan a 70x24. */
inline constexpr const char *BLOQUE_SIMPLE = "juego/bloque_simple.png";
/** Bloque simple de cada fila (el tablero repite estos 5 tonos de verde). Si falta alguno se usa BLOQUE_SIMPLE. */
inline constexpr const char *BLOQUE_SIMPLE_FILAS[5] = {
    "juego/bloque_simple.png",
    "juego/bloque_simple_2.png",
    "juego/bloque_simple_3.png",
    "juego/bloque_simple_4.png",
    "juego/bloque_simple_5.png",
};
/** Bloque reforzado según los golpes que le QUEDAN: [0] = 1 golpe (casi roto), [1] = 2 golpes, [2] = 3 golpes (nuevo). */
inline constexpr const char *BLOQUE_REFORZADO[3] = {
    "juego/bloque_reforzado_1.png",
    "juego/bloque_reforzado_2.png",
    "juego/bloque_reforzado_3.png",
};
inline constexpr const char *BLOQUE_INDESTRUCTIBLE = "juego/bloque_metal.png";

/** Láser de la paleta. Recomendado 8x32 px (1:4); se dibuja a 4x16. */
inline constexpr const char *LASER = "juego/laser.png";

/**
 * Power-ups (cápsulas que caen). Recomendado 76x36 px (≈19:9); se dibujan a 38x18.
 * Mismo orden que el enum TipoPowerUp: alargar, reducir, pelota extra, láser, puntos x2, vida extra, velocidad,
 * y los del modo libre: bomba, escudo, congelar y fuego.
 */
inline constexpr const char *POWERUP[11] = {
    "juego/powerup_alargar.png",
    "juego/powerup_reducir.png",
    "juego/powerup_pelota_extra.png",
    "juego/powerup_laser.png",
    "juego/powerup_puntos_x2.png",
    "juego/powerup_vida.png",
    "juego/powerup_velocidad.png",
    "juego/powerup_bomba.png",
    "juego/powerup_escudo.png",
    "juego/powerup_congelar.png",
    "juego/powerup_fuego.png",
};

// ---------------------------------------------------------------------------
//  FUENTE DE LETRA (opcional)
// ---------------------------------------------------------------------------
/** Archivo .ttf u .otf dentro de Recursos/Fuentes/. Si no existe se usa Comic Sans MS (viene con Windows). */
inline constexpr const char *FUENTE_ARCHIVO = "juego.ttf";

}

#endif
