'use strict';
const fs=require('fs'), path=require('path');
const {FelezSim}=require('/workspace/project/firmware/x3clone/sim/felezsim.js');
const HERE='/workspace/project/firmware/x3clone/sim', X3=path.join(HERE,'..','x3_reference');
function eep(f){const m=new Uint8Array(1024).fill(0xff);for(const l of fs.readFileSync(f,'utf8').split(/\r?\n/)){if(!l.startsWith(':'))continue;const n=parseInt(l.slice(1,3),16),a=parseInt(l.slice(3,7),16),t=parseInt(l.slice(7,9),16);if(t)continue;for(let i=0;i<n;i++)m[a+i]=parseInt(l.slice(9+2*i,11+2*i),16);}return m;}
for(const tau of [35,60,300]){
  const s=new FelezSim({hex:path.join(X3,'x3_335_firmware_full.hex'),symbols:path.join(HERE,'symbols_x3.json'),eeprom:eep(path.join(X3,'x3_335_eeprom_full.hex')),skipDataSeed:true});
  s.stim.fbSatUs=10;s.stim.fbAmp=400;s.stim.fbDecay=10;s.stim.fbSign=-1;s.advance(11500);
  s.stim.tgt={amp:80.3,tau,sign:-1};
  s.advance(200);
  const at2880=[], at14aa=[], at20f6=[];
  s.pcWatch=new Map([
    [0x2880>>1,(cpu)=>{const d=cpu.data; at2880.push({r98:(d[9]<<8)|d[8],id:511-((d[9]<<8)|d[8])});}],
    [0x14aa>>1,(cpu)=>{const d=cpu.data; at14aa.push({r98:(d[9]<<8)|d[8],r17:d[17]});}],
    [0x20f6>>1,(cpu)=>{const d=cpu.data; at20f6.push({r98:(d[9]<<8)|d[8],new:(d[31]<<8)|d[30]});}]
  ]);
  s.advance(12);
  const u=a=>[...new Set(a.map(x=>JSON.stringify(x)))];
  console.log(`tau${tau} l1=${JSON.stringify(s.lcdText()[0])}`);
  console.log('   @0x2880 (n='+at2880.length+'):',u(at2880).slice(0,3).join(' '));
  console.log('   @0x14aa (n='+at14aa.length+'):',u(at14aa).slice(0,3).join(' '));
  console.log('   @0x20f6 (n='+at20f6.length+'):',u(at20f6).slice(0,3).join(' '));
}
