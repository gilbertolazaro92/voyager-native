# Alerta inmediata · Voyager 0.37.1

[Cómo abrir el cuaderno de patrullas](#reproducir-desde-el-zip-de-fuentes)

**El primer cambio se nota antes del primer disparo.** No hace falta atacar para que una patrulla tome la iniciativa. Un dron a 12,75 bloques o menos, o un R-1 a 14 o menos, inicia el aviso en el primer paso en que tiene visión directa de EVA y su emisor entra en pantalla. Antes ambos necesitaban estar a menos de 182 píxeles (unos 11,4 bloques) y tenían una demora previa.

| Patrulla móvil existente | Alcance de alerta | Qué verás | Cómo probar la esquiva |
|---|---:|---|---|
| Monociclo R-1 | 224 px · 14 bloques | Barra y línea de puntos hasta el blanco o la roca | Sal de la línea con el jet antes de que termine la barra. El haz no corrige la puntería. |
| Dron | 204 px · 12,75 bloques | Signo de exclamación y cambio de postura | Deja que apunte y cambia de altura. El pulso viaja hacia la posición anunciada. |

Los dos conservan **1 segundo entero de aviso**, **1,65 s tras un disparo** antes de poder iniciar otro aviso, **18 de daño** y **cinco aciertos para desactivarlos** (15 de casco; 3 por acierto). Una pared impide iniciar el aviso; si te cubres después, la roca intercepta el tiro. Si el emisor sale de cuadro antes de disparar, el aviso se descarta. Al regresar necesita un segundo nuevo: no se pausa el último instante ni aparece una flecha en el borde. Perder el contacto no borra el descanso de un tiro que ya salió.

### Jugar sin buscar un enemigo

En el cuaderno de patrullas, **Probar R-1** y **Probar dron** abren dos puntos distintos del mismo yermo, **ARCYSS-644**. La patrulla está a la derecha. El reloj no corre en la pantalla de selección. EVA está a pie, con escudo completo y la herramienta ya en Fuego. Prueba primero sin disparar para reconocer el aviso; repite esquivando o atacando. En la pausa de esta vista previa tienes **Repetir** y **Encuentros**. También puedes recargar la página. No se escribe ninguna ranura al entrar ni al repetir.

- **Teclado y ratón:** Espacio para saltar, ↑ para el jet, clic sostenido sobre el robot para disparar. Esc abre la pausa.
- **Táctil:** juega en horizontal; A salta, el stick hacia arriba activa el jet y mantener el dedo sobre el objetivo dispara. Si el primer toque activa los controles, ya quedan disponibles para el encuentro.
- **Mando:** botón inferior para salto, stick izquierdo arriba para el jet, stick derecho para apuntar, RT/R2 para disparar.

El XDC conserva el **menú normal** y no incluye accesos directos, ranuras prefabricadas ni robots añadidos. En tu partida, consulta *Atlas → Ficha*: riesgo bajo conserva patrullas sólo en cuevas; riesgo alto, también en superficie. Las lunas y el mundo inicial siguen sin patrullas. La nave, la rampa y el hábitat siguen protegiéndote. La sonda de puesto conserva su comportamiento propio. La 0.37.1 no incluye fauna. El hito posterior, [Antes de la lluvia](PRADERA.md), mantiene este ajuste de combate.

[El R-1 avisa](capturas/iniciativa/r1-aviso.png) · [Disparo](capturas/iniciativa/r1-disparo.png) · [El dron avisa](capturas/iniciativa/dron-aviso.png) · [Galería de riesgo bajo](capturas/iniciativa/galeria.png) · [Encuentro en ventana móvil](capturas/iniciativa/r1-movil.png).

### Qué se comprobó

- Las mismas partidas de 0.37.0 situaron a EVA a unos **13 bloques del R-1** y **12 del dron**. Antes: sin alerta al primer paso. Después: alerta al primer paso; 59 pasos sin disparo y disparo al completar 60. Si EVA permanece en el blanco, el escudo baja de 100 a 82.
- Primer y último píxel visible por cada borde y cruce de la costura horizontal. Se usa el origen del pulso o el pivote del haz, **no el margen de dibujo del rayo**. Simulación y dibujo comparten las dimensiones lógicas del mundo para el zoom actual. Se valida la cámara que se va a dibujar después de mover a EVA, sin alterar la lectura del puntero.
- Zoom y seguimiento de cámara en el paso que habría disparado: salida del emisor sin tiro, regreso con un segundo nuevo. En WebKit móvil también se giró a vertical y de vuelta; no hay cuenta activa detrás del aviso de giro. Pruebas con Chromium y WebKit emulado, no en un teléfono físico.
- En la vista previa: selección → esquiva real con ↑ → repetición → impacto de 18 → cambio al dron, en ventanas de 960×540, 667×297 y 480×255, sin ocupar ranuras. El menú normal y la descarga coinciden byte a byte con el XDC.
- Cobertura, refugios de EVA y del emisor, cabina, miras comprometidas, tiempo real de recuperación, impactos del puntero en cueva y superficie, botín y canje en ORBE. 190 contratos Node. El cambio conserva la misma generación en 24 sistemas / 230 cuerpos y las ranuras de 0.37.0 bajo el mismo almacenamiento. El mensajero puede aislar el almacenamiento de dos adjuntos distintos.

### Reproducir desde el ZIP de fuentes

Desde `voyager/`:

```sh
python3 make.py && npm run check && npm test
python3 scripts/probar_iniciativa.py --port 8101
```

Abre `http://localhost:8101/` en el equipo que sirve el proyecto. No se necesitan paquetes adicionales para la vista previa. `/juego.html` sirve exactamente el HTML del XDC. Los puntos de partida de `docs/iniciativa/encuentros.json` son capturas del estado normal de la partida, sin relojes de ataque guardados; no sustituyen datos del usuario. Para repetir el ensayo comparado (Python con Playwright, Pillow y los motores instalados):

```sh
npm run iniciativa -- --base /ruta/voyager-0.37.0.xdc --states /tmp/encuentros.json
python3 test/encuentros_web.py --url http://127.0.0.1:8101/
python3 test/patrullas_migracion.py /ruta/voyager-0.37.0.xdc voyager.xdc
```
