const fs=require('fs');
const X='/workspace/project/FelezJoo-PI/firmware/x3clone';
const {FelezSim}=require(X+'/sim/felezsim.js');
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
const s=new FelezSim({hex:X+'/x3_reference/x3_335_firmware_full.hex',symbols:X+'/sim/symbols_x3.json',eeprom:eep.slice(),skipDataSeed:true});
Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5,tgt:null});
for(let i=0;i<12000;i++) s.advance(1);
const w=a=>s.cpu.data[a]|(s.cpu.data[a+1]<<8);
console.log('0x0628',s.cpu.data[0x0628],'0x0627',s.cpu.data[0x0627],'0x0619',w(0x0619),'0x0549',w(0x0549),'0x0617',w(0x0617));
for(let i=0;i<40;i++){ s.advance(100); }
console.log('after 4s more: 0x0619',w(0x0619),'0x0549',w(0x0549),'0x0617',w(0x0617));
