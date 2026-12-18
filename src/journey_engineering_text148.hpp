#pragma once
#include <string>
namespace vy::expedition::engineering148 {
// Verbatim selected original1750 strings; riFuture deliberately not exposed (travel deferred).
inline std::string text(const std::string&key,bool en=false){
 if(key=="riLast")return en?"Last charge":"Última carga";
 if(key=="riInsufficient")return en?"Insufficient charge":"Carga insuficiente";
 if(key=="riOne")return en?"1 charge band":"1 tramo de carga";
 if(key=="riMany")return en?"{n} charge bands":"{n} tramos de carga";
 if(key=="riPer")return en?"{n} per band":"{n} por tramo";
 if(key=="riOre")return en?"Free thermoxite in pack":"Termoxita libre en mochila";
 if(key=="riLoad")return en?"Recharge":"Recargar";
 if(key=="riLoaded")return en?"Loaded: {n}. Left in pack: {r}.":"Cargados: {n}. En mochila: {r}.";
 if(key=="riFull")return en?"Reactor full. No crystals consumed.":"Reactor lleno. No se gastan cristales.";
 if(key=="riNoOre")return en?"No thermoxite in the EVA pack.":"Falta termoxita en la mochila de EVA.";
 if(key=="riMarked")return en?"Unmark thermoxite to recharge.":"Desmarca la termoxita para recargar.";
 if(key=="riAboard")return en?"Recharge only aboard Alondra.":"Recarga sólo a bordo de Alondra.";
 if(key=="riNotFitted")return en?"Install an RI-01 before recharging.":"Instala un RI-01 antes de recargar.";
 if(key=="riAtCard")return en?"Open the RI-01 in Alondra / Systems.":"Abre el RI-01 en Alondra / Sistemas.";
 if(key=="riFitted")return en?"Installed":"Instalado";
 if(key=="coreOwned")return en?"This expedition already has an RI-01.":"Ya hay un RI-01 en esta expedición.";
 if(key=="corePrice")return en?"Requires 30 iolite and 20 credits.":"Requiere 30 iolitas y 20 créditos.";
 if(key=="coreFull")return en?"Free one EVA pack slot.":"Libera un hueco en la mochila.";
 if(key=="coreAtLab")return en?"Visit the M-01 bench.":"Ve al banco de M-01.";
 if(key=="coreCabin")return en?"Install aboard Alondra.":"Instala a bordo de Alondra.";
 if(key=="corePick")return en?"Select the core in the EVA pack.":"Selecciona el núcleo en la mochila.";
 if(key=="coreUnmark")return en?"Unmark the core before installation.":"Desmarca el núcleo antes de instalar.";
 if(key=="coreReceived")return en?"RI-01 received. Install in the cabin.":"RI-01 entregado. Instala en cabina.";
 if(key=="acFitted")return en?"Alcaudon is already installed.":"Alcaudón ya está instalado.";
 if(key=="acIssued")return en?"Part already issued. Check storage.":"Pieza ya entregada. Revisa tus almacenes.";
 if(key=="acShort")return en?"Not enough credits or free metals.":"Saldo o metales libres insuficientes.";
 if(key=="acFull")return en?"Free one slot in your pack.":"Falta un hueco en la mochila.";
 if(key=="acAtBench")return en?"Approach the M-01 workbench.":"Acércate al banco de M-01.";
 if(key=="acCabin")return en?"Install in Alondra's cabin.":"Instala en la cabina de Alondra.";
 if(key=="acSelect")return en?"Select the module in your pack.":"Elige el módulo en tu mochila.";
 if(key=="acUnstar")return en?"Unstar the module first.":"Desmarca el módulo favorito.";
 if(key=="acReceived")return en?"Received. Install aboard Alondra.":"Recibido. Instala a bordo de Alondra.";
 return key;
}
}
