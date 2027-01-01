// Record the argument of every delay call (0x0698) per frame, both sides.
const fs=require('fs');
const X='/workspace/project/FelezJoo-PI/firmware/x3clone';
const {FelezSim}=require(X+'/sim/felezsim.js');
const symF=JSON.parse(fs.readFileSync('symbols_fw.json','utf8')).addr;
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
const TF=+process.argv[2]||18, NFR=+process.argv[3]||6;
function mk(hex,sym,framePc,delayPc){
  const s=new FelezSim({hex,symbols:sym,eeprom:eep.slice(),skipDataSeed:true});
  Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,tgt:null,batVolts:16.5});
  s.f=0; s.log=[]; s.calls=[]; s.pending=[];
  s.pcWatch=new Map([
    [framePc>>1,()=>{s.pending=s.calls; s.calls=[]; s.f++;
      s.log.push({f:s.f,calls:s.pending});
      if(s.f===TF) s.stim.tgt={amp:60,tau:150,sign:-1};}],
    [delayPc>>1,()=>{s.calls.push((s.cpu.data[26]|(s.cpu.data[27]<<8)));}]
  ]);
  return s;
}
const o=mk(X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json',0x2854,0x0698);
const c=mk('/workspace/project/FelezJoo-PI/final5/hex/x3_335_clone.hex','symbols_fw.json',symF.fj_frame,0x03C4);
let t0=Date.now();
while(o.f<TF+NFR && Date.now()-t0<600000){o.advance(5);c.advance(5);}
// clone delay routine address
console.log('clone delay sym', JSON.stringify(Object.keys(symF).slice(0,3)));
let n=0;
for(let i=0;i<Math.min(o.log.length,c.log.length);i++){
  const a=o.log[i].calls, b=c.log[i].calls;
  if(JSON.stringify(a)===JSON.stringify(b)) continue;
  if(n++>3) break;
  console.log('frame',o.log[i].f,'len',a.length,b.length);
  console.log('  o',a.join(','));
  console.log('  c',b.join(','));
}
