# VOYAGER 1.7.37–1.7.57 · Implementación funcional consolidada

Este documento describe las funciones incorporadas y vigentes en la rama 1.7 desde la versión 1.7.37. Resume el comportamiento final del juego; no es una bitácora del proceso de desarrollo.

## Portada

- **Lema de VOYAGER (1.7.57).** La esquina superior izquierda del menú principal muestra «Descubre el universo» en español y «Discover the universe» en inglés, sustituyendo la etiqueta de edición obsoleta «1.6».

## Fortaleza F0: combate y vigías

- **Orientación y selección de objetivo (1.7.37).** EVA apunta al vigía correcto y puede disparar incluso a distancia de contacto. Los vigías patrullan su sector, persiguen a EVA al detectarla y regresan a patrullar cuando dejan de tenerla localizada.
- **Banco de pruebas F0 (1.7.38).** La opción de prueba crea una partida y galaxia nuevas, coloca a EVA en el muelle seguro D0 y habilita las mejoras, filtros, módulo Alcaudón, munición y combustible necesarios para probar la estación. Se retiró el interruptor de picado ×1,5 del menú de desarrollo.
- **Vigías independientes (1.7.39).** Cada unidad conserva posición, vida, patrulla, persecución y ataque propios. Los grupos aparecen separados, los impactos afectan al enemigo alcanzado y cada vigía muestra su propia vida.
- **Arma de EVA en F0 (1.7.40).** Los disparos son proyectiles móviles que salen de la boca del arma, avanzan por la habitación y dañan a un vigía al colisionar. Comparten con el combate planetario la velocidad, duración, aspecto pixelado, cadencia y daño, y se detienen en los límites de la sala.
- **Ataques y botín de vigías (1.7.41).** Los pulsos enemigos son proyectiles visibles y esquivables. Al caer un vigía se reproduce la explosión de combate planetario y aparece una pila física de 1–3 unidades de metal o mineral de F0; la pila queda disponible hasta recogerla.

## Cofres, visitas y reentrada

- **Extracción persistente (1.7.42).** El contenido restante de cada cofre se guarda tras cada extracción. Lo retirado no reaparece al reabrir, y lo que no cabe en el inventario permanece dentro.
- **Reentrada sin perder progreso (1.7.43).** Salir de F0 consolida el estado de la visita y permite volver a aterrizar y abordar. Se conservan las salas despejadas, los cofres, las fases orbitales y la vida o bajas parciales de los vigías.
- **Cofres seguros y compatibilidad de partidas guardadas (1.7.46).** Los cofres generan dos pilas de materiales y no ofrecen munición del Alcaudón. Si una partida anterior conserva munición en un cofre, esa pila se transforma en material al abrirlo y la conversión queda guardada; el contenido ya retirado no vuelve a aparecer.
- **Cierre tras vaciar el cofre (1.7.47).** Cuando se retira la última pila, el estado de cofre saqueado queda registrado y se cierra el panel vacío, devolviendo el control al juego. Si una pila no cabe, permanece dentro y el panel no se cierra.
- **Reentrada segura a cofres ya vaciados (1.7.48).** El estado de cofres abiertos se sincroniza entre la partida y la visita de F0. Un cofre saqueado no vuelve a ofrecer interacción; cualquier panel restaurado sin botín se descarta antes del render y deja la escena y los controles disponibles.
- **Reabordaje tras una derrota (1.7.49).** Al ser expulsada de F0, EVA regresa a la órbita del planeta con la estación visible y habilitada para volver a entrar. La conquista orbital ya alcanzada permanece registrada y el estado interior no se reinicia.
- **Silueta orbital tras el regreso (1.7.50).** El render consulta el cuerpo planetario activo en cada dibujo espacial, evitando depender de un indicador inicial desactualizado. La silueta F0 vuelve a aparecer después de regresar a la órbita y permanece ausente en planetas normales.
- **Calidad gráfica configurable y presentación limitada (1.7.51).** Se mantienen los seis presets y se añaden ajustes independientes de resolución interna (0,5×–4×), nubes, horizonte, estrellas, partículas, variantes de terreno y adornos visuales. Se puede limitar la frecuencia de dibujo y activar opcionalmente calidad adaptativa; el paso fijo de simulación y la lógica del juego no se alteran.
- **Cachés de render y preset Original (1.7.52).** El perfil gráfico, las filas geométricas del arco planetario y los contextos auxiliares del horizonte se reutilizan mientras sus entradas no cambien. El preset antes llamado «Supremo» ahora se denomina «Original»; mantiene los mismos parámetros y los mismos efectos visuales.
- **Índice espacial circular para vegetación (1.7.53).** Árboles y plantas visibles se obtienen desde buckets horizontales cercanos a cámara. Las listas candidatas se ordenan según su posición original y después pasan por los mismos filtros de visibilidad, conservando selección, solapamiento y orden del dibujo. El índice se reutiliza y se reconstruye ante un cambio de lista, ancho del mundo o cantidad de entidades.
- **Perfilador opcional de rendimiento (1.7.54).** La API `VOYAGER_DIAGNOSTICS` permite activar, pausar, reiniciar y consultar métricas en desarrollo. Registra distribución reciente p95/p99 de simulación, render y subsistemas de escena; contadores de aciertos/fallos/construcciones e invalidaciones de páginas `Strata`; candidatos/total de vegetación; dimensiones y píxeles de canvas. Inactivo por defecto, limitado a 240 muestras recientes por temporizador y sin persistencia.
- **Índice espacial para proximidad arbórea (1.7.55).** `treeNear()` consulta las columnas cercanas en vez de recorrer el planeta completo; `treesInColumn()` usa el mismo índice para identificar vegetación apoyada en el terreno. El índice admite árboles talados y replantados en la misma columna, actualiza nuevas siembras, detecta sustitución o adición externa de colecciones y preserva el primer elemento en empates.
- **Haz de linterna en superficie tenue (1.7.56).** Al caminar por planetas de baja luminosidad, la linterna proyecta su haz también durante el día. El resplandor en el traje y el haz ambiental usan la misma área válida de activación; el terreno sigue bloqueando la luz. No cambia la forma o alcance del haz ni la iluminación en cuevas y de noche.

## Superficie de fortalezas y comercio

- **Guarnición garantizada (1.7.44).** Toda fortaleza tiene centinelas en la superficie, incluso con peligro natural cero. La guarnición no altera el nivel de peligro del planeta.
- **Población reforzada (1.7.46).** Las patrullas de la superficie fortaleza superan al menos tres veces el máximo de enemigos de superficie de un planeta normal. La ampliación se aplica a fortalezas; los mundos normales mantienen sus cantidades habituales.
- **Canje de oro (1.7.44).** ORBE acepta oro en el punto de intercambio de objetos por créditos, a razón de **1 oro = 1 CR** por unidad libre.

## Presencia orbital de F0

- **Silueta de la estación (1.7.45).** Desde la órbita de un planeta fortaleza se ve una silueta fija de F0 junto al limbo, anclada a la vista del planeta y dibujada detrás de su disco. Los planetas normales no muestran la estación.

## Estado funcional de la rama

En conjunto, F0 conserva su estado exacto entre salida y reentrada, presenta combate de EVA y vigías con proyectiles y botín persistente, protege las partidas anteriores que guardaron munición en cofres y refuerza la guarnición superficial sin alterar planetas normales. La conversión de oro permanece en 1 CR por unidad.
