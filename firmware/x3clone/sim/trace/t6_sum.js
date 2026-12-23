'use strict';
/* Verify: 0x0543 == sum over phase 0..12 of u16 at 0x0493+2*phase */
const fs=require('fs'), path=require('path');
const {FelezSim}=require('/workspace/project/firmware/x3clone/sim/felezsim.js');
const HERE='/workspace/project/firmware/x3clone/sim', X3=path.join(HERE,'..','x3_reference');
function eep(f){const m=new Uint8Array(1024).fill(0xff);for(const l of fs.readFileSync(f,'utf8').split(/\r?\n/)){if(!l.startsWith(':'))continue;const n=parseInt(l.slice(1,3),16),a=parseInt(l.slice(3,7),16),t=parseInt(l.slice(7,9),16);if(t)continue;for(let i=0;i<n;i++)m[a+i]=parseInt(l.slice(9+2*i,11+2*i),16);}return m;}
for(const tau of [35,60,300]){
  const s=new FelezSim({hex:path.join(X3,'x3_335_firmware_full.hex'),symbols:path.join(HERE,'symbols_x3.json'),eeprom:eep(path.join(X3,'x3_335_eeprom_full.hex')),skipDataSeed:true});
  s.stim.fbSatUs=10;s.stim.fbAmp=400;s.stim.fbDecay=10;s.stim.fbSign=-1;s.advance(11500);
  s.stim.tgt={amp:80.3,tau,sign:-1};
  const rows=[];
  s.pcWatch=new Map([[0x31ac>>1,(cpu)=>{
    const d=cpu.data;
    let sum=0; for(let k=0;k<13;k++){const a=0x493+2*k; sum+=d[a]|(d[a+1]<<8);}
    rows.push({printed:d[30], cell543:d[0x543]|(d[0x544]<<8), sum13:sum, f3f8:d[0x3f8]});
  }]]);
  for(let i=0;i<6;i++) s.advance(100);
  console.log(`tau${tau} l1=${JSON.stringify(s.lcdText()[0])}`);
  for(const r of rows.slice(-2)) console.log(`   printed=${r.printed} 0x543=${r.cell543} sum13(0x493)=${r.sum13} 0x3f8=${r.f3f8}`);
}
