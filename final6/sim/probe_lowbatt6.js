const fs=require('fs'),path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require('./felezsim.js');
function loadEep(){const e=new Uint8Array(1024).fill(255);
 for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)e[a+i]=parseInt(l.substr(9+2*i,2),16);}return e;}
for(const bat of [10.0,9.0]){
 for(const [label,hex,sym] of [['ORACLE',X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json'],['CLONE',path.join(__dirname,'../hex/x3_335_clone_final.hex'),path.join(__dirname,'symbols_fw.json')]]){
  const s=new FelezSim({hex,symbols:sym,eeprom:loadEep(),skipDataSeed:true});
  Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:bat});
  for(let t=0;t<14000;t+=50)s.advance(50);
  console.log('bat',bat,label,JSON.stringify(s.lcdText()));
 }
}
