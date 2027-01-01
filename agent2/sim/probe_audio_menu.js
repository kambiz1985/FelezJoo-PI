const fs=require('fs');
const X='/workspace/project/FelezJoo-PI/firmware/x3clone';
const {FelezSim}=require(X+'/sim/felezsim.js');
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
function mk(hex,sym){
  const s=new FelezSim({hex,symbols:sym,eeprom:eep.slice(),skipDataSeed:true});
  Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5,tgt:null});
  return s;
}
const o=mk(X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json');
const c=mk('/workspace/project/FelezJoo-PI/final5/hex/x3_335_clone.hex','symbols_fw.json');
const step=(ms)=>{for(let i=0;i<ms;i+=20){o.advance(400);c.advance(400);}};
const show=(tag)=>console.log(tag.padEnd(22),'o',o.audioEdges,'c',c.audioEdges);
step(750); show('idle');
const key=(k,ms)=>{o.key(k,true);c.key(k,true);step(100);o.key(k,false);c.key(k,false);step(ms);};
key('OK',300); show('menu open');
key('DOWN',300); show('DOWN');
key('UP',300); show('UP');
key('RIGHT',300); show('RIGHT');
key('LEFT',300); show('LEFT');
key('OK',1500); show('menu closed');
