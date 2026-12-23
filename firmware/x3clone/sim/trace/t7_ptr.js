'use strict';
const fs=require('fs'), path=require('path');
const {FelezSim}=require('/workspace/project/firmware/x3clone/sim/felezsim.js');
const HERE='/workspace/project/firmware/x3clone/sim', X3=path.join(HERE,'..','x3_reference');
function eep(f){const m=new Uint8Array(1024).fill(0xff);for(const l of fs.readFileSync(f,'utf8').split(/\r?\n/)){if(!l.startsWith(':'))continue;const n=parseInt(l.slice(1,3),16),a=parseInt(l.slice(3,7),16),t=parseInt(l.slice(7,9),16);if(t)continue;for(let i=0;i<n;i++)m[a+i]=parseInt(l.slice(9+2*i,11+2*i),16);}return m;}
const s=new FelezSim({hex:path.join(X3,'x3_335_firmware_full.hex'),symbols:path.join(HERE,'symbols_x3.json'),eeprom:eep(path.join(X3,'x3_335_eeprom_full.hex')),skipDataSeed:true});
s.stim.fbSatUs=10;s.stim.fbAmp=400;s.stim.fbDecay=10;s.stim.fbSign=-1;s.advance(11500);
s.stim.tgt={amp:80.3,tau:60,sign:-1};
const log=[];
s.pcWatch=new Map([
  [0x2dfe>>1,(cpu)=>{const d=cpu.data; log.push({at:'ptr@2dfe',Z:(d[31]<<8)|d[30],phase:d[0x61f]});}],
  [0x2e02>>1,(cpu)=>{const d=cpu.data; log.push({at:'val@2e02',val:(d[31]<<8)|d[30],phase:d[0x61f],acc:d[0x543]|(d[0x544]<<8)});}]
]);
for(let i=0;i<2;i++) s.advance(100);
for(const e of log.slice(0,14)) console.log(JSON.stringify(e));
console.log('final 0x543 =',s.cpu.data[0x543]|(s.cpu.data[0x544]<<8));
