# VOYAGER 1.7.49 · Reentrada a F0 tras expulsión

## Comportamiento

Si EVA es derrotada en el interior de una fortaleza, vuelve a la órbita del mismo planeta. La silueta orbital de F0 continúa visible, y el abordaje está disponible sin repetir las fases de bloqueo que ya se habían superado para entrar. La vida/progreso interior que se conservan en la visita no se borran por la expulsión.

## Verificación de regresión

Se simula la expulsión con un cuerpo fortaleza y progreso interior previo. Se confirma que:

- la llegada sigue dirigida a la órbita del planeta fortaleza;
- el renderer de la órbita sigue identificando el cuerpo como fortaleza;
- las fases orbitales permanecen marcadas como superadas;
- el progreso interior se conserva;
- `canBoardFort` vuelve a habilitar el reabordaje.

Comandos finales: `npm run build`, `npm run check`, `npm test`.
