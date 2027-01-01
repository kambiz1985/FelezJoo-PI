/* Low-batt beep bursts aligned by frame index (14 TX pulses per frame). */
const fs=require('fs'),path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require('./felezsim.js');
function loadEep(){const e=new Uint8Array(1024).fill(255);
 for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)e[a+i]=parseInt(l.substr(9+2*i,2),16);}return e;}
const base=loadEep();
const symf=path.join(__dirname,'symbols_fw.json');
function run(hex,sym,label){
 const s=new FelezSim({hex,symbols:sym,eeprom:base.slice(),skipDataSeed:true});
 Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:10.0});
 const ev=[];
 for(const a of [0xB0,0xB3]){const h=s.cpu.writeHooks[a];
   s.cpu.writeHooks[a]=(v,o,addr,m)=>{ev.push([s.cpu.cycles,a,v&0xff]); return h?h(v,o,addr,m):undefined;};}
 for(let t=0;t<30000;t+=50)s.advance(50);
 const rises=s.pb2Events.filter(e=>e.level===1).map(e=>e.cycle);
 const frameIdx=c=>{let n=0;for(const r of rises){if(r<=c)n++;else break;}return Math.floor(n/14);};
 const bursts=[]; let inBurst=false;
 for(const e of ev){ if(e[1]===0xB0&&e[2]===131&&!inBurst){bursts.push(e[0]); inBurst=true;}
  if(e[1]===0xB0&&e[2]===0)inBurst=false; }
 console.log(label,'bursts:',bursts.length);
 bursts.slice(0,6).forEach((b,i)=>console.log(' #'+i,'t='+(b/20000).toFixed(1),'frame~'+frameIdx(b),
   i?('periodMs='+((b-bursts[i-1])/20000).toFixed(1)):''));
 // per-frame mute writes in a normal (non-burst) second
 const w=ev.filter(e=>e[0]>20000000&&e[0]<21000000&&e[1]===0xB0);
 console.log(label,'B0 writes in 1000-1050s window:',w.length, w.map(e=>(e[0]/20000).toFixed(1)+':'+e[2]).join(' ').slice(0,200));
}
run(X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json','ORACLE');
run(path.join(__dirname,'../hex/x3_335_clone_final.hex'),symf,'CLONE');
