'use strict';
/* Step 3: out-of-sample ID prediction at tau 45/120.
 * Step 4: address watch on 0x062B (FE value) -> name its writer. */
const fs=require('fs'), path=require('path');
const {FelezSim}=require('/workspace/project/firmware/x3clone/sim/felezsim.js');
const HERE='/workspace/project/firmware/x3clone/sim', X3=path.join(HERE,'..','x3_reference');
function eep(f){const m=new Uint8Array(1024).fill(0xff);for(const l of fs.readFileSync(f,'utf8').split(/\r?\n/)){if(!l.startsWith(':'))continue;const n=parseInt(l.slice(1,3),16),a=parseInt(l.slice(3,7),16),t=parseInt(l.slice(7,9),16);if(t)continue;for(let i=0;i<n;i++)m[a+i]=parseInt(l.slice(9+2*i,11+2*i),16);}return m;}
function mk(){const s=new FelezSim({hex:path.join(X3,'x3_335_firmware_full.hex'),symbols:path.join(HERE,'symbols_x3.json'),eeprom:eep(path.join(X3,'x3_335_eeprom_full.hex')),skipDataSeed:true});
  s.stim.fbSatUs=10;s.stim.fbAmp=400;s.stim.fbDecay=10;s.stim.fbSign=-1;s.advance(11500);return s;}
{ const s=mk(); let n=0; s.pcWatch=new Map([[0x23ab,()=>{n++;}]]); s.advance(500);
  console.log('GATE =',n,n>0?'PASS':'FAIL'); if(!n) process.exit(1); }

console.log('--- out-of-sample ID = trunc(100*A/B) ---');
for(const tau of [45,120]){
  const s=mk(); s.stim.tgt={amp:80.3,tau,sign:-1};
  s.advance(300);
  let A=0,B=0;
  s.pcWatch=new Map([[0x3118>>1,(cpu)=>{const d=cpu.data;
    const Y=(d[29]<<8)|d[28];
    A=d[(Y-0x166)&0xffff]|(d[(Y-0x165)&0xffff]<<8);
    B=d[(Y-0x168)&0xffff]|(d[(Y-0x167)&0xffff]<<8);}]]);
  for(let i=0;i<4;i++) s.advance(100);
  const m=s.lcdText()[0].match(/ID:(\d+)/); const id=m?+m[1]:null;
  const pred=B?Math.trunc(100*A/B):null;
  console.log(`  tau${tau}: A=${A} B=${B} pred=${pred} printed=${id} match=${pred===id}`);
}

console.log('--- FE value 0x062B writer ---');
{
  const s=mk(); s.stim.tgt={amp:80.3,tau:60,sign:-1};
  s.advance(300);
  const d0=s.cpu.data; let p=d0[0x62b]|(d0[0x62c]<<8);
  const ev=[]; let prevPc=null;
  const m=new Map();
  for(let pc=0;pc<0x4000;pc++) m.set(pc,(cpu)=>{
    const d=cpu.data; const v=d[0x62b]|(d[0x62c]<<8);
    if(v!==p){ev.push({pc:prevPc*2,old:p,nw:v,ph:d[0x61f]}); p=v;}
    if(cpu.pc===0x31ac>>1) ev.push({pc:'PRINT',val:d[30]});
    prevPc=cpu.pc;
  });
  s.pcWatch=m;
  s.advance(600);
  console.log('  l1 =',JSON.stringify(s.lcdText()[0]));
  const seen=new Set();
  for(const e of ev){if(e.pc==='PRINT'){console.log('  PRINT val=',e.val);continue;}
    const k='0x'+e.pc.toString(16); if(seen.has(k))continue; seen.add(k);
    console.log(`  0x062B writer pc=0x${e.pc.toString(16)} ${e.old}->${e.nw} ph=${e.ph}`);}
}
