# 145 — Adopción de la referencia1.7.50 (migración parcial)

Orden del usuario: actualizar la versión base a1.7.50, **sin implementar aún fortalezas**. Fuentes nativas0.145.0; cambia la referencia/identidad y la planificación, no se declara implementado todo lo que incorpora el original. Los sistemas funcionales nativos siguen siendo los integrados hasta144; no cambia ningún precio, pago, dueño, partida, receta, generador o menú.

## Original verificado y conservación

ProyectoDrive `VOYAGER_1.7.50_proyecto.zip`, id`10x_WwacT3yig1SOJwcsZ9AFCG3xPQGon`;6717403bytes,MD5`8aed1984d4fb8fcd851a71bd16f8f27f`,SHA256`732a8802988c906f0b4940fc40ed83e59306cffb3a39e625a0fce66f3ea82bcd`. Metadatos de búsqueda cotejados con bytes descargados, CRC779entradas y package.version1.7.50 verificados;755archivos. Se leyeron además las notas consolidadas y pruebas1.7.50, presentes también byteidénticas en el proyecto descargado. No upload ni modificación remota.

Inventario completo `BASE-1750-DELTA-145.json`: frente al original137 preservado, **706iguales,33modificados,16nuevos,0retirados**. No confundir conteo de archivos con porcentaje implementado. `base1750-source145` conserva45archivos originales modificados/nuevos de código/docs/pruebas; no es el árbol completo ni se compila como producto nativo. Se omiten de ese subset index.html/voyager.xdc generados y dos pyc, pero **todos** sus bytes están preservados en el deltaTAR.

`base1750-delta145.tar.xz` contiene los49archivos nuevos/modificados completos,1598248bytes,SHA256`09b585c3abb71d4f9b5abfb393ad09f8884fbbe3546f20b414068c6ee1957e90`. Su hash autoritativo está en el inventario JSON. El original755archivos se reconstruye **sin red**, validando primero los739archivos anteriores y cada entrada del delta:

```
python3 tools/restore-base1750.py /home/user/.cache/voyager-1.7.50-original/voyager
```

El destino debe ser nuevo, fuera del proyecto; se rechazan sobreescrituras/rutas inseguras/enlaces. La reconstrucción es de datos: no ejecuta JavaScript, Python, pyc ni scripts del original. Cache ya creada en esa ruta en145; tras reinicio/snapshot reconstruir sólo si se necesita. ZIPdescargado duplicado trasladado a cache; originales137/Git/QA/partidas y última entrega142 preservados.

## Clasificación del delta y exclusión explícita

- **Aplazado por orden:** F0, vigías independientes, proyectiles/ataques/botín de fortaleza, cofres/reentrada/derrota, garrison superficial reforzada y silueta orbitalF0. Incluye sus bancos de pruebas, mejoras gratuitas, bootstrap/debug y cambios de versiones38–50 asociados. No incorporar aunque ya se hayan corregido en la referencia nueva.
- **Módulos mixtos, no copiar enteros:** scene_game/field_combat/yard_visit/render/inventory/patrol/scene_title/yard_decks/banco/vestige_chest/panel/guardian_gate/fort_inside y main original. Sus cambios se revisarán por comportamiento; no se eliminan funcionalidades normales por el mero hecho de compartir módulo con fortalezas.
- **Cambio normal confirmado y pendiente:** `supply_logic.EXCHANGE_COST` añade oro1unidadlibre→1CR; `inventory` añade esa explicación. En145 **no se activa el canje ni se cambia la descripción nativa para anunciarlo como disponible**. La implementación siguiente debe cubrir favoritos/lotes/resto/saldo/pagoatómico/UI/guardado/retorno y matriz proporcional completa por tocar economía. No disfrazar esa implementación de actualización de etiqueta.
- **Conservado:** S0 ordinaria, navegación natural y todos los bloques previos. Oráculos y cierres137 históricos intactos; nuevo origen1750 se registra aparte. No se afirma compatibilidad con partidasWeb1750, paridad global o perfiles completos.

## Menú «Expediciones»

El usuario pregunta si desaparecerá al finalizar el port. Respuesta/propuesta: al unificar y validar todas sus funciones en el flujo normal Nueva partida/Continuar/Cargar, retirar la entrada experimental separada, **sin perder funciones ni acceso a partidas**. No es una orden de borrarla ahora ni una decisión de eliminar el modo. En145 no se modifica el menú; su retirada final sigue pendiente de confirmar y depende de integración/migración de acceso y pruebas reales de carga/importación.

## QA proporcional

Plan nuevo antes de producto `rounds/000145-base1750.json`. `check-base1750-145.py`: verifica inventario/hash/subset/reconstrucción755archivos/rechazo de destino existente, identidadC++145/1750 y que el único cambio en src sea build_identity; CPUatlas144 contra original137 y no mutación; HostSDLGL1.4 inicial/retorno pagado/carta/fortalezasaplazadas/regresión126/F5/UIreload/nuevoHost y humo independiente con el mismo arnés64. Resultado definitivo sólo en `cierres/RONDA-145.md` y logs. No se ejecuta por rutina matriz económica, dado que no se ha cambiado economía.

No probado: port funcional1750 completo, canjeoro, fortalezas/oleadas/F0, Appmain/jugable distribuido, i686/sanitizadores/hardwareAtomGMA950/FPS/audio-mando físicos, perfiles completos/campaña interestelar/partidasWeb. Sin ZIPjugable/proyecto ni subidaDrive. La antigua estimación70%(65–75%)/14–22rondas correspondía al alcance previo: no se recalcula automáticamente al cambiar base; revisar por familias incluyendo sólo cambios normales autorizados, no descontar o sumar rondas por archivos.
