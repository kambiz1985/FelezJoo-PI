const fs=require('fs');
const X='/workspace/project/FelezJoo-PI/firmware/x3clone';
const {FelezSim}=require(X+'/sim/felezsim.js');
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
function mk(hex,sym){const s=new FelezSim({hex,symbols:sym,eeprom:eep.slice(),skipDataSeed:true});
  Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:(+process.argv[5]||0),tgt:null,batVolts:16.5});return s;}
const o=mk(X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json');
const c=mk('/workspace/project/FelezJoo-PI/final5/src/../hex/x3_335_clone.hex','/workspace/project/FelezJoo-PI/agent2/sim/symbols_fw.json');
const g=s=>s.lcd.grid.map(r=>r.join(''));
for(let t=0;t<12500;t+=250){o.advance(250);c.advance(250);}
const amp=+process.argv[2]||60, tau=+process.argv[3]||150, sign=+process.argv[4]||1;
o.stim.tgt={amp,tau,sign}; c.stim.tgt={amp,tau,sign};
let seen=new Set(), diffs=0, first=null;
for(let t=12500;t<24500;t+=250){
  o.advance(250); c.advance(250);
  const ro=g(o).join('|'), rc=g(c).join('|');
  if(ro!==rc){diffs++; if(!first)first=[t,ro,rc];}
  seen.add(g(o)[0]+' || '+g(o)[1]);
}
console.log('amp',amp,'tau',tau,'sign',sign,'| frame samples with LCD diff:',diffs,'of',(24500-12500)/250);
if(first)console.log('first diff at',first[0],'\n  o',JSON.stringify(first[1]),'\n  c',JSON.stringify(first[2]));
console.log('last  o',JSON.stringify(g(o)),'\n      c',JSON.stringify(g(c)));
console.log('oracle distinct screens:');
for(const s of seen)console.log('  ',JSON.stringify(s));
