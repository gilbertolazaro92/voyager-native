// Build-time only: original static layers/UI and small actor pose sprites.
// Film motion, timing, crossfades, weather and compositing execute in C++.
const fs=require('fs'),path=require('path'),vm=require('vm'),zlib=require('zlib');
const {createCanvas,Image}=require('@napi-rs/canvas');
const B=path.resolve(__dirname,'..'),root=path.resolve(process.argv[2]||path.join(B,'reference/original-1.6.7'));
const ctx=vm.createContext({console,Image,document:{createElement(){return createCanvas(1,1)},getElementById(){return null}}});
const cache=new Map();function load(file){file=path.resolve(file);if(cache.has(file))return cache.get(file);let s=fs.readFileSync(file,'utf8');
 if(file.endsWith('/intro_land.js'))s+='\nexport {grades,starts,ground,skyPlate,terrain};';
 if(file.endsWith('/intro_film.js'))s+='\nexport {intertitle,passModel};';
 if(file.endsWith('/intro_type.js'))s+='\nexport {glyph};';
 if(file.endsWith('/flight_console.js'))s+='\nexport {model};';
 if(file.endsWith('/intro_score.js'))s+='\nexport {patches,envelope};';
 const m=new vm.SourceTextModule(s,{context:ctx,identifier:file});cache.set(file,m);return m;}
const images=[],names={},meta={};
function im(name,c,crop=false){let x=0,y=0,w=c.width,h=c.height;let data=c.getContext('2d').getImageData(0,0,w,h).data;
 if(crop){let l=w,t=h,r=-1,b=-1;for(let j=0;j<h;j++)for(let i=0;i<w;i++)if(data[(j*w+i)*4+3]){l=Math.min(l,i);t=Math.min(t,j);r=Math.max(r,i);b=Math.max(b,j);}if(r<0){l=t=0;r=b=0;}const n=createCanvas(r-l+1,b-t+1);n.getContext('2d').drawImage(c,-l,-t);c=n;x=l;y=t;w=c.width;h=c.height;data=c.getContext('2d').getImageData(0,0,w,h).data;}
 const id=images.length;names[name]=id;images.push({name,x,y,w,h,data:Buffer.from(data)});return id;}
function canvas(w=480,h=270){const c=createCanvas(w,h);c.getContext('2d').imageSmoothingEnabled=false;return c;}
(async()=>{const M={};for(const n of ['saves','slots_ui','intro_state','assets','intro_land','intro_film','intro_cabin','intro_score','intro_type','flight_console','title_signal','scene_title','land_flora','prairie_art','eva_model','wheel_art','supply_art','selene_art','celestial','texts']){const m=await load(path.join(root,'src/game/'+n+'.js'));if(m.status==='unlinked')await m.link((s,r)=>load(path.resolve(path.dirname(r.identifier),s)));if(m.status==='linked')await m.evaluate();M[n]=m.namespace;}
 const art=require('child_process').execFileSync('python3',['-c',"import sys,json;sys.path.insert(0,sys.argv[1]);import art;print(json.dumps(art.build_assets()))",root],{maxBuffer:8*1024*1024});fs.writeFileSync(path.join(B,'reference/startup-art.json'),art);
 M.assets.installAssets(JSON.parse(art));M.assets.logoCanvas();await new Promise(r=>setTimeout(r,100));if(!M.assets.logoReady())throw Error('Logo not ready');
 const film=new M.intro_land.FilmLand();film.resize(480,270);const fw=film.w;meta.fw=fw;
 for(let id=0;id<4;id++){const p=film.plate(id);im('sky'+id,p.sky);im('ground'+id,p.ground);p.bands.forEach((b,k)=>{im(`band${id}_${k}`,b.img);});}
 meta.grades=M.intro_land.grades;meta.bottoms=[0,1,2,3].map(id=>film.plate(id).bands.map(b=>b.col));
 const oak=M.land_flora.plantShape(film.oak,'PRAIRIE');im('oak',oak.m.img);im('oakWind',oak.m.wind||oak.m.img);meta.oak={x:oak.x0,y:oak.y0,w:oak.W,h:oak.H};
 im('relay',M.selene_art.station());im('host',M.celestial.discFor({kind:'planeta',seed:178249,tint:'#b99983',rings:true,ringTilt:-.29}));
 // Actors only: cropped transparent sprites, never full-screen film frames.
 for(let i=0;i<=390;i++){const t=i/30;for(let j=0;j<2;j++){const rise=M.intro_land.ease(8+j*.24,10.5+j*.25,t);const c=canvas(70,70);M.prairie_art.velaria(c.getContext('2d'),{fold:1-rise,clock:t,phase:j,dir:j?1:-1,mode:rise>.08?'planeo':'posada'},35,35);im(`bird${j}_${i}`,c,true);}}
 for(let i=0;i<=150;i++){const u=i/30,t=12+u,c=canvas(160,120),dc=c.getContext('2d');M.eva_model.SpriteEVA.draw(dc,80,90,{time:t,phase:u*4,walk:.22,tool:.55,direction:1,scale:.58});im('mesaEva'+i,c,true);
 const x=Math.round(fw*.79-u*1.4),ex=Math.round(fw*.58+u*1.5),y=M.intro_land.ground(x+Math.round(11+u*2.1),1)-16,ey=M.intro_land.ground(ex+Math.round(11+u*2.1),1),ang=Math.atan2(ey-24-(y-10),ex-x),a=-1.02+Math.atan2(Math.sin(ang+1.02),Math.cos(ang+1.02))*M.intro_land.ease(0,2.35,u);
 const w=canvas(120,100);M.wheel_art.wheelArt(w.getContext('2d'),60,60,{facing:-1,state:u>1.8?'aviso':'patrulla',spin:u*.9,blink:0},Math.cos(a),Math.sin(a));im('wheel'+i,w,true);
 const f=M.intro_land.ease(.15,3.2,u),hab=canvas(fw,224),hc=hab.getContext('2d'),d=Math.round(11+u*2.1),hx=Math.round(fw*.78-d*.28),at=x=>M.intro_land.ground(x+d,2),hy=at(hx)-8,hex=hx-65,hey=at(hex);
 M.supply_art.fieldHabArt(hc,{hab:{x:hx,y:hy,door:at(hx-56),feet:[-41,-25,25,42].map(k=>at(hx+k)),t:f,name:''},planet:{width:4096},time:16+u},0,0,fw,224);im('hab'+i,hab,true);
 const ec=canvas(160,120),ed=ec.getContext('2d'),pose={time:16+u,phase:(16+u)*.6,tool:1-f*.4,walk:0,crouch:.63*(1-f),direction:1,scale:.59},hand=M.eva_model.SpriteEVA.grip(80,90,pose);M.eva_model.SpriteEVA.draw(ed,80,90,pose);ed.fillStyle='#354955';ed.fillRect(Math.round(hand.x),Math.round(hand.y-3),6,4);ed.fillStyle=f>.92?'#b7e6c7':'#edaa74';ed.fillRect(Math.round(hand.x+1),Math.round(hand.y-3),4,1);im('habEva'+i,ec,true);
 }
 const projection=new M.intro_film.FilmProjection({});projection.prepare(480,270);im('shade',projection.shade);const lc=canvas(272,67);lc.getContext('2d').drawImage(M.assets.logoCanvas(),0,0);im('logo',lc);const pass=M.intro_film.passModel();im('pass',pass.im);meta.aft=pass.aft;
 const g={renderer:{width:480,height:270},i18n:{language:'es',t(k){return M.texts.MESSAGES[this.language][k]??M.texts.MESSAGES.en[k]??k}},controls:{usingPad:false},touchDetected:false,graphics:{options:{portalMotion:'full'}},version:'1.6.7',fps:30,audio:{muted:false},touch:{render(){}},canvas:{},stage:{}};
 const back=new M.flight_console.TitleBackdrop(480,270),bc=canvas();back.render(bc.getContext('2d'));im('titleSky',bc);
 meta.menuRows={};meta.cabin={};meta.credits={};
 const original=M.flight_console.model();im('shipIdle',original);
 for(let i=0;i<=32;i++)im('deploy'+i,M.title_signal.signalCard(original,{phase:'deploy',u:i/32,ac:false},false));
 im('shipOpen',M.title_signal.signalCard(original,{phase:'show',u:1,ac:true},false));for(let i=0;i<12;i++)im('glitch'+i,M.title_signal.signalCard(original,{phase:'glitch',u:i/12,ac:i<6},false));
 for(const lang of ['es','en']){g.i18n.language=lang;
  for(const phase of ['choose','ready'])for(let sel=0;sel<(phase==='choose'?3:2);sel++)for(let mute=0;mute<2;mute++){g.audio.muted=!!mute;const c=canvas(),s={game:g,index:sel,es:lang==='es'};meta.cabin[phase]=M.intro_cabin.showCabin(c.getContext('2d'),480,270,s,phase==='ready');im(`${phase}_${lang}_${sel}_${mute}`,c);}
  for(let sel=0;sel<2;sel++)for(let mute=0;mute<2;mute++){g.audio.muted=!!mute;const c=canvas(),s={game:g,index:sel,es:lang==='es',hold:0,soundWaiting:false};const F=M.intro_cabin.filmKeys(480,270,s);M.intro_cabin.drawFilmKeys(c.getContext('2d'),F,s);meta.filmKeys=F;im(`filmKeys_${lang}_${sel}_${mute}`,c,true);}
  for(const mode of ['root','play'])for(let sel=0;sel<6;sel++)for(let ac=0;ac<2;ac++)for(let saved=0;saved<(mode==='play'?2:1);saved++){
   const ids=mode==='root'?['play','seed','lang','settings','controls','credits']:['new','continue','load','export','import','back'];const keys=mode==='root'?['soloMenu','soloSeed','language','settings','controls','credits']:['newGame','continueGame','loadGame','exportGames','importGames','back'];const opts=ids.map((id,i)=>({id,label:g.i18n.t(keys[i]),...(id==='lang'?{name:g.i18n.t('language'),value:lang.toUpperCase()}:{}),disabled:id==='continue'&&!saved}));
   const c=canvas(),dc=c.getContext('2d'),draw=dc.drawImage.bind(dc);dc.drawImage=(img,...a)=>{if(img.width===236&&img.height===124)return;draw(img,...a)};const s={game:g,index:sel,mode,time:0,signalTime:ac?2:0,feedback:0};meta.menuRows[mode]=M.flight_console.flightMenu(dc,s,opts);im(`menu_${mode}_${lang}_${sel}_${ac}_${saved}`,c);
  }
  for(let sel=0;sel<3;sel++){const c=canvas(),s={game:g,creditsFocus:sel,creditsRects:{},syncContactLink(){}};M.scene_title.TitleScene.prototype.renderCreditsPanel.call(s,c.getContext('2d'),480,270);meta.credits=s.creditsRects;im(`credits_${lang}_${sel}`,c);}
  const c=canvas(),s={game:g};M.scene_title.TitleScene.prototype.renderControlsPanel.call(s,c.getContext('2d'),480,270);meta.helpBack=s.helpBack;im('controls_'+lang,c);
 }
 const golden=[];
 for(const mark of ['', 'done','pending:es','pending:en','bad'])for(const lang of ['', 'es','en','bad'])for(const has of [false,true]){const o=new M.intro_state.FirstOpening({getItem(k){return k==='voyager.presentation.v1'?mark:lang}});golden.push(['gate',mark||'_',lang||'_',+has,o.gate({hasAny(){return has},cross:false})].join(' '));}
 for(const t of [-1,0,.999,1,1.5,1.999,2,3.999,4,4.124,4.125,4.249,4.25,24.99,25,26,28,28.25,100]){const a=M.title_signal.titleSignal(t);golden.push(['signal',t,['idle','deploy','show','glitch'].indexOf(a.phase),a.u,+a.ac].join(' '));}
 fs.writeFileSync(path.join(B,'reference/startup-golden.txt'),golden.join('\n')+'\n');
 const policy=[];
 for(const stamps of [[-1,-1,-1,-1],[10,20,5,-1],[20,20,5,20],[1,2,3,4],[9,2,3,4],[-1,-1,-1,17],[0,0,0,0]]){const slots=stamps.slice(0,3).map((ts,id)=>ts<0?null:{ts,id}),auto=stamps[3]<0?null:{ts:stamps[3],id:3};const obj={slots,cross:null,imports:[],autoRecord(){return auto},get(i){return slots[i]||null},latest:M.saves.SaveSystem.prototype.latest};const r=M.saves.SaveSystem.prototype.resumeRecord.call(obj);policy.push([...stamps,r?r.id:-1].join(' '));}
 fs.writeFileSync(path.join(B,'reference/save-policy-golden.txt'),policy.join('\n')+'\n');
 const labelKeys=['saveGame','loadGame','slot','empty','back','deleteSlot','localBank','importBank','autoSlot','hintSlots','hintSlotsLoad','cancel','askErase','eraseWhich','overwriteTitle','overwriteAsk','overwrite','overwriteHint','noStorage','noSaves'];meta.slotMessages={};
 for(const lang of ['es','en']){g.i18n.language=lang;meta.slotMessages[lang]={};for(const key of labelKeys)meta.slotMessages[lang][key]=g.i18n.t(key);const c=canvas();new M.flight_console.TitleBackdrop(480,270).render(c.getContext('2d'));const empty={thumbOf(){return null},get(){return null},autoRecord(){return null},isEmpty(){return true},available:true};M.slots_ui.renderSlotPicker(c.getContext('2d'),480,270,empty,0,g.i18n,'save',g.i18n.t('saveGame'),false,true,'');fs.writeFileSync(path.join(B,'qa',`original-slots-save-empty-${lang}.png`),c.toBuffer('image/png'));const ci=canvas();new M.flight_console.TitleBackdrop(480,270).render(ci.getContext('2d'));M.slots_ui.renderSlotPicker(ci.getContext('2d'),480,270,empty,3,g.i18n,'save',g.i18n.t('saveGame'),false,true,'');fs.writeFileSync(path.join(B,'qa',`original-slots-imported-empty-${lang}.png`),ci.toBuffer('image/png'));}
 // Exact proportional intro glyph spans and normal UI font for native text.
 meta.glyphs={};for(const ch of Array.from(new Set(' Bienvenido,viajeroAquí comienza el viaje más asombroso de tu vida:exploracombateconstruyeencuentra!Welcome,travelerThe most amazing journey of your life begins here:explorefightbuilddiscover!'))){meta.glyphs[ch]=M.intro_type.glyph(ch);}
 meta.font=M.assets.getAssets().font;meta.notes=M.intro_score.INTRO_SCORE;meta.patches=M.intro_score.patches;
 // Golden film references use the complete original compositor, not these exported layers.
 g.title={options(){return [{id:'play',label:g.i18n.t('soloMenu')},{id:'seed',label:g.i18n.t('soloSeed')},{id:'lang',name:g.i18n.t('language'),value:g.i18n.language.toUpperCase(),label:g.i18n.t('language')},{id:'settings',label:g.i18n.t('settings')},{id:'controls',label:g.i18n.t('controls')},{id:'credits',label:g.i18n.t('credits')}]}};
 g.i18n.language='es';g.audio.muted=false;const scene={game:g,es:true,index:0,hold:0,soundWaiting:false},fp=new M.intro_film.FilmProjection(scene);
 for(const t of [0,1,4,8,10,12,12.5,14,16,16.5,18,20,20.5,21,24,28,30,31,31.8]){const c=canvas();fp.render(c.getContext('2d'),480,270,t);fs.writeFileSync(path.join(B,'qa',`original-intro-${t}.png`),c.toBuffer('image/png'));}
 for(const lang of ['es','en']){g.i18n.language=lang;g.audio.muted=false;for(const t of [0,1.5,2.5,4.15]){const c=canvas(),dc=c.getContext('2d');new M.flight_console.TitleBackdrop(480,270).render(dc);M.flight_console.flightMenu(dc,{game:g,index:0,mode:'root',time:t,signalTime:t,feedback:0},g.title.options());fs.writeFileSync(path.join(B,'qa',`original-title-${lang}-${t}.png`),c.toBuffer('image/png'));}
 const c=canvas();M.intro_cabin.showCabin(c.getContext('2d'),480,270,{game:g,index:0,es:lang==='es'},false);fs.writeFileSync(path.join(B,'qa',`original-choose-${lang}.png`),c.toBuffer('image/png'));}
 function u(n){const b=Buffer.alloc(4);b.writeUInt32LE(n);return b;}const pack=[Buffer.from('VYP2'),u(images.length)];for(const a of images){const b=zlib.deflateSync(a.data,{level:9});pack.push(u(a.w),u(a.h),u(b.length),b);}fs.writeFileSync(path.join(B,'assets/startup.vyp'),Buffer.concat(pack));
 meta.images=images.map(({data,...a})=>a);meta.names=names;fs.writeFileSync(path.join(B,'reference/startup.json'),JSON.stringify(meta));console.log('Startup exported:',images.length,'small actor sprites / static layers; film internal width',fw);
})().catch(e=>{console.error(e);process.exit(1)});
