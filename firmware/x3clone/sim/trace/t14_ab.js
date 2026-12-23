'use strict';
/* Read Z (r31:r30) BEFORE the loads at 0x30c8 and 0x30e0, and the u16 there. */
const fs=require('fs'), path=require('path');
const {FelezSim}=require('/workspace/project/firmware/x3clone/sim/felezsim.js');
const HERE='/workspace/project/firmware/x3clone/sim', X3=path.join(HERE,'..','x3_reference');
function eep(f){const m=new Uint8Array(1024).fill(0xff);for(const l of fs.readFileSync(f,'utf8').split(/\r?\n/)){if(!l.startsWith(':'))continue;const n=parseInt(l.slice(1,3),16),a=parseInt(l.slice(3,7),16),t=parseInt(l.slice(7,9),16);if(t)continue;for(let i=0;i<n;i++)m[a+i]=parseInt(l.slice(9+2*i,11+2*i),16);}return m;}
for(const tau of [20,35,60,90,300]){
  const s=new FelezSim({hex:path.join(X3,'x3_335_firmware_full.hex'),symbols:path.join(HERE,'symbols_x3.json'),eeprom:eep(path.join(X3,'x3_335_eeprom_full.hex')),skipDataSeed:true});
  s.stim.fbSatUs=10;s.stim.fbAmp=400;s.stim.fbDecay=10;s.stim.fbSign=-1;s.advance(11500);
  s.stim.tgt={amp:80.3,tau,sign:-1};
  s.advance(300);
  const R={};
  s.pcWatch=new Map([
    [0x30ce>>1,(cpu)=>{const d=cpu.data; const Z=(d[31]<<8)|d[30];
      R.Aaddr=Z; R.A=d[Z]|(d[Z+1]<<8); R.Y=(d[29]<<8)|d[28];}],
    [0x30e6>>1,(cpu)=>{const d=cpu.data; const Z=(d[31]<<8)|d[30];
      R.Baddr=Z; R.B=d[Z]|(d[Z+1]<<8);}]
  ]);
  for(let i=0;i<4;i++) s.advance(100);
  const m=s.lcdText()[0].match(/ID:(\d+)/); const id=m?+m[1]:null;
  const pred=(R.B?Math.trunc(100*R.A/R.B):null);
  console.log(`tau${String(tau).padEnd(4)} ID=${String(id).padEnd(3)} A=@0x${(R.Aaddr||0).toString(16)}=${String(R.A).padEnd(5)} B=@0x${(R.Baddr||0).toString(16)}=${String(R.B).padEnd(5)} 100A/B=${pred} match=${pred===id}`);
}
