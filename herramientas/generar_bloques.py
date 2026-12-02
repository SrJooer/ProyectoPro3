#!/usr/bin/env python3
"""
Genera las imagenes de los bloques del juego (tema bosque magico, estilo caricatura con relieve).

  python generar_bloques.py [carpeta_de_salida]

Por defecto guarda en ../Recursos/Imagenes/juego. Necesita Pillow (pip install pillow).
Todo se dibuja al cuádruple de tamaño y se reduce al final para que los bordes salgan suaves.
Para cambiar colores o el aspecto, edita las constantes de abajo y vuelve a ejecutar.

Archivos que crea (280x96 px, proporcion 35:12; el juego los dibuja a 70x24):
  bloque_simple.png ... bloque_simple_5.png   liso, sin patron: un verde distinto por fila
  bloque_reforzado_3/2/1.png                  ladrillos; se agrieta segun los golpes que le quedan
  bloque_metal.png                            placa de acero remachada con musgo (indestructible)
"""
import os
import sys

from PIL import Image, ImageChops, ImageDraw

W, H = 280, 96          # tamaño final
S = 4                   # factor de supermuestreo
w, h = W * S, H * S

CONTORNO = (46, 74, 58)  # verde bosque oscuro

# (arriba, abajo) de cada verde del bloque simple, de más amarillento a más azulado
VERDES_SIMPLES = [
    ((206, 244, 160), (150, 214, 120)),   # lima
    ((176, 236, 190), (120, 206, 150)),   # menta
    ((150, 222, 170), (96, 186, 130)),    # salvia
    ((118, 214, 156), (70, 172, 114)),    # esmeralda pastel
    ((112, 214, 190), (66, 172, 150)),    # jade
]

# Reforzado: (ladrillo, mortero) según golpes restantes. Más pálido y seco = más dañado.
LADRILLOS = {
    3: ((86, 190, 120), (36, 76, 56)),
    2: ((132, 204, 128), (52, 92, 66)),
    1: ((190, 220, 160), (72, 104, 76)),
}


# ------------------------------------------------------------------ utilidades
def sc(v):
    return int(round(v * S))


def mascara_redondeada(x0, y0, x1, y1, radio):
    m = Image.new("L", (w, h), 0)
    ImageDraw.Draw(m).rounded_rectangle([sc(x0), sc(y0), sc(x1) - 1, sc(y1) - 1], radius=sc(radio), fill=255)
    return m


def desplazada(mascara, dx, dy):
    salida = Image.new("L", (w, h), 0)
    salida.paste(mascara, (sc(dx), sc(dy)))
    return salida


def degradado(arriba, abajo):
    img = Image.new("RGBA", (w, h))
    d = ImageDraw.Draw(img)
    for y in range(h):
        t = y / (h - 1)
        d.line([(0, y), (w, y)], fill=tuple(int(arriba[i] + (abajo[i] - arriba[i]) * t) for i in range(3)) + (255,))
    return img


def cubrir(img, color, mascara, alfa=255):
    capa = Image.new("RGBA", (w, h), tuple(color) + (0,))
    capa.putalpha(mascara.point(lambda v: v * alfa // 255))
    return Image.alpha_composite(img, capa)


def cubrir_imagen(img, capa, mascara):
    capa = capa.copy()
    capa.putalpha(ImageChops.multiply(capa.getchannel("A"), mascara))
    return Image.alpha_composite(img, capa)


def sombreado(img, mascara, fuerza=60):
    """Luz arriba y sombra abajo, muy suave, para dar volumen."""
    luz = Image.new("L", (w, h), 0)
    sombra = Image.new("L", (w, h), 0)
    dl, ds = ImageDraw.Draw(luz), ImageDraw.Draw(sombra)
    for y in range(h):
        t = y / (h - 1)
        dl.line([(0, y), (w, y)], fill=int(fuerza * max(0.0, 1 - t * 2)))
        ds.line([(0, y), (w, y)], fill=int(fuerza * max(0.0, t * 2 - 1)))
    img = cubrir(img, (255, 255, 255), ImageChops.multiply(luz, mascara))
    return cubrir(img, (0, 30, 15), ImageChops.multiply(sombra, mascara))


def bisel(img, mascara, grosor=5, luz=95, sombra=80, tono_sombra=(0, 40, 20), invertido=False):
    arriba = ImageChops.subtract(mascara, desplazada(mascara, 0, grosor))
    abajo = ImageChops.subtract(mascara, desplazada(mascara, 0, -grosor))
    if invertido:
        arriba, abajo = abajo, arriba
    img = cubrir(img, (255, 255, 255), arriba if not invertido else abajo, luz)
    img = cubrir(img, tono_sombra, abajo if not invertido else arriba, sombra)
    return img


def brillo(img, interior):
    tira = ImageChops.multiply(mascara_redondeada(20, 10, W - 20, 22, 6), interior)
    return cubrir(img, (255, 255, 255), tira, 70)


def base(arriba, abajo, contorno=CONTORNO):
    img = Image.new("RGBA", (w, h), (0, 0, 0, 0))
    exterior = mascara_redondeada(1.5, 1.5, W - 1.5, H - 1.5, 20)
    interior = mascara_redondeada(6, 6, W - 6, H - 6, 16)
    img = cubrir(img, contorno, exterior)
    img = cubrir_imagen(img, degradado(arriba, abajo), interior)
    return img, exterior, interior


def linea(capa, puntos, color, grosor):
    ImageDraw.Draw(capa).line([(sc(x), sc(y)) for x, y in puntos], fill=color, width=sc(grosor), joint="curve")


def poligono(capa, puntos, color):
    ImageDraw.Draw(capa).polygon([(sc(x), sc(y)) for x, y in puntos], fill=color)


# ------------------------------------------------------------------ bloques
def bloque_simple(arriba, abajo):
    img, _, interior = base(arriba, abajo)
    img = bisel(img, interior)
    return brillo(img, interior)


def segmentos(fila):
    paso = 67
    if fila % 2 == 0:
        cortes = [6 + paso * k for k in range(5)]
    else:
        cortes = [6] + [6 + paso * (k + 0.5) for k in range(4)] + [274]
    return list(zip(cortes[:-1], cortes[1:]))


def bloque_reforzado(golpes):
    color_ladrillo, color_mortero = LADRILLOS[golpes]
    img = Image.new("RGBA", (w, h), (0, 0, 0, 0))
    exterior = mascara_redondeada(1.5, 1.5, W - 1.5, H - 1.5, 20)
    interior = mascara_redondeada(6, 6, W - 6, H - 6, 16)
    img = cubrir(img, CONTORNO, exterior)

    capa = Image.new("RGBA", (w, h), tuple(color_mortero) + (255,))
    filas_y = [(6, 32), (35, 61), (64, 90)]
    for i, (y0, y1) in enumerate(filas_y):
        for j, (x0, x1) in enumerate(segmentos(i)):
            xa = x0 + (0 if x0 <= 6 else 1.5)
            xb = x1 - (0 if x1 >= 274 else 1.5)
            variacion = ((i * 37 + j * 17) % 5 - 2) * 4      # cada ladrillo con un tono ligeramente distinto
            color = tuple(max(0, min(255, c + variacion)) for c in color_ladrillo)
            m = mascara_redondeada(xa, y0, xb, y1, 5)
            capa = cubrir(capa, color, m)
            capa = bisel(capa, m, grosor=3, luz=110, sombra=90, tono_sombra=(10, 50, 30))
    img = cubrir_imagen(img, capa, interior)

    # Grietas según el daño
    grietas = Image.new("RGBA", (w, h), (0, 0, 0, 0))
    oscuro, claro = (28, 54, 42, 255), (255, 255, 255, 70)
    caminos = []
    if golpes == 2:
        caminos = [[(150, 6), (143, 22), (154, 34), (146, 48), (158, 62)], [(146, 48), (132, 54)]]
    elif golpes == 1:
        caminos = [[(96, 6), (104, 20), (92, 34), (102, 50), (90, 64), (98, 90)],
                   [(190, 6), (182, 24), (196, 38), (186, 56), (200, 72), (192, 90)],
                   [(102, 50), (122, 56), (130, 70)]]
    for camino in caminos:
        linea(grietas, [(x + 1.2, y + 1.2) for x, y in camino], claro, 2.2)
        linea(grietas, camino, oscuro, 2.6)
    if golpes == 1:   # pedazos que ya se cayeron
        for hueco in ([(56, 38), (70, 35), (76, 48), (66, 58), (54, 52)],
                      [(208, 64), (224, 61), (232, 74), (220, 86), (206, 80)]):
            poligono(grietas, [(x + 1, y + 1.5) for x, y in hueco], (255, 255, 255, 60))
            poligono(grietas, hueco, (30, 52, 42, 255))
    img = cubrir_imagen(img, grietas, interior)

    img = sombreado(img, interior, 55)
    return bisel(img, interior, grosor=4, luz=80, sombra=70)


def remache(capa, cx, cy):
    d = ImageDraw.Draw(capa)

    def circulo(x, y, r, color):
        d.ellipse([sc(x - r), sc(y - r), sc(x + r), sc(y + r)], fill=color)

    circulo(cx + 1, cy + 2, 8.5, (20, 30, 28, 90))          # sombra
    circulo(cx, cy, 8.5, (62, 76, 82, 255))                 # aro
    circulo(cx, cy, 6.5, (150, 164, 170, 255))              # cuerpo
    circulo(cx - 1.5, cy - 1.5, 4.5, (205, 215, 219, 255))  # luz
    circulo(cx - 2.5, cy - 2.5, 1.8, (255, 255, 255, 255))  # destello


def bloque_metal():
    img, exterior, interior = base((184, 198, 202), (112, 126, 132), contorno=(52, 66, 72))
    img = bisel(img, interior, grosor=5, luz=120, sombra=90, tono_sombra=(20, 30, 40))

    # Panel hundido en el centro
    panel = mascara_redondeada(16, 14, W - 16, H - 14, 10)
    img = cubrir_imagen(img, degradado((150, 164, 170), (104, 118, 124)), panel)
    img = bisel(img, panel, grosor=4, luz=95, sombra=100, tono_sombra=(20, 30, 40), invertido=True)

    detalles = Image.new("RGBA", (w, h), (0, 0, 0, 0))
    # ranura central
    linea(detalles, [(46, 51), (234, 51)], (230, 238, 240, 150), 3)
    linea(detalles, [(46, 48), (234, 48)], (60, 74, 80, 255), 3.2)
    # remaches
    for cx, cy in ((26, 24), (254, 24), (26, 72), (254, 72)):
        remache(detalles, cx, cy)
    img = cubrir_imagen(img, detalles, interior)

    # franja de brillo diagonal
    brillo_diag = Image.new("RGBA", (w, h), (0, 0, 0, 0))
    poligono(brillo_diag, [(110, 0), (150, 0), (118, 96), (78, 96)], (255, 255, 255, 46))
    poligono(brillo_diag, [(160, 0), (172, 0), (140, 96), (128, 96)], (255, 255, 255, 30))
    img = cubrir_imagen(img, brillo_diag, interior)

    # musgo que crece sobre el metal
    musgo = Image.new("RGBA", (w, h), (0, 0, 0, 0))
    dm = ImageDraw.Draw(musgo)
    manchas = [(52, 9, 6), (62, 6, 9), (76, 9, 7), (90, 7, 5), (214, 90, 9), (229, 89, 7), (241, 91, 6)]
    for x, y, r in manchas:
        dm.ellipse([sc(x - r), sc(y - r + 2), sc(x + r), sc(y + r + 2)], fill=(64, 138, 82, 255))
    for x, y, r in manchas:
        dm.ellipse([sc(x - r), sc(y - r), sc(x + r), sc(y + r)], fill=(122, 202, 120, 255))
    for x, y, r in manchas:
        dm.ellipse([sc(x - r * 0.5), sc(y - r * 0.7), sc(x + r * 0.2), sc(y - r * 0.1)], fill=(196, 238, 164, 255))
    img = cubrir_imagen(img, musgo, exterior)
    return img


def reducir(img):
    return img.resize((W, H), Image.LANCZOS)


def main():
    destino = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(os.path.abspath(__file__)),
                                                                 "..", "Recursos", "Imagenes", "juego")
    os.makedirs(destino, exist_ok=True)
    archivos = {}
    for i, (arriba, abajo) in enumerate(VERDES_SIMPLES):
        archivos["bloque_simple.png" if i == 0 else "bloque_simple_%d.png" % (i + 1)] = bloque_simple(arriba, abajo)
    for golpes in (3, 2, 1):
        archivos["bloque_reforzado_%d.png" % golpes] = bloque_reforzado(golpes)
    archivos["bloque_metal.png"] = bloque_metal()
    for nombre, img in archivos.items():
        reducir(img).save(os.path.join(destino, nombre))
        print("creado", nombre)


if __name__ == "__main__":
    main()
