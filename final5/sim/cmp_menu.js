const fs=require('fs');
const X='/workspace/project/FelezJoo-PI/firmware/x3clone';
const {FelezSim}=require(X+'/sim/felezsim.js');
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
function mk(hex,sym){const s=new FelezSim({hex,symbols:sym,eeprom:eep.slice(),skipDataSeed:true});
  Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5});return s;}
const o=mk(X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json');
const c=mk('/workspace/project/FelezJoo-PI/agent2/fw/fw.hex','/workspace/project/FelezJoo-PI/agent2/sim/symbols_fw.json');
const g=s=>s.lcd.grid.map(r=>r.join(''));
for(let t=0;t<15000;t+=200){o.advance(200);c.advance(200);}
o.key('OK',true); c.key('OK',true); o.advance(120); c.advance(120);
o.key('OK',false); c.key('OK',false); o.advance(400); c.advance(400);
console.log('menu open   o',JSON.stringify(g(o)),'\n            c',JSON.stringify(g(c)));
for(let k=0;k<3;k++){
  o.key('DOWN',true); c.key('DOWN',true); o.advance(150); c.advance(150);
  o.key('DOWN',false); c.key('DOWN',false); o.advance(300); c.advance(300);
  console.log('DOWN x'+(k+1)+'  o',JSON.stringify(g(o)),'\n            c',JSON.stringify(g(c)));
}
o.key('RIGHT',true); c.key('RIGHT',true); o.advance(150); c.advance(150);
o.key('RIGHT',false); c.key('RIGHT',false); o.advance(300); c.advance(300);
console.log('RIGHT     o',JSON.stringify(g(o)),'\n            c',JSON.stringify(g(c)));
o.key('OK',true); c.key('OK',true); o.advance(150); c.advance(150);
o.key('OK',false); c.key('OK',false); o.advance(2500); c.advance(2500);
console.log('after OK exit o',JSON.stringify(g(o)),'\n               c',JSON.stringify(g(c)));
