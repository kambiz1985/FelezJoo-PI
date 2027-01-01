const fs=require('fs'),path=require('path');
const X='/workspace/project/FelezJoo-PI/firmware/x3clone';
const {FelezSim}=require(X+'/sim/felezsim.js');
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
function run(hex,sym){
  const opt={hex,eeprom:eep.slice(),skipDataSeed:true}; if(sym)opt.symbols=sym;
  const s=new FelezSim(opt);
  Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,tgt:null,batVolts:16.5});
  let starts=0, bat={};
  const h=s.cpu.writeHooks[0x7a];
  s.cpu.writeHooks[0x7a]=(v,o,a,m)=>{
    const old=s.cpu.data[0x7a];
    if(((v^old)&0x40)&&(v&0x40)){ starts++; total++; const ch=s.cpu.data[0x7c]&0x0f; bat[ch]=(bat[ch]||0)+1; }
    const r=h&&h(v,o,a,m); return r;};
  let fires=0; s.per=[]; const fp=(typeof sym==='string')?((JSON.parse(fs.readFileSync(sym,'utf8')).addr||{}).fj_frame||0x2854):(sym.fj_frame||0x2854);
  const realStarts=()=>0;
  let total=0; const hh=s.cpu.writeHooks[0x7a];
  s.pcWatch=new Map([[ (fp?fp>>1:0x2854>>1), ()=>{fires++; s.per.push([total,starts]); if(fires===20) s.m20=total; starts=0;} ]]);
  for(let t=0;t<12500;t+=250)s.advance(250);
  s.fires=fires;
  return {starts,bat,fires:s.fires,m20:s.m20,per:s.per.slice(0,5)};
}
const o=run(X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json');
const c=run('/workspace/project/FelezJoo-PI/final5/hex/x3_335_clone.hex','/workspace/project/FelezJoo-PI/agent2/sim/symbols_fw.json');
console.log('oracle total@20frames',o.m20,'fires',o.fires,'cum,frames1-5',JSON.stringify(o.per));
console.log('clone  total@20frames',c.m20,'fires',c.fires,'cum,frames1-5',JSON.stringify(c.per));
