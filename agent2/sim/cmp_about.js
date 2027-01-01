const fs=require('fs');
const X='/workspace/project/FelezJoo-PI/firmware/x3clone';
const {FelezSim}=require(X+'/sim/felezsim.js');
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
function mk(hex,sym){const s=new FelezSim({hex,symbols:sym,eeprom:eep.slice(),skipDataSeed:true});
  Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5,tgt:null});return s;}
const o=mk(X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json');
const c=mk('/workspace/project/FelezJoo-PI/final5/hex/x3_335_clone.hex','symbols_fw.json');
const g=s=>JSON.stringify(s.lcd.grid.map(r=>r.join('')));
const step=(n)=>{for(let i=0;i<n;i++){o.advance(1);c.advance(1);}};
step(750);
o.key('OK',true);c.key('OK',true);step(120);o.key('OK',false);c.key('OK',false);step(400);
for(let k=0;k<12;k++){o.key('DOWN',true);c.key('DOWN',true);step(150);o.key('DOWN',false);c.key('DOWN',false);step(300);}
console.log('About row  o',g(o),'\n           c',g(c));
for(const k of ['RIGHT','LEFT','OK']){
  o.key(k,true);c.key(k,true);step(150);o.key(k,false);c.key(k,false);step(1200);
  console.log(k.padEnd(10),'o',g(o),'\n           c',g(c));
}
