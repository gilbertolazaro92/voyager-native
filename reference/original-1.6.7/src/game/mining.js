/**
 * La Screw-It-All Multi-Tool: la herramienta de extraccion del explorador.
 *
 * Con ella se rompen los bloques del terreno y cada material suelta lo que
 * toque: la tierra suelta tierra, la roca suelta piedra y los arboles,
 * madera. La roca madre del fondo del planeta no se puede romper, para que
 * no se pueda agujerear el planeta de lado a lado.
 */
import { TILE, AIR, GRASS, DIRT, STONE, SAND, SANDSTONE, SNOW, ICE, ASH, BEDROCK, ORE_COPPER, ORE_IRON, ORE_GOLD, CRYSTAL, IOLITE, THERMOXITE } from "./world.js";
import { ITEMS } from "./inventory.js";
import { wrap, wrapDelta } from "./util.js";

/** Lo que suelta cada tile al romperlo. Los que no aparecen no se pueden romper. */
export const DROP = {
  [GRASS]: "dirt",
  [DIRT]: "dirt",
  [SAND]: "dirt",
  [ASH]: "dirt",
  [SNOW]: "dirt",
  [STONE]: "stone",
  [SANDSTONE]: "stone",
  [ICE]: "stone",
  [ORE_COPPER]: "stone",
  [ORE_IRON]: "stone",
  [ORE_GOLD]: "stone",
  [THERMOXITE]: "termoxita",
  [IOLITE]: "iolite",
  [CRYSTAL]: "crystal",
};

/** Tiles que la Screw-It-All no puede romper. */
export const DURO = new Set([AIR, BEDROCK]);

/** Color del destello que suelta cada material. */
export function itemColor(id) { return (ITEMS[id] || {}).color || "#cccccc"; }

/** Material que suelta un tile, o null si la Screw-It-All no puede con el. */
export function tileDrop(tile) {
  if (DURO.has(tile)) return null;
  return DROP[tile] || null;
}

/** Distancia maxima de picado, en pixeles (poco mas de un tile). */
export const ALCANCE = 22;

/**
 * La herramienta llega a tres cubos en redondo desde el explorador: se mide
 * al centro del tile, asi que da igual por donde se acerque el puntero.
 */
export const RADIO_PICO = 3;
export const ALCANCE_PICO = TILE * RADIO_PICO + TILE * 0.35;

/**
 * Segundos que tarda el rayo en romper cada material. La tierra cae enseguida
 * y el cristal cuesta lo suyo, pero todo se rompe de una sola pulsada.
 */
const DUREZA = { dirt: 0.22, stone: 0.34, crystal: 0.5, termoxita: 0.73, iolite: 0.67, wood: 0.3, fiber: 0.18, glass: 0.4 };
// Sólo los saltos automáticos: la fisura emplea este tiempo en crecer, sin un fotograma vacío ni un temporizador pendiente.
export const RETARDO_ENCADENADO = 0.50;
export function tiempoRecoleccion(item) { return DUREZA[item] || 0.4; }
// El doble del ciclo completo anterior, incluido el relevo. Sólo bloques: una planta de cristal no es la roca.
export function tiempoPicado(item, encadenado = false) {
  return 2 * tiempoRecoleccion(item) + (encadenado ? RETARDO_ENCADENADO : 0);
}

/**
 * ¿Esta este tile al alcance de la herramienta? Se mide en cubos: se cuenta
 * desde el cubo que ocupa el pecho del explorador, asi que tres de ancho y
 * el suelo que pisa entran, y el de mas alla ya no.
 */
export function tileAlAlcance(planet, px, py, tx, ty) {
  const ptx = Math.floor(wrap(px, planet.width) / TILE);
  const pty = Math.floor(py / TILE);           // el cubo que esta pisando
  let dx = tx - ptx;
  const wt = planet.widthTiles;
  if (dx > wt / 2) dx -= wt;
  else if (dx < -wt / 2) dx += wt;
  return Math.hypot(dx, ty - pty) <= RADIO_PICO + 0.35;
}

/**
 * Tile que hay bajo un punto del mundo, con su material. Devuelve null si
 * ahi no hay nada que picar (aire, roca madre o fuera del terreno).
 */
export function tileEnPunto(planet, wx, wy) {
  const tx = Math.floor(wrap(wx, planet.width) / TILE);
  const ty = Math.floor(wy / TILE);
  if (ty < 0 || ty >= planet.heightTiles) return null;
  const tile = planet.tileAt(tx, ty);
  const item = tileDrop(tile);
  if (!item) return null;
  return { tx, ty, tile, item };
}

/** Nombre oficial de la herramienta, para los textos y los avisos. */
export const TOOL_NAME = "Screw-It-All Multi-Tool";

/**
 * Elige que tile se va a picar sin puntero (teclado y mando). El orden es el de
 * siempre —delante a la altura del pecho, delante a las rodillas y bajo los
 * pies— y después, si los tres están en aire, **hacia arriba**: primero el
 * bloque que hay justo sobre la cabeza y luego los dos de la escalera de la
 * esquina, que es como se sube cavando un pozo. Antes no se miraba arriba y el
 * jugador podía perforar hacia abajo y hacia delante, pero no hacia arriba.
 * Devuelve null si no hay nada al alcance picable.
 */
export function pickTile(planet, px, py, facing) {
  const puntos = [
    [px + facing * ALCANCE * 0.55, py - 22],   // delante, a la altura del pecho
    [px + facing * ALCANCE * 0.55, py - 8],    // delante, a la altura de las rodillas
    [px, py + 6],                              // bajo los pies
    [px, py - 30],                             // justo sobre la cabeza
    [px + facing * ALCANCE * 0.55, py - 30],   // escalera: delante y arriba
    [px + facing * ALCANCE * 0.55, py - 44],   // escalera: delante y más arriba
  ];
  for (const [x, y] of puntos) {
    const tx = Math.floor(x / TILE);
    const ty = Math.floor(y / TILE);
    if (ty < 0 || ty >= planet.heightTiles) continue;
    const tile = planet.tileAt(tx, ty);
    if (tileDrop(tile)) return { tx, ty, tile, item: tileDrop(tile) };
  }
  return null;
}

/**
 * La herramienta en la mano del explorador se dibuja en tool.js: alla vive su
 * modelo modular en caché. El brazo y el punto de agarre son del rig de EVA.
 */
