'use strict';
/* G1: raw 0x062B -> printed FE. Capture at print (0x342c) and at each writer. */
const fs=require('fs'), path=require('path');
const {FelezSim}=require('/workspace/project/firmware/x3clone/sim/felezsim.js');
const HERE='/workspace/project/firmware/x3clone/sim', X3=path.join(HERE,'..','x3_reference');
function eep(f){const m=new Uint8Array(1024).fill(0xff);for(const l of fs.readFileSync(f,'utf8').split(/\r?\n/)){if(!l.startsWith(':'))continue;const n=parseInt(l.slice(1,3),16),a=parseInt(l.slice(3,7),16),t=parseInt(l.slice(7,9),16);if(t)continue;for(let i=0;i<n;i++)m[a+i]=parseInt(l.slice(9+2*i,11+2*i),16);}return m;}
function mk(){const s=new FelezSim({hex:path.join(X3,'x3_335_firmware_full.hex'),symbols:path.join(HERE,'symbols_x3.json'),eeprom:eep(path.join(X3,'x3_335_eeprom_full.hex')),skipDataSeed:true});
  s.stim.fbSatUs=10;s.stim.fbAmp=400;s.stim.fbDecay=10;s.stim.fbSign=-1;s.advance(11500);return s;}
{ const s=mk(); let n=0; s.pcWatch=new Map([[0x23ab,()=>{n++;}]]); s.advance(500);
  console.log('GATE =',n,n>0?'PASS':'FAIL'); if(!n) process.exit(1); }
for(const tau of [20,35,60,90,300]){
  const s=mk(); s.stim.tgt={amp:80.3,tau,sign:-1};
  s.advance(300);
  const P=[];
  s.pcWatch=new Map([
    // print site: r30 = magnitude printed, r24 = col; Y+23 holds the sign char
    [0x342c>>1,(cpu)=>{const d=cpu.data; const Y=(d[29]<<8)|d[28];
      P.push({at:'PRINT',mag:d[30],col:d[24],signChar:d[(Y+23)&0xffff],
              cell:d[0x62b]|(d[0x62c]<<8),ph:d[0x61f]});}],
    [0x33ea>>1,(cpu)=>{const d=cpu.data; P.push({at:'99-x',cell:d[0x62b]|(d[0x62c]<<8)});}],
    [0x2cd0>>1,(cpu)=>{const d=cpu.data; P.push({at:'w2cd0',newv:d[30]|(d[31]<<8)});}],
    [0x33ca>>1,(cpu)=>{const d=cpu.data; P.push({at:'w33ca',newv:d[30]|(d[31]<<8)});}],
    [0x387e>>1,(cpu)=>{const d=cpu.data; P.push({at:'w387e',newv:d[30]|(d[31]<<8)});}]
  ]);
  for(let i=0;i<3;i++) s.advance(100);
  const l1=s.lcdText()[0];
  const pr=P.filter(e=>e.at==='PRINT').slice(-1)[0]||{};
  console.log(`tau${String(tau).padEnd(4)} l1=${JSON.stringify(l1)}`);
  console.log(`    PRINT mag=${pr.mag} signChar=${pr.signChar} cell(0x62B)=${pr.cell} ph=${pr.ph}`);
  const others=P.filter(e=>e.at!=='PRINT');
  const u=new Set(others.map(e=>e.at+':'+(e.newv!==undefined?e.newv:e.cell)));
  console.log(`    writers: ${[...u].slice(0,6).join(' ')}`);
}
