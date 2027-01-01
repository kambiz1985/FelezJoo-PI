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
s.advance(300);
const cpu=s.cpu;
const hist=new Map(); let last=cpu.cycles;
const origTick=cpu.tick.bind(cpu);
let prevPc=cpu.pc;
cpu.tick=()=>{const cyc=cpu.cycles;
  const key=(prevPc>>8)<<8;
  hist.set(key,(hist.get(key)||0)+(cyc-last));
  last=cyc; prevPc=cpu.pc; origTick();};
s.runCycles(20*70000);
cpu.tick=origTick;
const tot=[...hist.values()].reduce((a,b)=>a+b,0);
console.log('total cycles',tot, (tot/20/1000).toFixed(2)+'ms');
[...hist.entries()].sort((a,b)=>b[1]-a[1]).slice(0,18).forEach(([k,v])=>
  console.log('0x'+k.toString(16).padStart(4,'0')+'-0x'+(k+255).toString(16), (v/20).toFixed(0)+'us', (100*v/tot).toFixed(1)+'%'));
