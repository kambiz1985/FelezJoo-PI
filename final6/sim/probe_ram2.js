const fs=require('fs'), path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require(X+'/sim/felezsim.js');
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
const freq=+(process.argv[2]||200), pw=+(process.argv[3]||160);
eep[0]=freq&255;eep[1]=freq>>8;eep[2]=pw&255;eep[3]=pw>>8;
const s=new FelezSim({hex:X+'/x3_reference/x3_335_firmware_full.hex',symbols:X+'/sim/symbols_x3.json',eeprom:eep,skipDataSeed:true});
Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0});
for(let t=0;t<13000;t+=50){s.advance(50); if(s.lcd.grid[1].join('').startsWith('_')) break;}
const d=s.cpu.data;
console.log('EEPROM[0..24]', Array.from(eep.slice(0,24)).join(','));
for(let base=0x400;base<0x500;base+=16){
  let row=[];
  for(let i=0;i<16;i++) row.push(d[base+i].toString(16).padStart(2,'0'));
  console.log('0x'+base.toString(16)+': '+row.join(' '));
}
const buf=[];for(let a=0x400;a<0x500;a++){const c=d[a];buf.push(c>=32&&c<127?String.fromCharCode(c):'\u00b7');}console.log('RAM 0x400..0x4FF as text:\n'+buf.join(''));
console.log('--- words 0x54x/0x55x');
const dv=s.cpu.dataView;
for(let a=0x540;a<0x560;a+=2) process.stdout.write('0x'+a.toString(16)+'='+dv.getUint16(a,true)+' ');
console.log();
console.log('LCD',JSON.stringify(s.lcdText()));
