/** Registro de taller por expedición: seis ramas (las cinco del traje y el cargador de la herramienta) y tres módulos pasivos. Una ficha v1/v2 no equipa filtros retroactivamente, y una ficha de 1.5.5 no trae cargador. */
export const BRANCHES = ["health", "shield", "walk", "flight", "tank", "charger"];
export const BRANCH_NAMES = [
  "evaHealth",
  "evaShield",
  "evaWalkModule",
  "evaFlight",
  "evaTank",
  "evaCharger",
];
// El cargador avanza de dos en dos: 8 → 10 → 12 → 14 disparos antes del bloqueo.
export const CHARGER_STEP = 2;
export const SHOT_LIMIT = 8;
export function shotLimit(levels) {
  const n = rank(levels?.charger);
  return SHOT_LIMIT + CHARGER_STEP * n;
}
export const PRICES = [3, 6, 9];
const rank = (x) => (Number.isInteger(x) ? Math.min(3, Math.max(0, x)) : 0);
export function workshopRecord(data) {
  const levels = {};
  for (const id of BRANCHES) levels[id] = rank(data?.levels?.[id]);
  return {
    v: 3,
    env: {
      cold: data?.v === 3 && data.env?.cold === true,
      heat: data?.v === 3 && data.env?.heat === true,
      rad: data?.v === 3 && data.env?.rad === true,
    },
    credits:
      Number.isSafeInteger(data?.credits) && data.credits > 0
        ? data.credits
        : 0,
    levels,
  };
}
export function stepSize(id) {
  return id === "walk" || id === "flight" ? 10 : id === "charger" ? CHARGER_STEP : 20;
}
export function statusValue(id, n) {
  const base = id === "charger" ? SHOT_LIMIT : 100;
  return base + stepSize(id) * rank(n);
}
export function suitStats(levels) {
  return {
    maxHealth: statusValue("health", levels?.health),
    maxShield: statusValue("shield", levels?.shield),
    maxJet: statusValue("tank", levels?.tank),
    walkFactor: statusValue("walk", levels?.walk) / 100,
    flightFactor: statusValue("flight", levels?.flight) / 100,
  };
}
export function upgradeQuote(work, id) {
  if (!BRANCHES.includes(id)) return null;
  const n = rank(work.levels[id]),
    price = PRICES[n] ?? null;
  return {
    n,
    price,
    from: statusValue(id, n),
    to: statusValue(id, Math.min(3, n + 1)),
    why: price === null ? "evaDone" : work.credits < price ? "evaShort" : "",
  };
}
