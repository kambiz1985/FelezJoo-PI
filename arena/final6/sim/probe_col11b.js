const fs=require('fs'),path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require('./felezsim.js');
function loadEep(){const e=new Uint8Array(1024).fill(255);
 for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)e[a+i]=parseInt(l.substr(9+2*i,2),16);}return e;}
function run(hex,sym,label){
 const s=new FelezSim({hex,symbols:sym,eeprom:loadEep(),skipDataSeed:true});
 Object.assign(s.stim,{fbSatUs:10,fbAmp:800,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5});
 const seen=new Map();
 for(let t=0;t<14600;t+=50){s.advance(50); if(t===13950)s.stim.fbDecay=7;
   const c=s.lcdText()[1][11]; const k=t+50;
   if(!seen.has(c))seen.set(c,k);}
 console.log(label,'row1 col11 first-seen times:',[...seen.entries()].map(e=>JSON.stringify(e[0])+'@'+e[1]).join(' '));
 console.log(label,'at 14000 state was sampled; final:',JSON.stringify(s.lcdText()));
}
run(path.join(__dirname,'../hex/x3_335_clone_final.hex'),path.join(__dirname,'symbols_fw.json'),'CLONE');
run(X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json','ORACLE');
