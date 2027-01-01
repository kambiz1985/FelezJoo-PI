// Frame-locked target test: both sides are driven frame by frame (the LCD is read
// at the frame entry), the target is applied at the SAME frame index, and only the
// first NF frames of each side are compared. This also aligns the simulator's noise
// sequence, so noise>0 becomes a meaningful comparison.
//   node cmp_idfe2.js [amp] [tau] [sign] [noise] [warmFrames] [measFrames]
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
const warm=+process.argv[6]||0, meas=+process.argv[7]||40;
const tgt={amp,tau,sign};
function mk(hex,sym,framePc,startWarm){
  const s=new FelezSim({hex,symbols:sym,eeprom:eep.slice(),skipDataSeed:true});
  Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise,tgt:null,batVolts:16.5});
  s.f=0; s.frames=[];
  s.pcWatch=new Map([[framePc>>1,()=>{
    s.f++;
    if(s.f===startWarm){ s.stim.tgt=tgt; }
    if(s.f>startWarm && s.frames.length<meas) s.frames.push(s.lcd.grid.map(r=>r.join('')).join('|'));
  }]]);
  return s;}
// warm-up: let the balance complete (wall clock is irrelevant, only frames count)
function warmup(s){
  const t0=Date.now();
  while(s.f<warm && Date.now()-t0<120000) s.advance(5);
}
const o=mk(X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json',0x2854,warm);
const c=mk('/workspace/project/FelezJoo-PI/final5/hex/x3_335_clone.hex','/workspace/project/FelezJoo-PI/agent2/sim/symbols_fw.json',symF.fj_frame,warm);
// advance both until each has collected `meas` frames
const t0=Date.now();
while((o.frames.length<meas||c.frames.length<meas)&&Date.now()-t0<180000){o.advance(5);c.advance(5);}
let bad=0, first=null;
const n=Math.min(o.frames.length,c.frames.length);
for(let i=0;i<n;i++) if(o.frames[i]!==c.frames[i]){bad++; if(!first)first=[i,o.frames[i],c.frames[i]];}
console.log(`amp ${amp} tau ${tau} sign ${sign} noise ${noise} warm ${warm} | LCD frame diffs: ${bad} of ${n}`);
(function(){const L=[];for(let i=0;i<n;i++)if(o.frames[i]!==c.frames[i])L.push(i+' o'+JSON.stringify(o.frames[i])+' c'+JSON.stringify(c.frames[i]));console.log(L.slice(0,6).join('\n'));})();
if(!bad)console.log('   sample o '+JSON.stringify(o.frames[n-1]));
