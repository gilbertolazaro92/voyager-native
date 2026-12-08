# 101 — Combate, apuntado y ecología compartidos con el consumidor App

## Frontera

Se amplía `surface_runtime.hpp`, no se crea un simulador paralelo. App usa ahora sus nuevas funciones para el combate del frame, selección geométrica del arma, disparo/recarga, crecimiento y fauna/aves. El host conserva muestreo SDL, transformación de coordenadas de pantalla, cámara, meteorología, invalidaciones de dibujo, mensajes y audio.

Son **vistas síncronas prestadas**, no un dueño, recibo de recursos ni permiso de importación. `Body` usa las referencias ya existentes al mundo, pasajero, acceso, inventario, recuperación, vitales, combate y capacidades. `Ecosystem` usa mundo/biomas/plantas/árboles, fauna, aves, caché botánica y los observadores de acceso/jugador/arma. No retienen referencias fuera de la llamada.

## Operaciones y orden

- `encounters`: ejecuta el mismo `combat::Field::step`, con la rampa derivada del acceso real, y devuelve diferencias de contadores/escudo previo/impacto de traje para que el host emita su feedback en el orden anterior. Incluye AI, proyectiles, daños, botín y recogida ya existentes; no inventa colocaciones ni recompensas.
- `fireAim`: conserva el apuntado de ratón y mando de App, memoria de dirección de stick, banda muerta, grip del traje, dirección, corrección a blancos, oclusión/rampa, costura horizontal y boca del arma. La apariencia de calor usa el mismo perfil de capacidades que el cargador, no ocho disparos implícitos cuando se pasa un perfil mejorado.
- `fire`: valida entradas antes de cambiar las barreras de liberación, luego conserva la secuencia armado/interrupción/liberación/apuntado/paso del cargador/disparo. Devuelve hechos de disparo/bloqueo/desbloqueo para el audio, sin emitirlo ni consultar dispositivos.
- `grow`: conserva el crecimiento de cultivo y devuelve los índices cuya imagen debe invalidar el host; delega la validación y semántica original de `cultivation::grow` (incluidos avances largos utilizados por las pruebas).
- `wildlife`: conserva foco de observación, ausencia de ojo libre al estar a bordo, señales de jet/arma y lluvia actual/próxima. Ejecuta primero pradera y después aves como el host anterior. Mantiene el contrato de acceso **de superficie en tierra** de App; no hace una simulación de fauna durante vuelo espacial.

El orden global de App permanece: servicio del traje → herramienta/movimiento → feedback → líquidos/daño térmico → encuentros → disparo → caída/sellado/recuperación → cámara → crecimiento → meteorología → pradera/aves → feedback/presentación. Los frames de recuperación activa, pausa, modal o barrera de entrada mantienen sus rutas anteriores.

## Validación

Combate y ecología aceptan ticks finitos `0 < dt <= 1`; el paso de arma permite cero igual que su primitiva anterior. El viewport debe ser finito, con dimensiones entre 16 y 8192 y coordenadas acotadas a ±1e9. El ratón debe tener coordenadas finitas/acotadas; ejes de mando y su memoria deben pertenecer a [-1,1]. La lluvia debe tener intensidad [0,1], tiempo hasta transición finito/acotado, y la banda de biomas debe corresponder al ancho del mundo.

Un rechazo de esas entradas ocurre antes de alterar memoria de apuntado, dirección, arma, encuentros o fauna. Esto no promete rollback de cualquier asignación fallida a mitad de la simulación. Las vistas siguen suponiendo referencias vivas y un dueño coherente; no vuelven a validar todo el mundo por frame ni sirven para cargar datos no fiables.

## Comprobación y consumidores

`tests/encounter101_tests.cpp` compara las nuevas funciones con las llamadas y fórmulas de App anteriores:

- Cuatro perfiles de rangos 0–3; trayectorias de disparo, AI, impacto, arma, memoria, geometría y todo el estado transitorio relevante, además de inventario y salud. Los perfiles se derivan de rangos válidos, no de máximos arbitrarios.
- Nueve recetas naturales de prueba, 2160 ticks de ecología con lluvia, ausencia de lluvia, anticipación, jet/arma, acceso a bordo/fuera y crecimiento. Incluye fauna y aves naturales realmente presentes, no sólo estados vacíos.
- Entradas inválidas y rechazo sin mutación; regresión íntegra del núcleo 097.

El arnés App combina la batería 100 con el combate interactivo existente y un recorrido nuevo de 960 ticks en garden27, lluvia/pausa/modal, snapshot/reload y render. El mismo arnés se compila contra `main.cpp` congelado antes de 101 y contra la implementación nueva, compartiendo las dependencias comunes y la misma identidad durante la comparación. Los artefactos se cotejan sin máscaras; sólo puede normalizarse fecha META2/checksum después de validar FNV64 en ambos archivos.

Es comparación de integración **C++ previa**, no un oráculo JavaScript nuevo. Los corpus históricos completos originales de combate/pradera/aves no presentes no se regeneran ni se declaran ejecutados.

## Límites

No se habilita EVA libre de Journey, no se introduce otro inventario ni un archivo Native30/Journey4. Los recursos actuales de ReturnFlight no se sustituyen por metadatos históricos; no cambia el terreno, anclaje ni formatos Native1–29/Journey1–3. App es el consumidor de las nuevas funciones en esta ronda; no se afirma que Journey ya las simule.

La dependencia de mecánica directa en el host queda reducida; sigue pendiente crear el dueño mutable de superficie Journey y publicar/guardar conjuntamente su estado con los recursos y capacidades actuales, además de conectar su escena completa. No hay nuevo paquete jugable ni afirmación de paridad global/hardware/FPS.
