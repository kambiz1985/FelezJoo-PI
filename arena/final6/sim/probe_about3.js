const fs=require('fs'),path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require('./felezsim.js');
function loadEep(){const e=new Uint8Array(1024).fill(255);
 for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)e[a+i]=parseInt(l.substr(9+2*i,2),16);}return e;}
const s=new FelezSim({hex:X+'/x3_reference/x3_335_firmware_full.hex',symbols:X+'/sim/symbols_x3.json',eeprom:loadEep(),skipDataSeed:true});
Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5});
const adv=ms=>{for(let t=0;t<ms;t+=10)s.advance(10);};
adv(14000); s.key('OK',true); adv(120); s.key('OK',false);
for(let i=0;i<40;i++){ if(s.lcdText()[1].includes('About'))break; s.key('DOWN',true); adv(200); s.key('DOWN',false); adv(300); }
s.key('RIGHT',true); adv(200); s.key('RIGHT',false);
const t0=s.cpu.cycles/20000;
console.log('RIGHT done at',t0.toFixed(0),'LCD',JSON.stringify(s.lcdText()));
let prev=s.lcdText().join('|');
for(let t=0;t<20000;t+=50){ adv(50); const cur=s.lcdText().join('|');
  if(cur!==prev){ console.log('+'+(t+50)+'ms',JSON.stringify(s.lcdText())); prev=cur; } }
