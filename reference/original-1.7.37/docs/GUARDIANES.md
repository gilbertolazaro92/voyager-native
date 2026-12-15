# Guardianes y sobreescritura · Voyager: Vestigios 0.51.3

**Entra en L-07, deja la puerta atrás y guarda el arma.** El Agrimensor te apunta sin esperar a que su barrido pase por ti. Si te quedas en la marca, el pulso alcanza el traje; si sigues caminando, se descarga donde estabas. La Lapa, el Husillo y el Custodio tienen la misma iniciativa. El cambio no sube el daño ni los puntos de vida del guardián.

| Guardián | Sala | Aviso antes del disparo | Entre disparos con EVA a la vista | Daño si acierta |
|---|---|---:|---:|---:|
| Agrimensor | Archivo L-07 | 0,50 s | 1,20 s | 18 |
| Lapa | Cúpula D-12 | 0,55 s | 1,40 s | 23 |
| Husillo | Nácar · Galería de antenas | 0,45 s | 1,10 s | 21 |
| Custodio | Nácar · Sala de registro | 0,50 s | 1,25 s | 24 |

La cuenta comienza al verte dentro del alcance, en el primer paso de simulación fuera del umbral. La marca no se mueve una vez anunciada. El proyectil se ve viajar desde el guardián y sólo hace daño al llegar. El alcance de los rieles corresponde al del dron de superficie y el de las conchas al del monociclo. Los rieles se desplazan hacia EVA dentro de sus guías; los guardianes fijos se orientan al blanco. No hay ataques de otro cuarto ni desde fuera de pantalla. Con un cofre abierto, la mochila o la pausa no transcurre el combate. No hay que luchar para abrir las salidas ni para cobrar el botín.

[Pulso del Agrimensor](capturas/guardias/pulso-lab.png) · [Pulso del Husillo](capturas/guardias/pulso-loom.png) · [Aviso de guardado en español](capturas/guardias/sobreescribir-es.png) · [Aviso en inglés](capturas/guardias/sobreescribir-en.png).

## Comparación jugable con la edición anterior

Se usó el mismo rumbo `V1-2A-G00` en los dos XDC. El ensayo arranca en la puerta, espera allí, camina hasta un punto lateral y se queda quieto durante cinco segundos; EVA no dispara. Para el Husillo se entra por la puerta derecha desde el registrador. Se cuentan los disparos durante el pequeño recorrido y la espera, y los impactos que realmente descontaron escudo o vida. Un disparo puede llegar a una marca de la que EVA ya se apartó.

| Mismo punto en ambos XDC | 0.51.2 · disparos / impactos | 0.51.3 · disparos / impactos |
|---|---:|---:|
| L-07, x ≈ 80 | 0 / 0 | 4 / 3 |
| D-12, x ≈ 80 | 0 / 0 | 4 / 4 |
| Galería de Nácar, x ≈ 286 | 2 / 1 | 5 / 4 |
| Registrador de Nácar, x ≈ 81 | 0 / 0 | 4 / 4 |

Resultados iguales en Chromium 159 y WebKit 27.2, sin red. Escapar a la puerta durante el vuelo del pulso, salir de la marca, girar a vertical y ocultar al emisor con zoom no producen daño atrasado. En la ruta orbital completa, EVA recuperó la cinta y el botín **antes de disparar por primera vez**. También pudo desactivar al Custodio con mando. Se recorrieron las dos ruinas terrestres, incluida la salida al pozo excavado. La linterna y las partidas de 0.51.2 se conservan: al continuar una ranura con la Lapa desactivada, no se rearmó ni se repuso el contenido retirado del cofre. Son pruebas de navegador, no de un teléfono físico en Delta Chat.

## Confirmar sólo cuando toca

Pausa → Guardar → elige una ranura ocupada. El aviso conserva el número de ranura, los datos de la partida y los botones **Cancelar** y **Sobreescribir**. Ya no aparece la fila de instrucciones inferior. Cancelar sigue seleccionado al abrir: Enter no reemplaza la partida por accidente. Flechas, Enter, Escape, ratón, mando y tacto conservan su función. La confirmación separada de borrado por mando mantiene su ayuda. Se verificó en ES/EN que cancelar no cambia el almacenamiento y que aceptar cambia únicamente la ranura elegida.

## Repetir las pruebas

Desde `voyager/`:

```sh
python3 make.py
npm run check && npm test
python3 test/guardias_web.py --xdc voyager.xdc --base /ruta/externa/voyager-0.51.2.xdc --shots build/guardias
python3 test/nacar_web.py --xdc voyager.xdc
python3 test/linterna_web.py --xdc voyager.xdc
python3 test/nacar_visitas.py --xdc voyager.xdc
python3 scripts/probar_nacar.py --xdc voyager.xdc --port 8117
```

La base para el contraste es el XDC 0.51.2 publicado, no una recreación; sin `--base`, el ensayo comprueba la edición nueva. El cuaderno se sirve aparte. Desde 0.51.4, abre **Guardianes** al pie del cuaderno de canje para llegar a esta página. El enlace **Probar el encuentro** abre una visita aislada frente a L-07; **Juego completo** sirve el HTML del XDC sin modificar.
