const fs=require('fs'),path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require('./felezsim.js');
function loadEep(){const e=new Uint8Array(1024).fill(255);
 for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)e[a+i]=parseInt(l.substr(9+2*i,2),16);}return e;}
const base=loadEep();
function run(amp,dec,sign,ee14){
 const e=base.slice(); if(ee14!=null)e[14]=ee14;
 const s=new FelezSim({hex:path.join(__dirname,'../hex/x3_335_clone_final.hex'),symbols:path.join(__dirname,'symbols_fw.json'),eeprom:e,skipDataSeed:true});
 Object.assign(s.stim,{fbSatUs:10,fbAmp:amp,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5});
 for(let t=0;t<14000;t+=50)s.advance(50);
 s.stim.fbDecay=dec; s.stim.fbSign=sign;
 for(let t=0;t<2500;t+=50)s.advance(50);
 console.log(`amp${amp} dec${dec} sign${sign} ee14=${ee14}:`,JSON.stringify(s.lcdText().map(r=>r.replace(/[-]/g,c=>'#'+c.charCodeAt(0)))));
}
run(800,7,-1); run(200,3,-1); run(800,8.5,-1); run(800,7,-1,0); run(800,7,-1,30);
run(800,7,-1,20); run(800,7,-1,10); run(200,2,-1); run(600,7,-1); run(1000,8,-1);
run(400,9.5,-1); run(800,8,-1);
