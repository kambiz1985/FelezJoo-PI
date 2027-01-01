const fs=require('fs');
const X='/home/user/FelezJoo-PI/firmware/x3clone';
const {FelezSim}=require(X+'/sim/felezsim.js');
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
function mk(hex,sym){const s=new FelezSim({hex,symbols:sym,eeprom:eep.slice(),skipDataSeed:true});
  Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5});return s;}
const o=mk(X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json');
const c=mk('/home/user/FelezJoo-PI/final6/sim/../hex/x3_335_clone_final.hex','/home/user/FelezJoo-PI/final6/sim/symbols_fw.json');
const lcd=s=>s.lcd.grid.map(r=>r.join(''));
for(let t=0;t<14000;t+=200){o.advance(200);c.advance(200);}
function show(tag){console.log(tag,'\n  o',JSON.stringify(lcd(o)),'\n  c',JSON.stringify(lcd(c)));}
show('before');
o.key('UP',true); c.key('UP',true);
o.advance(120); c.advance(120);
show('UP held 60ms');
o.key('UP',false); c.key('UP',false);
o.advance(300); c.advance(300);
show('after UP 1');
o.key('UP',true); c.key('UP',true); o.advance(120); c.advance(120);
o.key('UP',false); c.key('UP',false); o.advance(300); c.advance(300);
show('after UP 2');
o.key('UP',true); c.key('UP',true); o.advance(120); c.advance(120);
o.key('UP',false); c.key('UP',false); o.advance(300); c.advance(300);
show('after UP 3 (back to view 0)');
o.key('RIGHT',true); c.key('RIGHT',true); o.advance(120); c.advance(120);
o.key('RIGHT',false); c.key('RIGHT',false); o.advance(600); c.advance(600);
show('after RIGHT (sens+1)');
o.key('DOWN',true); c.key('DOWN',true); o.advance(50); c.advance(50);
o.key('DOWN',false); c.key('DOWN',false); o.advance(3000); c.advance(3000);
show('after DOWN re-balance');
