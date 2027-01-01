'use strict';
/* Step 2: hook every `call 0x4b68` site, capture column (r24) and the value
 * pushed (r31:r30), so the ID/FE print sites can be identified by column. */
const fs=require('fs'), path=require('path');
const {FelezSim}=require('/workspace/project/firmware/x3clone/sim/felezsim.js');
const HERE='/workspace/project/firmware/x3clone/sim', X3=path.join(HERE,'..','x3_reference');
function eep(f){const m=new Uint8Array(1024).fill(0xff);for(const l of fs.readFileSync(f,'utf8').split(/\r?\n/)){if(!l.startsWith(':'))continue;const n=parseInt(l.slice(1,3),16),a=parseInt(l.slice(3,7),16),t=parseInt(l.slice(7,9),16);if(t)continue;for(let i=0;i<n;i++)m[a+i]=parseInt(l.slice(9+2*i,11+2*i),16);}return m;}
const SITES=[0x080a,0x0d80,0x0e74,0x13ea,0x1474,0x14ea,0x155a,0x15e2,0x1658,0x16ca,0x174c,0x17e8,0x1862,0x18d4,0x1946,0x24f2,0x31ac,0x342c,0x39c4,0x3b2e,0x3c2a,0x3cc2,0x3d3a,0x3db2,0x4298,0x456a];
function run(tau){
  const s=new FelezSim({hex:path.join(X3,'x3_335_firmware_full.hex'),symbols:path.join(HERE,'symbols_x3.json'),eeprom:eep(path.join(X3,'x3_335_eeprom_full.hex')),skipDataSeed:true});
  s.stim.fbSatUs=10;s.stim.fbAmp=400;s.stim.fbDecay=10;s.stim.fbSign=-1;s.advance(11500);
  s.stim.tgt={amp:80.3,tau,sign:-1};
  const hits=[]; s.pcWatch=new Map();
  for(const a of SITES) s.pcWatch.set(a>>1,(cpu)=>{const d=cpu.data;
    hits.push({site:'0x'+a.toString(16),col:d[24],val:d[30]|(d[31]<<8)});});
  for(let i=0;i<14;i++) s.advance(100);
  const l1=s.lcdText()[0];
  console.log(`tau${tau} l1=${JSON.stringify(l1)}`);
  const agg=new Map();
  for(const h of hits){const k=`${h.site} col=${h.col}`; const e=agg.get(k)||{n:0,v:new Set()}; e.n++; e.v.add(h.val); agg.set(k,e);}
  for(const [k,v] of [...agg].sort()) console.log(`   ${k} x${v.n} values=[${[...v.v].slice(0,6).join(',')}]`);
}
for(const tau of [35,60]) run(tau);
