# -*- coding: utf-8 -*-
"""Arte estático de Voyager: terreno, texto y marca. Los actores se componen en Canvas."""
import base64
import io
import math
import os
import random

from PIL import Image

from font import FONT
from font_extra import FONT_EXTRA

HERE = os.path.dirname(os.path.abspath(__file__))
ASSETS = os.path.join(HERE, "assets")

TILE = 16

# ------------------------------------------------------------------ tiles

def _suave(t):
    """Curva de interpolacion: coseno, para que el ruido no salga a facetas."""
    return 0.5 - 0.5 * math.cos(t * math.pi)


def ruido_tileable(seed, celdas=4, octavas=2):
    """
    Ruido de valor suavizado y ENLAZADO: el borde derecho casa con el izquierdo
    y el de abajo con el de arriba, asi los bloques vecinos no se ven cortados.
    """
    rng = random.Random(seed)
    out = [[0.0] * TILE for _ in range(TILE)]
    amp = 1.0
    total = 0.0
    for o in range(octavas):
        n = celdas * (2 ** o)
        rej = [[rng.random() for _ in range(n)] for _ in range(n)]
        for y in range(TILE):
            fy = y / TILE * n
            y0 = int(fy) % n
            y1 = (y0 + 1) % n
            ty = _suave(fy - int(fy))
            for x in range(TILE):
                fx = x / TILE * n
                x0 = int(fx) % n
                x1 = (x0 + 1) % n
                tx = _suave(fx - int(fx))
                a = rej[y0][x0] + (rej[y0][x1] - rej[y0][x0]) * tx
                b = rej[y1][x0] + (rej[y1][x1] - rej[y1][x0]) * tx
                out[y][x] += (a + (b - a) * ty) * amp
        total += amp
        amp *= 0.5
    for y in range(TILE):
        for x in range(TILE):
            out[y][x] /= total
    return out


def textura(seed, tonos):
    """Manchas suaves de cuatro tonos: la base de todos los materiales."""
    n = ruido_tileable(seed, 4, 2)
    g = [[tonos[2] for _ in range(TILE)] for _ in range(TILE)]
    for y in range(TILE):
        for x in range(TILE):
            v = n[y][x]
            if v < 0.30:
                g[y][x] = tonos[0]
            elif v < 0.50:
                g[y][x] = tonos[1]
            elif v < 0.80:
                g[y][x] = tonos[2]
            else:
                g[y][x] = tonos[3]
    return g


def bisel(g, tonos, seed):
    """
    Canto del bloque: luz arriba-izquierda y sombra abajo-derecha, que es lo
    que hace que se lea como un bloque y no como un plano. El canto se rompe
    donde el ruido manda, para que los bloques no parezcan una rejilla.
    """
    osc, osc2, base, claro = tonos
    n = ruido_tileable(seed + 77, 8, 1)
    for x in range(TILE):
        if n[0][x] > 0.35:
            g[0][x] = claro
        if n[TILE - 1][x] > 0.30:
            g[TILE - 1][x] = osc2
    for y in range(TILE):
        if n[y][0] > 0.35:
            g[y][0] = claro
        if n[y][TILE - 1] > 0.30:
            g[y][TILE - 1] = osc2
    for (x, y) in ((0, 0), (TILE - 1, 0), (0, TILE - 1), (TILE - 1, TILE - 1)):
        g[y][x] = osc2
    return g


def capa_superior(g, tonos_capa, seed, minimo=3, maximo=6, dientes=0.55):
    """
    Franja de arriba con borde irregular (hierba, nieve): el grosor cambia
    columna a columna y algun pico baja, como en los bloques de Terraria.
    """
    rng = random.Random(seed)
    n = ruido_tileable(seed + 31, 4, 1)
    for x in range(TILE):
        grueso = minimo + int(n[0][x] * (maximo - minimo))
        for y in range(grueso):
            g[y][x] = tonos_capa[2] if y < grueso - 1 else tonos_capa[1]
        # brillo en el filo y algun diente que baja
        if rng.random() < 0.7:
            g[0][x] = tonos_capa[3]
        if rng.random() < dientes and grueso < TILE - 2:
            g[grueso][x] = tonos_capa[1]
            if rng.random() < 0.4:
                g[grueso + 1][x] = tonos_capa[0]
    return g


def pepitas(g, tonos, seed, cuantas=4, radio=2):
    """Vetas de mineral: rombos con brillo arriba y sombra abajo."""
    rng = random.Random(seed)
    for _ in range(cuantas):
        cx = rng.randrange(radio + 1, TILE - radio - 1)
        cy = rng.randrange(radio + 1, TILE - radio - 1)
        for dy in range(-radio, radio + 1):
            for dx in range(-radio, radio + 1):
                if abs(dx) + abs(dy) > radio:
                    continue
                y, x = cy + dy, cx + dx
                if not (0 <= y < TILE and 0 <= x < TILE):
                    continue
                g[y][x] = tonos[2]
                if dx < 0 and dy < 0:
                    g[y][x] = tonos[3]
                if dx > 0 and dy > 0:
                    g[y][x] = tonos[1]
    return g


def cristales(g, tonos, seed, cuantas=3):
    """Puntas de cristal: rombos altos con brillo en la arista izquierda."""
    rng = random.Random(seed)
    for _ in range(cuantas):
        cx = rng.randrange(3, TILE - 3)
        alto = rng.randrange(5, 9)
        base_y = rng.randrange(alto + 1, TILE - 1)
        ancho = rng.randrange(1, 3)
        for i in range(alto):
            y = base_y - i
            hw = max(0, ancho - (i * ancho) // alto)
            for dx in range(-hw, hw + 1):
                x = cx + dx
                if 0 <= y < TILE and 0 <= x < TILE:
                    g[y][x] = tonos[3] if dx < 0 else (tonos[1] if dx > 0 else tonos[2])
    return g


def vetas(g, tono, seed, cuantas=3):
    """Lineas diagonales finas: el brillo del hielo y el veteado de la roca."""
    rng = random.Random(seed)
    for _ in range(cuantas):
        x = rng.randrange(0, TILE)
        y = rng.randrange(0, TILE)
        largo = rng.randrange(5, 12)
        for i in range(largo):
            yy = y + i
            xx = x + i // 2
            if 0 <= yy < TILE and 0 <= xx < TILE:
                g[yy][xx] = tono
    return g


def bandas(g, tono_claro, tono_oscuro, seed, cuantas=3):
    """Bandas horizontales: la arenisca y la roca madre."""
    rng = random.Random(seed)
    for _ in range(cuantas):
        y = rng.randrange(1, TILE - 2)
        for x in range(TILE):
            g[y][x] = tono_oscuro
            if rng.random() < 0.6:
                g[y - 1][x] = tono_claro
    return g


def puntos(g, tono, seed, cuantos=8):
    """Grano grueso: la ceniza y la arena."""
    rng = random.Random(seed)
    for _ in range(cuantos):
        x, y = rng.randrange(0, TILE), rng.randrange(0, TILE)
        g[y][x] = tono
    return g


def make_tile(seed, tonos, dibujo=None):
    """
    Compone un tile de 16x16: manchas suaves, canto con luz arriba-izquierda y
    el detalle que toque segun el material (capa de hierba, vetas de mineral,
    cristales...). `dibujo` es una funcion que recibe (rejilla, seed).
    """
    g = textura(seed, tonos)
    # primero el canto y despues el detalle: asi la hierba y la nieve tapan el
    # canto de arriba, que es como se ve un bloque con la cubierta encima
    g = bisel(g, tonos, seed)
    if dibujo:
        g = dibujo(g, seed)
    return {"rows": ["".join(fila) for fila in g]}


# Paleta global de tiles, en codigos de un caracter (formato del motor).
# Cada tile referencia estas claves; el renderer resuelve color = TILE_PAL[char].
TILE_PAL = {
    # tierra
    "a": "#7a4a2b", "b": "#5c3520", "c": "#452614", "d": "#985f37",
    # hierba
    "e": "#4f9e3a", "f": "#357026", "g": "#77c95a",
    # piedra
    "h": "#6a6a72", "i": "#4e4e57", "j": "#383840", "k": "#8b8b95",
    # arena
    "l": "#d8c07a", "m": "#b79f5c", "n": "#967f45", "o": "#f0dc9c",
    # arenisca
    "p": "#b08a52", "q": "#8e6c3c", "r": "#6c5029", "s": "#d3aa69",
    # nieve
    "t": "#e8f2ff", "u": "#c2d2e8", "v": "#a0b4d0", "w": "#ffffff",
    # hielo
    "x": "#7fd7e8", "y": "#4fa6bd", "z": "#35809a", "A": "#bff2ff",
    # ceniza volcanica
    "B": "#4a4048", "C": "#332c33", "D": "#221d22", "E": "#63565f",
    # roca madre
    "F": "#2a2a33", "G": "#1c1c24", "H": "#121218", "I": "#3c3c48",
    # minerales
    "J": "#d97b32", "K": "#ffb066",
    "L": "#9fb0c4", "M": "#d6e2f0",
    "N": "#e8c33a", "O": "#fff08a",
    "P": "#c869e0", "Q": "#ffc2ff",
    "R": "#8a3c1c",
}


# Tonos de cada material, de mas oscuro a mas claro: [sombra, oscuro, base, luz]
MATERIAL = {
    "tierra":    ["c", "b", "a", "d"],          # tierra y hierba comparten base
    "piedra":    ["j", "i", "h", "k"],
    "arena":     ["n", "m", "l", "o"],
    "arenisca":  ["r", "q", "p", "s"],
    "nieve":     ["v", "u", "t", "w"],
    "hielo":     ["z", "y", "x", "A"],
    "ceniza":    ["D", "C", "B", "E"],
    "roca madre": ["H", "G", "F", "I"],
}
# minerales: [sombra, oscuro, base, luz] del propio mineral
MENA = {
    "cobre": ["R", "J", "J", "K"],
    "hierro": ["i", "L", "L", "M"],
    "oro": ["J", "N", "N", "O"],
    "cristal": ["i", "P", "P", "Q"],
}

VARIANTES = 3     # dibujos distintos de cada material: quita el efecto papel pintado


def build_tiles():
    """
    14 materiales con tres variantes cada uno. La variante la elige el renderer
    segun la posicion del bloque, asi un muro de piedra no se ve repetido.
    """
    t = {}
    def pon(nombre, semilla, tonos, dibujo=None):
        for v in range(VARIANTES):
            clave = nombre if v == 0 else "%s-%d" % (nombre, v)
            t[clave] = make_tile(semilla + v * 1013, tonos, dibujo)

    # tierra y hierba: la hierba es tierra con una capa verde encima
    pon("dirt", 1100, MATERIAL["tierra"],
        lambda g, sd: puntos(g, "b", sd + 5, 10))
    pon("grass", 1200, MATERIAL["tierra"],
        lambda g, sd: capa_superior(puntos(g, "b", sd + 5, 8), ["f", "e", "e", "g"], sd))
    # piedra y sus menas
    pon("stone", 1300, MATERIAL["piedra"],
        lambda g, sd: vetas(g, "j", sd + 3, 3))
    pon("ore_copper", 1400, MATERIAL["piedra"],
        lambda g, sd: pepitas(vetas(g, "j", sd + 3, 2), MENA["cobre"], sd))
    pon("ore_iron", 1500, MATERIAL["piedra"],
        lambda g, sd: pepitas(vetas(g, "j", sd + 3, 2), MENA["hierro"], sd))
    pon("ore_gold", 1600, MATERIAL["piedra"],
        lambda g, sd: pepitas(vetas(g, "j", sd + 3, 2), MENA["oro"], sd))
    pon("crystal", 1700, MATERIAL["piedra"],
        lambda g, sd: cristales(vetas(g, "j", sd + 3, 2), MENA["cristal"], sd))
    # arena y arenisca
    pon("sand", 1800, MATERIAL["arena"],
        lambda g, sd: puntos(g, "o", sd + 7, 14))
    pon("sandstone", 1900, MATERIAL["arenisca"],
        lambda g, sd: bandas(g, "s", "r", sd + 11, 3))
    # nieve sobre piedra, hielo veteado
    pon("snow", 2000, MATERIAL["piedra"],
        lambda g, sd: capa_superior(vetas(g, "j", sd + 3, 2), MATERIAL["nieve"], sd, 3, 6))
    pon("ice", 2100, MATERIAL["hielo"],
        lambda g, sd: vetas(g, "A", sd + 13, 4))
    # ceniza volcanica y roca madre del fondo
    pon("ash", 2200, MATERIAL["ceniza"],
        lambda g, sd: puntos(g, "R", sd + 17, 7))
    pon("bedrock", 2300, MATERIAL["roca madre"],
        lambda g, sd: bandas(g, "I", "H", sd + 19, 4))
    # variedad volcanica de la mena: piedra oscura con vetas de fuego
    pon("ash_ore", 2400, MATERIAL["ceniza"],
        lambda g, sd: pepitas(puntos(g, "R", sd + 17, 5), MENA["cobre"], sd))
    return t


# ------------------------------------------------------------------ logotipo e icono

def build_logo():
    """Logotipo VOYAGER del menu principal, ya recortado y en rejilla de pixel."""
    return Image.open(os.path.join(ASSETS, "logo.png")).convert("RGBA")


def build_icon(size=512):
    """Icono del webxdc: portal de metal oxidado sobre fondo de estrellas.

    El maestro se guarda a 128x128 (rejilla real de pixel art) y se escala
    con vecino mas cercano, asi el icono nunca se difumina.
    """
    master = Image.open(os.path.join(ASSETS, "icon.png")).convert("RGB")
    if size == master.width:
        return master.copy()
    return master.resize((size, size), Image.NEAREST).convert("RGB")


def png_data_uri(im):
    buf = io.BytesIO()
    im.save(buf, "PNG", optimize=True)
    return "data:image/png;base64," + base64.b64encode(buf.getvalue()).decode("ascii")


# ------------------------------------------------------------------ salida

def build_assets():
    font = {}
    merged = dict(FONT)
    merged.update(FONT_EXTRA)
    for ch, glyph in merged.items():
        font[ch] = glyph.split("\n")
    logo = build_logo()
    return {
        "tiles": build_tiles(),
        "tilePal": TILE_PAL,
        "font": font,
        "logo": png_data_uri(logo),
        "logoSize": list(logo.size),
    }


def validate():
    errs = []
    a = build_assets()

    for name, t in a["tiles"].items():
        if len(t["rows"]) != TILE or any(len(r) != TILE for r in t["rows"]):
            errs.append("tile %s: tamano incorrecto" % name)
    for path in ("logo.png", "icon.png"):
        if not os.path.exists(os.path.join(ASSETS, path)):
            errs.append("falta assets/%s" % path)
    return errs


if __name__ == "__main__":
    e = validate()
    print("errores:", e if e else "ninguno")
