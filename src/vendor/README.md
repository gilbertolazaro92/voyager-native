# Dependencias nativas vendorizadas (ronda-240)

Copias unmodified de librerías de terceros usadas por el motor de audio 1.8.1 del port.
Cada fichero conserva su licencia inline; aquí se resume la procedencia.

| Fichero | Proyecto | Licencia | Origen |
|---|---|---|---|
| `tsf.h` | TinySoundFont (Bernhard Schelling) | MIT (`tsf-LICENSE.txt`) | librería single-header; usada para SF3 (con stb_vorbis) |
| `tml.h` | TinyMidiLoader (Bernhard Schelling) | Zlib (cabecera del fichero) | librería single-header para SMF |
| `stb_vorbis.c` | stb_vorbis v1.25 (Sean Barrett et al.) | Dominio público (cabecera del fichero; ver final del fichero) | decodifica las muestras Ogg Vorbis del SF3 |
| `tsf-LICENSE.txt` | TinySoundFont | MIT | licencia verbatim |
| `minimp3/minimp3.h`, `minimp3/minimp3_ex.h` | minimp3 2.0.0 (lieff) | MIT (`minimp3/LICENSE`) | commit upstream `ea99364f61c14656440e8d77e9c233ccf3124633` (ver `minimp3/UPSTREAM.md`) |
| `minimp3/LICENSE`, `minimp3/UPSTREAM.md` | minimp3 | MIT | licencia + puntero upstream |

Notas:

- El orden de inclusión importa: `recorded_music.hpp` incluye `stb_vorbis.c` **antes** que `tsf.h`,
  porque TSF habilita la decodificación SF3 sólo si `STB_VORBIS_INCLUDE_STB_VORBIS_H` está definido
  (lo define el propio `stb_vorbis.c`).
- `TSF_STATIC`, `TML_STATIC`, `STB_VORBIS_STATIC`, `MINIMP3_IMPLEMENTATION` se definen en el único TU
  consumidor de cada implementación; no hay símbolos exportados entre objetos.
- Ninguna de estas librerías cambia la licencia del código del port (MIT del proyecto).
