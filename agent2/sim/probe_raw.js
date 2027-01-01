const fs=require('fs');
const X='/workspace/project/FelezJoo-PI/firmware/x3clone';
const {FelezSim}=require(X+'/sim/felezsim.js');
const symF=JSON.parse(fs.readFileSync('symbols_fw.json','utf8')).addr;
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
function run(hex,sym,pc){
  const opt={hex,eeprom:eep.slice(),skipDataSeed:true}; if(sym)opt.symbols=sym;
  const s=new FelezSim(opt);
  Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:3,tgt:null,batVolts:16.5});
  const raw=[]; const orig=s.stimSignal.bind(s); s.stimSignal=()=>{const v=orig(); raw.push(v.toFixed(3)); return v;};
  let nf=0,out=null;
  s.pcWatch=new Map([[pc>>1,()=>{nf++; if(nf===25) s.mark=raw.length;
    if(nf===26&&out===null) out=raw.slice(s.mark,s.mark+8);}]]);
  const t0=Date.now();
  while(out===null&&Date.now()-t0<60000) s.advance(5);
  return out;
}
const o=run(X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json',0x2854);
const c=run('/workspace/project/FelezJoo-PI/final5/hex/x3_335_clone.hex','symbols_fw.json',symF.fj_frame);
console.log('oracle raw',o.join(' '));
console.log('clone  raw',c.join(' '));
