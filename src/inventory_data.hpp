#pragma once
// Legacy native IDs0..17 stay fixed. Vesperita from original1.6.14 appends as18.
// Catalogue IDs are NOT tile IDs: new cave tile16 remains unsupported here.
namespace vy::items {
struct Definition {const char*id;const char*es;const char*en;int category;const char*color;const char*desc_es;const char*desc_en;};
inline constexpr Definition catalog[]={
{"shrikeModule","MÓDULO ALCAUDÓN","ALCAUDÓN MODULE",2,"#eab37e","AC-01 plegado. En la cabina de Alondra elige Instalar: incluye 18 disparos láser y 3 misiles.","Folded AC-01. Choose Install aboard Alondra. Includes 18 laser rounds and 3 missiles."},
{"reactorCore","NÚCLEO RI-01","RI-01 CORE",2,"#eca56b","Pieza del reactor interestelar. A bordo de Alondra, selecciónala y elige Instalar.","Interstellar reactor component. Aboard Alondra, select it and choose Install."},
{"termoxita","TERMOXITA","THERMOXITE",1,"#ee5750","Cristal de planetas calientes. ORBE vende 20 por 10 créditos y canjea 4 por 1 CR. Recarga el RI-01 desde Sistemas.","Crystal from hot planets. ORBE sells 20 for 10 credits and trades 4 per CR. Recharge the RI-01 in Systems."},
{"scrap","CHATARRA","SCRAP",2,"#d6ad79","Restos de patrullas y guardianes. ORBE da 1 crédito por pieza.","Patrol and guardian scrap. ORBE pays 1 credit per piece."},
{"iolite","ESQUIRLA DE IOLITA","IOLITE SHARD",1,"#bd70ec","Se usa en A-01. ORBE cambia 3 esquirlas por 1 crédito. Busca las vetas ricas en los yermos.","Tender at A-01. Trade 3 shards for 1 credit at ORBE. Look for rich outcrops on wasteland planets."},
{"habkit","MALETÍN N-01","N-01 FIELD KIT",2,"#e1c6a1","Un puesto por mundo. Usa Montar en la superficie.","One outpost per world. Deploy on the surface."},
{"dirt","TIERRA","SOIL",0,"#8a6a44","Sustrato fertil y sedimentos.","Fertile soil and planetary sediments."},
{"stone","PIEDRA","STONE",1,"#9aa3b0","Roca solida para construccion.","Standard rock for construction."},
{"wood","MADERA","WOOD",0,"#b5813f","Troncos de arboles alienigenas.","Lumber harvested from alien flora."},
{"fiber","FIBRA","FIBRE",0,"#8fbf6a","Materia vegetal flexible.","Pliable organic planetary fiber."},
{"crystal","CRISTAL","CRYSTAL",1,"#b58ad8","Mineral resonante de energia.","Energy-resonant crystal mineral."},
{"seeds","SEMILLAS","SEEDS",0,"#a8d878","Planta arboles en terreno fertil.","Plantable seeds for new trees."},
{"copper","COBRE","COPPER",1,"#d97443","1 por enemigo. En ORBE: compra 1 por 1 CR; vende 2 por 1 CR. Para el AC-01 y el casco.","1 per enemy. At ORBE: buy 1 for 1 CR; sell 2 for 1 CR. Used for the AC-01 and hull."},
{"iron","HIERRO","IRON",1,"#b8bcc7","1 por enemigo. En ORBE: compra 1 por 2 CR; vende 1 por 1 CR. Para el AC-01 y el casco.","1 per enemy. At ORBE: buy 1 for 2 CR; sell 1 for 1 CR. Used for the AC-01 and hull."},
{"gold","ORO","GOLD",1,"#ffd54f","Metal superconductor valioso. En ORBE: vende 1 por 1 CR.","Valuable superconducting metal. At ORBE: sell 1 for 1 CR."},
{"alloy","ALEACION","ALLOY",2,"#7ee7ef","Compuesto aeroespacial resistente.","Advanced aerospace composite."},
{"fuel","COMBUSTIBLE","FUEL CELL",2,"#ff9f43","Celula de plasma para propulsion.","Plasma power cell for thrusters."},
{"bio","BIOMASA","BIOMASS",0,"#78d669","Muestra organica del ecosistema.","Harvested alien bio-samples."},
{"vesperita","VESPERITA","VESPERITE",1,"#50c5b3","Geoda rara de las paredes de cuevas profundas. ORBE canjea 4 unidades por 1 CR.","Rare geode found in deep cave walls. ORBE trades 4 units for 1 CR."},
};
inline constexpr const char* patterns[19][12]={
{"      4441","    44331","  423211 24"," 1243334421","1224334421","134443211"," 222321","  11","","","",""},
{"   222222","  24343431"," 1132323211"," 4323232341"," 1132323211","  12323221","   111111","","","","",""},
{"   44","  4333","  34231 4","  32231 34","  32231342","  13233321","   122221","    1111","","","",""},
{"  411  43"," 44431 43","1432334311","132 132321"," 233332134"," 12123111","  111  4","","","","",""},
{"      34","     342  3"," 43  321 34"," 343 321342","  43232421","   321421","   132211","    1111","","","",""},
{"    1441","   11  11","  433434334"," 4334343341"," 3232222321"," 1114111411"," 3232222321"," 1111111111","","","",""},
{"   433","  33322","  32134"," 1222211","122232221","1222222121","1112111121"," 11111111","","","",""},
{"     333","   334443","  33233321"," 332223321","32222232111"," 2222132111","  11111111","","","","",""},
{"      3321","    3324211","  332432211"," 323232211","122312211","13432111","1243211"," 12111","","","",""},
{"   4     3","  34   33","   32 322"," 4 32123  4","  32222133","   223233","    3322","    122","   122","","",""},
{"      4","     432","  4 43221"," 43243221"," 32243221"," 12232211"," 1223221","  12221","   121","","",""},
{"       34","   3  432","  432 321"," 3221 11","  11    34","    34 322","   432 21","   211","","","",""},
{"    3333","  33344432"," 3322222211","  1111111","   333322"," 332222211","  1111111","","","","",""},
{"  344444"," 33222211"," 1111111","    344444","   33222211","   1111111","","","","","",""},
{"    343","   43221","  1111111"," 333  333","43221 43221","11111111111","","","","","",""},
{"   444444","  43333321"," 112222211","   444444","  33333221"," 11111111","","","","","",""},
{"   3333","  122221","  143321","  143321","  133321","  123321","  122221","  111111","","","",""},
{"    3444","  343223"," 4332231","3224331","123331"," 131"," 11","","","","",""},
{"    4","   43","  432"," 4321"," 321  43"," 121 432","  211321","   1111","","","",""},
};
inline constexpr const char* palettes[19][4]={
{"#273c48","#6a8189","#e3a56f","#d3e0c9"},
{"#32424e","#a56649","#e5a468","#b4e4d2"},
{"#762c42","#aa3c4d","#ef6354","#ffd397"},
{"#334048","#807767","#bc9d74","#f3d9a5"},
{"#4c2868","#8345ad","#b963e7","#f2c3ff"},
{"#354344","#a2987d","#e59a55","#eee0bb"},
{"#514d37","#97714d","#94a355","#c3c579"},
{"#484f61","#7a8998","#a8b8b6","#dee2d1"},
{"#5f4436","#956843","#c59960","#edce90"},
{"#425f4d","#67875a","#a3b678","#d4cd94"},
{"#58476f","#82689b","#baa0c7","#ead5e5"},
{"#5b563c","#8d8550","#b5ae6f","#ded197"},
{"#744737","#ad6949","#d7936b","#f0b98a"},
{"#535e6d","#8995a3","#bec5c8","#e3e3d5"},
{"#876333","#b9934c","#e2ba62","#f7df99"},
{"#44626b","#5d8f99","#89c1bf","#c3ded2"},
{"#6e5348","#99704b","#de9958","#f6cf8d"},
{"#466949","#719055","#99ba71","#c9d48c"},
{"#17343a","#28716f","#50c5b3","#fff0bd"},
};
inline constexpr int COUNT=sizeof(catalog)/sizeof(catalog[0]);
inline constexpr int VESPERITA=18;
static_assert(COUNT==19);
}
