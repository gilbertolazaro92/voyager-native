// Ajustes de un perfil nuevo, actualización y almacenamiento defectuoso. La partida no se toca.
const assert = require('node:assert/strict');
module.exports = function ({ m, check }) {
  const { GraphicsSettings } = m['src/core/effects.js'];
  const stage = { classList: { toggle() {} } };
  const key = 'voyager.graphics';
  function profile(raw) {
    const store = new Map([['partida de control', 'intacta']]);
    if (raw !== undefined) store.set(key, raw);
    const storage = { getItem: k => store.get(k) ?? null, setItem(k,v) { assert.equal(k,key);store.set(k,v); } };
    return { store, open: () => new GraphicsSettings(stage, {}, storage) };
  }
  check('portal: un perfil nuevo o sin una opción válida parte de Animado (1 s)', () => {
    for (const raw of [undefined, '{}', '{"portalMotion":"antiguo","zoom":120}', 'null', '{']) {
      const p = profile(raw), g = p.open();
      assert.equal(g.options.portalMotion, 'full');
      assert.equal(JSON.parse(p.store.get(key)).portalMotion, 'full');
      assert.equal(p.store.get('partida de control'), 'intacta');
    }
    const denied = { getItem() { throw Error('no disponible'); }, setItem() { throw Error('no disponible'); } };
    assert.equal(new GraphicsSettings(stage, {}, denied).options.portalMotion,'full');
  });
  check('portal: actualizar y volver a abrir conserva los tres modos, calidad y zoom', () => {
    for (const v of ['system','reduce','full']) {
      const p = profile(JSON.stringify({ portalMotion:v, zoom:130, preset:'bajo' }));
      const g = p.open();
      assert.equal(g.options.portalMotion,v); assert.equal(g.options.zoom,130); assert.equal(g.options.preset,'bajo');
      const chosen = v === 'reduce' ? 'full' : 'reduce';g.setPortalMotion(chosen);g.setPortalMotion('desconocido');
      assert.equal(p.open().options.portalMotion,chosen);assert.equal(p.store.get('partida de control'),'intacta');
    }
  });
};
