'use strict';
/* Address watch: every change to 0x0543 and 0x03F8, with the pc that did it,
 * plus every ID print.  Full-pc trap (never pc enumeration). */
const fs=require('fs'), path=require('path');
const {FelezSim}=require('/workspace/project/firmware/x3clone/sim/felezsim.js');
const HERE='/workspace/project/firmware/x3clone/sim', X3=path.join(HERE,'..','x3_reference');
function eep(f){const m=new Uint8Array(1024).fill(0xff);for(const l of fs.readFileSync(f,'utf8').split(/\r?\n/)){if(!l.startsWith(':'))continue;const n=parseInt(l.slice(1,3),16),a=parseInt(l.slice(3,7),16),t=parseInt(l.slice(7,9),16);if(t)continue;for(let i=0;i<n;i++)m[a+i]=parseInt(l.slice(9+2*i,11+2*i),16);}return m;}
function mk(){const s=new FelezSim({hex:path.join(X3,'x3_335_firmware_full.hex'),symbols:path.join(HERE,'symbols_x3.json'),eeprom:eep(path.join(X3,'x3_335_eeprom_full.hex')),skipDataSeed:true});
  s.stim.fbSatUs=10;s.stim.fbAmp=400;s.stim.fbDecay=10;s.stim.fbSign=-1;s.advance(11500);return s;}
{ const s=mk(); let n=0; s.pcWatch=new Map([[0x23ab,()=>{n++;}]]); s.advance(500);
  console.log('GATE word 0x23ab =',n,n>0?'PASS':'FAIL'); if(!n) process.exit(1); }

const tau=+process.argv[2]||60;
const s=mk(); s.stim.tgt={amp:80.3,tau,sign:-1};
s.advance(300);
const T=[];
let p543=s.cpu.data[0x543]|(s.cpu.data[0x544]<<8), p3f8=s.cpu.data[0x3f8];
let prevPc=null, lastPrint=-1, lastReset=-1;
const m=new Map();
for(let pc=0;pc<0x4000;pc++) m.set(pc,(cpu)=>{
  const d=cpu.data;
  const v543=d[0x543]|(d[0x544]<<8);
  if(v543!==p543){ T.push({ev:'w543',pc:prevPc*2,old:p543,nw:v543,ph:d[0x61f],cyc:cpu.cycles}); p543=v543; }
  const v3f8=d[0x3f8];
  if(v3f8!==p3f8){ T.push({ev:'w3f8',pc:prevPc*2,old:p3f8,nw:v3f8,ph:d[0x61f],cyc:cpu.cycles}); p3f8=v3f8; }
  if(cpu.pc===0x31ac>>1) T.push({ev:'PRINT',pc:0x31ac,val:d[30],c543:v543,ph:d[0x61f],cyc:cpu.cycles});
  prevPc=cpu.pc;
});
s.pcWatch=m;
s.advance(600);
console.log(`tau${tau} l1=${JSON.stringify(s.lcdText()[0])}  events=${T.length}`);
for(const e of T.slice(0,40)) console.log(`  ${e.ev.padEnd(6)} pc=0x${e.pc.toString(16).padStart(4,'0')} ${e.old}->${e.nw} ph=${e.ph} ${e.val!==undefined?'printed='+e.val:''}`);
