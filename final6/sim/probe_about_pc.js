const fs=require('fs'),path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require('./felezsim.js');
function loadEep(){const e=new Uint8Array(1024).fill(255);
 for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)e[a+i]=parseInt(l.substr(9+2*i,2),16);}return e;}
const s=new FelezSim({hex:path.join(__dirname,'../hex/x3_335_clone_final.hex'),symbols:path.join(__dirname,'symbols_fw.json'),eeprom:loadEep(),skipDataSeed:true});
Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5});
const adv=ms=>{for(let t=0;t<ms;t+=10)s.advance(10);};
adv(14000); s.key('OK',true); adv(120); s.key('OK',false);
for(let i=0;i<40;i++){ if(s.lcdText()[1].includes('About'))break; s.key('DOWN',true); adv(200); s.key('DOWN',false); adv(300); }
console.log('at',JSON.stringify(s.lcdText()));
let armed=false; const hits=[]; s.pcWatch=new Map();
const labels={0x16d6:'L340_about',0x16b8:'L339_else?',0x16bd:'L341_mstep'};
for(const [a,name] of Object.entries(labels)) s.pcWatch.set(+a,(cpu)=>{ if(armed) hits.push(name+' pc=0x'+cpu.pc.toString(16)+' r16='+cpu.data[16]+' r17='+cpu.data[17]+' PINC=0x'+cpu.data[0x26].toString(16)); });
armed=true; s.key('RIGHT',true); adv(1000); s.key('RIGHT',false); adv(500); armed=false;
console.log('hits',hits.slice(0,20));
console.log('LCD',JSON.stringify(s.lcdText()));
