const fs=require('fs'), path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require(X+'/sim/felezsim.js');
const eep0=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep0[a+i]=parseInt(l.substr(9+2*i,2),16);}
const sens=+process.argv[2];
const eep=eep0.slice(); eep[15]=sens;
const s=new FelezSim({hex:X+'/x3_reference/x3_335_firmware_full.hex',symbols:X+'/sim/symbols_x3.json',eeprom:eep,skipDataSeed:true});
Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0});
for(let t=0;t<14000;t+=50){s.advance(50); if(s.lcd.grid[1].join('').startsWith('_')) break;}
const d=s.cpu.data;
console.log('sens',sens,'ram627',d[0x627],'r17',d[17],'r16',d[16]);
// dump flash bytes the code would read: Z=0xFE4C+sens masked in the sim
const Z=((0xFE4C+sens)&0xffff);
const w=Z>>1; console.log('progMem[0x'+w.toString(16)+'] =', s.cpu.progMem[w]&0xff, s.cpu.progMem[w]>>8);
