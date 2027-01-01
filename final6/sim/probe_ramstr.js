const fs=require('fs'),path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require('./felezsim.js');
function loadEep(){const e=new Uint8Array(1024).fill(255);
 for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)e[a+i]=parseInt(l.substr(9+2*i,2),16);}return e;}
const s=new FelezSim({hex:X+'/x3_reference/x3_335_firmware_full.hex',symbols:X+'/sim/symbols_x3.json',eeprom:loadEep(),skipDataSeed:true});
Object.assign(s.stim,{fbSatUs:10,fbAmp:800,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5});
for(let t=0;t<12000;t+=50)s.advance(50);
function rd(a){let out='';for(let i=0;i<24;i++){const c=s.cpu.data[a+i];if(!c)break;out+=String.fromCharCode(c);}return out;}
for(const a of [0x3fe,0x417,0x41f,0x427,0x42f,0x435,0x438,0x43b,0x444,0x446,0x472,0x47e])
 console.log('RAM 0x'+a.toString(16),JSON.stringify(rd(a)));
