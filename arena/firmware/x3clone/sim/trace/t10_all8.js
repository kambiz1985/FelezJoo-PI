'use strict';
/* Hook ALL 8 static writers of 0x0543; find which one produces the printed ID. */
const fs=require('fs'), path=require('path');
const {FelezSim}=require('/workspace/project/firmware/x3clone/sim/felezsim.js');
const HERE='/workspace/project/firmware/x3clone/sim', X3=path.join(HERE,'..','x3_reference');
function eep(f){const m=new Uint8Array(1024).fill(0xff);for(const l of fs.readFileSync(f,'utf8').split(/\r?\n/)){if(!l.startsWith(':'))continue;const n=parseInt(l.slice(1,3),16),a=parseInt(l.slice(3,7),16),t=parseInt(l.slice(7,9),16);if(t)continue;for(let i=0;i<n;i++)m[a+i]=parseInt(l.slice(9+2*i,11+2*i),16);}return m;}
const WR=[0x094c,0x2880,0x2da8,0x2e0e,0x3c98,0x3d10,0x3d88,0x44d0];
for(const tau of [35,60,300]){
  const s=new FelezSim({hex:path.join(X3,'x3_335_firmware_full.hex'),symbols:path.join(HERE,'symbols_x3.json'),eeprom:eep(path.join(X3,'x3_335_eeprom_full.hex')),skipDataSeed:true});
  s.stim.fbSatUs=10;s.stim.fbAmp=400;s.stim.fbDecay=10;s.stim.fbSign=-1;s.advance(11500);
  s.stim.tgt={amp:80.3,tau,sign:-1};
  s.advance(200);
  const W=[];
  const m=new Map();
  for(const a of WR) m.set(a>>1,(cpu)=>{const d=cpu.data;
    W.push({pc:a,old:d[0x543]|(d[0x544]<<8),nw:d[30]|(d[31]<<8)});});
  m.set(0x31ac>>1,(cpu)=>{const d=cpu.data; W.push({pc:'PRINT',old:d[0x543]|(d[0x544]<<8),nw:d[30]});});
  s.pcWatch=m;
  s.advance(12);
  const counts={}; for(const w of W) counts[w.pc]=counts[w.pc]||0, counts[w.pc]++;
  console.log(`tau${tau} l1=${JSON.stringify(s.lcdText()[0])}`);
  console.log('   writer counts:',Object.entries(counts).map(([k,v])=>`${k}:${v}`).join(' '));
  // show the last few writes before the last PRINT
  const i=W.map(w=>w.pc).lastIndexOf('PRINT');
  for(const w of W.slice(Math.max(0,i-4),i+1)) console.log(`     ${String(w.pc)}: ${w.old} -> ${w.nw}`);
}
