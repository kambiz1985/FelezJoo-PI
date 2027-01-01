const fs=require('fs');
const X='/workspace/project/FelezJoo-PI/firmware/x3clone';
const {FelezSim}=require(X+'/sim/felezsim.js');
const symF=JSON.parse(fs.readFileSync('symbols_fw.json','utf8')).addr;
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
const WANT=+process.argv[2]||25;
function mk(hex,sym,framePc){
  const s=new FelezSim({hex,symbols:sym,eeprom:eep.slice(),skipDataSeed:true});
  Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,tgt:null,batVolts:16.5});
  s.f=0; s.out=null;
  s.pcWatch=new Map([[framePc>>1,()=>{s.f++;
    if(s.f===WANT) s.f0=s.cpu.cycles, s.mark=s.adcStarts.length;
    if(s.f===WANT+1&&!s.out) s.out={
      tx:s.pb2Events.filter(e=>e.cycle>=s.f0&&e.level===1).map(e=>e.cycle-s.f0),
      ad:s.adcStarts.slice(s.mark).filter(x=>x.ch===0).map(x=>x.cycle-s.f0)};}]]);
  const t0=Date.now();
  while(!s.out&&Date.now()-t0<60000) s.advance(5);
  return s.out;
}
const o=mk(X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json',0x2854);
const c=mk('/workspace/project/FelezJoo-PI/final5/hex/x3_335_clone.hex','symbols_fw.json',symF.fj_frame);
console.log('TX off edges  o',o.tx.join(' '));
console.log('              c',c.tx.join(' '));
console.log('ADC starts    o',o.ad.join(' '));
console.log('              c',c.ad.join(' '));
console.log('start-off     o',o.ad.map((v,i)=>o.tx[i]===undefined?'-':v-o.tx[i]).join(' '));
console.log('              c',c.ad.map((v,i)=>c.tx[i]===undefined?'-':v-c.tx[i]).join(' '));
