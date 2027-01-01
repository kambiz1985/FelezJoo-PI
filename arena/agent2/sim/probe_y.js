const fs=require('fs');
const X='/workspace/project/FelezJoo-PI/firmware/x3clone';
const {FelezSim}=require(X+'/sim/felezsim.js');
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
const s=new FelezSim({hex:X+'/x3_reference/x3_335_firmware_full.hex',symbols:X+'/sim/symbols_x3.json',eeprom:eep.slice(),skipDataSeed:true});
Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,tgt:null,batVolts:16.5});
let n=0;
s.pcWatch=new Map([[0x2854>>1,()=>{n++; if(n===25){
  const Y=s.cpu.data[28]|(s.cpu.data[29]<<8);
  console.log('Y=0x'+Y.toString(16));
  const w=a=>s.cpu.data[a]|(s.cpu.data[a+1]<<8);
  console.log('mean0..2 @Y-0x16A',w(Y-0x16a),w(Y-0x168),w(Y-0x166));
  console.log('refv0..2 @Y+50/48/46',w(Y+50),w(Y+48),w(Y+46));
  console.log('s[0..2] @0x0541/43/45',w(0x541),w(0x543),w(0x545));
  console.log('sig 0x053F',w(0x53F),'histn 0x061F?',s.cpu.data[0x61f]);
}}]]);
var t=0; while(n<26&&t++<400) s.advance(250);
