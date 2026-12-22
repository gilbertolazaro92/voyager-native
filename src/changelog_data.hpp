#pragma once
// Ronda-244 · Visor "Novedades 1.8.x" en el menú del port.
// Ronda-252 · Bloque 1.8.2 añadido verbatim al conmutar la base (tag v1.8.2,
// commit 2ddc71929c8f1a81d9c3ec7465a0da4721002e5c; árbol byte-idéntico al zip
// de Drive voyager-1.8.2-github.zip, md5 bf52d16af0244bd9770a70f029ad4d81).
// Ronda-273 · Bloques 1.8.4 y 1.8.3 añadidos verbatim al conmutar la base
// (tag v1.8.4, commit 77324049b9b20b6ffefd0fa1eff5d886070adad3; árbol
// byte-idéntico al espejo de Drive voyager-1.8.4-github.zip, md5
// 7232316569b6d0900891c2d979536bba, sha256 b0495d5851d43bc2c7abc41b1d3e3bbd4ce5c170f998594ebbce0c2e915249de;
// la web 1.8.4 ya no incluye el changelog en el build ni en el menú, pero el
// visor del port lo conserva por orden del usuario — ver rounds/000273-base184.json).
//
// Contenido: los bloques 1.8.4, 1.8.3, 1.8.2, 1.8.1 y 1.8.0 del changelog
// OFICIAL de la referencia (1.8.4/1.8.3: referencia/base184-source273/src/game/changelog.js;
// 1.8.2: referencia/base182-source252/src/game/changelog.js;
// 1.8.1/1.8.0: referencia/base181-source235/src/game/changelog.js,
// tag v1.8.1, commit 4605987be79c2310478f4210b800c3429ff92702), verbatim en es y en.
// El port es PARCIAL: no se reivindica paridad con la web; el historial
// completo (0.1.0 … 1.7.57) vive en ese fichero y no se copia aquí.
//
// Sanea SÓLO para la fuente UI del port (uiGlyphs del juego, 5x7: sin U+2194
// ↔, sin U+2212 −, sin '&'). Mapa documentado y verificado por
// tools/check-changelog244.py:
//   ↔ (U+2194) → <->
//   − (U+2212) → -
//   &          → and   (sólo en nombres EN)
// Ninguna cadena del port añade contenido que no esté en el fuente.
#include <string>
#include <vector>
namespace vy::changelog {
struct Entry {
  const char *version;
  const char *date;
  const char *name;      // ya saneado
  const char *changes[3]; // ya saneados
};
inline const Entry *entries(bool es) {
  static const Entry es_[] = {
    {"1.8.4", "16 Dec 2026",
     "Optimización de texto, biomas y consultas de flora",
     {"El texto bitmap cachea glifos normalizados y agrupa trazos horizontales en contextos seguros, conservando acentos, alfa, transformaciones y el recorrido píxel a píxel como fallback.",
      "La mezcla de biomas y las consultas espaciales y de flora reducen trabajo repetido, con pruebas de equivalencia, selección, orden y estado.",
      "Se añaden regresiones específicas y un banco A/B de coste; la documentación y la versión se sincronizan para esta entrega."}},
    {"1.8.3", "21 Dec 2026",
     "Robustez MIDI, pruebas web y documentación",
     {"La intro coordina la carga asíncrona MIDI, reinicia su estado al repetir, invalida cargas al cambiar de AudioContext y calcula posición y fundido con AudioContext.currentTime; los fallos conservan el respaldo procedural.",
      "compress_sf3.py registra el SF3 final, su hash, calidad y el SF2 intermedio. Cuatro arneses web extraen el XDC completo y sirven sus assets relativos offline, incluido el iframe aislado.",
      "Documentación y créditos actualizados a 146 recursos, 13 MIDI y SF3. Se retiran dos informes y nueve utilidades/pruebas 0.x aprobadas, conservando ZIP fuente, fixtures y compatibilidad histórica."}},
    {"1.8.2", "16 Dec 2026",
     "Correcciones de botín, guardados y presentación",
     {"La recolección de flora y la excavación comprueban la capacidad conjunta antes de mutar el mundo: si no caben todos los recursos, no se tala, recoge ni excava.",
      "Continuar selecciona sólo partidas compatibles, sin que versiones futuras o inválidas oculten una válida. Los nuevos guardados no heredan relojes futuros y conservan el orden de escrituras en el mismo milisegundo.",
      "La música de introducción usa el respaldo procedural ante fallos de carga o reproducción MIDI, manteniendo el avance de la presentación."}},
    {"1.8.1", "16 Dec 2026",
     "Audio de jugabilidad, transformación y compresión universal",
     {"146 recursos de audio licenciados (145 CC0 1.0/dominio público y 1 CC-BY 4.0 windPass): añade rayo continuo SIA (drillBeam), minado diferenciado por material, salpicaduras/daño térmico de agua y lava, salto warp y secuencia mecánica de 6 cues para la transformación Alondra <-> Alcaudón.",
      "13 partituras MIDI originales con la nueva pista de combate orbital combat.mid (150 BPM, 25,60 s en loop) y respaldo procedural.",
      "Compresión universal para iOS, Android y escritorio: voyager-gm.sf3 (Ogg Vorbis decodificado con stb_vorbis WASM en spessasynth_processor), effects/tones/beds en MP3 mono (conservando uiTick.wav y jetOff.wav por ser más pequeños) y voyager.xdc reducido de 11,46 MiB a 2,76 MiB (-76 %)."}},
    {"1.8.0", "16 Dec 2026",
     "Audio y música offline",
     {"124 recursos de audio licenciados en mono: 100/100 efectos nombrados, 3/3 camas continuas y 21 clips para las 50 llamadas activas de audio.tone() en 13 módulos (123 CC0 1.0 y 1 CC-BY 4.0 windPass con créditos incluidos).",
      "Música MIDI/GM offline con 12 partituras propias, SoundFont recortado FluidR3 GM (MIT, PCM16) y spessasynth_lib (Apache-2.0), con respaldo automático al sintetizador procedural.",
      "Cargador offline endurecido con validación SHA-256 de salida, comprobación de licencias y degradación segura sin red ni errores en frío."}},
  };
  static const Entry en_[] = {
    {"1.8.4", "16 Dec 2026",
     "Text, Biome and Flora Query Optimization",
     {"Bitmap text caches normalized glyphs and merges horizontal runs in safe contexts, preserving accents, alpha, transforms, and the pixel-by-pixel fallback path.",
      "Biome blending and spatial/flora queries reduce repeated work, with equivalence, selection, ordering, and state regression tests.",
      "Specific regressions and an A/B cost benchmark are added; documentation and the version are synchronized for this release."}},
    {"1.8.3", "21 Dec 2026",
     "MIDI Robustness, Web Tests and Documentation",
     {"The intro coordinates asynchronous MIDI loading, resets when replaying, invalidates loads across AudioContext changes, and uses AudioContext.currentTime for position and fades; failures retain procedural fallback.",
      "compress_sf3.py records the final SF3, its hash, quality, and the intermediate SF2. Four web harnesses extract the complete XDC and serve relative assets offline, including the sandboxed iframe.",
      "Documentation and credits updated for 146 assets, 13 MIDI tracks, and SF3. Two reports and nine approved 0.x utilities/tests were removed while preserving source ZIPs, fixtures, and historical compatibility."}},
    {"1.8.2", "16 Dec 2026",
     "Harvest, Save and Intro Fixes",
     {"Flora harvesting and excavation check shared capacity before mutating the world: if every resource does not fit, nothing is chopped, gathered, or excavated.",
      "Continue only selects compatible saves, without future or invalid versions hiding a valid one. New saves do not inherit future clocks and preserve same-millisecond write ordering.",
      "Intro music uses procedural fallback after MIDI loading or playback failures while the presentation keeps advancing."}},
    {"1.8.1", "16 Dec 2026",
     "Gameplay Audio, Morph Sequence and Universal Compression",
     {"146 licensed audio assets (145 CC0 1.0/public domain and 1 CC-BY 4.0 windPass): adds continuous SIA beam (drillBeam), per-material mining, water/lava splashes and burn, warp travel/arrival, and a 6-cue mechanical sequence for the Alondra <-> Alcaudón transformation.",
      "13 original MIDI scores adding orbital combat track combat.mid (150 BPM, 25.60 s loop) with procedural fallback.",
      "Universal compression for iOS, Android, and desktop: voyager-gm.sf3 (Ogg Vorbis decoded via embedded stb_vorbis WASM inside spessasynth_processor), mono MP3 effects/tones/beds (keeping uiTick.wav and jetOff.wav where smaller), shrinking voyager.xdc from 11.46 MiB to 2.76 MiB (-76%)."}},
    {"1.8.0", "16 Dec 2026",
     "Offline Audio and Music",
     {"124 licensed mono audio assets: 100/100 named effects, 3/3 continuous beds, and 21 clips covering all 50 active audio.tone() calls across 13 modules (123 CC0 1.0 and 1 CC-BY 4.0 windPass with bundled credits).",
      "Offline MIDI/GM music with 12 original scores, trimmed FluidR3 GM SoundFont (MIT, PCM16), and spessasynth_lib (Apache-2.0), with automatic fallback to procedural synthesis.",
      "Hardened offline loader with output SHA-256 verification, license checks, and safe fallback on cold start or decode errors."}},
  };
  return es ? es_ : en_;
}
// Líneas listas para pintar (es ya con "- " en bullets). Determinista.
inline std::vector<std::string> lines(bool es) {
  std::vector<std::string> v;
  v.reserve(64);
  v.push_back(es ? "Acerca de la referencia 1.8.x (el port es PARCIAL):"
                 : "About the 1.8.x reference (this port is PARTIAL):");
  for (const auto &e : {entries(es)[0], entries(es)[1], entries(es)[2], entries(es)[3], entries(es)[4]}) {
    v.push_back(std::string(e.version) + " · " + e.name + " · " + e.date);
    for (int i = 0; i < 3; ++i)
      v.push_back(std::string("- ") + e.changes[i]);
  }
  v.push_back(es ? "PORT: historial completo en reference/base184-source273/src/game/changelog.js"
                 : "PORT: full history at reference/base184-source273/src/game/changelog.js");
  return v;
}
inline size_t lineCount(bool es) { return lines(es).size(); }
} // namespace vy::changelog
