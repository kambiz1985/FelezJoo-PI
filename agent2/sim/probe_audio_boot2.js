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
for(let i=0;i<20;i++){
  o.advance(1); c.advance(1);
  if(i<10) continue;
  for(let k=0;k<100;k++){o.advance(1);c.advance(1);}
  for(let k=0;k<10;k++){o.advance(1);c.advance(1);}
  console.log(`${(o.cpu.cycles/20e6).toFixed(3)}s o ${o.audioEdges} c ${c.audioEdges} OCR2A ${o.cpu.data[0xB3]} TCCR2B ${o.cpu.data[0xB1]} PB3 ${(o.cpu.data[0x25]>>3)&1}`);
}
