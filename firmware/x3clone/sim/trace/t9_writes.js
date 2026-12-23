'use strict';
/* Step 2: every write to 0x0543 for 2 full cycles: (pc, phase, old, new). */
const fs=require('fs'), path=require('path');
const {FelezSim}=require('/workspace/project/firmware/x3clone/sim/felezsim.js');
const HERE='/workspace/project/firmware/x3clone/sim', X3=path.join(HERE,'..','x3_reference');
function eep(f){const m=new Uint8Array(1024).fill(0xff);for(const l of fs.readFileSync(f,'utf8').split(/\r?\n/)){if(!l.startsWith(':'))continue;const n=parseInt(l.slice(1,3),16),a=parseInt(l.slice(3,7),16),t=parseInt(l.slice(7,9),16);if(t)continue;for(let i=0;i<n;i++)m[a+i]=parseInt(l.slice(9+2*i,11+2*i),16);}return m;}
const s=new FelezSim({hex:path.join(X3,'x3_335_firmware_full.hex'),symbols:path.join(HERE,'symbols_x3.json'),eeprom:eep(path.join(X3,'x3_335_eeprom_full.hex')),skipDataSeed:true});
s.stim.fbSatUs=10;s.stim.fbAmp=400;s.stim.fbDecay=10;s.stim.fbSign=-1;s.advance(11500);
s.stim.tgt={amp:80.3,tau:60,sign:-1};
s.advance(200);
const W=[];
s.pcWatch=new Map([
  [0x2da8>>1,(cpu)=>{const d=cpu.data; W.push({pc:'2da8(reset)',ph:d[0x61f],old:d[0x543]|(d[0x544]<<8),nw:d[30]});}],
  [0x2e0e>>1,(cpu)=>{const d=cpu.data; W.push({pc:'2e0e(acc)',ph:d[0x61f],old:d[0x543]|(d[0x544]<<8),nw:d[30]|(d[31]<<8)});}],
  [0x31ac>>1,(cpu)=>{const d=cpu.data; W.push({pc:'31ac(PRINT)',ph:d[0x61f],old:d[0x543]|(d[0x544]<<8),nw:d[30]});}]
]);
s.advance(12);
console.log('writes seen:',W.length);
for(const w of W.slice(0,26)) console.log(`  ${w.pc.padEnd(12)} ph=${String(w.ph).padStart(2)} ${w.old} -> ${w.nw}`);
const resets=W.filter(w=>w.pc.startsWith('2da8')).length, accs=W.filter(w=>w.pc.startsWith('2e0e')).length, pr=W.filter(w=>w.pc.startsWith('31ac')).length;
console.log(`counts: reset=${resets} acc=${accs} print=${pr}`);
