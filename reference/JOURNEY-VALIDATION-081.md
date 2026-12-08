# Contrato081 — validación autorizada y correcciones del adaptador

El usuario autorizó expresamente compilar y ejecutar pruebas en081, incluidos i686 y sanitizadores según riesgo. Esa autorización modifica la prohibición anterior para esta ronda; no cambia retroactivamente lo que se ejecutó en075–080. Sus recibos históricos permanecen intactos.

## Unidad de trabajo

Validar la cadena acumulada de dueño de estación075, archivo076, aceptación077, dueño/registro078, controlador079 y adaptador080, corregir defectos concretos y cubrirlos con regresión081. No activar App sobre fallos sin resolver. No sustituir controlesPC históricos, física, persistencia o inventarios por un arnés simulado.

## Correcciones081

1. Una confirmación de descarte es una decisión de un solo uso. Al ejecutarla, el diálogo se cierra antes de intentar recuperar. Si la lectura falla, el dueño local sigue válido, el controlador queda bloqueado y la entrada revocada; intentar descartar otra vez exige abrir y confirmar un diálogo nuevo. Cancelar sigue siendo la selección inicial.
2. Notificaciones redundantes `focus(true)` o `pause(false)` también revocan la entrada del controlador si el adaptador obliga a liberar de nuevo. No basta con desarmar la compuerta local: de lo contrario el neutral de rearme podía ejecutar un frame contra un controlador aún armado.
3. La activación pública de una fila deshabilitada o índice fuera de rango consume la revisión y exige liberar, igual que el hit-test interno. No se transmite una pulsación fallida deUI al mundo.
4. El helper de mutación JSON del test076 se denomina `field76`, evitando ambigüedad de compilación con el namespace `vy::field` importado por el soporte. No se cambia el archivo de partida ni el validador para aceptar un test incorrecto.
5. La prueba080 informa fase/modal/tipo de acción cuando falta una oferta. Es diagnóstico, no relajación de aserciones. La regresión081 comprueba estados y bytes de dueño antes/después,6versiones24–29, notificaciones redundantes, filas inválidas, error de recuperación, cancelación y nueva confirmación.

## Ejecución reproducible

`python3 -B tools/check-expedition81.py MODO suites...`

Modos `native`, `i686`, `sanitizers`, `sanitizers-i686`, `extracted`. Compila y ejecuta **en serie**, con límites de tiempo y logs por suite en `qa/validation81-MODO`. Comprueba hashes de fixtures independientes ya existentes y no los regenera. No compila ni reemplaza `bin/voyager-native*`. Los resultados de distintos modos son separados; los resúmenes finales081 indican la selección realmente ejecutada, no toda la lista posible del runner.

El modo extracted reconstruye/ejecuta sólo la regresión081 en el árbol extraído para comprobar que la entrega es reproducible. No equivale a repetir toda la batería ni a validar un paquete jugable. Los binarios deQA son temporales; sus comandos, hashes, resultados y tiempos se conservan en recibos antes de limpiarlos.

## Qué no demuestra

- Pruebas CPU no son pruebas SDL, OpenGL, audio ni teclado/mando físicos. App sigue sin instanciar este adaptador.
- Inyección de excepciones de almacenamiento no equivale a cortes de energía o crash en todos los puntos posibles. Sanitizadores no prueban ausencia absoluta de fallos de asignación ni atomicidad global de un frame compuesto.
- Races con procesos cooperantes del repositorio no son antirollback/autenticación contra escritor malicioso.
- i686 sobre el host de pruebas no demuestra ABI de cualquier Void/musl, rendimiento AtomN270/GMA950 ni legibilidad física del panel.
- No se añaden nuevas rutas, retorno de estación al planeta, Native30, apuntado/minería/render del mundo o autosave.

Los logs y el informe ESTADO-PORT-081.md establecen qué pruebas terminaron. Un resultado histórico con comentario «PREPARED ONLY» en su fuente se registra ahora como ejecutado en081, sin reescribir cierres previos para fingir ejecución anterior.
