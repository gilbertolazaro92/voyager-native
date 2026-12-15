/**
 * Presets de calidad. Misma escala que Delta Universe: las coordenadas del
 * juego se mantienen, lo que cambia es el numero de pixels reales del canvas
 * detras (1x a 4x), para que el texto y los bordes se vean limpios en
 * pantallas densas sin alterar la hitbox ni el equilibrio.
 *
 * El filtro CRT y el bloom no existen en VOYAGER: se eliminaron por completo.
 */
export const GRAPHICS_PRESET_IDS = Object.freeze([
  "ultrabajo", "bajo", "medio", "alto", "ultra", "supremo"
]);

export const DEFAULT_GRAPHICS_PRESET = "alto";

/**
 * Cada preset cambia cosas que se ven, no solo la resolucion: cuantas capas de
 * nubes y de sierras se dibujan, cuantas estrellas, cuantos dibujos distintos
 * usa cada bloque y si el sol lleva halo. Asi "ultra bajo" y "supremo" no
 * salen iguales, que era el problema de antes.
 */
export const GRAPHICS_PRESETS = Object.freeze({
  ultrabajo: Object.freeze({
    id: "ultrabajo", label: "ULTRA BAJO", resolutionScale: 1,
    starCount: 30, particleMultiplier: 0.25, maxParticles: 24,
    glow: false, detail: 0,
    cloudLayers: 0, ridgeLayers: 1, tileVariants: 1, blend: false, sunHalo: false, wind: false,
    summary: "1x - sin nubes ni adornos"
  }),
  bajo: Object.freeze({
    id: "bajo", label: "BAJO", resolutionScale: 1,
    starCount: 50, particleMultiplier: 0.5, maxParticles: 48,
    glow: false, detail: 1,
    cloudLayers: 1, ridgeLayers: 2, tileVariants: 1, blend: false, sunHalo: false, wind: true,
    summary: "1x - una capa de nubes"
  }),
  medio: Object.freeze({
    id: "medio", label: "MEDIO", resolutionScale: 2,
    starCount: 70, particleMultiplier: 0.75, maxParticles: 80,
    glow: false, detail: 2,
    cloudLayers: 2, ridgeLayers: 3, tileVariants: 2, blend: true, sunHalo: true, wind: true,
    summary: "2x - nubes y horizonte completo"
  }),
  alto: Object.freeze({
    id: "alto", label: "ALTO", resolutionScale: 2,
    starCount: 100, particleMultiplier: 1, maxParticles: 116,
    glow: true, detail: 3,
    cloudLayers: 3, ridgeLayers: 3, tileVariants: 3, blend: true, sunHalo: true, wind: true,
    summary: "2x - tres capas y bloques variados"
  }),
  ultra: Object.freeze({
    id: "ultra", label: "ULTRA", resolutionScale: 3,
    starCount: 126, particleMultiplier: 1.35, maxParticles: 164,
    glow: true, detail: 4,
    cloudLayers: 3, ridgeLayers: 3, tileVariants: 3, blend: true, sunHalo: true, wind: true,
    summary: "3x - resplandores y mas estrellas"
  }),
  supremo: Object.freeze({
    id: "supremo", label: "SUPREMO", resolutionScale: 4,
    starCount: 150, particleMultiplier: 1.7, maxParticles: 220,
    glow: true, detail: 5,
    cloudLayers: 3, ridgeLayers: 3, tileVariants: 3, blend: true, sunHalo: true, wind: true,
    summary: "4x - maximo detalle"
  })
});

/** Ajustes de calidad que puede cambiar el jugador. */
export class GraphicsSettings {
  constructor(stage, canvas, storage = globalThis.localStorage,
    key = "voyager.graphics", renderer = null) {
    this.stage = stage;
    this.canvas = canvas;
    this.storage = storage;
    this.key = key;
    this.renderer = renderer;
    this.options = {
      preset: DEFAULT_GRAPHICS_PRESET, zoom: 100, portalMotion: "full"
    };
    try {
      const saved = JSON.parse(storage?.getItem(key) || "{}");
      if (["system","full","reduce"].includes(saved.portalMotion)) this.options.portalMotion=saved.portalMotion;
      if (Number.isFinite(saved.zoom)) this.options.zoom=Math.min(180,Math.max(75,Math.round(saved.zoom)));
      if (GRAPHICS_PRESET_IDS.includes(saved.preset)) this.options.preset = saved.preset;
    } catch {}
    this.apply();
  }

  getPreset() {
    return GRAPHICS_PRESETS[this.options.preset] || GRAPHICS_PRESETS[DEFAULT_GRAPHICS_PRESET];
  }

  setPreset(id) {
    if (!GRAPHICS_PRESET_IDS.includes(id)) throw new Error("Preset desconocido: " + id);
    this.options.preset = id;
    this.apply();
  }

  cyclePreset(dir = 1) {
    const i = GRAPHICS_PRESET_IDS.indexOf(this.options.preset);
    const n = GRAPHICS_PRESET_IDS.length;
    this.setPreset(GRAPHICS_PRESET_IDS[(i + dir + n) % n]);
  }

  setPortalMotion(id) {
    if(!["system","full","reduce"].includes(id) || this.options.portalMotion===id)return;
    this.options.portalMotion=id;this.save(); // ajuste local, no toca las ranuras ni reinicia el lienzo
  }
  rememberZoom(value) {
    const n=Math.max(75,Math.min(180,Math.round(value*100)));
    if(Number.isFinite(n) && this.options.zoom!==n){this.options.zoom=n;this.save();}
  }
  save() {try {this.storage?.setItem(this.key,JSON.stringify(this.options));} catch {}}

  resize(logicalWidth, logicalHeight) {
    this.renderer?.resize(logicalWidth, logicalHeight, this.getPreset().resolutionScale);
  }

  apply() {
    const preset = this.getPreset();
    if (this.renderer && this.renderer.resolutionScale !== preset.resolutionScale) {
      this.renderer.setResolutionScale(preset.resolutionScale);
    }
    this.stage.classList.toggle("high-fx", preset.glow);
    for (const id of GRAPHICS_PRESET_IDS) {
      this.stage.classList.toggle("quality-" + id, id === preset.id);
    }
    this.save();
  }
}
