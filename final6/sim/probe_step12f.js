/* Screen-change times (1ms) + first frame entries, absolute. node probe_step12f.js */
const fs=require('fs'),path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require('./felezsim.js');
function loadEep(){const e=new Uint8Array(1024).fill(255);
 for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)e[a+i]=parseInt(l.substr(9+2*i,2),16);}return e;}
const eep=loadEep(); const symf=path.join(__dirname,'symbols_fw.json');
const sc=JSON.parse(fs.readFileSync(symf,'utf8')).addr;
function run(hex,sym,isOrig,label){
 const s=new FelezSim({hex,symbols:sym,eeprom:eep.slice(),skipDataSeed:true});
 Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5});
 const frames=[]; s.pcWatch=new Map([[(isOrig?0x2854>>1:sc.fj_frame>>1),c=>{if(frames.length<3)frames.push(c.cycles/20000);}]]);
 let prev='';
 const ev=[];
 for(let t=0;t<11500;t+=1){s.advance(1);const x=s.lcdText().join('|');
   if(x!==prev){ if(t>8500)ev.push(t+' '+JSON.stringify(x)); prev=x;}}
 console.log(label,'first frames ms:',frames.map(v=>v.toFixed(2)).join(', '));
 console.log(label,'screen changes >8500ms:'); for(const e of ev)console.log(' ',e);
}
run(X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json',true,'ORACLE');
run(path.join(__dirname,'../hex/x3_335_clone_final.hex'),symf,false,'CLONE');
