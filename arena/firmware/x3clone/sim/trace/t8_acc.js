'use strict';
/* Step 1-4: correct register (X=r27:r26) for the 0x51dc reads; log addends,
 * the 0x0543 writes, and the phase at each ID print. */
const fs=require('fs'), path=require('path');
const {FelezSim}=require('/workspace/project/firmware/x3clone/sim/felezsim.js');
const HERE='/workspace/project/firmware/x3clone/sim', X3=path.join(HERE,'..','x3_reference');
function eep(f){const m=new Uint8Array(1024).fill(0xff);for(const l of fs.readFileSync(f,'utf8').split(/\r?\n/)){if(!l.startsWith(':'))continue;const n=parseInt(l.slice(1,3),16),a=parseInt(l.slice(3,7),16),t=parseInt(l.slice(7,9),16);if(t)continue;for(let i=0;i<n;i++)m[a+i]=parseInt(l.slice(9+2*i,11+2*i),16);}return m;}
function mk(){const s=new FelezSim({hex:path.join(X3,'x3_335_firmware_full.hex'),symbols:path.join(HERE,'symbols_x3.json'),eeprom:eep(path.join(X3,'x3_335_eeprom_full.hex')),skipDataSeed:true});
  s.stim.fbSatUs=10;s.stim.fbAmp=400;s.stim.fbDecay=10;s.stim.fbSign=-1;s.advance(11500);return s;}
{ const s=mk(); let n=0; s.pcWatch=new Map([[0x23ab,()=>{n++;}]]); s.advance(500);
  console.log('GATE word 0x23ab =',n,n>0?'PASS':'FAIL'); if(!n) process.exit(1); }

for(const tau of [35,60,300]){
  const s=mk(); s.stim.tgt={amp:80.3,tau,sign:-1};
  const calls=[], prints=[], writes=[];
  let prev543=s.cpu.data[0x543]|(s.cpu.data[0x544]<<8);
  s.pcWatch=new Map([
    // before the read: capture X and phase
    [0x2dfe>>1,(cpu)=>{const d=cpu.data; calls.push({ph:d[0x61f],X:(d[27]<<8)|d[26]});}],
    // after the read: capture the value (r31:r30) and accumulate
    [0x2e02>>1,(cpu)=>{const d=cpu.data; const v=(d[31]<<8)|d[30];
      calls[calls.length-1].val=v;
      calls[calls.length-1].atX=(d[calls[calls.length-1].X]|(d[calls[calls.length-1].X+1]<<8));}],
    // ID print
    [0x31ac>>1,(cpu)=>{const d=cpu.data; prints.push({ph:d[0x61f],c543:d[0x543]|(d[0x544]<<8),printed:d[30]});}]
  ]);
  for(let i=0;i<4;i++) s.advance(100);
  // verify addend == value at X for the last full cycle
  const byPh={};
  for(const c of calls) if(c.val!==undefined) (byPh[c.ph]=byPh[c.ph]||[]).push(c);
  const bad=calls.filter(c=>c.val!==undefined && c.val!==c.atX);
  console.log(`tau${tau} l1=${JSON.stringify(s.lcdText()[0])}`);
  console.log(`   calls=${calls.length} addend==mem[X]: ${calls.length-bad.length}/${calls.length}`);
  const seq=[]; for(let p=0;p<13;p++){const a=byPh[p]&&byPh[p][0]; if(a) seq.push(`${p}:X=0x${a.X.toString(16)},v=${a.val}`);}
  console.log('   phase->(X,addend):',seq.slice(0,5).join(' '),'...');
  const pr=prints.slice(-3).map(p=>`ph=${p.ph} 0x543=${p.c543} printed=${p.printed}`);
  console.log('   ID prints:',pr.join(' | '));
}
