'use strict';
/* ID = (int)(100 * A / B) with A = u16 at Y-0x166, B = u16 at Y-0x168. Verify. */
const fs=require('fs'), path=require('path');
const {FelezSim}=require('/workspace/project/firmware/x3clone/sim/felezsim.js');
const HERE='/workspace/project/firmware/x3clone/sim', X3=path.join(HERE,'..','x3_reference');
function eep(f){const m=new Uint8Array(1024).fill(0xff);for(const l of fs.readFileSync(f,'utf8').split(/\r?\n/)){if(!l.startsWith(':'))continue;const n=parseInt(l.slice(1,3),16),a=parseInt(l.slice(3,7),16),t=parseInt(l.slice(7,9),16);if(t)continue;for(let i=0;i<n;i++)m[a+i]=parseInt(l.slice(9+2*i,11+2*i),16);}return m;}
for(const tau of [20,35,60,90,300]){
  const s=new FelezSim({hex:path.join(X3,'x3_335_firmware_full.hex'),symbols:path.join(HERE,'symbols_x3.json'),eeprom:eep(path.join(X3,'x3_335_eeprom_full.hex')),skipDataSeed:true});
  s.stim.fbSatUs=10;s.stim.fbAmp=400;s.stim.fbDecay=10;s.stim.fbSign=-1;s.advance(11500);
  s.stim.tgt={amp:80.3,tau,sign:-1};
  s.advance(300);
  const rows=[];
  s.pcWatch=new Map([[0x3118>>1,(cpu)=>{const d=cpu.data;
    const Y=(d[29]<<8)|d[28];
    const A=d[(Y-0x166)&0xffff]|(d[(Y-0x165)&0xffff]<<8);
    const B=d[(Y-0x168)&0xffff]|(d[(Y-0x167)&0xffff]<<8);
    rows.push({A,B,pred:B?Math.trunc(100*A/B):null});}]]);
  for(let i=0;i<4;i++) s.advance(100);
  const m=s.lcdText()[0].match(/ID:(\d+)/); const id=m?+m[1]:null;
  const r=rows[rows.length-1]||{};
  console.log(`tau${String(tau).padEnd(4)} ID=${String(id).padEnd(3)} A=${String(r.A).padEnd(5)} B=${String(r.B).padEnd(5)} 100*A/B=${r.pred}  match=${r.pred===id}`);
}
