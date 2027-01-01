// Target response vs oracle, with the target applied at a FRAME BOUNDARY on both
// sides so the stimulus phase is identical (a mid-frame application makes the
// first affected frame differ by how many of its 14 pulses saw the target).
//   node cmp_idfe.js [amp] [tau] [sign] [noise]
const fs=require('fs');
const X='/workspace/project/FelezJoo-PI/firmware/x3clone';
const {FelezSim}=require(X+'/sim/felezsim.js');
const symF=JSON.parse(fs.readFileSync('/workspace/project/FelezJoo-PI/agent2/sim/symbols_fw.json','utf8')).addr;
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
const amp=+process.argv[2]||60, tau=+process.argv[3]||150, sign=+process.argv[4]||1, noise=+process.argv[5]||0;
const tgt={amp,tau,sign};
function mk(hex,sym,framePc){
  const s=new FelezSim({hex,symbols:sym,eeprom:eep.slice(),skipDataSeed:true});
  Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise,tgt:null,batVolts:16.5});
  s.armed=false;
  s.pcWatch=new Map([[framePc>>1,()=>{ if(!s.armed){s.armed=true; s.stim.tgt=tgt;} }]]);
  return s;}
const o=mk(X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json',0x2854);
const c=mk('/workspace/project/FelezJoo-PI/final5/hex/x3_335_clone.hex','/workspace/project/FelezJoo-PI/agent2/sim/symbols_fw.json',symF.fj_frame);
const g=s=>s.lcd.grid.map(r=>r.join(''));
for(let t=0;t<12500;t+=250){o.advance(250);c.advance(250);}
const t0=Date.now();
while(!(o.armed&&c.armed)&&Date.now()-t0<20000){o.advance(10);c.advance(10);}
let diffs=0, n=0, first=null;
for(let t=0;t<6000;t+=70){
  o.advance(70); c.advance(70); n++;
  const ro=g(o).join('|'), rc=g(c).join('|');
  if(ro!==rc){diffs++; if(!first)first=[t,ro,rc];}
}
console.log(`amp ${amp} tau ${tau} sign ${sign} noise ${noise} | LCD diffs: ${diffs} of ${n}`);
if(first)console.log('  first@+'+first[0]+'ms\n   o '+JSON.stringify(first[1])+'\n   c '+JSON.stringify(first[2]));
console.log('  last o '+JSON.stringify(g(o))+'\n       c '+JSON.stringify(g(c)));
