'use strict';
/* Step 1 (pointer-resolved): full-pc watch over a short window; record the
 * instruction that changes 0x03F8. */
const fs=require('fs'), path=require('path');
const {FelezSim}=require('/workspace/project/firmware/x3clone/sim/felezsim.js');
const HERE='/workspace/project/firmware/x3clone/sim', X3=path.join(HERE,'..','x3_reference');
function eep(f){const m=new Uint8Array(1024).fill(0xff);for(const l of fs.readFileSync(f,'utf8').split(/\r?\n/)){if(!l.startsWith(':'))continue;const n=parseInt(l.slice(1,3),16),a=parseInt(l.slice(3,7),16),t=parseInt(l.slice(7,9),16);if(t)continue;for(let i=0;i<n;i++)m[a+i]=parseInt(l.slice(9+2*i,11+2*i),16);}return m;}
function mk(){const s=new FelezSim({hex:path.join(X3,'x3_335_firmware_full.hex'),symbols:path.join(HERE,'symbols_x3.json'),eeprom:eep(path.join(X3,'x3_335_eeprom_full.hex')),skipDataSeed:true});
  s.stim.fbSatUs=10;s.stim.fbAmp=400;s.stim.fbDecay=10;s.stim.fbSign=-1;s.advance(11500);return s;}
const s=mk();                          // NO target yet
const CELL0=0x3f8;
console.log('0x543 before target =',s.cpu.data[CELL0]);
const CELL=0x543;
const prev={v:s.cpu.data[CELL],pc:null};
const events=[];
const m=new Map();
for(let pc=0;pc<0x4000;pc++){
  m.set(pc,(cpu)=>{
    const v=cpu.data[CELL];
    if(v!==prev.v){ events.push({pc:prev.pc,cpuPc:cpu.pc,from:prev.v,to:v,cyc:cpu.cycles}); prev.v=v; }
    prev.pc=cpu.pc;
  });
}
s.pcWatch=m;
s.stim.tgt={amp:80.3,tau:60,sign:-1};  // target appears now
s.advance(600);                       // ~120 frames from onset
console.log('l1 =',JSON.stringify(s.lcdText()[0]),' 0x543 =',s.cpu.data[CELL]);
console.log('changes to 0x543:',events.length);
for(const e of events.slice(0,8)) console.log(`   prevPc=0x${(e.pc*2).toString(16)} (word 0x${e.pc.toString(16)}) ${e.from} -> ${e.to}`);
