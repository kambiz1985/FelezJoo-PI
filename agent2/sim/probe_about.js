const fs=require('fs');
const X='/workspace/project/FelezJoo-PI/firmware/x3clone';
const {FelezSim}=require(X+'/sim/felezsim.js');
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
const s=new FelezSim({hex:X+'/x3_reference/x3_335_firmware_full.hex',
  symbols:X+'/sim/symbols_x3.json',eeprom:eep.slice(),skipDataSeed:true});
Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5,tgt:null});
const g=()=>JSON.stringify(s.lcd.grid.map(r=>r.join('')));
for(let t=0;t<15000;t+=200) s.advance(200);
s.key('OK',true); s.advance(120); s.key('OK',false); s.advance(400);
console.log('menu open', g());
const n=+(process.argv[2]||12);
for(let k=0;k<n;k++){ s.key('DOWN',true); s.advance(150); s.key('DOWN',false); s.advance(300); }
console.log('after DOWN x'+n, g());
s.key(process.argv[3]||'OK',true); s.advance(150); s.key(process.argv[3]||'OK',false);
for(let k=0;k<25;k++){ s.advance(20000); console.log('t+'+(k*1).toFixed(0), g()); }
