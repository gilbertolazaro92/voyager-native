# Vigilancia de pradera — integración063

## Alcance jugable

Nueva partida → CATÁLOGO → planeta garden riesgo1 → IolitaON → Vigilia praderaON. El segundo interruptor es independiente, predeterminadoOFF y no disponible sin esos requisitos. Cambiar preferencias no cambia la partida activa. La elegibilidad final y la existencia de un emplazamiento siguen `meadow_watch047`; activar la receta NO garantiza enemigo. Se conserva explícitamente la ausencia calculada.

Se utiliza una unidad normal `combat::Robot` (Flyer/R-1), con IA, aviso, alcance, armas, daño al escudo/traje, muerte y botín del motor ya integrado. No hay una IA alternativa ni otro sistema de armas. Se añade una sola vez al roster inicial y no durante la carga. La identidad es `D/pradera/tx` o `R/pradera/tx`; el botín sigue asociado a ese dueño, incluido muerto/pagado.

El límite26 de40unidades/160botines se mantiene: no se amplía a41 ni se truncan cuotas. En la cobertura de1024sistemas, el máximo entre cuerpos elegibles es16. Si una receta futura excediera40, se rechazaría antes de modificar el vector.

## Sondeo e identidad

`meadow::generate` exige origen recipe2 y geología27 validada. En copia: base → termoxita → iolita; usa los territorios primarios de prairie de la base y el amarre/pie de puerta realmente usados por la App. Invoca el planificador047 existente con esos sitios. Conserva distancias a spawn/rampa, bioma, apoyos planos, cajas y línea de visión; no recoloca fauna ni talla terreno, ni fuerza pocket.

El cuerpo/semilla/ancho/nombre de catálogo y la identidad revision1 siguen intactos. Esto es la rama de vigilancia sobre la receta nativa27, NO fieldLayout050 completo: no Selene/sonda dormida/vestigios/viajes/interiores/multisave. La reserva de puerta es la nativa; no se afirma igualdad con una llegada original que tenga otros edificios/reservas.

## Native28

Sólo la activación explícita y elegible crea native28, incluso cuando el plan es ausente. Se heredan IOLITE27 y CATALOG26 2 sin cambiar su codec ni recipe2. Después de CATALOG26 y antes de META2 se escribe:

```
MEADOW28 1 hasPlan
id wheel base floor phase siteTx
```

La segunda fila existe sólo si hasPlan=1. Se persiste una copia del plan estático/ausencia y, por separado, el estado real de la unidad en PATROL23. Campo/roster/botín no se regeneran al restaurar.

Parser, writer y apply validan el registro contra generación determinista sobre geología completa, origen/amarre, hábitat primario activo y roster estático exacto (cantidad, orden, id, familia, zona, base, altura/fase/y0). No se confía en la identidad escrita por el archivo. Límites/finite/flags/versión se comprueban antes de instalar en App. Falsificar ausencia, mover sitio, quitar unidad/hábitat/geología, añadir dueño o degradar formato se rechaza. La carga App conserva commit por fases y valida de nuevo su plantilla de actores.

Partidas24/25/26/27 no reciben unidades por preferencia activada. Local/recomendado siguen sin esta rama; watchOFF conserva27. No se promete abrir28 en ejecutables viejos, ni migrar partidas tempranas de desarrollo.

## Lectura del catálogo

La consola toma una copia de ids del roster real al abrir. Para el cuerpo vinculado usa esa lista persistida: vacío confirma ausencia; id/pradera/ confirma presencia histórica, aun muerto. Para otro cuerpo elegible muestra POSIBLE sin generar una superficie ni prometer enemigo real. Consultar mapa no instancia actores, no consume RNG ni escribe guardados; conserva pausa/barrera de entrada. La etiqueta es telemetría de consulta, no una visita/viaje.

## QA y límites

`sh tools/check-meadow63.sh`: CPU64 y App64 SDL/OpenGL1.4. CPU1024sistemas:1162cuerpos garden/riesgo1,219planes (3ruedas/216drones),943ausencias y402fortalezas entre los candidatos. Igualdad de plan con047, codec, generación pura, id/roster/capacidad/ausencia/catálogo y rechazos. Oráculo diferencial original047/050 previo preservado; no se reexporta ni se atribuye uno nuevo a063.

App usa14cuerpos naturales:10planes (2ruedas/8drones) y4ausencias. Menú teclado/ratón/mando SDL virtual real, render/GL, consola pausada y lectura de muerto/ausencia,32pasos mixtos30/60Hz reproducibles, daño R-1 a escudo por stepCombat, muerte/pago único/botín/carga exactos, slots/banco/import/export y errores atómicos. Comparación raw incluyeTHUMB; asienta horizonte de cámara tras teletransportesQA y compara reposo sin partículas efímeras.

Sanitizadores CPU ASan/UBSan y regresiones iolita062, selección061, origen060, controlesPC, patrullas y consola059. Suites históricas globales/corpus podados no se declaran ejecutados. No nueva entrega jugable, no fullgame32 ni hardware físico/FPS. Binarios048 y paquete058 intactos. LinuxPC exclusivamente; no Windows/táctil/multijugador.
