/* Oracle ID/FE row0 writes (goto + chars) in target frames.
 * node probe_idfe.js [amp] [decay] [sign]   (sign: fbSign, default -1) */
const fs=require('fs'),path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require('./felezsim.js');
function loadEep(){const e=new Uint8Array(1024).fill(255);
 for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)e[a+i]=parseInt(l.substr(9+2*i,2),16);}return e;}
const amp=+(process.argv[2]||800), dec=+(process.argv[3]||7), sign=+(process.argv[4]||-1);
const s=new FelezSim({hex:X+'/x3_reference/x3_335_firmware_full.hex',symbols:X+'/sim/symbols_x3.json',eeprom:loadEep(),skipDataSeed:true});
Object.assign(s.stim,{fbSatUs:10,fbAmp:amp,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5});
const ev=[]; let armed=false;
s.onLcdChar=(ch,row,col)=>{ if(armed&&row===0)ev.push({t:+(s.cpu.cycles/20000).toFixed(1),col,ch:String.fromCharCode(ch)}); };
for(let t=0;t<14000;t+=50)s.advance(50);
s.stim.fbDecay=dec; s.stim.fbSign=sign;
for(let t=0;t<300;t+=50)s.advance(50);
armed=true;
for(let t=0;t<1500;t+=50)s.advance(50);
console.log('final LCD:',JSON.stringify(s.lcdText()));
// group by goto bursts: print stream with col markers
let out='',lastCol=-99;
for(const e of ev){ if(e.col!==lastCol+ (out?1:0) && e.col!==lastCol+1) out+=' <goto'+e.col+'>'; out+=e.ch; lastCol=e.col; }
console.log(out.slice(0,600));
