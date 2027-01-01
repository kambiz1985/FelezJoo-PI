'use strict';
/* Find base of the Y+0x3A table at runtime, then watch it for writes. */
const fs=require('fs'), path=require('path');
const {FelezSim}=require('/workspace/project/firmware/x3clone/sim/felezsim.js');
const HERE='/workspace/project/firmware/x3clone/sim', X3=path.join(HERE,'..','x3_reference');
function eep(f){const m=new Uint8Array(1024).fill(0xff);for(const l of fs.readFileSync(f,'utf8').split(/\r?\n/)){if(!l.startsWith(':'))continue;const n=parseInt(l.slice(1,3),16),a=parseInt(l.slice(3,7),16),t=parseInt(l.slice(7,9),16);if(t)continue;for(let i=0;i<n;i++)m[a+i]=parseInt(l.slice(9+2*i,11+2*i),16);}return m;}
const s=new FelezSim({hex:path.join(X3,'x3_335_firmware_full.hex'),symbols:path.join(HERE,'symbols_x3.json'),eeprom:eep(path.join(X3,'x3_335_eeprom_full.hex')),skipDataSeed:true});
s.stim.fbSatUs=10;s.stim.fbAmp=400;s.stim.fbDecay=10;s.stim.fbSign=-1;s.advance(11500);
s.stim.tgt={amp:80.3,tau:60,sign:-1};
s.advance(300);
let base=null, Y=null;
s.pcWatch=new Map([[0x40d6>>1,(cpu)=>{const d=cpu.data; base=(d[27]<<8)|d[26]; Y=(d[29]<<8)|d[28];}]]);
s.advance(20);
console.log('Y+0x3A table base = 0x'+(base||0).toString(16),' Y=0x'+(Y||0).toString(16),
            ' (base-Y = 0x'+((base-Y)||0).toString(16)+')');
if(!base){console.log('NO BASE');process.exit(0);}
const lo=base, hi=base+2*30;
const snap=new Uint8Array(hi-lo+1);
for(let a=lo;a<=hi;a++) snap[a-lo]=s.cpu.data[a];
const ev=[]; let prevPc=null;
const m=new Map();
for(let pc=0;pc<0x4000;pc++) m.set(pc,(cpu)=>{
  const d=cpu.data;
  for(let a=lo;a<=hi;a++) if(d[a]!==snap[a-lo]){ev.push({pc:prevPc*2,addr:a,old:snap[a-lo],nw:d[a]}); snap[a-lo]=d[a];}
  prevPc=cpu.pc;
});
s.pcWatch=m;
s.advance(400);
const byPc={}; for(const e of ev) byPc['0x'+e.pc.toString(16)]=(byPc['0x'+e.pc.toString(16)]||0)+1;
console.log('writes:',ev.length,'writers:',JSON.stringify(byPc));
for(const e of ev.slice(0,10)) console.log(`  pc=0x${e.pc.toString(16)} @0x${e.addr.toString(16)} ${e.old}->${e.nw}`);
