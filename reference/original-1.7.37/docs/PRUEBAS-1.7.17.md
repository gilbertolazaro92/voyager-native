# Pruebas 1.7.17 · Estación fortaleza orbital

## Cambios

- El asedio final usa sprites inline con alfa real para estación abandonada (256 × 96), cañón montado (48 × 40) y satélite rediseñado (64 × 40).
- La estación entra desde fuera del borde derecho mediante una aproximación suave de 10,5 segundos y ocupa el lado derecho de la pista.
- La tercera fase fija tres cañones a montajes locales del casco; se mantienen anclados mientras la estación avanza y sus posiciones se reconstruyen al restaurar un checkpoint.
- Al destruir los tres cañones, la opción **Aterrizar en estación** inicia una secuencia de acoplamiento de 3,6 segundos. Se guarda el progreso de la animación y sólo entonces se liquida la fase.
- El límite de cañones por asalto es tres; la fase conserva su cuenta independiente de naves y satélites.

## Verificación ejecutada

- `npm run check` — sintaxis correcta.
- `npm test` — `TODAS LAS PRUEBAS PASARON`; añade prueba de modelo para entrada gradual, tres cañones y anclaje dinámico.
- `python3 -m py_compile art.py` — correcto.
- `npm run build` — XDC generado correctamente como VOYAGER 1.7.17.

La compilación confirma el empaquetado de los recursos. No se ejecutó una sesión de Chromium/WebView de la fase jugable.
