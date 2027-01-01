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
const marks=[];
s.pcWatch=new Map();
s.pcWatch.set(0x2aea>>1,c=>marks.push({c:c.cycles,t:'sum',ph:c.data[0x61f]}));
s.pcWatch.set(0x2854>>1,c=>marks.push({c:c.cycles,t:'frame'}));
s.advance(400);
const on=s.pb2Events.filter(e=>e.level===0).map(e=>e.cycle);
console.log('frame/sum marks:');
for(const m of marks.slice(0,10)) console.log(' ', m.t, (m.c/20).toFixed(0), 'phase='+m.ph);
// pulses between first two sums
const s0=marks.find(m=>m.t==='sum'), s1=marks.filter(m=>m.t==='sum')[1], s2=marks.filter(m=>m.t==='sum')[2];
function between(a,b){const P=on.filter(c=>c>a.c&&c<b.c);return P.map((c,i)=>i?(c-P[i-1]).toFixed(0):'-');}
console.log('pulses between sum1..sum2:', between(s0,s1).join(' '));
console.log('pulses between sum2..sum3:', between(s1,s2).join(' '));
const fr=marks.filter(m=>m.t==='frame');
console.log('frame entries:', fr.slice(0,6).map(m=>(m.c/20).toFixed(0)).join(' '));
const first=on.find(c=>c>s0.c), last=[...on].reverse().find(c=>c<s1.c);
console.log('sum->first pulse', ((first-s0.c)/20).toFixed(1),'us; last pulse->sum', ((s1.c-last)/20).toFixed(1),'us');
