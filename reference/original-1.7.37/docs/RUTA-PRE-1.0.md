# Hoja de ruta · El ajuste final

**Una versión por entrega.** `pre-1.0` es la base pública; `pre-1.0.x` son las revisiones. Todas llevan **Voyager: El ajuste final** junto al icono. Se prueba cada XDC antes de empezar la siguiente revisión. Esta hoja resume la serie completada.

| Versión | Estado | Contenido jugable |
|---|---|---|
| **pre-1.0** | **Implementada** | [Diez mejoras ilustradas](EL-AJUSTE-FINAL.md), nombre de la serie, portada sin historial, traslado de una partida 0.x y copia de seguridad del banco anterior. |
| **pre-1.0.1** | **Implementada** | [Luces de maniobra](LUCES-DE-MANIOBRA.md). EVA: linterna manual también en la superficie nocturna; conserva la luz al salir de una cueva de noche y se apaga al amanecer afuera. Alondra: faros de proa/popa en tierra y en la maniobra nocturna; cinco bloques desde cada lente, no vuelo continuo. |
| **pre-1.0.2** | **Implementada** | Banderitas en todos los destinos naturales visitados del mapa estelar; nunca en la estación solar. Registrar los tramos reales con línea punteada: cuerpo a cuerpo en el sistema y estrella a estrella en la galaxia. Control para ocultar el trazado sin borrar lo recorrido. Una partida antigua aporta visitas comprobables, no un itinerario ficticio. |
| **pre-1.0.3** | **Implementada** | Wiki de Alondra. Registrar por tipo la primera entrada efectiva a inventario. Aviso de nuevo objeto que remite a la nave, libro en el HUD de cabina con indicación de novedades, índice a pantalla completa y ficha con usos de cada objeto. Ni mover una pila ni cargar una partida debe repetir el descubrimiento. |
| **pre-1.0.4** | **Implementada** | Recicladora física en una habitación ya vacía de la estación solar. Tierra/piedra a cambio de un mineral rojo o morado al azar. Mostrar coste y resultados posibles antes de confirmar; sin consumir un lote si no cabe la recompensa. Actualizar esas fichas de la Wiki en la misma entrega. |
| **pre-1.0.5** | **Implementada** | Respuesta inmediata del enemigo alcanzado a distancia: inicia el acercamiento hacia EVA, sin teletransporte ni disparos que atraviesen roca. Explosión local para todos los robots eliminados. Duplicar vida máxima de los enemigos (incluidos interceptores) sin duplicar daño; respetar bajas previas y no premiar dos veces. No convertir fauna pacífica en enemiga. |
| **pre-1.0.6** | **Implementada** | Al entrar en la mazmorra un guardián vivo despierta, se acerca a EVA en una animación a pantalla completa y pide contraseña. **Tres opciones, sin pista; una correcta fija para ese guardián y un solo intento.** Acierto: autodestrucción. Fallo: combate. Salir y volver no vuelve a sortear ni a ofrecer las opciones tras fallar. |
| **pre-1.0.7** | **Implementada** | **Abordaje animado en combate espacial real.** Láser y misiles a cero; dejar resolver el último proyectil propio y comprobar que el combate no se ha ganado. Retirar la mitad por tipo de objeto, en la mochila y en la bodega **por separado**, redondeando la cantidad robada **hacia abajo**. Favoritas incluidas. No intervienen créditos, equipo instalado, cofres de mundo/de retorno ni llaves. El simulador no roba. |
| **pre-1.0.8** | **Implementada** | Exploración discreta, despertar y abordaje en fases audibles. Misión Selene completada con sonido y en silencio: mismo resultado, sin repetir los efectos al dibujar ni oírlos bajo pausa. |

## Resultado y reglas de juego

Las nueve entregas están implementadas y probadas por separado. La última edición de esta serie fue la **pre-1.0.8**. La [serie 1.0 multijugador](MULTIJUGADOR-1.0.md) empieza con una alfa aparte. [Cuaderno de vuelo ES/EN](BITACORA-FINAL.md) · [Pruebas de expedición y sonido](ECOS-DE-LA-EXPEDICION.md).

- **Cartas:** contorno al visitar en órbita, bandera llena al aterrizar. No hay bandera en la estación. Ocultar las rutas no borra ninguna; inspecciones, retiradas, abordajes y remolques no añaden tramos.
- **Inventario:** la Wiki conserva sus huecos «???» hasta un hallazgo real. La RC-08 toma ocho unidades no favoritas de tierra o piedra de la mochila. Con espacio para el premio entrega una termoxita o una iolita (50/50).
- **Guardianes:** L-07, D-12 y las dos salas hostiles de Nácar tienen intentos independientes. Misma semilla y mismo guardián, misma clave. Acertar deja los restos normales una sola vez; el fallo queda en esa historia, no en el perfil. Las copias anteriores son independientes.
- **Abordaje:** si ambos depósitos ya están vacíos en el aviso real, no hay retirada. En vuelo se resuelve antes la última salva: una victoria o un remolque no se convierten en asalto. Tres cobres en mochila y cinco en bodega pierden uno y dos, incluso favoritos. No se tocan créditos, equipo instalado, cajas ni llaves. Volver al recibo no cobra otra vez.
- **Sonido:** sin bucles nuevos en exploración; los encuentros tienen fases más largas. Los sonidos de mundo y de encuentro se cortan al pausar; ningún dibujo crea sonido.

## Criterio de entrega

ES/EN, teclado/tacto/mando según la escena, guardado y carga de la misma edición; regresión, XDC y ZIP editable reproducibles. Sin requisito de retrocompatibilidad. Cada revisión conserva su par en Drive; sólo la edición vigente queda en la entrega local. Exportar/importar sigue siendo el puente entre clientes que aíslan el almacenamiento por adjunto.
