const fs=require('fs'),path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require('./felezsim.js');
function loadEep(){const e=new Uint8Array(1024).fill(255);
 for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)e[a+i]=parseInt(l.substr(9+2*i,2),16);}return e;}
const s=new FelezSim({hex:path.join(__dirname,'../hex/x3_335_clone_final.hex'),symbols:path.join(__dirname,'symbols_fw.json'),eeprom:loadEep(),skipDataSeed:true});
Object.assign(s.stim,{fbSatUs:10,fbAmp:800,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5});
const hits=[];
s.onLcdChar=(ch,row,col)=>{ if(row===1&&col===11)hits.push([(s.cpu.cycles/20000).toFixed(1),String.fromCharCode(ch)]); };
for(let t=0;t<14000;t+=50)s.advance(50);
s.stim.fbDecay=7;
for(let t=0;t<600;t+=50)s.advance(50);
console.log('clone row1 col11 writes:',hits.filter(h=>+h[0]>13800));
console.log('total',hits.length,'first at t=',hits[0]&&hits[0][0]);
