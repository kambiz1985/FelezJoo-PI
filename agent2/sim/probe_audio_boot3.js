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
for(let i=0;i<4000;i++) s.advance(1);          /* 4 s */
let prev=s.audioEdges;
for(let i=0;i<3000;i++){
  s.advance(1);
  if(s.audioEdges!==prev){
    console.log(`t=${((4000+i)/1000).toFixed(3)}s edges ${prev}->${s.audioEdges} OCR2A ${s.cpu.data[0xB3]} TCCR2A ${s.cpu.data[0xB0]} TCCR2B ${s.cpu.data[0xB1]} OCR0A ${s.cpu.data[0x47]} PB3 ${(s.cpu.data[0x25]>>3)&1}`);
    prev=s.audioEdges;
  }
}
