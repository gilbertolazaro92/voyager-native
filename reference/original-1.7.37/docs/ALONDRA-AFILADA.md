# AC-01 · Perfil A: Alondra afilada

Perfil elegido tras comparar A y B, probado en el ensayo 0.52.8 e incorporado a la edición normal 0.52.9. Alondra sigue siendo la VT-02 de siempre fuera del combate. El mismo dibujante usa el progreso del despliegue de 3,6 s y después la pose de vuelo; es común a M-02 y a los contactos de ruta. Conserva el parabrisas tripulado y los dos motores. Alas en flecha, placas de marfil y cobre y proa baja. No se incluye el modelo alternativo de doble góndola.

![M-02: la Alondra extiende sus alas durante la transformación.](capturas/orbita/transformacion-es.png)

El tambor completa dos vueltas al desplegarse y continúa con `f.spin`. El reloj de la llama y las luces continúa en el mismo punto en el primer cuadro pilotable. El carril ventral usa `f.rail` y las reservas prestadas o reales. El siguiente misil se desliza sólo si queda alguno; a cero quedan las mordazas. El cuerpo del proyectil es el mismo sello de píxeles que la carga visible y su orientación deriva de `vx, vy`. El arte se apoya en `SpriteEVA` y `NaveAlondra`, sin imágenes externas. Para el resto de la configuración orbital, véase [la guía del combate](COMBATE-ORBITAL.md).

**Prueba:** M-02 → Simulador de vuelo → Volar. Usa flechas/WASD para mover, Espacio/J para disparar y X/K para el buscador. En mando/táctil: A y B. El simulador no descuenta reservas reales. En el cuaderno de prueba puedes abrir M-02 o el aviso de contacto Helira-307 → Radeda-701 b. Al recargar se reinicia la visita; ni las ranuras ni el diario de la expedición real se modifican.

![Contacto en ruta: piloto al mando del AC-01 con el buscador en vuelo.](capturas/orbita/intercepcion-es.png)

**Reconstrucción y comprobación:** `python3 make.py`, `npm test`, `python3 test/flight_sim_web.py` y `python3 test/flight_contact_web.py`. `python3 test/afilada_web.py` comprueba también las dos visitas en el visor sin red, las muestras de referencia del perfil A y el traspaso del control. Las pruebas de navegador requieren Playwright con Chromium y WebKit. No se migran las ranuras ni se cambian daño, colisiones, cadencia, carga inicial, botín, precios ni el AC-01 plegado en M-01.
