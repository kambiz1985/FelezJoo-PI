// Basic-block trace of ONE search frame of the ORIGINAL.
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
s.advance(300);           // let a few frames settle
const cpu=s.cpu;
let last=cpu.pc, blocks=[], cur=null;
const origTick=cpu.tick.bind(cpu);
cpu.tick=()=>{const pc=cpu.pc; const cyc=cpu.cycles;
  if(cur && pc===cur.end){cur.end=pc+2; cur.cyc=cyc;}
  else {cur={start:last,end:pc+2,cyc:cyc,at:cyc}; blocks.push(cur);}
  last=pc; origTick();};
const t0=cpu.cycles;
s.runCycles(20*70000);   // 70 ms
cpu.tick=origTick;
// print blocks between the first 0x2aea and the next 0x2aea
let a=-1,b=-1;
for(let i=0;i<blocks.length;i++){ if(blocks[i].start===0x2aea){ if(a<0)a=i; else {b=i;break;} } }
console.log('blocks total',blocks.length,'frame blocks',a,b);
for(let i=a;i<b;i++){const k=blocks[i];
  console.log('0x'+k.start.toString(16).padStart(4,'0')+'-0x'+(k.end-2).toString(16).padStart(4,'0'),
    't='+((k.at-t0)/20).toFixed(1)+'us');}
