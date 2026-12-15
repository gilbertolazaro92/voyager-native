# Paisajes de expedición

Serie sobre Voyager 0.19.0. La referencia aprobada es la pradera de Arcorn-785, semilla de sistema `123456789`, P2, 10:52 y zoom 1×. No hay mundo de demostración dentro del juego ni una segunda física. La geometría, gravedad, reservas, recompensas de minería, tripulación, misión y ranuras son las del Atlas. Los ajustes de calidad del menú también se aplican a los dibujos nuevos.

## 0.20 · Estratos

La materia se dibuja a escala de paisaje y no como una colección de cuadrados biselados. Tierra con humus, capas de arenisca, placas de hielo gris azulado, nieve, ceniza y regolito tienen tintas distintas. Las inclusiones se dibujan sólo donde existe la casilla mineral correspondiente; no añaden recursos ni cambian el botín. El canto se revela cuando hay aire al otro lado. Cuatro esquinas marcan el objetivo de la broca y una fisura crece con el progreso real de extracción.

`land_ink.js` reutiliza las primitivas raster del proyecto de actores sin editarlas. `land_strata.js` conserva tintas compartidas y hasta 256 sectores de 64×64 por cuerpo. La cámara desplaza las placas ya pintadas; excavar invalida el sector y sus vecinos afectados, también en la costura este/oeste. Ni placas ni decorados se serializan.

## 0.21 · Flora de superficie

El roble de pradera tiene el porte abierto de la lámina aprobada. El roble forestal es más alto, el abeto presenta agujas colgantes con bolsas de nieve y el cactus lleva costillas y brazos propios del desierto **habitable**. Se mantienen la especie, anclaje, distribución, tres fases y recursos reales. Brote, ejemplar joven y adulto se dibujan por separado. Las praderas tienen espigas, el desierto matas y la tundra líquenes apagados. Las raíces visibles sólo entran en terreno sólido; nunca se dibujan al talar o en un hueco. En los ajustes con viento se desplazan ligeramente dos mechones, no todo el árbol.

`land_flora.js` cachea dibujos por especie, variante y fase y conserva una máscara del mismo dibujo. Se puede apuntar a una rama; un hueco de cielo en la copa no se tala. El alcance sigue medido desde el explorador a la base: apuntar a árboles remotos no concede madera. Ninguna flora se genera en lunas o yermos.

## 0.22 · Horizontes

Los sotos y valles de las praderas dejan paso a bosques más cerrados, dunas en los desiertos habitables y sierras frías con coníferas en la tundra. En los yermos no hay árboles, ni siquiera al fondo: las mesas quebradas identifican el calor y las crestas de hielo el frío. En las lunas, las cuencas de impacto tienen una paleta según la órbita; el planeta padre que ves en el cielo sigue siendo el suyo. Ningún accidente del fondo se puede minar ni bloquea el camino.

`land_horizon.js` rasteriza hasta tres cinturones al entrar en un paisaje y los reutiliza al mover la cámara. Cada cinturón completa un número entero de vueltas por circunferencia, mezcla los biomas en sus fronteras y se pierde al ascender. El ajuste ultrabajo mantiene el cinturón próximo para seguir reconociendo el paisaje.

## 0.23 · Galerías

El suelo sólido conserva las mismas 16×16 unidades de colisión y sus filos al aire. El fondo es otra superficie: diaclasas anchas, de poco contraste, pizarra fría o roca más cálida según el bioma. Un techo arroja sombra sobre la pared trasera; los labios del suelo reciben luz arriba. Al abrir un hueco hacia el exterior, la luz entra unos pocos bloques y pierde fuerza al doblar. Un tabique intacto corta esa luz. Nada de la pared trasera es botín; los colores del mineral aparecen sólo en celdas con ese material. El cristal del puesto Selene sigue siendo una veta única real.

En las zonas de contacto entre roca, hielo y arenisca ambos lados comparten un desplazamiento de pocos píxeles: hay una sola junta, no dos costuras paralelas. El centro de la casilla conserva el material real.

La lectura de las entradas se actualiza al romper el suelo y al cargar una ranura. No se crean bocas falsas, plataformas, minerales ni lámparas sobre el traje. Una galería bajo una raíz intacta no tala la vegetación de la superficie; romper la casilla que la sostiene sí. Las partículas de intemperie respetan el techo. `land_caves.js` produce una hoja indexada por semilla y calcula el alcance de la luz sólo para las placas que se rehacen. La colisión y la gravedad son las del Atlas.

**Cómo reconocerlo al jugar.** Apunta a un bloque y mantén el ratón, el dedo o RT/R2. Las cuatro esquinas delimitan una sola casilla; si está cerca, la fisura se abre antes del golpe final. Suelta para elegir la siguiente. En huecos la veta del fondo no activa la herramienta. La tabla histórica no cambia: las inclusiones de cobre, hierro y oro siguen dando piedra y el cristal real da cristal. No hay un inventario nuevo de metales ni una ventaja minera para los yermos.

En 0.54.5 las [grutas de goteo](GRUTAS-DE-GOTEO.md) añaden formaciones con anclaje y cota real sobre la pared de fondo. No se hornean en las texturas ni se reparten por los pozos excavados.

Desde 0.54.6 se distinguen los **relieves comunes**, garantizados para cada caverna natural de los cuerpos sin visitar, de las grutas especiales con agua. [Dos rutas de observación y comprobación de cobertura](RELIEVES-DE-CAVERNA.md).
