'use strict';
/* Step 1: address watch on A=u16@0x3EF and B=u16@0x3F1 (full-pc trap).
 * Also dump the 13 per-phase addends (u16 @0x493+2p) at each print. */
const fs=require('fs'), path=require('path');
const {FelezSim}=require('/workspace/project/firmware/x3clone/sim/felezsim.js');
const HERE='/workspace/project/firmware/x3clone/sim', X3=path.join(HERE,'..','x3_reference');
function eep(f){const m=new Uint8Array(1024).fill(0xff);for(const l of fs.readFileSync(f,'utf8').split(/\r?\n/)){if(!l.startsWith(':'))continue;const n=parseInt(l.slice(1,3),16),a=parseInt(l.slice(3,7),16),t=parseInt(l.slice(7,9),16);if(t)continue;for(let i=0;i<n;i++)m[a+i]=parseInt(l.slice(9+2*i,11+2*i),16);}return m;}
function mk(){const s=new FelezSim({hex:path.join(X3,'x3_335_firmware_full.hex'),symbols:path.join(HERE,'symbols_x3.json'),eeprom:eep(path.join(X3,'x3_335_eeprom_full.hex')),skipDataSeed:true});
  s.stim.fbSatUs=10;s.stim.fbAmp=400;s.stim.fbDecay=10;s.stim.fbSign=-1;s.advance(11500);return s;}
{ const s=mk(); let n=0; s.pcWatch=new Map([[0x23ab,()=>{n++;}]]); s.advance(500);
  console.log('GATE word 0x23ab =',n,n>0?'PASS':'FAIL'); if(!n) process.exit(1); }

for(const tau of [35,60,300]){
  const s=mk(); s.stim.tgt={amp:80.3,tau,sign:-1};
  s.advance(300);
  const d0=s.cpu.data;
  let pA=d0[0x3ef]|(d0[0x3f0]<<8), pB=d0[0x3f1]|(d0[0x3f2]<<8);
  const ev=[]; let prevPc=null;
  const m=new Map();
  for(let pc=0;pc<0x4000;pc++) m.set(pc,(cpu)=>{
    const d=cpu.data;
    const a=d[0x3ef]|(d[0x3f0]<<8); if(a!==pA){ev.push({c:'A',pc:prevPc*2,old:pA,nw:a,ph:d[0x61f]}); pA=a;}
    const b=d[0x3f1]|(d[0x3f2]<<8); if(b!==pB){ev.push({c:'B',pc:prevPc*2,old:pB,nw:b,ph:d[0x61f]}); pB=b;}
    if(cpu.pc===0x31ac>>1){const ad=[];for(let k=0;k<13;k++){const q=0x493+2*k;ad.push(d[q]|(d[q+1]<<8));}
      ev.push({c:'PRINT',pc:0x31ac,val:d[30],A:a,B:b,addends:ad});}
    prevPc=cpu.pc;
  });
  s.pcWatch=m;
  s.advance(600);
  console.log(`\ntau${tau} l1=${JSON.stringify(s.lcdText()[0])}`);
  const pr=ev.filter(e=>e.c==='PRINT').slice(-1)[0];
  if(pr) console.log(`  PRINT A=${pr.A} B=${pr.B} ID=${pr.val} addends=[${pr.addends.join(',')}]`);
  const seen=new Set();
  for(const e of ev){const k=`${e.c}@0x${e.pc.toString(16)}`; if(seen.has(k))continue; seen.add(k);
    console.log(`  ${e.c} writer pc=0x${e.pc.toString(16)} ${e.old}->${e.nw} ph=${e.ph}`);}
}
