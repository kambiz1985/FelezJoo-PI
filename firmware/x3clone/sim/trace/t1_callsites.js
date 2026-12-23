'use strict';
/* Step 1+2: verify harness, then tag every number/string print call with the
 * column its digits land on (r24 at the call), plus caller pc and AVR args. */
const fs=require('fs'), path=require('path');
const {FelezSim}=require('/workspace/project/firmware/x3clone/sim/felezsim.js');
const HERE='/workspace/project/firmware/x3clone/sim', X3=path.join(HERE,'..','x3_reference');
function eep(f){const m=new Uint8Array(1024).fill(0xff);for(const l of fs.readFileSync(f,'utf8').split(/\r?\n/)){if(!l.startsWith(':'))continue;const n=parseInt(l.slice(1,3),16),a=parseInt(l.slice(3,7),16),t=parseInt(l.slice(7,9),16);if(t)continue;for(let i=0;i<n;i++)m[a+i]=parseInt(l.slice(9+2*i,11+2*i),16);}return m;}
function mk(){
  const s=new FelezSim({hex:path.join(X3,'x3_335_firmware_full.hex'),symbols:path.join(HERE,'symbols_x3.json'),eeprom:eep(path.join(X3,'x3_335_eeprom_full.hex')),skipDataSeed:true});
  s.stim.fbSatUs=10;s.stim.fbAmp=400;s.stim.fbDecay=10;s.stim.fbSign=-1;s.advance(11500);return s;
}
/* --- gate: known-hot site must fire --- */
{ // GATE.  cpu.pc is WORD addressed.  The LCD driver's store instruction was
  // observed at pc 0x23ab (word) == byte 0x4756, so the correct key for that
  // hot site is 0x23ab, not 0x23ab>>1.
  const s=mk(); let n=0; s.pcWatch=new Map([[0x23ab,()=>{n++;}]]); s.advance(500);
  console.log('GATE word 0x23ab (byte 0x4756) hits =',n, n>0?'PASS':'FAIL'); if(n===0){process.exit(1);} }

/* These are WORD addresses read from the call stack, so they are used as-is. */
const CALLSITES=[0x22de,0x1a17,0x1c17,0x180d,0x1dce,0x22ce,0x18ce,0x1a00,0x1c08,0x1cce,0x190d];
const s=mk(); s.stim.tgt={amp:80.3,tau:60,sign:-1};
const hits=[];
s.pcWatch=new Map();
for(const a of CALLSITES){
  s.pcWatch.set(a,(cpu)=>{
    const d=cpu.data;
    hits.push({ret:'0x'+a.toString(16),col:d[24],r22:d[22],r23:d[23],r25:d[25],
               cyc:cpu.cycles});
  });
}
for(let i=0;i<14;i++) s.advance(100);
console.log('line1 =',JSON.stringify(s.lcdText()[0]));
const agg=new Map();
for(const h of hits){const k=`ret=${h.ret} col=${h.col} r25:r24=0x${((h.r25<<8)|h.col).toString(16)}`;
  const e=agg.get(k)||{n:0,r22:h.r22,r23:h.r23}; e.n++; agg.set(k,e);}
for(const [k,v] of [...agg].sort()) console.log(k,'  x'+v.n,' r23:r22=',v.r23+':'+v.r22);
fs.writeFileSync(path.join(HERE,'trace','t1_callsites.json'),JSON.stringify(hits.slice(0,400),null,0));
