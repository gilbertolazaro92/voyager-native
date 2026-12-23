# Especificación para la IA — Optimización segura del proceso de rondas de Voyager Native

**Tipo de trabajo:** modernización de herramientas de desarrollo, verificaciones locales y CI.  
**Objetivo principal:** reducir al mínimo las tareas manuales y repetitivas entre rondas de implementación, sin reducir la cobertura, el rigor ni la trazabilidad del porteado.  
**Ámbito:** proceso de trabajo y herramientas auxiliares. No es una ronda para implementar funcionalidades del juego.

---

## 0. Instrucción principal

Debes estudiar el repositorio real y mejorar el proceso con cambios pequeños, verificables y reversibles. El resultado debe permitir que, en una ronda normal, el agente se concentre en estudiar la referencia, implementar el cambio y analizar las pruebas. La selección y ejecución de las comprobaciones rutinarias, la actualización de controles compartidos y la preparación de documentos repetitivos deben automatizarse.

**No reduzcas las comprobaciones para ganar velocidad. Automatiza su ejecución y elimina duplicaciones, no sus garantías.**

La propuesta de este documento es un objetivo de diseño, no una autorización para asumir que los archivos, nombres, números de pasos o dependencias descritos siguen exactamente iguales. Primero inspecciona el estado real del repositorio y adapta la implementación a la estructura existente.

## 1. Límites obligatorios del trabajo

### 1.1 Lo que sí puedes modificar

- Scripts y herramientas de verificación del proceso.
- Registro centralizado de checkers y contratos, si la auditoría demuestra que es seguro.
- Workflows de GitHub Actions relacionados con las comprobaciones existentes.
- Scripts de preparación del entorno local.
- Validadores de coherencia documental y plantillas de rondas.
- Documentación técnica que explique el nuevo proceso.

### 1.2 Lo que no puedes modificar en esta tarea

- Código funcional del juego, simulación, lógica, interfaz, textos, audio o guardado.
- Assets, recursos audiovisuales o contenido del porteado.
- Comportamiento del juego para hacer que una prueba pase.
- Baseline, resultados históricos o reglas de paridad para simplificar una comprobación.
- Alcance de las rondas funcionales en curso.

No aproveches esta tarea para refactorizar código del juego, corregir deuda técnica no relacionada ni implementar cues pendientes. Si descubres un problema funcional, documenta el hallazgo por separado y no lo mezcles con esta modernización.

### 1.3 Invariantes del proyecto que debes preservar

1. La referencia/oráculo vigente es la **1.8.4** (tag público v1.8.4, commit `77324049…`; snapshot curado en `reference/base184-source273/`): es de solo lectura y su integridad se verifica mediante SHA-256. No la modifiques ni sustituyas. (Los oráculos generados contra 1.8.2 en las rondas 261/262/266/268 se conservan solo porque la ronda-273 verificó que esos módulos son byte-idénticos en el árbol 1.8.4.)
2. No inventes triggers, call-sites, evidencias ni comportamiento ausente en el oráculo.
3. La paridad 1×1 y sus comprobaciones siguen siendo obligatorias.
4. Mantén la identidad `0.247.1` y `VY_BASE_VERSION 1.8.4`; no hagas bump automático ni manual en esta tarea.
5. Conserva los manifiestos por ronda y su valor histórico. No los reescribas para que coincidan artificialmente con el estado actual.
6. Conserva las exclusiones que consten en `reference/active-version.json`. Ojo: la fortaleza (paquete completo: planetaria + F0 + asedio orbital + oleadas + «Nueva F0» del Banco) está **autorizada desde la ronda-277** y se implementa por sub-bloques con verificación 1×1 previa de cada capa (sub-bloque 1 en la 278); no la trates como excluida ni la mezcles en tareas ajenas.
7. La regla técnica de audio «el asset sustituye al oscilador; no se superponen» permanece intacta.
8. No elimines suites CPU, legacy sweeps, SDL/GL, Xvfb/Mesa, pruebas de guardado ni comprobaciones de identidad/licencia.
9. No hagas merge, tag, release ni bump de versión. No cierres ni fusiones PR existentes.
10. No hagas push sin que el usuario lo haya autorizado expresamente. Si existe una instrucción vigente de un push por entrega, no la conviertas en varios pushes.

---

## 2. Fase obligatoria previa: auditoría del repositorio

Antes de editar archivos, registra el estado real:

- Rama actual, `git status`, HEAD local y remoto, commits recientes y PR asociadas.
- Workflows activos, eventos que los disparan, condiciones, dependencias entre jobs y pasos.
- Inventario de todos los checkers existentes, incluyendo sus entradas, salidas, dependencias y predicados que validan.
- Suites CPU locales y de CI, orden actual, comandos, compiladores y flags utilizados.
- Comprobaciones SDL/GL y dependencias de build/artifacts.
- Ubicación y formato real de los manifiestos, `README`, `reference/active-version.json` y datos del oráculo.
- Restricciones de árbol limpio, allowlists y scripts que las aplican.

No deduzcas dependencias únicamente por el nombre de los archivos. Lee el contenido de los scripts y del workflow. No cambies nada durante esta fase.

### Entregable de auditoría

Prepara un mapa breve que relacione:

| Elemento | Qué verifica | Dependencias | Dónde se ejecuta | ¿Se duplica? | Riesgo al moverlo |
|---|---|---|---|---|---|

Identifica especialmente los checkers que repiten la regla «pending sin call-site» y las validaciones de contadores de ronda.

Guarda también una referencia del comportamiento inicial: qué comandos pasan, cuántos checks ejecuta cada uno y qué pasos de CI son obligatorios. Esta referencia permitirá demostrar que la nueva infraestructura no ha debilitado el control existente.

Si el repositorio no coincide con el informe previo, prevalece siempre la evidencia actual del repositorio. Documenta las diferencias y adapta el plan sin inventar archivos ni resultados.

---

## 3. Prioridad P0 — crear una puerta de verificación local única

### 3.1 Implementa `tools/check-all.py`

Debe ser el punto de entrada habitual para las comprobaciones locales antes de una entrega.

No ejecutes indiscriminadamente todos los archivos cuyo nombre coincida con `check-*.py`. Usa un registro explícito, versionado y auditable de verificaciones. El registro debe indicar como mínimo:

- identificador y ruta del checker;
- categoría (estático, CPU, compilación, integridad u otra que exista realmente);
- si es obligatorio o condicional;
- condición para ejecutarlo (por ejemplo, cabecera o subsistema afectado);
- dependencias previas;
- timeout razonable, si procede;
- si es exclusivamente CI y por qué.

El registro puede estar en Python o en un archivo de configuración claro. No mantengas la misma lista manual en varios lugares.

### 3.2 Comportamiento requerido

`check-all.py` debe:

1. Ejecutar las verificaciones en un orden determinista.
2. Permitir ejecutar todas las verificaciones locales y, cuando sea útil, subconjuntos explícitos (por ejemplo `--static`, `--cpu`, `--compile`).
3. Capturar stdout, stderr, código de salida y duración de cada comprobación.
4. Mostrar estados distintos: `PASS`, `FAIL`, `SKIP` y `BLOCKED`.
5. No presentar una prueba CI-only como aprobada localmente. Debe indicar claramente que quedó pendiente de CI.
6. Continuar con comprobaciones independientes después de un fallo, pero bloquear las que dependan de una comprobación fallida.
7. Terminar con código distinto de cero cuando falle cualquier verificación obligatoria.
8. Mostrar un resumen final, incluyendo la causa de los bloqueos y los comandos que fallaron.
9. No modificar el código, no hacer commits y no ejecutar pushes.
10. Poder funcionar con archivos de la ronda aún sin commit.

No debe ocultar fallos mediante `|| true`, filtros que descarten errores ni conversión de fallos a advertencias.

### 3.3 Separar comprobación de cambios y requisito de árbol limpio

La verificación local debe poder ejecutarse sobre un árbol Git con cambios sin confirmar. Separa estas responsabilidades:

- **Control de alcance:** valida que los archivos modificados pertenecen a la allowlist declarada para la ronda.
- **Validación técnica:** ejecuta los checkers y pruebas aunque los cambios no estén committeados.
- **Control de entrega:** exige árbol limpio en el momento apropiado para commit/push, según la política vigente.

No elimines ni relajes la allowlist. El objetivo es evitar que un checker de integridad obligue a hacer commit antes de poder verificar el contenido.

### 3.4 Pruebas del propio orquestador

Añade pruebas para demostrar que:

- un checker fallido produce resultado global fallido;
- una prueba dependiente se marca `BLOCKED`;
- una prueba CI-only queda `SKIP` o `CI-only`, nunca `PASS`;
- se conserva el código de salida original;
- el orden de ejecución es determinista;
- un árbol Git modificado no impide ejecutar la validación técnica;
- el modo subconjunto no omite silenciosamente controles obligatorios cuando se usa el modo completo.

---

## 4. Prioridad P0 — unificar los contratos repetidos de cues

### 4.1 Crear una única fuente de estado

Audita los checkers que mantienen copias de listas como `WIRED_251`, `WIRED_256`, `WIRED_263`, `WIRED_264` y predicados equivalentes. Si realmente representan el mismo estado, migra esa información a una fuente central, por ejemplo `tools/wired-cues.json`.

El esquema definitivo debe basarse en los datos que existan en el repositorio. Como mínimo, cada cue debe poder identificarse sin ambigüedad y distinguir:

- conectado (`wired`);
- pendiente (`pending`);
- excluido o no aplicable, únicamente cuando el proyecto ya tenga una definición explícita para ese caso.

Para cues conectados, conserva la ronda que los cableó y evidencia verificable del call-site nativo y del origen en el oráculo. Para cues pendientes, no inventes call-sites ni evidencias.

No rellenes el inventario por inferencia. Construye la migración a partir de los manifiestos, checkers y código reales, y marca cualquier discrepancia para revisión.

### 4.2 Requisitos del checker compartido

Crea un checker central (por ejemplo `tools/check-wired.py`) que compruebe, adaptando las reglas existentes:

- IDs duplicados, desconocidos o ausentes;
- estados inválidos;
- cues declarados `wired` sin call-site verificable;
- cues `pending` que ahora tengan un call-site prohibido por el contrato existente;
- contradicciones entre el inventario, manifiestos y código;
- identidad y baseline requeridas por los contratos actuales.

Un dato declarado en JSON no constituye evidencia por sí solo. El checker debe verificar el código y la documentación de origen. No uses simples contadores como sustituto de la comprobación individual de los IDs.

### 4.3 Migración sin pérdida de cobertura

Haz la migración en modo de compatibilidad:

1. Implementa el inventario y el checker central sin retirar los checkers históricos.
2. Ejecuta ambos sistemas sobre el mismo HEAD y compara resultados.
3. Añade fixtures o pruebas negativas que demuestren que el nuevo checker detecta los mismos errores que los antiguos.
4. Corrige discrepancias antes de continuar.
5. Solo después convierte los checkers antiguos en wrappers finos del checker compartido o retíralos si se demuestra que no aportan una comprobación independiente.

Conserva la identidad y el historial de los manifiestos por ronda. No cambies los valores históricos para hacerlos pasar.

**Criterio de seguridad:** no retires un checker antiguo si no puedes demostrar qué contrato cubría y dónde queda cubierto en el sistema nuevo.

---

## 5. Prioridad P0 — optimizar GitHub Actions sin perder pruebas

### 5.1 Eliminar ejecuciones duplicadas

Inspecciona los eventos reales del workflow. Evita ejecutar dos baterías completas para el mismo SHA cuando una rama de trabajo genera tanto `push` como `pull_request`.

Diseña los triggers para que:

- las actualizaciones de una PR ejecuten la validación de PR;
- los pushes a la rama principal continúen validados;
- se conserven los eventos manuales u otros triggers necesarios que ya existan;
- ningún camino permita introducir cambios sin las verificaciones obligatorias.

No confíes únicamente en `concurrency` para deduplicar `push` y `pull_request`: sus grupos pueden ser distintos aunque apunten al mismo SHA. Evita el evento redundante mediante triggers/condiciones correctamente diseñados.

### 5.2 Añadir cancelación segura

Configura concurrencia para cancelar ejecuciones antiguas de una misma PR cuando un commit nuevo las sustituya. No canceles una validación final útil de la rama principal ni ejecuciones de ramas distintas.

La clave de concurrencia debe considerar el número de PR cuando el evento sea `pull_request` y la referencia de rama cuando corresponda. Valida el comportamiento con los tipos de evento usados por el workflow.

### 5.3 Separar contratos rápidos de la batería completa

Organiza CI en dos niveles lógicos:

**Nivel 1 — `fast-contracts`**
- checkers estáticos;
- checker de cues central, cuando esté migrado;
- identidad, manifiestos, baseline y licencia;
- contratos que no requieren SDL/GL.

Objetivo orientativo: resultado en menos de dos minutos, siempre que el entorno y GitHub Actions lo permitan.

**Nivel 2 — `full-validation`**
- builds reales necesarios;
- todas las suites CPU obligatorias;
- legacy CPU sweep;
- pruebas SDL/GL, Xvfb y Mesa;
- pruebas de integración y compilación de cabeceras;
- todos los controles que el workflow actual ejecute y que no hayan sido reemplazados por una equivalencia demostrada.

El nivel completo debe depender de que `fast-contracts` pase. Así, un fallo estático evita gastar recursos en la batería larga. Si una dependencia técnica exige conservar un paso previo, artefacto o build común, documenta esa dependencia y conserva el orden correcto.

No muevas pasos a otros jobs sin comprobar variables, caches, artefactos, compilaciones y dependencias implícitas. No elimines pasos solo porque parezcan redundantes.

### 5.4 Criterios para CI

- Un cambio de PR no debe disparar dos ejecuciones completas por los eventos `push` y `pull_request`.
- Un fallo de `fast-contracts` debe impedir iniciar `full-validation`.
- Una ejecución completa verde debe seguir cubriendo el mismo conjunto obligatorio de pruebas que antes.
- Una ejecución principal debe continuar validando los cambios de la rama principal.
- Los estados omitidos o no ejecutados deben mostrarse claramente y nunca interpretarse como aprobados.

---

## 6. Prioridad P1 — reproducir el entorno local

Implementa `tools/setup-local-env.sh` solo después de auditar las dependencias y los comandos reales de build.

Debe ser idempotente y:

- comprobar herramientas y versiones requeridas;
- detectar dependencias ausentes y explicar cómo instalarlas;
- preparar o reutilizar una copia local de zlib con versión/hash fijados, sin reconstruirla innecesariamente;
- evitar instalaciones con privilegios elevados sin autorización explícita;
- no modificar el entorno global del usuario de forma inesperada;
- informar qué pruebas pueden ejecutarse localmente y cuáles siguen siendo exclusivas de CI.

La referencia/oráculo se trata aparte: no la descargues ni cambies sin autorización expresa. Si ya existe localmente, valida su hash y úsala en solo lectura.

### SDL y stubs

Prioriza instalar o localizar dependencias SDL reales compatibles con el entorno de desarrollo. Si ofreces stubs para un análisis sintáctico parcial:

- guárdalos en una ruta inequívoca, separada del build real;
- etiquétalos como `parse-only`;
- impide que entren en el build de producción o en CI como sustituto de SDL;
- no presentes el resultado como prueba de compatibilidad real con SDL;
- mantén la compilación y ejecución con SDL/GL real en CI.

Un `-fsyntax-only` con stubs no reemplaza la compilación real.

---

## 7. Prioridad P1 — reducir divergencias documentales

### 7.1 Fuente única del contador

Inspecciona `reference/active-version.json` y decide si puede alojar los campos de rango/contador de rondas sin alterar su semántica actual.

Si es seguro, define una única fuente canónica para los valores de baseline y rango aplicables. Haz que los checkers lean esa fuente en lugar de mantener números mágicos independientes.

No generes automáticamente todo el README ni sobrescribas prosa explicativa. Es preferible que el README conserve su edición humana y que un checker valide los números relevantes.

### 7.2 Checker de manifiestos

Añade un validador (por ejemplo `tools/check-manifests.py`) que detecte contradicciones entre:

- estado actual del proyecto;
- manifiestos de ronda relevantes;
- inventario central de cues;
- contadores del README;
- identidad y baseline.

Usa fuentes canónicas reales. No compares documentos que describen momentos históricos diferentes como si tuvieran que contener exactamente el mismo estado actual.

### 7.3 Plantilla de ronda

Solo después de estabilizar P0, puedes crear un generador (por ejemplo `tools/new-round.py`) que prepare el esqueleto del manifiesto, checker específico si realmente sigue siendo necesario y entrada documental.

El generador no puede inventar evidencia, call-sites, IDs conectados, resultados de pruebas, exclusiones ni conclusiones. Debe dejar esos campos claramente pendientes para que se completen con datos verificados. Debe admitir excepciones explícitas por ronda.

---

## 8. Prioridad P2 — métricas de proceso (opcional)

Cuando P0 y P1 estén estables, añade métricas append-only, por ejemplo `rounds/METRICS.jsonl`, con datos objetivos:

- identificador de ronda y SHA;
- cantidad de archivos cambiados, separando juego y proceso;
- duración de comprobaciones locales;
- duración de CI;
- número de reintentos/enmiendas;
- fallos detectados localmente frente a los detectados en CI.

No inventes valores retroactivos. No conviertas las métricas en un gate que bloquee una ronda hasta que haya una política explícita. Evita registrar secretos, tokens o datos privados.

---

## 9. Orden de ejecución recomendado

Implementa en entregas pequeñas para que cualquier regresión de la infraestructura sea fácil de localizar:

1. **Auditoría sin cambios.** Elaborar mapa y baseline del proceso real.
2. **Orquestador local.** Crear el registro explícito y `check-all.py`, manteniendo intactos todos los checkers.
3. **Pruebas del orquestador y separación de guardias.** Permitir validar cambios sin commit, sin relajar allowlists ni controles de entrega.
4. **Inventario central en modo compatibilidad.** Añadir tabla de cues y checker compartido; comparar con los antiguos.
5. **Retirada controlada de duplicaciones.** Solo tras equivalencia demostrada, convertir antiguos checkers en wrappers o retirar lo redundante.
6. **Optimización CI.** Eliminar duplicidad de eventos, añadir concurrencia segura y separar fast contracts de validación completa.
7. **Bootstrap local.** Reproducir dependencias reales y documentar pruebas locales/CI-only.
8. **Coherencia documental y generador.** Fuente única de contadores, checker de manifiestos y plantilla, si siguen aportando valor.
9. **Métricas.** Opcional, una vez estable el flujo.

No combines la migración de checkers y el rediseño del workflow en un único cambio grande. Si es posible, cada etapa debe tener su propia validación y punto de reversión.

---

## 10. Criterios de aceptación obligatorios

La tarea solo se considera terminada cuando se pueda demostrar todo lo siguiente:

### Cobertura y estabilidad

- [ ] Ninguna suite obligatoria existente fue eliminada ni convertida en opcional sin autorización.
- [ ] Los checkers históricos y el nuevo sistema producen resultados equivalentes durante la migración.
- [ ] El checker central detecta IDs duplicados, desconocidos, ausentes y estados incoherentes.
- [ ] Un cue `wired` sin call-site verificable falla.
- [ ] Un cue `pending` conectado accidentalmente falla según el contrato histórico.
- [ ] Los manifiestos históricos permanecen íntegros.
- [ ] La identidad, baseline, licencia y hash del oráculo siguen comprobándose.
- [ ] No se modificó código funcional ni contenido del juego.

### Facilidad de uso

- [ ] Existe un único comando documentado para ejecutar todas las comprobaciones locales obligatorias.
- [ ] El comando funciona con cambios sin commit.
- [ ] Distingue `PASS`, `FAIL`, `SKIP` y `BLOCKED`.
- [ ] Indica la causa de cada fallo/bloqueo y devuelve un código de salida correcto.
- [ ] No depende de recordar manualmente qué checkers ejecutar.

### CI

- [ ] Una actualización normal de PR no ejecuta dos baterías completas por duplicación de eventos.
- [ ] Una actualización nueva puede cancelar una ejecución antigua de la misma PR.
- [ ] Las validaciones de la rama principal siguen activas.
- [ ] Los contratos rápidos fallan antes de iniciar las pruebas largas.
- [ ] Una validación completa verde conserva todas las comprobaciones obligatorias anteriores.
- [ ] Los logs permiten identificar qué job y prueba fallaron.

### Higiene del proyecto

- [ ] No se hizo bump de versión.
- [ ] No se modificó el oráculo.
- [ ] No se hizo merge, tag ni release.
- [ ] No se cambió el alcance de ninguna ronda funcional.
- [ ] La documentación explica el flujo nuevo y los comandos exactos.
- [ ] Se informa de cualquier comprobación que no pudo ejecutarse localmente y por qué.

---

## 11. Qué debes entregar al usuario

Al finalizar, presenta un informe verificable en español con:

1. **Auditoría inicial:** qué encontraste y qué discrepancias había respecto al informe de proceso anterior.
2. **Cambios realizados:** archivos nuevos/modificados y propósito de cada uno.
3. **Automatización conseguida:** qué tareas manuales desaparecen y cuál será el comando habitual de cada ronda.
4. **Cobertura preservada:** tabla que relacione cada checker/suite anterior con su ubicación nueva.
5. **Resultados:** comandos ejecutados, contadores, duración, PASS/FAIL/SKIP/BLOCKED y enlaces o IDs de CI cuando existan.
6. **Limitaciones:** dependencias que sigan requiriendo CI, pruebas no ejecutadas y motivos.
7. **Riesgos residuales:** cualquier equivalencia que no haya podido demostrarse.
8. **Estado Git:** rama, commits, archivos pendientes y estado de PR. No afirmes haber hecho push, merge o CI si no ocurrió.
9. **Siguiente paso:** una recomendación concreta, sin ejecutar acciones fuera del alcance autorizado.

No declares éxito basándote únicamente en que el código compila o en que el workflow está sintácticamente correcto. La aceptación requiere evidencia de equivalencia de cobertura y de ejecución.

---

## 12. Resultado operativo esperado

Después de esta modernización, una ronda funcional normal debería seguir este flujo:

1. Leer automáticamente el estado real del repositorio, la ronda anterior, las restricciones y el oráculo verificado.
2. Anunciar alcance y exclusiones antes de implementar.
3. Modificar únicamente los archivos de juego previstos y el manifiesto de esa ronda.
4. Actualizar únicamente el inventario central cuando cambie realmente el estado de un cue; no editar en cadena múltiples checkers heredados.
5. Ejecutar un solo comando local para todos los controles aplicables.
6. Revisar el diff y la allowlist sin tener que hacer commit anticipado.
7. Crear la entrega según la política vigente.
8. Ejecutar una sola batería CI pertinente para la PR y conservar la validación completa.
9. Informar resultados con evidencia.

**Definición de éxito:** menos intervenciones manuales, menos archivos auxiliares tocados por ronda, feedback más temprano y menos ejecuciones duplicadas, manteniendo intactos la paridad, el oráculo, los controles históricos y la batería completa de regresión.
