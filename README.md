# Brick Breaker (Rompe Bloques)

Proyecto final de Programación III. Qt 6 Widgets (`QGraphicsView` / `QGraphicsScene`) y C++17.

Abre `CMakeLists.txt` con Qt Creator y elige el kit **Desktop Qt 6.x MinGW 64-bit**. Necesita los módulos **Widgets** y **Multimedia** de Qt.

## Si la compilación falla con rutas con tildes
Esta carpeta tiene tilde y espacios (`Programación III`). `moc` falla si la **carpeta de compilación** tiene tildes. En Qt Creator:
*Projects* → *Build* → **Build directory** = `C:\qtbuild\BrickBreaker-Debug`, con el generador **Ninja**.

## Por qué antes se consumían 7 GB de RAM al compilar
La música (`Musica BrickBreaker.mp3`, 70 MB) estaba dentro de `recursos.qrc`. Qt convierte cada recurso en un arreglo de C++
(`qrc_recursos.cpp`) y ese archivo salía de **346 MB de código fuente**; el compilador y el analizador de código de Qt Creator
tenían que cargar 70 millones de elementos en memoria.

**Solución:** la música ya no se incrusta. Vive en `Recursos/Musica/` y CMake la copia junto al `.exe` al compilar (igual que las imágenes y fuentes).
`recursos.qrc` solo contiene los efectos de sonido (12 archivos, 196 KB en total). Resultado: el proceso del compilador más pesado usa unos 300 MB.

## Controles
| Acción | Tecla |
|---|---|
| Mover la paleta | Flechas, A / D o ratón |
| Lanzar la pelota, disparar el láser o pasar de nivel | Espacio o clic |
| Pausa | Esc o P |
| En pausa o al terminar: reiniciar nivel / guardar / menú | R / G / M |

## Niveles
| Nivel | Qué tiene |
|---|---|
| 1 Muro estándar | Bloques de 1 golpe, velocidad constante, power-ups básicos (paleta larga, pelotas extra, vida extra) |
| 2 Muro blindado | Bloques reforzados (2 o 3 golpes, cambian de color), bloques metálicos indestructibles, más power-ups (también láser y pelotas extra) |
| 3 Muros en movimiento | Filas que se desplazan, multipelota, láser y velocidad que aumenta con el tiempo |

Cada nivel tiene dos diseños y el juego elige uno al azar **sin repetir el último**. Cada nivel tiene un límite de tiempo y los segundos que sobran dan puntos extra.
Los diseños están en `src/nucleo/Niveles.cpp` como matrices fáciles de editar (`S` simple, `D` doble golpe, `T` triple golpe, `X` metálico, `V` vacío).

## Modo libre
Botón **MODO LIBRE** del menú (debajo de **MODO HISTORIA**). Sin cronómetro: dura hasta perder las 3 vidas o hasta que un bloque
destruible cruce la línea rosa. La matriz (17 filas) baja una fila cada 12 s y el intervalo se acorta con cada oleada (mínimo 5 s).

- **Oleadas:** cada 5 filas nuevas. Suben la velocidad de la pelota y aparecen reforzados, triples y metálicos.
- **Combo:** cada 5 bloques rotos sin tocar la paleta multiplica los puntos (hasta x4).
- **Modo caos:** el medidor del HUD se llena rompiendo bloques; lleno, empiezan 20 s de caos (casi todo suelta power-ups y
  llueven del cielo; los efectos duran menos). Desde la oleada 8 el caos es permanente.
- No se guarda la partida: solo el puntaje entra al ranking (también si sales a mitad de partida).

Las reglas están en `src/juego/ModoLibre.cpp` y los números en la sección *Modo libre* de `src/nucleo/Constantes.h`.

## Power-ups
Alargar paleta · reducir paleta · pelotas extra · láser temporal · puntos x2 · vida extra · velocidad extra.
Solo en el modo libre: **bomba** (rompe 3x3, también metálicos) · **escudo** (piso temporal) · **congelar** (detiene la bajada) ·
**pelota de fuego** (atraviesa bloques).
Probabilidad de premio por bloque: 35 % (`Const::PROBABILIDAD_POWERUP`), 85 % durante el caos.
Los efectos temporales duran 12 s (`Const::DURACION_EFECTO`); fuego y congelar, 8 s.

## Cambiar los gráficos por imágenes (assets)
El juego se ve con formas y colores por defecto (tema alegre, fuente Comic Sans MS y fondo de burbujas animadas),
pero está preparado para reemplazar **cada objeto por una imagen** sin tocar el código:

1. Abre `src/nucleo/Assets.h`: ahí está **una constante por imagen** con su dirección y, en comentarios, la resolución y proporción recomendadas.
2. Guarda tu imagen en `Recursos/Imagenes/` con ese nombre (la lista completa está en `Recursos/Imagenes/LEEME.txt`) y vuelve a compilar.
3. **Si la imagen no existe o no se puede abrir, el juego sigue dibujando el gráfico por defecto**, objeto por objeto.

Se pueden reemplazar: fondo de los menús, fondo del juego (y uno por nivel), logo del título, botones (normal / encima / presionado),
pelota, paleta, bloques (simple, reforzado en sus 3 estados, metálico), láser y los 7 power-ups. La fuente se cambia con `Recursos/Fuentes/juego.ttf`.
Las direcciones pueden ser relativas a `Recursos/Imagenes/`, absolutas (`C:/...`) o de recurso (`qrc:/...`).

Clases involucradas: `Assets.h` (direcciones), `GestorImagenes` (carga con caché y sin errores), `Sprite` (objeto del juego con imagen o forma por defecto),
`PantallaBase` y `FondoDecorativo` (fondos de las pantallas), `Tema` (colores, fuente, botones y títulos).

## Cómo está organizado el código
```
main.cpp                      solo crea la aplicación y la ventana
src/
  estructuras/  Cola.h  Pila.h                  estructuras de datos hechas a mano con punteros
  nucleo/       Constantes.h  Niveles  Tema  Assets.h  GestorImagenes  FondoDecorativo  TipoPowerUp.h
  fisica/       Pelota  Proyectil  MotorFisica  (se ejecuta en un hilo aparte)
  tablero/      Bloque  MatrizBloques  Paleta  PowerUp  GestorEfectos  VistasMoviles  Sprite
  audio/        GestorAudio                     música, efectos y "ducking"
  datos/        GestorUsuarios  GestorPuntajes  GestorPartidas  Ajustes  RutasApp
  juego/        Partida  Juego  Hud
  interfaz/     VentanaPrincipal  PantallaBase  MenuPrincipal  PaginaInicioSesion  PaginaRegistro
                MenuJuego  PantallaNiveles  PantallaRanking  PantallaTutorial  PantallaAjustes
Recursos/       Musica/ Imagenes/ Fuentes/ (se copian junto al .exe)   Sonidos/ (se incrustan)
herramientas/   generar_sonidos.py              crea los .wav por síntesis
```

| Clase | Responsabilidad |
|---|---|
| `VentanaPrincipal` | Muestra una pantalla a la vez y decide a cuál ir; une las pantallas con los archivos de datos |
| `Juego` | Ventana del juego: convierte teclado y ratón en órdenes para `Partida` |
| `Partida` | Reglas: vidas, puntos, cronómetro, niveles, estados, power-ups. Crea y coordina todo lo demás |
| `Hud` | Dibuja textos (barra superior, avisos, pausa) |
| `MotorFisica` | **Hilo secundario**: movimiento y colisiones de todas las pelotas y del láser |
| `Pelota` / `Proyectil` | Datos y matemática vectorial (sin gráficos, por eso pueden vivir en el hilo de física) |
| `MatrizBloques` / `Bloque` | `Bloque** matriz` con `new` / `delete[]`; liberación individual de cada bloque |
| `Paleta` | La paleta del jugador |
| `PowerUp` (+ 7 clases hijas) | Clase abstracta con **herencia simple**: cada power-up sobrescribe `aplicar()` |
| `ReceptorPowerUps` | Interfaz que implementa `Partida`: lo único que los power-ups conocen de ella |
| `GestorEfectos` | **Pila** de efectos temporales |
| `Cola<T>` / `Pila<T>` | Estructuras de datos manuales con nodos y punteros |
| `GestorAudio` | Música (pausar, volumen, cambiar canción) y efectos que bajan la música un poco al sonar |
| `GestorUsuarios` / `GestorPuntajes` / `GestorPartidas` / `Ajustes` | Archivos: cuentas (hash SHA-256 con sal), ranking, partida guardada (binario) y preferencias |

## Los hilos: quién hace qué
- **Hilo principal:** interfaz, `Partida`, dibujo, power-ups que caen (`QTimer` de 16 ms), cronómetro.
- **Hilo de física (`QThread`):** `MotorFisica` actualiza cada 8 ms las pelotas, el láser y las filas móviles.
  No toca nada gráfico: avisa con **señales** (`pelotaMovida`, `bloqueDestruido`...) y la pantalla se actualiza en el hilo principal mediante **slots**.
- Las órdenes del hilo principal al motor (lanzar pelota, pausar...) se ejecutan dentro del hilo de física, así que no hace falta un mutex.
  Cada campo de `Bloque` lo toca un solo hilo (ver el comentario en `Bloque.h`).
- Al cambiar de nivel o cerrar, `detenerYLimpiar()` espera (bloqueante) a que el hilo termine y borra todo antes de liberar la matriz.

## Estructuras de datos (sin contenedores de Qt/STL para el juego)
- `Cola<Pelota*>` y `Cola<Proyectil*>` en el motor; `Cola<PowerUp*>` y las colas de vistas en `Partida`.
  Para quitar un elemento intermedio se usa la **rotación de la cola**.
- `Pila<EfectoTemporal*>` en `GestorEfectos`; para quitar efectos vencidos se usan dos pilas.

## Archivos que crea el juego
En `%APPDATA%\UNITEC-Programacion3\BrickBreaker\`: `usuarios.txt`, `puntajes.txt`, `partida_*.dat`, `ajustes.ini`.

## Audio
- Cambiar la canción: *Ajustes → Canción* (o poner más archivos en `Recursos/Musica/`).
- Para regenerar los efectos de sonido: `py herramientas/generar_sonidos.py`.
- La pista incluida dura 1 h 12 min a 128 kbps (por eso pesa 70 MB). Para un repositorio más liviano, recorta una pista de 3 a 4 minutos con un editor de audio. Recuerda citar la fuente de la música en el informe.

## Pendiente de la entrega (no es código)
Instalador, informe con manual de usuario y manual técnico, presentación y publicación (GitHub Releases / Itch.io).
