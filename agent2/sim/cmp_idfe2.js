// Frame-locked target comparison.
//  * both firmware runs are driven frame by frame (the LCD is read at the frame entry)
//  * both are aligned on the first frame whose row 1 shows the idle '_' (balance done)
//  * the target is applied at the SAME aligned frame index on both sides
//  * then `meas` frames are compared, LCD row by row
//   node cmp_idfe2.js [amp] [tau] [sign] [noise] [delayFrames] [measFrames]
const fs=require('fs');
const X='/workspace/project/FelezJoo-PI/firmware/x3clone';
const {FelezSim}=require(X+'/sim/felezsim.js');
const symF=JSON.parse(fs.readFileSync('/workspace/project/FelezJoo-PI/agent2/sim/symbols_fw.json','utf8')).addr;
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
const amp=+process.argv[2]||60, tau=+process.argv[3]||150, sign=+process.argv[4]||1;
const noise=process.argv[5]===undefined?0:+process.argv[5];
const delay=process.argv[6]===undefined?8:+process.argv[6], meas=+process.argv[7]||30;
const tgt={amp,tau,sign};
function mk(hex,sym,framePc){
  const s=new FelezSim({hex,symbols:sym,eeprom:eep.slice(),skipDataSeed:true});
  Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise,tgt:null,batVolts:16.5});
  s.f=0; s.all=[]; s.tgtFrame=null; s.done=false;
  s.pcWatch=new Map([[framePc>>1,()=>{
    s.f++;
    s.all.push(s.lcd.grid.map(r=>r.join('')).join('|'));
    if(s.tgtFrame!==null && s.f===s.tgtFrame) s.stim.tgt=tgt;
    if(s.tgtFrame!==null && s.f===s.tgtFrame+meas+1) s.done=true;
  }]]);
  return s;}
const o=mk(X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json',0x2854);
const c=mk('/workspace/project/FelezJoo-PI/final5/hex/x3_335_clone.hex','/workspace/project/FelezJoo-PI/agent2/sim/symbols_fw.json',symF.fj_frame);
const idle=g=>g.split('|')[1].startsWith('_');
const step=()=>{o.advance(5);c.advance(5);};
let t0=Date.now();
while((!o.all.some(idle)||!c.all.some(idle))&&o.f<80&&c.f<80&&Date.now()-t0<120000) step();
const oi=o.all.findIndex(idle), ci=c.all.findIndex(idle);
if(oi<0||ci<0){console.log('no idle screen',oi,ci);process.exit(1);}
o.tgtFrame=oi+1+delay; c.tgtFrame=ci+1+delay;
t0=Date.now();
while((!o.done||!c.done)&&Date.now()-t0<180000) step();
const of=o.all.slice(o.tgtFrame,o.tgtFrame+meas), cf=c.all.slice(c.tgtFrame,c.tgtFrame+meas);
let bad=0, lines=[];
const SHIFT=+(process.env.SHIFT||0);
if(SHIFT){const a=o.all.slice(o.tgtFrame+SHIFT,o.tgtFrame+SHIFT+meas); const b=c.all.slice(c.tgtFrame,c.tgtFrame+meas);
  let k=0; for(let i=0;i<Math.min(a.length,b.length);i++) if(a[i]!==b[i]) k++;
  console.log('shift',SHIFT,'diffs',k,'of',Math.min(a.length,b.length));}
for(let i=0;i<Math.min(of.length,cf.length);i++)
  if(of[i]!==cf[i]){bad++; if(lines.length<6) lines.push(`  ${i} o${JSON.stringify(of[i])} c${JSON.stringify(cf[i])}`);}
console.log(`amp ${amp} tau ${tau} sign ${sign} noise ${noise} | LCD frame diffs: ${bad} of ${Math.min(of.length,cf.length)}`);
console.log(lines.join('\n'));
if(!bad) console.log('  last o '+JSON.stringify(of[Math.min(of.length,cf.length)-1]));
