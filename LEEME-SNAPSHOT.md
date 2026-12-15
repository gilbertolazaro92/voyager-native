# Proyecto Voyager Native 0.215.0 / base1.7.57 parcial

Instantánea del proyecto cerrado en ronda215, commit4a8250f8033ed3f819839677f995a190ed0339c0.
Incluye fuentes, assets, tests/tools, documentación, cierres, referencias conservadas,
original1.7.37 completo para restauración offline y evidenciasQA (`qa-rounds/`).
VERSION-GIT.bundle contiene historial y etiquetas Git; no contiene configuración ni credenciales.
MANIFEST-SNAPSHOT.json enumera SHA256 de cada archivo conservado.

Es un proyecto de desarrollo: NO es una nueva compilación jugable. No incluye el
ZIP i686214 anterior, partidas personales, cachés ni instrucciones operativas externas.
La integración base1.7.57 sigue siendo parcial: fortalezas/oleadas/F0 aplazados.
Solar56App/otros55/arco52 no se dan por terminados. Ver README, PLAN-1x1-1.7.57.md
y cierres/RONDA-215.md para estado y alcance real de pruebas.

Para recuperar la historia: `git clone VERSION-GIT.bundle proyecto-git`.
Los archivos no versionados (referencias/QA) de este ZIP se conservan aparte;
el bundle no los sustituye. Las fuentes del árbol corresponden al HEAD indicado.
Para compilar, instalar C++17, make, pkg-config, SDL2/OpenGL/zlib de la arquitectura
objetivo y consultar README/COMPILAR-DEBIAN13.md. Para32bits: `make ARCH=i686` con
dependencias/multilib32; no garantiza musl ni ABI de distribuciones antiguas.
No se repitió la matriz de implementación por empaquetar: se verificaron la
integridad del ZIP, todos los hashes de miembros y el bundle. QA215 ya cerrada.

Restauración offline de referencias completas, siempre destinos NUEVOS externos:
`python3 tools/restore-base1750.py /ruta/nueva1750 reference/original-1.7.37`
`python3 tools/restore-base1756.py /ruta/nueva1756 /ruta/nueva1750`
`python3 tools/restore-base1757.py /ruta/nueva1757 /ruta/nueva1756`
Algunos scripts históricos conservan rutas absolutas del entorno original;
no son dependencias instaladas automáticamente. Los registrosQA no son partidas del usuario.
