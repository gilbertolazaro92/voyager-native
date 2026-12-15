# 0.46 · Carta de navegación

En órbita (o en espera fuera del astillero), abre el Atlas con **M / Y / estrella táctil**. **G / RB / Galaxia** cambia de escala. Flechas, cruceta, `<` y `>` recorren la carta; un toque selecciona la estrella. **Ficha / Intro / A** lee el rumbo. **Volver / Esc / B** retrocede un nivel. En esta edición la carta es sólo de consulta. No interviene el RI-01.

32 entradas, incluidas el Sol original y 31 exteriores. Ocho estrellas por sector, un puerto por sector. Los tres círculos representan distancias euclídeas de 18, 36 y 54 unidades de carta, no píxeles. La estrella y el progreso del hogar conservan los valores antiguos. La ficha distingue actual, detectada y visitada; un cuadro dorado señala puerto. Se guardan semilla, versión de carta, ubicación y modificaciones locales; los planetas no se serializan enteros. La migración es al cargar y no escribe en ninguna ranura hasta que se pide guardar.

`python3 make.py && npm run check && npm test`. Prueba de navegador: `python3 test/carta_web.py --base ../Ruta-de-la-Alondra/0.45.0/voyager-0.45.0.xdc`. No se requiere red ni motor 3D.
