// Page-level (64 B) execution profile + transition list for ONE original frame.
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
const hist=new Map(); const trans=[];
let curPage=-1, pageStart=0, lastPc=0, seen=0;
const origTick=cpu.tick.bind(cpu);
cpu.tick=()=>{
  const pc=cpu.pc, cyc=cpu.cycles;
  const page=lastPc>>6;
  if(page!==curPage){
    if(curPage>=0){ hist.set(curPage,(hist.get(curPage)||0)+(cyc-pageStart)); trans.push([curPage,pageStart,cyc]); }
    curPage=page; pageStart=cyc;
  }
  lastPc=pc; origTick();};
s.runCycles(20*70000);
cpu.tick=origTick;
if(curPage>=0){hist.set(curPage,(hist.get(curPage)||0)+(cpu.cycles-pageStart)); trans.push([curPage,pageStart,cpu.cycles]);}
const t0=trans.length?trans[0][1]:0;
// find two 0x2a pages (sum) to delimit a frame
const idx=trans.map((t,i)=>(t[0]>=0xa0&&t[0]<=0xb2)?i:-1).filter(i=>i>=0);
console.log('pages', [...new Set(trans.map(t=>t[0]))].sort((a,b)=>a-b).map(p=>'0x'+(p*64).toString(16)).join(' '));
const A=idx[0], B=idx[idx.length-1];
console.log('frame transitions', A, B, 'of', trans.length);
for(let i=A;i<B;i++){const [pg,st,en]=trans[i];
  console.log('page 0x'+(pg*64).toString(16).padStart(4,'0'), 'dur='+((en-st)/20).toFixed(1)+'us', 'at='+((st-t0)/20).toFixed(1));}
