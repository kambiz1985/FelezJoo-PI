// From claud/c:  node trace_menu.js [seed] [steps] && gcc test_menu.c -o t && ./t < menu.txt
const fs=require('fs'), X=__dirname+'/../../firmware/x3clone';
const {FelezSim}=require(X+'/sim/felezsim.js');
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
const SEED=+(process.argv[2]||1), STEPS=+(process.argv[3]||45);
let rnd=SEED*2654435761>>>0; const rand=n=>{rnd=(Math.imul(rnd,1664525)+1013904223)>>>0;return (rnd>>>8)%n;};
const out=[];
// value patches put each walk close to the limits
const P=[{},{0:997&255,1:997>>8,6:9,7:1},{12:9,13:2,14:1,8:2},{2:105,3:0,10:11,9:64},{9:60,11:46,12:1,7:9}];
for(let walk=0;walk<P.length;walk++){
  const e=eep.slice(); for(const [a,v] of Object.entries(P[walk]))e[a]=v;
  const s=new FelezSim({hex:X+'/x3_reference/x3_335_firmware_full.hex',symbols:X+'/sim/symbols_x3.json',eeprom:e,skipDataSeed:true});
  Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0}); s.advance(12000);
  const scr=()=>s.lcdText().join('');
  let drawn=0;const c=s.cpu,tick=c.tick.bind(c);c.tick=()=>{if(c.pc===0x47d4/2)drawn++;return tick();};
  // a tap the firmware did not notice draws nothing: press again
  const tap=k=>{for(let j=0;j<3;j++){const n=drawn;s.key(k,true);s.advance(150);s.key(k,false);s.advance(800);if(drawn!==n)break;}};
  tap('OK'); s.advance(1500);
  out.push(['N',e[0]|e[1]<<8,e[2]|e[3]<<8,e[9],e[11],e[12],e[13],e[14],e[6],e[8],e[7],e[10]].join(' '));
  const rec=k=>out.push([k,...[...scr()].map(c=>c.charCodeAt(0))].join(' '));
  rec(9);
  let cur=0;
  for(let i=0;i<STEPS;i++){
    let k=rand(10); k = k<1?0 : k<4?1 : k<7?2 : 3;      // UP DOWN LEFT RIGHT
    if(cur>10&&k>1)k=1;                                 // skip sub-screens
    if(k===0)cur=(cur+12)%13; if(k===1)cur=(cur+1)%13;
    tap(['UP','DOWN','LEFT','RIGHT'][k]); rec(k);
  }
  console.log('walk',walk,'done');
}
fs.writeFileSync('menu.txt',out.join('\n'));
