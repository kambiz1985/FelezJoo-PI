'use strict';
/* Ninth edge: who accumulates the scaled ADC sample into 0x053D? */
const fs=require('fs'), path=require('path');
const {FelezSim}=require('/workspace/project/firmware/x3clone/sim/felezsim.js');
const HERE='/workspace/project/firmware/x3clone/sim', X3=path.join(HERE,'..','x3_reference');
function eep(f){const m=new Uint8Array(1024).fill(0xff);for(const l of fs.readFileSync(f,'utf8').split(/\r?\n/)){if(!l.startsWith(':'))continue;const n=parseInt(l.slice(1,3),16),a=parseInt(l.slice(3,7),16),t=parseInt(l.slice(7,9),16);if(t)continue;for(let i=0;i<n;i++)m[a+i]=parseInt(l.slice(9+2*i,11+2*i),16);}return m;}
function mk(){const s=new FelezSim({hex:path.join(X3,'x3_335_firmware_full.hex'),symbols:path.join(HERE,'symbols_x3.json'),eeprom:eep(path.join(X3,'x3_335_eeprom_full.hex')),skipDataSeed:true});
  s.stim.fbSatUs=10;s.stim.fbAmp=400;s.stim.fbDecay=10;s.stim.fbSign=-1;s.advance(11500);return s;}
{ const s=mk(); let n=0; s.pcWatch=new Map([[0x23ab,()=>{n++;}]]); s.advance(500);
  console.log('GATE =',n,n>0?'PASS':'FAIL'); if(!n) process.exit(1); }
for(const tau of [35,60]){
  const s=mk(); s.stim.tgt={amp:80.3,tau,sign:-1};
  s.advance(300);
  let prev=null, prevPc=null, adcN=0;
  const ev=[];
  const m=new Map();
  for(let pc=0;pc<0x4000;pc++) m.set(pc,(cpu)=>{
    const d=cpu.data;
    const v=d[0x53d]|(d[0x53e]<<8);
    if(prev!==null && v!==prev){
      const Y=(d[29]<<8)|d[28];
      const a=d[(Y-0x16c)&0xffff]|(d[(Y-0x16b)&0xffff]<<8);
      ev.push({pc:prevPc*2,old:prev,nw:v,delta:v-prev,adc:a,cyc:cpu.cycles});
    }
    prev=v; prevPc=cpu.pc;
    if(cpu.pc===0x44ea>>1) adcN++;
  });
  s.pcWatch=m;
  s.advance(2000);
  console.log(`\ntau${tau} l1=${JSON.stringify(s.lcdText()[0])}  changes=${ev.length} ADCreads=${adcN}`);
  const by={}; for(const e of ev){const k='0x'+e.pc.toString(16); by[k]=by[k]||[]; by[k].push(e);}
  for(const [pc,list] of Object.entries(by))
    console.log(`  ${pc}: n=${list.length} deltas=[${[...new Set(list.map(e=>e.delta))].slice(0,6)}] adc=[${[...new Set(list.map(e=>e.adc))].slice(0,6)}] old->new sample=${list[0].old}->${list[0].nw}`);
}
