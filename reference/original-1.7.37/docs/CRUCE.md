# 0.47 · Primer cruce de la Alondra

La primera pareja navegable es Sol (G00) y su vecina G01. El resto de la carta se puede consultar. En la ficha, **Saltar -20** (toque, Intro o A de mando) autoriza únicamente la ida. Volver a la ficha anterior cancela gratis. Al terminar el cruce se abre el Atlas local en órbita de un planeta. No se exige combustible para una vuelta ni la presencia de un puerto en el destino. Los viajes entre planetas del mismo sistema siguen sin gastar carga del RI-01.

El RI-01 debe estar instalado y previamente cargado en Sistemas; conserva sus cinco segmentos y los avisos. Cada uno representa un tramo de 20, no un viaje de cualquier longitud. Comprobar `carga >= coste`, no `mochila + bodega + carga`. Llegar con 0 es posible. Sólo se mueve carga del reactor. Mismo combustible de maniobra, traje, equipo, taller e inventarios.

**Cierre durante la maniobra:** el cruce escribe la llegada completa (órbita, modificaciones, balances y expedición) en una clave local independiente antes de iniciar la animación. Si el cliente deniega la escritura, sigues en la estrella anterior, sin cobro. Continuar compara la fecha de las tres ranuras con la del cruce. Cargar conserva las tres elecciones manuales. Al reanudar no se reproduce el débito. El punto automático es de cruce, no un guardado continuo de todo lo que hagas después.

`python3 test/cruce_web.py`: 37/100 en espera en COBRE-29 → ficha → cancelar → confirmar → 17 en RIGEL → recargar los 83 de la mochila → vuelta voluntaria → 80 en Sol. Chromium teclado/mando y WebKit táctil. En Chromium se fuerza un fallo de almacenamiento y se recarga la página durante el cruce correcto. Las ranuras manuales no cambian.
