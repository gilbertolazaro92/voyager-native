/** 1.6.3 · Estación fortaleza por dentro: plano propio, guarnición, cofres y registro. */
const A = require("node:assert/strict");
module.exports = ({ m, check }) => {
  const P = m["src/game/yard_plan.js"],
    F = m["src/game/fort_inside.js"],
    W = m["src/game/fort_watch.js"],
    G = m["src/game/guardian_gate.js"],
    H = m["src/game/yard_hull.js"],
    C = m["src/game/vestige_chest.js"],
    { makeSystem } = m["src/game/starsystem.js"],
    { YardVisit } = m["src/game/yard_visit.js"],
    { Inventory } = m["src/game/inventory.js"];

  const forts = (n = 60, step = 9973) =>
    Array.from({ length: n }, (_, i) => makeSystem((i + 1) * step, "normal"))
      .map((sys) => ({ sys, body: sys.bodies.find((b) => b.fortress) }))
      .filter((q) => q.body);

  check("Fortaleza interior: plano propio, otra semilla y otra paleta; el astillero solar no cambia", () => {
    const solar = P.makeYard(1234);
    A.equal(P.FORT_ID, "F0");
    A.equal(solar.id, "S0");
    A.equal(solar.fortress, false);
    A.ok(P.yardService("A-01",solar), "S0 debe conservar sus servicios");
    A.equal(solar.tint, "#e7a16a");
    A.notEqual(P.makeFortress({ id: "P2", seed: 77, name: "ZYX", fortress: true }, 1234).seed, solar.seed);
    for (const { sys, body } of forts()) {
      const f = P.makeFortress(body, sys.seed);
      A.notEqual(H.hullPlate(f),H.hullPlate(solar),"F0 debe dibujar un casco diferente a S0");
      A.equal(f.id, "F0");
      A.equal(f.fortress, true);
      A.equal(f.parent, body.id);
      A.equal(f.tint, P.FORT_TINT);
      A.ok(f.rooms.length >= 4, "fortaleza sin salas");
      for (const id of f.rooms) {
        A.ok(f.nodes[id], "sala sin nodo");
        A.equal(P.yardService(id,f),null,"F0 no debe contener tiendas ni servicios");
      }
      A.deepEqual(F.passcodeRooms(f,body),[],"las puertas no usan códigos");
      // Los anclajes llevan el id del plano, no el S0 histórico.
      for (const id of Object.keys(f.nodes))
        for (const a of f.nodes[id].anchors) A.ok(a.id.startsWith("F0/"), "anclaje con id ajeno: " + a.id);
      // El mismo cuerpo da siempre el mismo plano; otro cuerpo del mismo sistema, otro.
      A.deepEqual(P.makeFortress(body, sys.seed), f);
    }
    const sys = forts(1, 4242)[0];
    const other = sys.sys.bodies.find((b) => b.kind === "planeta" && b.id !== sys.body.id);
    if (other) A.notEqual(P.makeFortress(other, sys.sys.seed).seed, P.makeFortress(sys.body, sys.sys.seed).seed);
  });

  check("Fortaleza interior: guarnición por peligro y extensión en todos los cuartos y pasillos", () => {
    A.ok(F.fortGuardRooms(P.makeFortress({id:"PX",seed:9,name:"PX",fortress:true},3)).includes("A"));
    const soft = { id: "P1", fortress: true, danger: 0, widthTiles: 320, seed: 5 },
      hard = { id: "P2", fortress: true, danger: 2, widthTiles: 704, seed: 6 };
    A.equal(F.guardCount(soft), 1);
    A.ok(F.guardCount(hard) >= F.guardCount(soft));
    A.ok(F.guardCount(hard) <= 2);
    for (const { sys, body } of forts()) {
      const f = P.makeFortress(body, sys.seed),
        g = F.fortGuards(f, body);
      A.ok(g && g.guards, "fortaleza sin guarnición");
      const need = F.fortGuardRooms(f);
      A.deepEqual(Object.keys(g.guards).sort(), [...need].sort());
      for (const id of need) {
        A.equal(g.guards[id].hp, g.guards[id].n * F.GUARD_HP);
        A.ok(g.guards[id].hp > 0);
        A.ok(["lab","dome","loom","spool"].includes(g.guards[id].kind),"tipo fuera de los custodios de mazmorra");
      }
    }
    A.equal(F.fortGuards(P.makeYard(7), soft), null, "el astillero solar no lleva guarnición");
  });

  check("Fortaleza interior: el Alcaudón queda fijado en FUEGO al entrar y al reanudar", () => {
    const u={mode:"broca",padAim:{x:1},stopped:false,interrupt(){this.stopped=true;} };
    A.equal(F.forceFortressWeapon(u),true);
    A.equal(u.mode,"fuego"); A.equal(u.padAim,null); A.equal(u.stopped,true);
    u.stopped=false;
    A.equal(F.forceFortressWeapon(u),false,"no debe reiniciar cada fotograma");
    A.equal(u.stopped,false,"interrumpió un arma ya preparada");
  });

  check("Fortaleza interior: puertas sin contraseña y los combates se activan al entrar", () => {
    const { sys, body } = forts(1, 1919)[0], def = P.makeFortress(body, sys.seed);
    A.deepEqual(F.passcodeRooms(def, body), [], "F0 no debe generar acertijos de acceso");
    A.deepEqual(F.fortGuardRooms(def), [...def.rooms, "A", "B"]);
    for(const id of F.fortGuardRooms(def)){
      const y={def,body,stage:"walk",node:id,progresoRecord:{},fortHp:{}};
      A.ok(W.guardHere(y), "zona sin encuentro: "+id);
    }
    A.equal(G.fortGateAvailable({def,body,stage:"walk",node:"B-01"}), false,
      "las puertas son de proximidad y no exigen código");
    // Muelle y vestíbulo son los únicos tramos seguros.
    for(const id of ["D0","H0"]){
      const y={def,body,stage:"walk",node:id,progresoRecord:{},fortHp:{}};
      A.equal(W.guardHere(y),null,"zona inicial debería quedar segura: "+id);
    }
  });

  check("Fortaleza interior: botín propio — munición del Alcaudón y una pieza rara por cofre", () => {
    for (const { sys, body } of forts(24)) {
      const f = P.makeFortress(body, sys.seed),
        chests = F.fortChests(f, body);
      A.ok(chests.length >= 2 && chests.length <= 4, "cofres fuera de la tabla");
      const rooms = chests.map((c) => c.room);
      A.equal(new Set(rooms).size, rooms.length, "dos cofres en la misma sala");
      for (const c of chests) {
        A.ok(["laser", "missiles"].includes(c.ammo));
        A.ok(F.RARE.includes(c.rare));
        A.ok(c.n >= 1 && c.m >= 1);
        if (c.ammo === "laser") A.ok(c.n >= 6 && c.n <= 12);
        else A.ok(c.n >= 1 && c.n <= 2);
        A.ok(Number.isInteger(c.x) && c.x > 0);
      }
      // Determinista y sin tocar tiradas ajenas.
      A.deepEqual(F.fortChests(f, body), chests);
    }
  });

  check("Fortaleza interior: lo derrotado no se repite y el registro se sanea", () => {
    const { sys, body } = forts(1, 555)[0],
      f = P.makeFortress(body, sys.seed),
      id = body.id;
    let rec = {};
    A.equal(F.fortCleared(rec, id, f), false);
    A.deepEqual(F.cleanedRooms(rec, id, f), []);
    rec = F.markInside(rec, id, { room: "M-02" });
    rec = F.markInside(rec, id, { room: "B-01" });
    A.deepEqual(F.cleanedRooms(rec, id, f), ["B-01", "M-02"]);
    // Repetir no duplica ni desordena.
    rec = F.markInside(rec, id, { room: "M-02" });
    A.deepEqual(F.cleanedRooms(rec, id, f), ["B-01", "M-02"]);
    rec = F.markInside(rec, id, { room: "M-01" });
    A.equal(F.fortCleared(rec, id, f), false, "faltan salas y pasillos por limpiar");
    for(const room of F.fortGuardRooms(f))rec=F.markInside(rec,id,{room});
    A.equal(F.fortCleared(rec, id, f), true);
    // Cofres abiertos: enteros, sin repetir, ordenados.
    let r2 = F.markInside({}, id, { box: 2 });
    r2 = F.markInside(r2, id, { box: 0 });
    A.deepEqual(F.openedBoxes(r2, id, 4), [0, 2]);
    // Basura de una partida vieja: salas inventadas, negativos y texto.
    const junk = { [id]: { inside: { cleared: ["Z-99", "M-01", "M-01", 7, null], boxes: [-1, 0, 0, 99, "1"] } } };
    A.deepEqual(F.cleanedRooms(junk, id, f), ["M-01"]);
    A.deepEqual(F.openedBoxes(junk, id, 4), [0]);
    // El registro no muta el de entrada.
    const before = JSON.stringify(rec);
    F.markInside(rec, id, { room: "A-01" });
    A.equal(JSON.stringify(rec), before);
    A.ok(F.fortLine(rec, id, f, false).length > 0);
  });

  check("Fortaleza interior: el cofre da sus piezas y lo que no cabe se queda dentro", () => {
    const { sys, body } = forts(1, 777)[0],
      f = P.makeFortress(body, sys.seed),
      c = F.fortChests(f, body)[0],
      s = {
        inventario: new Inventory(),
        // Sin el AC-01 instalado, la munición cae al saco y el cofre se vacía igual.
        alcaudon: { installed: false, laser: 0, missiles: 0 },
        cuerpo: body,
        progreso: {},
        game: { i18n: { language: "es" }, audio: { play() {} }, touch: { setActive() {} } },
        yard: {
          def: f,
          body,
          progresoRecord: {},
          walk: true,
          stage: "walk",
          node: c.room,
        },
      };
    s.yard.eva = { x: c.x };
    s.alcaudon = { installed: true, laser: 0, missiles: 0 };
    A.ok(W.openFortBox(s, c.ix), "no abrió el cofre");
    A.equal(s.supplyModal.kind, "chest");
    A.equal(s.supplyModal.fort, true);
    const v = C.chestView(s);
    A.ok(v && v.fort, "la vista no reconoce el cofre fuerte");
    A.equal(v.slots.length, 2);
    A.equal(v.slots[0].id, c.ammo);
    A.equal(v.slots[1].id, c.rare);
    // Sacar una unidad deja el resto dentro.
    A.equal(C.moveBox(s, 1), 1, "no salió la primera unidad");
    A.equal(v.slots[0].n, c.n - 1);
    // Sacar todo el resto del primer montón.
    A.equal(C.moveBox(s, 64), c.n - 1, "no salió el resto del montón");
    A.equal(v.slots.length, 1);
    // La munición va a la recámara del Alcaudón, no al saco.
    A.equal(s.inventario.count(c.ammo), 0, "la munición no ocupa saco");
    A.ok(s.alcaudon[c.ammo] > 0, "la munición no llegó a la recámara");
    // Saco lleno: la pieza rara no cabe y no se marca el cofre como abierto.
    s.inventario.slots = Array.from({ length: 16 }, (_, i) => ({ id: i ? "wood" : "dirt", n: 64 }));
    A.equal(C.moveBox(s, 64), 0, "con el saco lleno no debería caber");
    A.deepEqual(F.openedBoxes(s.progreso, body.id, 4), []);
    // Con hueco, la pieza rara entra y el cofre queda apuntado.
    s.inventario.slots[15] = null;
    A.ok(C.moveBox(s, 64) > 0);
    A.deepEqual(F.openedBoxes(s.progreso, body.id, 4), [c.ix]);
  });

  check("Fortaleza interior: sólo se aborda con la órbita limpia, en el espacio y sin visita abierta", () => {
    const plan = { body: "P2", phases: [], total: 0 },
      base = { ship: { state: "space" }, yard: null, viaje: null, air: null, paused: false, invOpen: false, mapaAbierto: false };
    A.equal(F.canBoardFort(base, plan, true), true);
    A.equal(F.canBoardFort(base, plan, false), false, "sin órbita limpia no se aborda");
    A.equal(F.canBoardFort({ ...base, ship: { state: "landed" } }, plan, true), false);
    A.equal(F.canBoardFort({ ...base, yard: {} }, plan, true), false);
    A.equal(F.canBoardFort({ ...base, viaje: {} }, plan, true), false);
    A.equal(F.canBoardFort({ ...base, paused: true }, plan, true), false);
    A.equal(F.canBoardFort(base, null, true), false, "un mundo que no es fortaleza no se aborda");
    A.equal(F.fortOf({}, { kind: "luna", fortress: true }), null);
  });

  check("Fortaleza interior: el disparo tiene trazador visible y el vigía ataca también a quemarropa", () => {
    const { sys, body } = forts(1, 1771)[0],
      f = P.makeFortress(body, sys.seed),
      W = m["src/game/fort_watch.js"],
      Unit = m["src/game/field_combat.js"].ScrewUnit,
      room = F.fortGuardRooms(f).find((id) => f.nodes[id]),
      y = { def:f, body, progresoRecord:{}, stage:"walk", walk:true, node:room,
        eva:{x:0,facing:1}, fortGuard:null, clock:0, cell:f.nodes[room] },
      slot = W.guardSlot(y),
      u = new Unit({mode:"fuego"},8);
    y.eva.x=slot-12; u.waitRelease=false;
    let hits=0;
    const s={sia:u,player:{health:100,shield:0,takeHit(n){hits+=n;}},progreso:{},
      game:{i18n:{t:k=>k},audio:{tone(){},play(){}}},hud:{toast(){}}};
    W.stepFort(s,y,0.02,true);
    A.equal(y.eva.facing,1,"EVA quedó de espaldas al vigía que tiene delante");
    A.ok(y.fortGuard?.shot,"al disparar no se creó el trazador visible");
    A.equal(y.fortGuard.shot.toX,slot,"el disparo cercano no se dirigió al vigía");
    for(let i=0;i<90;i++)W.stepFort(s,y,0.02,false);
    A.ok(hits>0,"el vigía no atacó dentro de su alcance a corta distancia");
  });

  check("Fortaleza interior: los vigías patrullan y persiguen a EVA al detectarla", () => {
    const {sys,body}=forts(1,1903)[0],
      def=P.makeFortress(body,sys.seed),
      y=new YardVisit(def,{},null,null,[],null,body,{}),
      room=def.rooms.find(id=>def.nodes[id].type==="room"&&def.nodes[id].width>300),
      W=m["src/game/fort_watch.js"],
      Unit=m["src/game/field_combat.js"].ScrewUnit;
    y.stage="walk";y.node=room;
    const s={sia:new Unit({mode:"fuego"},8),player:y.eva,progreso:{},
      game:{i18n:{t:k=>k},audio:{tone(){},play(){}}},hud:{toast(){}}};
    let before=W.guardSlot(y);
    y.eva.x=Math.abs(before-15)>Math.abs(y.cell.width-15-before)?15:y.cell.width-15;
    for(let i=0;i<50;i++)W.stepFort(s,y,0.02,false);
    const patrolled=W.guardSlot(y);
    A.notEqual(patrolled,before,"el vigía no patrulló cuando EVA estaba lejos");
    y.eva.x=Math.max(15,Math.min(y.cell.width-15,patrolled+(patrolled<y.cell.width/2?100:-100)));
    before=Math.abs(y.eva.x-W.guardSlot(y));
    for(let i=0;i<20;i++)W.stepFort(s,y,0.02,false);
    A.ok(Math.abs(y.eva.x-W.guardSlot(y))<before,"el vigía detectó a EVA pero no la persiguió");
  });

  check("Fortaleza interior: recibir un pulso al tocar al vigía no bloquea la visita", () => {
    const {sys,body}=forts(1,1907)[0],
      def=P.makeFortress(body,sys.seed),
      y=new YardVisit(def,{},null,null,[],null,body,{}),
      room=F.fortGuardRooms(def).find(id=>def.nodes[id]),
      W=m["src/game/fort_watch.js"],
      Unit=m["src/game/field_combat.js"].ScrewUnit;
    y.stage="walk";y.node=room;y.eva.x=W.guardSlot(y);y.eva.shield=0;
    const before=y.eva.health,
      s={sia:new Unit({mode:"fuego"},8),player:y.eva,progreso:{},
        game:{i18n:{t:k=>k},audio:{tone(){},play(){}}},hud:{toast(){}}};
    for(let i=0;i<70;i++)W.stepFort(s,y,0.02,false);
    A.ok(y.eva.health<before,"el vigía no alcanzó al EVA en contacto");
    A.ok(y.eva.health>0,"el caso de prueba debía aislar el primer impacto, no la derrota");
  });

  check("Fortaleza interior: la sala se cierra con el gatillo de siempre y la guarnición contesta", () => {
    const { sys, body } = forts(1, 313)[0],
      f = P.makeFortress(body, sys.seed),
      y = {
        def: f,
        body,
        progresoRecord: {},
        stage: "walk",
        walk: true,
        node: F.fortGuardRooms(f).find((id) => f.nodes[id]),
        eva: { x: 40, facing: 1 },
        fortGuard: null,
        clock: 0,
      };
    y.cell = f.nodes[y.node];
    const g = W.guardHere(y);
    A.ok(g, "sala sin vigía");
    const slot = W.guardSlot(y);
    A.ok(slot > 0 && slot < y.cell.width);
    y.eva.x = slot - 20;
    A.equal(W.fortNear(y)?.to, "guard", "el vigía no se da por alcanzable");
    const s = {
      sia: { mode: "fuego", step: () => true },
      game: { i18n: { t: (k) => k }, audio: { tone() {}, play() {} } },
      hud: { toast() {} },
      progreso: {},
    };
    let changed = false;
    for (let i = 0; i < 40 && W.guardHere(y); i++) changed = W.stepFort(s, y, 0.02, true) || changed;
    A.equal(W.guardHere(y), null, "el vigía no cayó");
    A.equal(changed, true);
    A.ok(F.cleanedRooms(s.progreso, body.id, f).includes(y.node), "la sala limpia no se apuntó");
    A.equal(W.guardHere(y), null, "un vigía derrotado no vuelve");
    const resumed = { ...y, progresoRecord: s.progreso[body.id], fortHp: {}, fortGuard: null };
    A.equal(W.guardHere(resumed), null, "una sala limpia no debe regenerar su dron tras cargar la partida");
  });

  check("Fortaleza interior: la puerta se anima sin código y queda sellada hasta limpiar la sala", () => {
    const {sys,body}=forts(1,901)[0], def=P.makeFortress(body,sys.seed),
      room=def.rooms.find(id=>def.nodes[id].doors.length),
      y=new YardVisit(def,{},null,null,[],null,body,{});
    y.stage="walk"; y.node=room; y.eva.x=def.nodes[room].doors[0].x; y.doorFlash=0;
    const door=def.nodes[room].doors[0];
    A.ok(W.guardHere(y),"la sala de combate no despertó");
    y.step(0,0,false,true,{yard:y,game:{audio:{play(){}},touch:{setActive(){}}}});
    A.equal(y.node,room,"la puerta dejó abandonar una sala en combate");
    const cleared=F.markInside({},body.id,{room}); y.progresoRecord=cleared[body.id];
    y.step(0,0,false,true,{yard:y,game:{audio:{play(){}},touch:{setActive(){}}}});
    A.equal(y.node,door.to,"la puerta no se abrió al limpiar la sala");
  });
};
