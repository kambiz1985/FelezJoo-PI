'use strict';
/* G3 step 1: real table bases from X at the three 0x51dc/ld sites, then watch. */
const fs=require('fs'), path=require('path');
const {FelezSim}=require('/workspace/project/firmware/x3clone/sim/felezsim.js');
const HERE='/workspace/project/firmware/x3clone/sim', X3=path.join(HERE,'..','x3_reference');
function eep(f){const m=new Uint8Array(1024).fill(0xff);for(const l of fs.readFileSync(f,'utf8').split(/\r?\n/)){if(!l.startsWith(':'))continue;const n=parseInt(l.slice(1,3),16),a=parseInt(l.slice(3,7),16),t=parseInt(l.slice(7,9),16);if(t)continue;for(let i=0;i<n;i++)m[a+i]=parseInt(l.slice(9+2*i,11+2*i),16);}return m;}
function mk(){const s=new FelezSim({hex:path.join(X3,'x3_335_firmware_full.hex'),symbols:path.join(HERE,'symbols_x3.json'),eeprom:eep(path.join(X3,'x3_335_eeprom_full.hex')),skipDataSeed:true});
  s.stim.fbSatUs=10;s.stim.fbAmp=400;s.stim.fbDecay=10;s.stim.fbSign=-1;s.advance(11500);return s;}
{ const s=mk(); let n=0; s.pcWatch=new Map([[0x23ab,()=>{n++;}]]); s.advance(500);
  console.log('GATE =',n,n>0?'PASS':'FAIL'); if(!n) process.exit(1); }

const tau=+process.argv[2]||60;
const s=mk(); s.stim.tgt={amp:80.3,tau,sign:-1};
s.advance(300);
const B={};
s.pcWatch=new Map([
  [0x2f70>>1,(cpu)=>{const d=cpu.data; B.ch1=(d[27]<<8)|d[26];}],   // ld r12,X+ (phase 0)
  [0x2faa>>1,(cpu)=>{const d=cpu.data; B.ch2=(d[27]<<8)|d[26];}],   // call 0x51dc
  [0x2fda>>1,(cpu)=>{const d=cpu.data; B.ch3=(d[27]<<8)|d[26];}]
]);
s.advance(20);
console.log('table bases (phase0, from X at runtime):', JSON.stringify(
  Object.fromEntries(Object.entries(B).map(([k,v])=>[k,'0x'+(v||0).toString(16)]))));
