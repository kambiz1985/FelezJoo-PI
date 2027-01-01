const fs=require('fs');
const X='/workspace/project/FelezJoo-PI/firmware/x3clone';
const {FelezSim}=require(X+'/sim/felezsim.js');
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
function mk(hex,sym){const s=new FelezSim({hex,symbols:sym,eeprom:eep.slice(),skipDataSeed:true});
  Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5,tgt:null});return s;}
const o=mk(X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json');
const c=mk('/workspace/project/FelezJoo-PI/final5/hex/x3_335_clone.hex','symbols_fw.json');
const st=(n)=>{for(let i=0;i<n;i++){o.advance(1);c.advance(1);}};
st(12000);
console.log('before DOWN  o',o.audioEdges,'c',c.audioEdges);
o.key('DOWN',true);c.key('DOWN',true);st(150);o.key('DOWN',false);c.key('DOWN',false);st(1500);
console.log('after DOWN   o',o.audioEdges,'c',c.audioEdges);
console.log('TCCR2A o',o.cpu.data[0xB0],'OCR2A o',o.cpu.data[0xB3]);
