# Pruebas 1.7.29 · Composición continua del vuelo

## Cambio

- El último cuadro de morph y el render de combate usan `fighterArtDirect`; no hay salto de compositor al entregar control.
- Se retiró el aumento temporal de escala de handoff: el primer cuadro de vuelo conserva la escala 1,6 del último cuadro cinematográfico.
- Se revirtió la compensación experimental de ancla de 1.7.28; el arte vuelve a usar exactamente `f.x/f.y`, que también son el origen de tiros e impactos.
- La regresión de `afilada_web.py` compara el render directo en el último cuadro de morph con el primero de vuelo; el entorno actual no tiene Playwright para ejecutarla.

## Verificación

- `npm run check` — pendiente.
- `npm test` — pendiente.
- `python3 -m py_compile art.py test/afilada_web.py` — pendiente.
- `npm run build` — pendiente.
- Chromium/Playwright no está instalado aquí; el caso de desktop Linux debe confirmarse visualmente.
