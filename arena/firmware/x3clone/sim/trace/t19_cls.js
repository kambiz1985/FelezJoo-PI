'use strict';
/* G2 held-out: does the 25..75 ID band reproduce the class at tau 45/120/200? */
const fs=require('fs'), path=require('path');
const {FelezSim}=require('/workspace/project/firmware/x3clone/sim/felezsim.js');
const {classify}=require('/workspace/project/firmware/x3clone/sim/refmodel.js');
const HERE='/workspace/project/firmware/x3clone/sim', X3=path.join(HERE,'..','x3_reference');
function eep(f){const m=new Uint8Array(1024).fill(0xff);for(const l of fs.readFileSync(f,'utf8').split(/\r?\n/)){if(!l.startsWith(':'))continue;const n=parseInt(l.slice(1,3),16),a=parseInt(l.slice(3,7),16),t=parseInt(l.slice(7,9),16);if(t)continue;for(let i=0;i<n;i++)m[a+i]=parseInt(l.slice(9+2*i,11+2*i),16);}return m;}
for(const tau of [45,120,200,50,110]){
  const s=new FelezSim({hex:path.join(X3,'x3_335_firmware_full.hex'),symbols:path.join(HERE,'symbols_x3.json'),eeprom:eep(path.join(X3,'x3_335_eeprom_full.hex')),skipDataSeed:true});
  s.stim.fbSatUs=10;s.stim.fbAmp=400;s.stim.fbDecay=10;s.stim.fbSign=-1;s.advance(11500);
  s.stim.tgt={amp:80.3,tau,sign:-1};
  for(let i=0;i<6;i++) s.advance(100);
  const l1=s.lcdText()[0];
  const m=l1.match(/ID:(\d+)/); const id=m?+m[1]:null;
  const shown=/NON-FE/.test(l1)?'NON-FE':(/FE/.test(l1)?'FE':(/FERRO/.test(l1)?'FERRO':null));
  const pred=classify(id);
  console.log(`tau${String(tau).padEnd(4)} l1=${JSON.stringify(l1)}  ID=${id} shown=${shown} predicted=${pred} ${shown===pred?'MATCH':'MISMATCH'}`);
}
