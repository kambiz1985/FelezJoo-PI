'use strict';
/* Pre-flight gate + the TRUE Z at the load (read before execution). */
const fs=require('fs'), path=require('path');
const {FelezSim}=require('/workspace/project/firmware/x3clone/sim/felezsim.js');
const HERE='/workspace/project/firmware/x3clone/sim', X3=path.join(HERE,'..','x3_reference');
function eep(f){const m=new Uint8Array(1024).fill(0xff);for(const l of fs.readFileSync(f,'utf8').split(/\r?\n/)){if(!l.startsWith(':'))continue;const n=parseInt(l.slice(1,3),16),a=parseInt(l.slice(3,7),16),t=parseInt(l.slice(7,9),16);if(t)continue;for(let i=0;i<n;i++)m[a+i]=parseInt(l.slice(9+2*i,11+2*i),16);}return m;}
function mk(){const s=new FelezSim({hex:path.join(X3,'x3_335_firmware_full.hex'),symbols:path.join(HERE,'symbols_x3.json'),eeprom:eep(path.join(X3,'x3_335_eeprom_full.hex')),skipDataSeed:true});
  s.stim.fbSatUs=10;s.stim.fbAmp=400;s.stim.fbDecay=10;s.stim.fbSign=-1;s.advance(11500);return s;}
/* GATE */
{ const s=mk(); let n=0; s.pcWatch=new Map([[0x23ab,()=>{n++;}]]); s.advance(500);
  console.log('GATE word 0x23ab hits =',n,n>0?'PASS':'FAIL'); if(!n) process.exit(1); }
for(const tau of [35,60,300]){
  const s=mk(); s.stim.tgt={amp:80.3,tau,sign:-1};
  const obs=[];
  s.pcWatch=new Map([[0x319e>>1,(cpu)=>{const d=cpu.data;
    obs.push({Z:(d[31]<<8)|d[30], atZ:d[((d[31]<<8)|d[30])&0xffff], Y:(d[29]<<8)|d[28]});}]]);
  for(let i=0;i<6;i++) s.advance(100);
  const u=[...new Set(obs.map(o=>'Z=0x'+o.Z.toString(16)+' byte='+o.atZ+' Y=0x'+o.Y.toString(16)))];
  console.log(`tau${tau} l1=${JSON.stringify(s.lcdText()[0])} -> ${u.slice(0,3).join(' | ')}`);
}
