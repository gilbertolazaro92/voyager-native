# Pruebas 1.7.34 · Combate visible en F0

## Corrección

- En las habitaciones de F0, el tiro descontaba vida y calentaba el cargador, pero no existía ninguna entidad visual del proyectil. Ahora se genera y dibuja un trazador breve en el plano de la cubierta.
- El cargador de F0 no recibía `step()` al soltar el gatillo; ahora el arma actualiza el enfriamiento/bloqueo continuamente durante el combate y rearma el gatillo como en el bucle habitual.
- La guarnición ignoraba al EVA cuando estaba a menos de 30 px, creando una zona segura accidental a quemarropa. Ahora los vigías atacan a cualquier distancia hasta su alcance normal de 85.8 px.
- D0 y H0 permanecen zonas seguras según el diseño; la prueba del ataque se realiza dentro de habitación hostil.

## Regresión

`test/estacion_fortaleza.js` verifica el trazador creado al disparar y que un vigía ataque a corta distancia.

## Verificación

- `npm run build` — generó `voyager.xdc` VOYAGER 1.7.34.
- `npm run check` — sintaxis correcta.
- `npm test` — TODAS LAS PRUEBAS PASARON; incluye trazador y ataque a quemarropa.
- `python3 -m py_compile test/estacion_fortaleza_web.py` — correcto.
- No hice prueba visual con navegador: Playwright no está disponible en este entorno.
