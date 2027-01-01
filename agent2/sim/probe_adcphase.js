// Exact ADC start phase: first N channel-0 conversions of a frame, in cycles from
// the frame entry, oracle vs clone.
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
  Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,tgt:null,batVolts:16.5});
  let mark=null, got=null, nf=0;
  s.pcWatch=new Map([[pc>>1,(cpu)=>{nf++; if(nf===25){mark=s.adcStarts.length;}
     if(nf===26 && got===null){ got=s.adcStarts.slice(mark).filter(x=>x.ch===0).slice(0,14);}}]]);
  const t0=Date.now();
  while(got===null && Date.now()-t0<60000) s.advance(5);
  const base=got.length?got[0].cycle:0;
  return got.map(x=>x.cycle-base);
}
const o=run(X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json',0x2854);
const c=run('/workspace/project/FelezJoo-PI/final5/hex/x3_335_clone.hex','symbols_fw.json',symF.fj_frame);
console.log('oracle cycles from first start:',o.join(' '));
console.log('clone  cycles from first start:',c.join(' '));
console.log('delta (c-o)                  :',o.map((v,i)=>c[i]===undefined?'-':c[i]-v).join(' '));
