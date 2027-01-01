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
const dv=s.cpu.dataView, u16=a=>dv.getUint16(a,true);
const reg=(d,i)=>d[i]|(d[i+1]<<8);
s.pcWatch=new Map(); const L=[];
const snap=(cpu,tag)=>{const d=cpu.data,Y=reg(d,28);
  L.push({c:cpu.cycles,tag,sum:reg(d,2),Y42:u16(Y+42),Y44:u16(Y+44),thr:reg(d,10),
    ring:[1,2,3,4,5].map(i=>u16(0x54d+2*i)), idx:d[0x62a], win:[d[0x62c],d[0x62d]], ph:d[0x61f], Y});};
s.pcWatch.set(0x2b2e>>1,(c)=>snap(c,'afterSum'));
s.pcWatch.set(0x2ca2>>1,(c)=>snap(c,'afterInit'));
s.pcWatch.set(0x3de2>>1,(c)=>snap(c,'baseUpd'));
s.advance(250);
for(const e of L) console.log((e.c/20).toFixed(0).padStart(9), e.tag, 'sum='+e.sum, 'Y42='+e.Y42, 'Y44='+e.Y44,
  'thr='+e.thr, 'ring='+JSON.stringify(e.ring), 'idx='+e.idx, 'win='+JSON.stringify(e.win), 'ph='+e.ph, 'Y=0x'+e.Y.toString(16));
