const fs=require('fs'),path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require('./felezsim.js');
function loadEep(){const e=new Uint8Array(1024).fill(255);
 for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)e[a+i]=parseInt(l.substr(9+2*i,2),16);}return e;}
const s=new FelezSim({hex:X+'/x3_reference/x3_335_firmware_full.hex',symbols:X+'/sim/symbols_x3.json',eeprom:loadEep(),skipDataSeed:true});
Object.assign(s.stim,{fbSatUs:10,fbAmp:800,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5});
const ev=[]; const orig=s.lcdByte.bind(s); let armed=false;
s.lcdByte=(b,rs)=>{ if(armed)ev.push([rs,'0x'+(s.cpu.pc*2).toString(16),b]); return orig(b,rs); };
for(let t=0;t<14000;t+=50)s.advance(50);
s.stim.fbDecay=7; armed=true;
for(let t=0;t<400;t+=50)s.advance(50);
armed=false;
// find the C80 followed by 'I'
for(let i=0;i<ev.length;i++){ if(!ev[i][0]&&ev[i][2]===0x80){
 console.log(ev.slice(i,i+40).map(e=>(e[0]?'D':'C')+e[2].toString(16).padStart(2,'0')+'@'+e[1]).join(' ')); break; } }
function rd(a){let o='';for(let i=0;i<24;i++){const c=s.cpu.data[a+i];if(!c)break;o+=String.fromCharCode(c);}return o;}
console.log('RAM 0x3DE',JSON.stringify(rd(0x3DE)),' 0x415',JSON.stringify(rd(0x415)),' buf643',JSON.stringify(rd(0x643)));
