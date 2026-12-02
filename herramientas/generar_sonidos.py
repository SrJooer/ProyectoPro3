"""
Genera los efectos de sonido del juego (archivos .wav) por síntesis, sin
descargar nada de internet: así los sonidos son de autoría propia y pesan pocos KB.

Uso (desde la carpeta del proyecto):
    py herramientas/generar_sonidos.py

Cada sonido es una combinación de ondas (seno, cuadrada, ruido) con una
envolvente que lo hace decaer, para que no suene como un "clic" brusco.
"""
import math
import os
import random
import struct
import wave

FRECUENCIA_MUESTREO = 22050
AMPLITUD = 0.55

CARPETA_SALIDA = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "Recursos", "Sonidos")


def onda(tipo, fase):
    """Valor de la onda entre -1 y 1 para una fase en radianes."""
    if tipo == "seno":
        return math.sin(fase)
    if tipo == "cuadrada":
        return 1.0 if math.sin(fase) >= 0 else -1.0
    if tipo == "sierra":
        return 2.0 * ((fase / (2 * math.pi)) % 1.0) - 1.0
    return 0.0


def nota(frecuencia_inicial, frecuencia_final, duracion, tipo="seno", decaimiento=4.0, ruido=0.0):
    """Una nota que puede subir o bajar de frecuencia y se apaga exponencialmente."""
    muestras = int(FRECUENCIA_MUESTREO * duracion)
    fase = 0.0
    datos = []
    for i in range(muestras):
        t = i / muestras
        frecuencia = frecuencia_inicial + (frecuencia_final - frecuencia_inicial) * t
        fase += 2 * math.pi * frecuencia / FRECUENCIA_MUESTREO
        envolvente = math.exp(-decaimiento * t)
        ataque = min(1.0, i / (FRECUENCIA_MUESTREO * 0.004))  # sube en 4 ms para evitar chasquidos
        valor = onda(tipo, fase) * (1.0 - ruido) + (random.uniform(-1, 1) * ruido)
        datos.append(valor * envolvente * ataque)
    return datos


def secuencia(*notas):
    resultado = []
    for n in notas:
        resultado.extend(n)
    return resultado


def guardar(nombre, datos):
    os.makedirs(CARPETA_SALIDA, exist_ok=True)
    ruta = os.path.join(CARPETA_SALIDA, nombre + ".wav")
    with wave.open(ruta, "wb") as archivo:
        archivo.setnchannels(1)
        archivo.setsampwidth(2)
        archivo.setframerate(FRECUENCIA_MUESTREO)
        archivo.writeframes(b"".join(struct.pack("<h", int(max(-1, min(1, v * AMPLITUD)) * 32767)) for v in datos))
    print(f"{nombre}.wav  ({os.path.getsize(ruta) // 1024} KB)")


random.seed(7)

guardar("rebote_pared", nota(520, 480, 0.06, "seno", 5))
guardar("rebote_paleta", nota(330, 460, 0.09, "seno", 4))
guardar("golpe_bloque", nota(620, 600, 0.07, "cuadrada", 6, 0.05))
guardar("bloque_destruido", nota(420, 160, 0.16, "cuadrada", 5, 0.45))
guardar("golpe_metal", [a + b for a, b in zip(nota(1400, 1400, 0.12, "seno", 7), nota(2100, 2100, 0.12, "seno", 9))])
guardar("powerup_bueno", secuencia(nota(523, 523, 0.07, "seno", 2), nota(659, 659, 0.07, "seno", 2), nota(784, 784, 0.12, "seno", 3)))
guardar("powerup_malo", nota(420, 170, 0.26, "sierra", 3))
guardar("laser", nota(1300, 280, 0.14, "cuadrada", 4))
guardar("vida_perdida", nota(440, 110, 0.5, "sierra", 3))
guardar("vida_extra", secuencia(nota(523, 523, 0.06, "seno", 2), nota(659, 659, 0.06, "seno", 2),
                                nota(784, 784, 0.06, "seno", 2), nota(1047, 1047, 0.16, "seno", 3)))
guardar("nivel_completado", secuencia(nota(392, 392, 0.12, "cuadrada", 2), nota(523, 523, 0.12, "cuadrada", 2),
                                      nota(659, 659, 0.12, "cuadrada", 2), nota(784, 784, 0.55, "cuadrada", 2.5)))
guardar("game_over", secuencia(nota(392, 392, 0.2, "sierra", 2.5), nota(349, 349, 0.2, "sierra", 2.5),
                               nota(311, 311, 0.2, "sierra", 2.5), nota(262, 262, 0.6, "sierra", 2.5)))
