# Pruebas 1.7.21 · Respaldo de renderizado del Alcaudón

## Cambio

- La escena de vuelo pinta una segunda silueta pixel-art directamente sobre el lienzo principal, por detrás del sprite compuesto en canvas, para cubrir WebViews que no muestren ese canvas intermedio.
- Si falla un checkpoint, el panel de guardado queda sobre la escena con atenuación reducida; no reemplaza el fondo ni oculta el vuelo.
- Se conserva la escala final 1,6 compartida por transformación y primer cuadro de combate.

## Verificación

- `npm run check` — sintaxis correcta.
- `npm test` — pasada con regresiones de escala, selector de armas y renderizado de combate.
- `python3 -m py_compile art.py` — correcto.
- `npm run build` — XDC generado como VOYAGER 1.7.21.
- Playwright no está instalado; no se ejecutó Chromium/WebView.
