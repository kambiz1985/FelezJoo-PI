/* Oracle menu-entry loop timestamps + clone lcdByte timestamps around menu entry.
 *   node probe_menuphase2.js
 */
const fs=require('fs'),path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require('./felezsim.js');
function loadEep(){const e=new Uint8Array(1024).fill(255);
 for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)e[a+i]=parseInt(l.substr(9+2*i,2),16);}return e;}
const eep=loadEep();
const symf=path.join(__dirname,'symbols_fw.json');
{ // oracle pc timestamps
 const s=new FelezSim({hex:X+'/x3_reference/x3_335_firmware_full.hex',symbols:X+'/sim/symbols_x3.json',eeprom:eep.slice(),skipDataSeed:true});
 Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5});
 const marks=[]; s.pcWatch=new Map();
 for(const a of [0x120c,0x127a,0x12d2,0x1404,0x1bfe,0x1c72]) s.pcWatch.set(a>>1,c=>marks.push(a.toString(16)+'@'+(c.cycles/20000).toFixed(2)));
 const adv=ms=>{for(let t=0;t<ms;t+=10)s.advance(10);};
 adv(15000); s.key('OK',true); adv(120); s.key('OK',false); adv(1200);
 console.log('ORACLE marks after OK:',marks.join(' '));
}
{ // clone lcdByte timestamps
 const s=new FelezSim({hex:path.join(__dirname,'../hex/x3_335_clone_final.hex'),symbols:symf,eeprom:eep.slice(),skipDataSeed:true});
 Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5});
 const log=[]; let armed=false; const tArm=()=>s.cpu.cycles/20000;
 const orig=s.lcdByte.bind(s);
 s.lcdByte=(b,rs)=>{ if(armed)log.push((rs?'D':'C')+b.toString(16).padStart(2,'0')+'@'+tArm().toFixed(1)); return orig(b,rs);};
 const adv=ms=>{for(let t=0;t<ms;t+=10)s.advance(10);};
 adv(15000); armed=true; s.key('OK',true); adv(120); s.key('OK',false); adv(1200);
 console.log('CLONE lcdByte after OK (first 60):',log.slice(0,60).join(' '));
}
