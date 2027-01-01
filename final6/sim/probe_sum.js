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
const d=s.cpu.data, dv=s.cpu.dataView;
const u16=a=>dv.getUint16(a,true);
console.log('RAM: 0x61F',d[0x61f],'0x62C',d[0x62c],'0x62D',d[0x62d],'0x629',d[0x629],
 '0x656',d[0x656],'0x620',d[0x620],'0x627',d[0x627],'0x628',d[0x628],'0x626',d[0x626]);
s.pcWatch=new Map(); const L=[];
s.pcWatch.set(0x2b2e>>1,(cpu)=>{const Y=cpu.data[28]|(cpu.data[29]<<8);
  L.push({c:cpu.cycles, sum:u16(0x2a+Y), prev:u16(0x2c+Y), r10:cpu.data[10]|(cpu.data[11]<<8),
   r2:u16(0), start:cpu.data[0x62c], end:cpu.data[0x62d], ph:cpu.data[0x61f]});});
s.pcWatch.set(0x2aea>>1,(cpu)=>{L.push({c:cpu.cycles,mark:'sum'});});
s.advance(60);
for(const e of L) console.log((e.c/20).toFixed(0).padStart(9), e.mark||('sum='+e.sum+' prev='+e.prev+' r10='+e.r10+' r2='+e.r2+' win=['+e.start+','+e.end+') ph='+e.ph));
