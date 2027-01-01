'use strict';
/* Name the writer(s) of the Y+0x3A table. 2 s watch, tau 60. */
const fs=require('fs'), path=require('path');
const {FelezSim}=require('/workspace/project/firmware/x3clone/sim/felezsim.js');
const HERE='/workspace/project/firmware/x3clone/sim', X3=path.join(HERE,'..','x3_reference');
function eep(f){const m=new Uint8Array(1024).fill(0xff);for(const l of fs.readFileSync(f,'utf8').split(/\r?\n/)){if(!l.startsWith(':'))continue;const n=parseInt(l.slice(1,3),16),a=parseInt(l.slice(3,7),16),t=parseInt(l.slice(7,9),16);if(t)continue;for(let i=0;i<n;i++)m[a+i]=parseInt(l.slice(9+2*i,11+2*i),16);}return m;}
const s=new FelezSim({hex:path.join(X3,'x3_335_firmware_full.hex'),symbols:path.join(HERE,'symbols_x3.json'),eeprom:eep(path.join(X3,'x3_335_eeprom_full.hex')),skipDataSeed:true});
s.stim.fbSatUs=10;s.stim.fbAmp=400;s.stim.fbDecay=10;s.stim.fbSign=-1;s.advance(11500);
s.stim.tgt={amp:80.3,tau:60,sign:-1};
s.advance(300);
console.log('Y = 0x'+(((s.cpu.data[29]<<8)|s.cpu.data[28])).toString(16));
const LO=0x2c1, HI=0x2fa;
const snap=new Uint8Array(HI-LO+1);
for(let a=LO;a<=HI;a++) snap[a-LO]=s.cpu.data[a];
const ev=[]; let prevPc=null;
const m=new Map();
for(let pc=0;pc<0x4000;pc++) m.set(pc,(cpu)=>{
  const d=cpu.data;
  for(let a=LO;a<=HI;a++) if(d[a]!==snap[a-LO]){ev.push({pc:prevPc*2,addr:a,old:snap[a-LO],nw:d[a],cyc:cpu.cycles}); snap[a-LO]=d[a];}
  prevPc=cpu.pc;
});
s.pcWatch=m;
s.advance(2000);
const byPc={}; for(const e of ev) byPc['0x'+e.pc.toString(16)]=(byPc['0x'+e.pc.toString(16)]||0)+1;
console.log('writes:',ev.length,'writers:',JSON.stringify(byPc));
for(const e of ev.slice(0,16)) console.log(`  pc=0x${e.pc.toString(16)} @0x${e.addr.toString(16)} ${e.old}->${e.nw}`);
console.log('table now:',Array.from({length:8},(_,i)=>s.cpu.data[LO+2*i]|(s.cpu.data[LO+2*i+1]<<8)).join(','));
