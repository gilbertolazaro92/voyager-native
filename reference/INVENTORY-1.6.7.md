# Mochila EVA — 0.17.0 / referencia1.6.7

## Fuente y alcance

`inventory.hpp` traslada las operaciones de `Inventory` de `inventory.js`: contenedores8/16/32, pilas64, count/has/room/lleno/add/move/removeAt/transferAt/favorite/organize/remove/total/usados. IDs/nombres/categorías/descripciones/colores y patrones/paletas12×12 vienen de `inventory.js` y `pack_icons.js`; `inventory_data.hpp` se genera en desarrollo. Ordenación por categoría y nombre ES/EN, no locale del sistema. Los métodos numéricos rechazan cantidades no enteras/seguras como el original. No se porta el cargador JSON histórico ni se promete importación jugable web.

`pack_ui.hpp` integra el subconjunto EVA de `inv_ui.js`/`pack_ops.js`: panel412×214, rejilla4×4, fuente/acentos/paleta, cantidades/pila/mitad/una/exacta, mover/favorito/ordenar, selección y colocación pendiente sin débito. Mitad usa ceil. No se quitan unidades al tomar; colocar llama al mismo `Inventory.move`. Favoritos se mantienen al dividir/reunir. Salir/cancelar/perder foco no borra stock. Flechas envuelven fila/columna como el original. 036 añade arrastrePC transaccional y previsualización (PACK-POINTER-1.6.7.md).035 añade mandoPC (ver PC-CONTROLS-1.6.7.md); táctil excluido del alcance.

La UI está rotulada PARCIAL; Alondra, plantar, enviar y coincidencias están deshabilitados. No se ofrecen entregas ni controles multijugador. El dossier/equipo, bodega, plantación, fabricación y los estados restantes de la interfaz se dejan pendientes. No se afirma que esta adaptación sea toda la interfaz1×1 original.

`harvest.hpp` valida ID del bloque, identidad del blanco, rendimiento y capacidad antes de modificar terreno/mochila. `main.cpp` conecta la misma disponibilidad al encadenado y la extracción. No hay reserva parcial ni stock retirado en un temporizador. add en un contenedor fijo válido no asigna memoria ni puede aceptar menos tras comprobar room. Si la capacidad no alcanza, terreno/stock no cambian. Aviso de mochila llena separado de los demás mensajes, con espera2,5s.

`tileYield` reproduce HEAT_YIELD=5 y amountOfVein para los **planetas** disponibles: iolita4 en scorched/frozen y2 en los demás. No se atribuye soporte a lunas o facetas de vetas aún no integradas. Cobre/hierro/oro minados siguen dando stone, como DROP original.

## Persistencia y transacciones

El formato nativo v5 añade PACK5 con16 triples ID/cantidad/favorito. Se conservan PLANET3/EVA4/META2 como bloques de contrato: que EVA4 siga llamándose así no significa que el archivo completo sea v4. Los cinco totales iniciales son una proyección derivada y se exige concordancia al parsear. Vacíos canónicos(-1,0,0), IDs18conocidos, cantidades1–64, favoritos0/1, tamaño16 y checksum estrictos. No se serializa una colocación ni una pulsación de broca.

`SaveMeta.inventory` permite pasar la mochila por las rutas manual/auto/banco existentes sin romper los arneses antiguos. Antes de cambiar App se prepara/valida mochila, planeta, EVA y arteGL; sólo después se intercambian recursos. Un error de mochila no reemplaza el mundo válido. Los lectores antiguos se conservan para QA, sin nueva capa de migración: los contadores viejos que no caben se **rechazan**, nunca se truncan silenciosamente. Datos actuales en directorio0.17 separado.

## Pruebas

- `tools/export_inventory.cjs` ejecuta Inventory original sin cambiar métodos. Sólo se exponen constantes privadas de patrones/paletas para generar datos; los iconos se rasterizan mediante itemIcon original y Canvas en desarrollo. Hashes de fuentes/fixtures en `inventory-1.6.7/report.json`.
- **54.000 operaciones originales**, dos contenedores por secuencia de8/16/32, comparando retorno, cada ID/cantidad/favorito, total, ocupación y lleno. Incluye operaciones fallidas, entradas fuera de rango, cantidades enormes/fraccionarias/NaN/Infinity, protección y orden ES/EN.
- **2.589.762 comprobaciones por arquitectura** en `inventory_tests.cpp`. Los18iconos12×12/18×18 tienen RGBA exacto. La regla de nearest en empates se restringe a estos iconos; no se modifica Canvas global.
- Capacidad/rendimientos, recogida fallida sin cambios, favoritos, pending/cancel, v5 por los18IDs, manual/auto, banco y corrupción incluso con checksum recalculado.
- `inventory_gl_tests.cpp`: **41checks/arquitectura**,18paneles ES/EN con1.587.024píxelesRGB iguales al rendererCPU **nativo**; no comparación con todo inv_ui.js original. Incluye aislamiento de mochila inválida/contadores antiguos excesivos y restauración de Appv5.
- `inventory_interactive.py`: eventos SDLi686 reales, I/tomar/Esc/salir sin retirada, media pila fusionada conservando favoritos, panel modal sin movimiento/minería de fondo, guardado/reinicio y mochila llena que no rompe terreno. Usa fixture de QA explícito generado por `inventory-tests-i686 --fixture`; no añade trucos ni inyección de objetos al ejecutable de juego.
- ASan/UBSan64 y regresiones completas32/64, sin sustituir oráculos de etapas anteriores para esconder diferencias. Reconstrucción desde ZIP extraído y hashes finales documentados junto a la entrega.

```sh
npm ci
node --experimental-vm-modules tools/export_inventory.cjs
make bin/inventory-tests bin/inventory-gl-tests
./bin/inventory-tests
MESA_GL_VERSION_OVERRIDE=1.4 SDL_AUDIODRIVER=dummy xvfb-run -a ./bin/inventory-gl-tests
make ARCH=i686 all bin/inventory-tests-i686 bin/inventory-gl-tests-i686
./bin/inventory-tests-i686
MESA_GL_VERSION_OVERRIDE=1.4 xvfb-run -a ./bin/inventory-gl-tests-i686
xvfb-run -a -s '-screen 0 1024x600x24' python3 tests/inventory_interactive.py
./tools/validate.sh
```

El juego no necesita Node ni carga los oráculos. La UI reutiliza la texturaPOT512² del frontend, sin shaders/FBO. Sólo está abierta como modal; no se le atribuye coste de rendimiento medido enEM250. El reporte positivo de presentación corresponde a la entrega anterior.

## Límite de la ronda

MochilaEVA/pilas/capacidad/recogida/persistencia/panelparcial, no inventario de todo el juego. Faltan acceso y transferencias jugables a bodega, otros contenedores, recetas/producción/construcción, equipo y mejora, resto de estados completos de UI (arrastrePC036 y mandoPC035 implementados; táctil excluido), sonidos completos y equivalencia integral de UI. No se inventa un botón de descarte para compensar que la bodega aún no existe. Multijugador excluido.

## Integración vigente0.18

La etapa0.17descrita arriba implementóEVA. En0.18se conecta depósito/consulta de bodega32 y guardadov6; retirada/cabina siguen pendientes. Ver `CARGO-1.6.7.md` para límites y pruebas nuevas. Corpus/iconos originales de este documento sin cambios.


## Integración037 — consultaPC

Leyenda de botonesmando en mochila y ayudaF1 modal sobre una pila pendiente, sin confirmar/cancelar/modificar stock al consultar. Las reglas de inventario/transferencia/persistencia no cambian. Ver `PC-GUIDE-1.6.7.md` y matriz vigente; límites antiguos de cabina/retiro de este documento son históricos, no pendientes actuales.
