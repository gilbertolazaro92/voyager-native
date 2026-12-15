/** 1.7.31 · Combate y cofres DENTRO de la estación fortaleza.
 *
 * El recorrido a pie (`yard_visit.js`) conserva el control lateral y la generación
 * determinista de puertas, pero ahora cada módulo alberga enemigos y ambos pasillos
 * patrullan. Las salas se sellan mientras el combate está vivo.
 *
 *  - **Sin apuntar**: el vigía se planta en su sala y dispara al traje cuando lo tiene a
 *    tiro. Se responde con el gatillo del traje, en el modo FUEGO de siempre, con el
 *    mismo daño y el mismo sobrecalentamiento del cargador (1.6.0).
 *  - **Lo derrotado no se repite**: la sala o corredor limpio se apunta en la ficha del cuerpo.
 *  - **Botín propio**: munición del Alcaudón y una pieza rara por cofre (`fortBox`).
 *
 * Todo el estado del combate es derivable del registro guardado; lo efímero (el pulso en
 * vuelo, el fogonazo) vive aquí y nunca entra en la partida.
 */
import { clamp } from "./util.js";
import { strikeSuit, SHOT_DAMAGE } from "./field_combat.js";
import { fortGuards, fortChests, openedBoxes, cleanedRooms, markInside } from "./fort_inside.js";

/** Alcance del vigía y su cadencia. Mismas cifras que el centinela de ruinas. */
export const RANGE = 78 * 1.1;
export const HIT = 16;
const WIND = 0.62,
  REST = 0.78,
  PULSE = 420,
  REACH = 96;

/**
 * Guarnición viva de la sala, o `null` si la sala no tiene guarnición o ya está limpia.
 *
 * El plano sólo dice cuántos vigías hay y cuánta vida tienen. La vida que se lleva
 * gastada vive en la visita (`y.fortHp`), porque dañar a un vigía no toca la ficha
 * guardada: sólo cerrar la sala se apunta, y eso es lo que no se repite.
 */
export function guardHere(y) {
  if (!y?.def?.fortress || y.stage !== "walk" || cleanedRooms(y.progresoRecord, y.body?.id, y.def).includes(y.node)) return null;
  const spec = fortGuards(y.def, y.body).guards[y.node];
  if (!spec) return null;
  const st = (y.fortHp ||= {}),
    hp = Number.isFinite(st[y.node]) ? st[y.node] : spec.hp;
  return hp > 0 ? { room: y.node, kind:spec.kind, max: spec.max, n: spec.n, hp, hurt(v) { st[y.node] = v; } } : null;
}

const DETECT = 148,
  CHASE_STOP = 50,
  PATROL_SPEED = 20,
  CHASE_SPEED = 34;
function guardHome(y) {
  const n=y.cell;
  if(n?.type==="wing")return Math.round(n.width/2);
  const a=(n?.anchors||[]).find(q=>q.kind==="fixture-01")||{x:Math.round((n?.width||80)/2)};
  const side=a.x>n.width/2?-1:1;
  return clamp(Math.round(a.x+side*54),26,n.width-26);
}
function patrolBounds(y,z) {
  const n=y.cell;
  return n?.type==="wing"?[32,n.width-32]:[Math.max(26,z.home-44),Math.min(n.width-26,z.home+44)];
}
/** Estado efímero del vigía (nunca se guarda). */
function zed(y) {
  if(y.fortGuard?.room===y.node)return y.fortGuard;
  const home=guardHome(y);
  return y.fortGuard={room:y.node,t:0,mode:"scan",left:0,facing:-1,glow:0,stung:0,
    pulse:null,shot:null,mark:0,x:home,home,dir:y.node==="B"?-1:1,alerted:false};
}

/** Lo que hay al alcance del traje, en coordenadas de la sala. */
export function fortNear(y) {
  if (!y?.def?.fortress || y.stage !== "walk") return null;
  const x = y.eva.x,
    g = guardHere(y),
    chests = fortChests(y.def, y.body) || [],
    opened = openedBoxes(y.progresoRecord, y.body?.id, chests.length);
  if (g) {
    const spec = y.cell?.anchors?.find((a) => a.kind === "fixture-01"),
      slot = guardSlot(y);
    if (Math.abs(slot - x) <= 46) return { to: "guard", x: slot };
  }
  for (const c of chests) {
    if (c.room !== y.node || opened.includes(c.ix)) continue;
    if (Math.abs(c.x - x) <= 26) return { to: "box", x: c.x, box: c.ix };
  }
  return null;
}

/** Posición móvil del vigía: patrulla su sector y avanza al detectar a EVA. */
export function guardSlot(y) {
  const n=y?.cell,z=y?.fortGuard?.room===y?.node?y.fortGuard:null;
  if(z&&Number.isFinite(z.x))return clamp(Math.round(z.x),n?.type==="wing"?32:26,n.width-(n?.type==="wing"?32:26));
  return guardHome(y);
}

/** Nombres de lo que se ve por pantalla. */
function toast(s, key, col = "#ffd9a8", life = 2.1) {
  s.hud?.toast?.(s.game.i18n.t(key), col, life);
}

/**
 * Un paso de la guarnición. Devuelve `true` si el estado de la fortaleza cambió este
 * fotograma (sala limpia o traje en el suelo), para que quien llama sepa que hay algo
 * que guardar.
 */
export function stepFort(s, y, dt, held) {
  // Banco de pruebas: sala cerrada sin gastar el cargador (`game.fortAutoClear`).
  if (s?.game?.fortAutoClear === true && y?.def?.fortress && guardHere(y)) {
    const g = guardHere(y);
    g.hp = 0;
    g.hurt(0);
    s.progreso = markInside(s.progreso, y.body.id, { room: y.node });
    y.progresoRecord = s.progreso[y.body.id];
    return true;
  }
  if (!y?.def?.fortress) return false;
  const g = guardHere(y);
  if (!g || y.stage !== "walk") {
    if (y.fortGuard) y.fortGuard.pulse = null;
    return false;
  }
  const z=zed(y),u=s.sia,x=y.eva.x;
  z.t+=dt;
  z.glow=Math.max(0,z.glow-dt);
  if(z.shot&&(z.shot.t+=dt)>=z.shot.span)z.shot=null;
  z.stung=Math.max(0,z.stung-dt);
  const beforeDist=Math.abs(x-z.x),bounds=patrolBounds(y,z),roomLo=26,roomHi=y.cell.width-26;
  z.alerted=beforeDist<=DETECT;
  if(z.alerted){
    const toward=Math.sign(x-z.x),gap=Math.abs(x-z.x);
    if(gap>CHASE_STOP)z.x=clamp(z.x+toward*Math.min(CHASE_SPEED*dt,gap-CHASE_STOP),roomLo,roomHi);
  }else{
    z.x=clamp(z.x,bounds[0],bounds[1]);
    let next=z.x+z.dir*PATROL_SPEED*dt;
    if(next<=bounds[0]){next=bounds[0];z.dir=1;}
    else if(next>=bounds[1]){next=bounds[1];z.dir=-1;}
    z.x=next;
  }
  const slot=guardSlot(y),dx=x-slot,dist=Math.abs(dx);
  z.facing=Math.sign(dx)||z.facing; // el vigía mira desde su puesto hacia EVA
  let changed=false;

  // ---- el traje dispara: mismo gatillo, mismo cargador, mismo daño
  // Actualizar el cargador también al soltar: F0 no pasa por el bucle de disparo normal.
  if (!held && u) u.waitRelease = false;
  const hit = dist <= REACH;
  if (held && hit) y.eva.facing = Math.sign(slot - x) || y.eva.facing || 1;
  const shot = u?.step ? u.step(dt, !!(held && u.mode === "fuego" && !u.waitRelease)) : false;
  if (shot) {
    const facing = y.eva.facing || 1,
      fromX = x + facing * Math.min(8, dist * 0.35),
      toX = hit ? (dist < 10 ? x + facing * 12 : slot) : x + facing * REACH;
    z.shot = { fromX, toX, t: 0, span: 0.14 };
    s.game.audio.tone(318, 0.046, "triangle", 0.14, "world");
    if (hit) {
      g.hp = Math.max(0, g.hp - SHOT_DAMAGE);
      g.hurt(g.hp);
      z.glow = 0.13;
      if (!g.hp) {
        changed = true;
        z.pulse = null;
        s.game.audio.play("robotBurst", 0.82);
        toast(s, "fortRoomClear", "#a5f6d9", 2.6);
        s.progreso = markInside(s.progreso, y.body.id, { room: y.node });
        y.progresoRecord = s.progreso[y.body.id];
      } else s.game.audio.play("wall", 0.62);
    }
  }

  // ---- el vigía contesta: aviso, pulso, descarga en la marca
  if (z.mode === "rest" && (z.left = Math.max(0, z.left - dt)) <= 0) z.mode = "scan";
  // Sin zona muerta a quemarropa: toda la distancia hasta el alcance es hostil.
  const clear = dist <= RANGE;
  if (!clear) {
    z.pulse = null;
    z.left = 0;
    z.mode = "scan";
    return changed;
  }
  if (z.mode === "scan") {
    z.mode = "wind";
    z.left = WIND;
    z.mark = x;
    s.game.audio.tone(483, 0.095, "triangle", 0.12, "world");
  } else if (z.mode === "wind" && (z.left -= dt) <= 0) {
    z.pulse = { fromX: slot + Math.sign(dx) * 12, x: slot + Math.sign(dx) * 12, t: 0, span: Math.max(0.1, dist / PULSE) };
    z.mode = "rest";
    z.left = REST;
    s.game.audio.tone(281, 0.082, "triangle", 0.16, "world");
  }
  if (z.pulse) {
    z.pulse.t += dt;
    if (z.pulse.t >= z.pulse.span) {
      const span = z.pulse.span;
      z.pulse = null;
      z.stung = 0.19;
      if (Math.abs(x - z.mark) <= 22) {
        strikeSuit(s, HIT);
        changed = true;
      }
      void span;
    }
  }
  return changed;
}

/** Botín de un cofre abierto, ya en la lista del panel. */
export function openFortBox(s, ix) {
  const y = s.yard,
    chests = y?.def?.fortress ? fortChests(y.def, y.body) || [] : [],
    c = chests.find((q) => q.ix === ix);
  if (!c || !y.walk || y.node !== c.room) return false;
  const ammo = c.ammo === "laser" ? { id: "laser", n: c.n, ac: true } : { id: "missiles", n: c.n, ac: true };
  s.fortBoxLive = { key: c.key, ix: c.ix, room: c.room, left: [ammo, { id: c.rare, n: c.m, ac: false }], done: false };
  s.supplyModal = { kind: "chest", key: c.key, side: "box", fort: true, index: 0, rects: [], receipt: null };
  s.game.audio.play("panel");
  s.game.touch.setActive(false);
  return true;
}

/** ¿La fortaleza entera está limpia? Con guarnición, todas las salas de guardia. */
export function allClear(y) {
  const need = Object.keys(fortGuards(y.def, y.body).guards),
    done = cleanedRooms(y.progresoRecord, y.body?.id, y.def);
  return need.length > 0 && need.every((id) => done.includes(id));
}
