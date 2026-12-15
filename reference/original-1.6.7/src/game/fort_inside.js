/** 1.6.3 · Estación fortaleza por dentro.
 *
 * El plano lo pone `yard_plan.js` (`makeFortress`: mismo generador, otra semilla, otra
 * paleta y otro id). Aquí vive lo único que el astillero solar no tiene:
 *
 *  - **Población hostil**: un vigía por sala de servicio, derivado del peligro y la
 *    extensión del cuerpo. Ni azar por paso ni estado escondido en el dibujo.
 *  - **Botín propio**: munición del Alcaudón y piezas raras. Los cofres no se compran
 *    ni se venden: se abren y lo que no cabe se queda dentro.
 *  - **Lo derrotado no se repite**: el registro viaja en la ficha del cuerpo, con la
 *    misma regla que las fases del bloqueo orbital.
 *
 * Puro y determinista. Nada de aquí toca un mundo que no sea fortaleza.
 */
import { makeRng, clamp } from "./util.js";

/** Sal propia: ni plano, ni relieve, ni bloqueo, ni botín orbital comparten tirada. */
export const FORT_SALT = 0x3f86b21d;

/** Toberas del vigía: mismas cifras que el centinela de interior (`watch_room`). */
export const GUARD_HP = 24;

/** Piezas raras del cofre fuerte. `AC` es munición del Alcaudón, el resto son materiales. */
export const RARE = Object.freeze(["crystal", "alloy", "gold"]);

/** Cupo de vigías por sala de servicio (armería, taller de naves, taller EVA, recicladora). */
export function guardCount(body) {
  const d = Math.trunc(Number(body?.danger));
  const danger = Number.isFinite(d) ? Math.max(0, Math.min(2, d)) : 0;
  const wide = Number.isFinite(body?.widthTiles) && body.widthTiles > 512;
  return Math.min(2, 1 + (danger >= 2 ? 1 : 0) + (wide && danger >= 1 ? 1 : 0));
}

/** Semilla de la fortaleza de un cuerpo, sin generar el plano entero. */
export function fortSeed(cuerpo, systemSeed = 0) {
  return (((systemSeed >>> 0) || 0) ^ FORT_SALT ^ ((cuerpo?.seed >>> 0) || 0)) >>> 0;
}

/** Salas que llevan guarnición: las de servicio, siempre las mismas claves. */
export const GUARD_ROOMS = Object.freeze(["B-01", "M-01", "M-02"]);

/** Guarnición de un plano de fortaleza. `null` si el plano no es fortaleza. */
export function fortGuards(def, cuerpo) {
  if (!def?.fortress) return null;
  const n = guardCount(cuerpo),
    r = makeRng(fortSeed(cuerpo, def.seed)),
    out = {};
  for (const room of GUARD_ROOMS) {
    if (!def.nodes?.[room]) continue;
    out[room] = { room, max: GUARD_HP, hp: n * GUARD_HP, n };
  }
  // La tirada se usa igualmente: dos fortalezas del mismo sistema no comparten la
  // secuencia de cofres por haber cambiado el número de vigías.
  return { v: 1, guards: out, roll: r() };
}

/**
 * Botín de un cofre de fortaleza. Siempre munición (láser o misiles) y una pieza rara.
 * La cantidad sale de la semilla de la fortaleza, del cuerpo y del índice del cofre.
 *
 * Las piezas se devuelven como lista de `[id, n]` porque el cofre fuerte no es un
 * `Inventory` de 8 huecos: se entrega en mano, con las reglas de capacidad de siempre.
 */
export function fortBox(def, cuerpo, ix) {
  const i = Number.isInteger(ix) && ix >= 0 ? ix : 0,
    r = makeRng((fortSeed(cuerpo, def?.seed) ^ Math.imul(i + 1, 0x85ebca6b)) >>> 0);
  const ammo = r() < 0.62 ? "laser" : "missiles",
    n = ammo === "laser" ? 6 + Math.floor(r() * 7) : 1 + Math.floor(r() * 2);
  const rare = RARE[Math.floor(r() * RARE.length) % RARE.length],
    m = 1 + Math.floor(r() * 3);
  return { key: "box" + (i + 1), ammo, n, rare, m };
}

/** Cofres de la fortaleza, en orden. La armería lleva el fuerte. */
export function fortChests(def, cuerpo) {
  if (!def?.fortress) return null;
  const rooms = (def.rooms || []).filter((id) => def.nodes?.[id]);
  const picks = ["M-02", "M-01", "B-01", ...rooms].filter(
    (id, i, all) => def.nodes?.[id] && all.indexOf(id) === i,
  );
  const count = Math.min(4, Math.max(2, Math.floor(rooms.length / 2)));
  const chosen = picks.slice(0, count);
  return chosen.map((room, ix) => {
    const loc = (def.nodes[room].anchors || []).find((a) => a.kind === "fixture-01");
    return { ix, room, x: loc ? loc.x : Math.round(def.nodes[room].width / 2), ...fortBox(def, cuerpo, ix) };
  });
}

/** Cuerpo fortaleza del sistema en curso, o `null`. */
export function fortOf(sistema, cuerpo) {
  return cuerpo && cuerpo.fortress && cuerpo.kind === "planeta" ? cuerpo : null;
}

/** ¿Se puede abordar? Órbita limpia, en el espacio y sin haber abordado ya. */
export function canBoardFort(s, plan, canLandNow) {
  return !!(
    plan &&
    canLandNow &&
    s?.ship &&
    s.ship.state === "space" &&
    !s.yard &&
    !s.viaje &&
    !s.air &&
    !s.paused &&
    !s.invOpen &&
    !s.mapaAbierto
  );
}

/* ------------------------------------------------------------ registro guardado */

const ids = (v) => (typeof v === "string" && /^[A-Z]-[0-9]{2}$/.test(v) ? v : null);

/** Habitaciones ya limpias de este cuerpo, sin repetidos y sólo con ids reales del plano. */
export function cleanedRooms(record, bodyId, def = null) {
  const list = record?.[bodyId]?.inside?.cleared;
  if (!Array.isArray(list)) return [];
  const seen = new Set();
  for (const id of list) {
    const k = ids(id);
    if (!k || seen.has(k)) continue;
    if (def && !def.nodes?.[k]) continue;
    seen.add(k);
  }
  return [...seen];
}

/** Cofres ya abiertos: índice entero, sin repetir y dentro del número real de cofres. */
export function openedBoxes(record, bodyId, count = 4) {
  const list = record?.[bodyId]?.inside?.boxes;
  if (!Array.isArray(list)) return [];
  const seen = new Set();
  for (const v of list)
    if (Number.isInteger(v) && v >= 0 && v < count) seen.add(v);
  return [...seen].sort((a, b) => a - b);
}

/** ¿Está limpia la fortaleza? Con guarnición, todas las salas de guardia. */
export function fortCleared(record, bodyId, def) {
  if (!def?.fortress) return false;
  const done = cleanedRooms(record, bodyId, def);
  const need = GUARD_ROOMS.filter((id) => def.nodes?.[id]);
  return need.length > 0 && need.every((id) => done.includes(id));
}

/** Registro nuevo tras cerrar una sala o abrir un cofre. No muta el de entrada. */
export function markInside(record, bodyId, patch) {
  const prev = record?.[bodyId] && typeof record[bodyId] === "object" ? record[bodyId] : {},
    inside = prev.inside && typeof prev.inside === "object" ? prev.inside : {};
  const cleared = cleanedRooms(record, bodyId),
    boxes = openedBoxes(record, bodyId, 64);
  const room = ids(patch?.room),
    box = Number.isInteger(patch?.box) ? patch.box : null;
  // Se guarda en orden de sala real, no en orden de llegada.
  const nextCleared = room && !cleared.includes(room) ? [...cleared, room].sort() : cleared,
    nextBoxes = box !== null && !boxes.includes(box) ? [...boxes, box].sort((a, b) => a - b) : boxes;
  return {
    ...record,
    [bodyId]: {
      ...prev,
      inside: { v: 1, ...inside, ...(nextCleared.length ? { cleared: nextCleared } : {}), ...(nextBoxes.length ? { boxes: nextBoxes } : {}) },
    },
  };
}

/** Renglón de ficha: cuántas salas quedan, sin revelar el botín. */
export function fortLine(record, bodyId, def, en = false) {
  if (!def?.fortress) return "";
  const done = cleanedRooms(record, bodyId, def),
    need = GUARD_ROOMS.filter((id) => def.nodes?.[id]),
    left = need.filter((id) => !done.includes(id)).length;
  if (!left) return en ? "Station taken: every room is clear." : "Estación tomada: todas las salas están limpias.";
  return en
    ? "Hostiles inside: " + left + (left === 1 ? " room" : " rooms") + "."
    : "Hostiles dentro: " + left + (left === 1 ? " sala." : " salas.");
}

/** Sanea un cupo leído de una partida vieja o de un cargador ajeno. */
export function safeHp(n, max = GUARD_HP) {
  return Number.isFinite(n) ? clamp(Math.round(n), 0, max) : max;
}
