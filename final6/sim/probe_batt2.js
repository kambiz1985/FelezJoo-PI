const fs=require('fs'), path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require(X+'/sim/felezsim.js');
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
const s=new FelezSim({hex:X+'/x3_reference/x3_335_firmware_full.hex',symbols:X+'/sim/symbols_x3.json',eeprom:eep,skipDataSeed:true});
Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:+(process.argv[2]||16.5)});
for(let t=0;t<20000;t+=50){s.advance(50); if(s.lcd.grid[1].join('').startsWith('_')) break;}
const L=[];
s.pcWatch=new Map([[0x44f2>>1,(c)=>{ if(L.length<6) L.push([c.data[30]|(c.data[31]<<8), c.data[0x7c]]); }]]);
s.advance(80);
console.log('batV',s.stim.batVolts,'ADC',JSON.stringify(L),'LCD',JSON.stringify(s.lcdText()),'Y16C',s.cpu.dataView.getUint16(0x3f5,true));
