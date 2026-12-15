# Alcaudón · combate orbital · 0.52.9

Es parte de la expedición normal: no es un selector de aspectos ni una visita obligatoria. En **M-01** se compra el módulo Alcaudón y se instala a bordo de Alondra. Se puede practicar en **M-02 → Simulador de vuelo → Volar**. Con el AC-01 instalado, un aviso en un trayecto local te permite elegir **Desplegar AC-01** o **Retirarse**. Ni la Alondra de exploración, ni EVA ni los enemigos planetarios cambian de diseño.

![Despliegue de la Alondra de alas en flecha en el juego completo](capturas/orbita/despliegue-es.png)

| Qué ves | Qué indica |
|---|---|
| La cabina y los dos motores de Alondra, con alas en flecha y proa baja | El perfil **A · Alondra afilada**. El mismo dibujante pasa del despliegue de 3,6 s al primer cuadro pilotable, sin cambiar de modelo, posición ni escala. |
| Tambor dorsal, fogonazo y pulso alargado con centro claro | Fuego de Alondra. Mantén **Espacio/J** en teclado o **A** en mando/táctil. |
| Buscador bajo el fuselaje y estela que sigue la curva | Pulsa **X/K** o **B**. La carga en el carril y el proyectil usan el mismo dibujo. Vuelve a entrar otro sólo si queda reserva. |
| Escolta de placas superpuestas sin parabrisas | El iris se ilumina y sus marcas ópticas convergen antes de que salga el proyectil enemigo, un rombo coral. Un impacto que no derriba deja una chispa breve. |
| Núcleo luminoso, anillo oblicuo y siete recortes de las placas | Derribo local, sin fogonazo a pantalla completa. El monitor puede mostrar el último reactor mientras el botón de salvamento ya está disponible. |

![Intercambio de disparos: el pulso láser y el rombo enemigo se distinguen por la forma](capturas/orbita/fuego-es.png)

**Reglas.** Se conservan las reservas, el daño y el escudo, las colisiones, las cadencias, los precios y el diario de viaje. La práctica presta 36 disparos y 4 buscadores, sin cobrar ni dar botín. En ruta se usan reservas reales. Ganar y confirmar **Recoger y seguir** entrega 3 chatarras y los metales de las bajas (3 Fe y 3 Cu si derribas los tres interceptores de esta edición). La retirada y el remolque siguen siendo salidas válidas. Flechas o stick para mover, Esc/Start para pausar; en móvil, horizontal.

**Fuentes.** `alcaudon_art.js` compone sobre `NaveAlondra.draw`; `orbital_ink.js`, `interceptor_art.js` y `orbital_fx.js` emplean las primitivas de `SpriteEVA` y estampas en lienzos internos. `flight_visual.js` asocia estelas y edades de reactor a la salida actual, fuera de la ficha de la nave. No usa el azar del mundo, no escribe en el guardado y no cambia el paso de simulación. Las fuentes de las reglas `flight_model.js`, `flight_scene.js`, `flight_route.js` y `alcaudon_model.js` son las mismas que en 0.52.7.

![Última baja: animación local en el monitor y salvamento accionable](capturas/orbita/ultimo-es.png)

## Jugar y reconstruir

- `voyager.xdc` es el cliente normal para webxdc. Emplea la presentación, el menú y las ranuras del juego; no contiene las fichas de ensayo.
- `python3 scripts/probar_alcaudon.py --port 8129` abre el cuaderno ES/EN. **Abrir juego completo** lleva al juego normal; **M-02** y **Contacto en ruta** son dos visitas rápidas en memoria que nunca escriben las ranuras reales.
- `python3 make.py && npm run check && npm test`. Pruebas de navegador: `python3 test/afilada_web.py`, `python3 test/orbita_web.py --base RUTA_AL_XDC_0.52.7` y `python3 test/normal_web.py`. Se requieren Python con Pillow, Playwright y los navegadores Chromium y WebKit. Para reproducir la entrega completa: `python3 scripts/release.py CARPETA_FUERA_DEL_PROYECTO`.
