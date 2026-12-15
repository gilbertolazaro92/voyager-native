# Antes de la lluvia · Voyager 0.38.0

[Cómo reproducir la visita al claro de NOXLER-559](#reproducir-y-comprobar)

Esta página documenta la 0.38.0. Para el pastoreo itinerante y las rondas de superficie de la **0.41.0**, ver [La senda del rebaño](MANADA.md).

### Un minuto en el borde

Entras a pie, a la izquierda del roble. Quédate donde estás y mira el espacio entre EVA y el árbol. Los dos trípodes adultos tienen el lomo ocre y la cresta verde salvia; la cría, más pequeña y moteada, pace con ellos. Las dos siluetas marfil de cola hendida que los sobrevuelan son velarias.

| Momento de la visita | Qué puedes ver |
|---|---|
| Al entrar | La familia pasta y las velarias planean. No hace falta provocar un encuentro. |
| Hacia los 21 s de juego | Las velarias abandonan el planeo y buscan apoyo. Los trípodes siguen comiendo. En **este** claro, una encuentra sitio en el roble y la otra en la tierra firme. |
| Hacia los 25 s | Llegan las gotas. Los adultos se acercan por lados opuestos a la cría y le hacen sitio entre ellos. |
| Cuando escampa | Las velarias no levantan el vuelo a la vez; los trípodes vuelven a separarse y a pastar. |

Después, prueba a **caminar despacio hacia la cría** (→, D o stick izquierdo). El adulto de ese lado levanta la cabeza y se interpone. Si te acercas a una velaria posada, busca otro apoyo. Puedes usar ↑ o el stick hacia arriba para llegar con el jet hasta una copa. No necesitas usar la herramienta. No hay ataques, colisiones, botín, recompensa ni registro de avistamientos.

[Tiempo seco](capturas/pradera/calma.png) · [Chaparrón](capturas/pradera/lluvia.png) · [La visita en 480 × 255](capturas/pradera/ventana-480.png) · [Dos apoyos antes de las gotas, en otro planeta](capturas/pradera/antes.png) · [Cautela](capturas/pradera/cautela.png) · [Después de talar](capturas/pradera/roble-talado.png) · [Al escampar](capturas/pradera/escampa.png).

**La visita es opcional.** Abrirla o recargarla no escribe en ninguna ranura. El cuaderno y las pistas quedan fuera del juego. En el archivo `.xdc`, el menú y las partidas son los habituales; puedes encontrar los animales explorando sin que el Atlas, un aviso o una barra te indiquen dónde mirar.

### En tu partida

- Sólo algunas **praderas de planetas habitables** tienen terreno adecuado. Puede no haber ningún claro; nunca hay más de dos, con tramos sin encuentros y con el desembarco libre. Bosques, tundras, desiertos, yermos y lunas no reciben estas especies.
- Cada claro ocupado tiene dos trípodes adultos, una cría y dos velarias. Viven allí también en seco. Una copa de roble adulto tiene preferencia; donde no haya un apoyo adecuado y separado, sirve el suelo natural del claro. Si talas el roble o excavas la columna, las aves no quedan posadas en el aire.
- **Persiste el territorio, no la pose.** Guardar y cargar, o irte y volver, conserva qué claros tienen qué grupo. No se guardan las pisadas ni los puntos de vuelo. La tala y la excavación siguen siendo cambios normales del terreno; los animales no restauran un árbol ni rellenan un hoyo. Dos adjuntos diferentes del mensajero pueden tener almacenamientos separados.
- Las patrullas siguen las [reglas de 0.37.1](INICIATIVA.md). La familia y las velarias no forman parte del sistema de combate.

### Reproducir y comprobar

El XDC no accede a internet. Para recrear **la visita opcional** desde la carpeta `voyager/` del ZIP:

```sh
python3 scripts/probar_pradera.py --xdc /ruta/voyager-0.38.0.xdc --port 8102
```

En el equipo que sirve el proyecto, abre `http://localhost:8102/` (cuaderno) o `http://localhost:8102/claro.html` (visita). La versión inglesa es `/en.html` o `/claro.html?idioma=en`. `/juego.html` sirve exactamente el HTML del XDC. La preparación sólo lee en memoria `docs/pradera/visita.json`, una partida de **0.37.1**, anterior a la fauna, con EVA en la repisa. No se colocan animales, no se varía la velocidad y no se ajusta el reloj de lluvia.

```sh
python3 make.py && npm run check && npm test
npm run fauna                        # extrae el XDC y bloquea la red
# Opcional: cotejar la migración y recrear el punto de partida (requiere el XDC anterior).
npm run fauna -- --base /ruta/voyager-0.37.1.xdc --visit /tmp/visita.json
# Con el servidor del cuaderno en marcha:
python3 test/visita_pradera_web.py --xdc /ruta/voyager-0.38.0.xdc
```

`prairie_sites.js` selecciona los territorios a partir de la geología original y un generador local, antes de restaurar las modificaciones de una partida. `prairie_life.js` sólo anima grupos cercanos, consulta el parte real de `Weather` y revalida los apoyos frente a árboles y suelo actuales. `prairie_art.js` dibuja los animales en la capa de mundo, con las patas sobre sus huellas y las alas plegadas junto al cuerpo. No se añade ningún objeto a la generación del terreno ni ningún campo de fauna a las ranuras.

**Pruebas de esta entrega:**

- En **NOXLER-559**, el enlace se probó en 960 × 540 (Chromium) y en 667 × 297 y 480 × 255 (WebKit con tacto emulado). Se comprobó la secuencia completa hasta el corro, los dos tipos de apoyo, la aproximación de EVA y la recarga de la visita sin ocupar ranuras. El HTML del menú normal y el XDC descargable coinciden byte a byte con los empaquetados.
- En **MIREON-715**, se verificaron dos apoyos distintos en la misma copa, su contacto con la máscara del árbol, la retirada ante el jet, la tala con E y la pérdida de suelo al excavar. Al recargar permanecieron las modificaciones y el territorio original. En WebKit, al decaer la lluvia, una velaria despegó mientras la otra seguía posada; después la familia volvió a abrirse. Los disparos de EVA no produjeron bajas, daño ni botín de fauna.
- En **UMBYSS-950**, la familia y las velarias ocuparon los dos lados de la coordenada cero. EVA cruzó en ambos sentidos con la misma familia; ni saltos de territorio ni duplicados.
- Los contratos recorren **96 sistemas**: 62 claros ocupados en la muestra, 20 planetas con dos. La comparación con 0.37.1 verificó que **24 sistemas y 230 cuerpos** conservan sus órbitas, terreno, árboles, filones, salas y rampas. También se probaron las ranuras reales, alerta y disparos de patrullas, canje en ORBE, taller y navegación. Escritorio y motores móviles emulados, no teléfono físico.
