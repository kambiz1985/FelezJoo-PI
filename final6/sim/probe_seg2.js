const fs=require('fs'), path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require(X+'/sim/felezsim.js');
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
const which=process.argv[2]||'orig';
const hex = which==='orig'? X+'/x3_reference/x3_335_firmware_full.hex' : path.join(__dirname,'../hex/x3_335_clone_final.hex');
const symbols = which==='orig'? X+'/sim/symbols_x3.json' : path.join(__dirname,'symbols_fw.json');
if(process.argv[3]){eep[0]=+process.argv[3]&255;eep[1]=+process.argv[3]>>8;}
if(process.argv[4]){eep[2]=+process.argv[4]&255;eep[3]=+process.argv[4]>>8;}
const s=new FelezSim({hex,symbols,eeprom:eep.slice(),skipDataSeed:true});
Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5});
for(let t=0;t<20000;t+=50){s.advance(50); if(s.lcd.grid[1].join('').startsWith('_')) break;}
s.advance(200);
const marks=[];
s.pcWatch=new Map();
const W=(a,n)=>s.pcWatch.set(a>>1,(c)=>marks.push([c.cycles,n]));
if(which==='orig'){W(0x2854,'frame');W(0x2aea,'sum');W(0x2b70,'binit');W(0x2cbc,'detect');W(0x3464,'notgt');
  W(0x3564,'audio');W(0x37c0,'bar');W(0x3a16,'idle');W(0x3bb6,'up');W(0x3de2,'bupd');W(0x3f38,'ref');
  W(0x4170,'sens');W(0x4450,'keys');W(0x44c4,'batt');W(0x4686,'cnt');W(0x470a,'loopend');}
else{W(0x4e8,'frame');}
s.advance(200);
const t0=marks.length?marks[0][0]:0;
for(const [c,n] of marks) console.log(n.padEnd(8), ((c-t0)/20).toFixed(1));
