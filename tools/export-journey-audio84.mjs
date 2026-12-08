// Build-time oracle/export only; the game has no JavaScript runtime.
import fs from 'node:fs';
import path from 'node:path';
import crypto from 'node:crypto';
const root=path.resolve(path.dirname(new URL(import.meta.url).pathname),'..');
const source='reference/original-1.6.11/src/core/foley_bank.js';
const text=fs.readFileSync(path.join(root,source),'utf8');
const original=await import('data:text/javascript;base64,'+Buffer.from(text).toString('base64'));
const ids=['rampMove','hatchOpen','hatchSeal','bootMetal','ignition','gearUp','gearDown','skids','dock','kitDrop','kitLatch','reserve','dry','send','receive','deny','panel','orePress'];
const out=path.join(root,'reference/journey-audio-084');
if(fs.existsSync(out))throw Error('Never overwrite an existing oracle');
fs.mkdirSync(out);
const sha=b=>crypto.createHash('sha256').update(b).digest('hex');
const files={},specs=[];
for(const id of [...ids,'turbine']){
 const pcm=original.synthFoley(id);if(!pcm)throw Error('Missing original cue '+id);
 const bytes=Buffer.alloc(pcm.length*4);pcm.forEach((v,i)=>bytes.writeFloatLE(v,i*4));
 fs.writeFileSync(path.join(out,id+'.f32le'),bytes);files[id+'.f32le']=sha(bytes);
 if(id!=='turbine')specs.push({id,family:['reserve','dry','send','receive','deny','panel'].includes(id)?7:['bootMetal'].includes(id)?5:['kitDrop','kitLatch'].includes(id)?6:3,layers:original.CUES[id].map(l=>[l.dt,l.a||0,l.b||0,l.v,l.at,l.attack,l.lo||0,l.hi||0,l.flutter||0,({sin:1,reed:2,bell:3})[l.shape]||0])});
}
const params=Buffer.from(JSON.stringify({specs,turbine:original.BEDS.turbine},null,2)+'\n');fs.writeFileSync(path.join(out,'parameters.json'),params);files['parameters.json']=sha(params);
let header='#pragma once\n#include "foley_data.hpp"\n// Original1.6.11 source-derived layers; exporter and independent PCM in reference/journey-audio-084.\nnamespace vy::expedition::audio84 {\ninline const std::vector<foley::Spec> specs={\n';
for(const s of specs)header+='{"'+s.id+'",'+s.family+',{'+s.layers.map(l=>'{'+l.join(',')+'}').join(',')+'}},\n';
header+='};\ninline constexpr double turbine[6]={'+original.BEDS.turbine.join(',')+'};\n}\n';fs.writeFileSync(path.join(root,'src/journey_audio_data.hpp'),header);
fs.writeFileSync(path.join(out,'manifest.json'),JSON.stringify({oracle:'Original1.6.11 synthFoley directly, NOT native-generated PCM',rate:original.FOLEY_RATE,encoding:'float32 little-endian mono',source:{[source]:sha(Buffer.from(text))},files},null,2)+'\n');
console.log('ORIGINAL_AUDIO84_EXPORT_PASS cues='+ids.length+' beds=1');
