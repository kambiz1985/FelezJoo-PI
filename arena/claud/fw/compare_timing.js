// From claud/fw:  node compare_timing.js [pulse_us] [freq_hz] [fbSatUs]
// Builds hw_test.c and compares every TX / ADC / PD6 event, cycle by cycle, with the original.
const fs=require('fs'),{execSync}=require('child_process'),X=__dirname+'/../../firmware/x3clone';
const {FelezSim}=require(X+'/sim/felezsim.js');
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
const [pw,freq,fbSatUs]=[+(process.argv[2]||160),+(process.argv[3]||200),+(process.argv[4]||10)];
function run(hex,ms){
  const e=eep.slice();e[0]=freq&255;e[1]=freq>>8;e[2]=pw&255;e[3]=pw>>8;
  const s=new FelezSim({hex,symbols:X+'/sim/symbols_x3.json',eeprom:e,skipDataSeed:true});
  Object.assign(s.stim,{fbSatUs,fbAmp:400,fbDecay:10,fbSign:-1,noise:0});s.advance(ms);
  const c=s.cpu,ev=[];
  for(const [addr,name] of [[0x7a,'ADCSRA'],[0x25,'PORTB'],[0x2b,'PORTD']]){const h=c.writeHooks[addr];
    c.writeHooks[addr]=(v,old,a,m)=>{const o=c.data[addr];
      if(name==='PORTB'){if((v^o)&4)ev.push([c.cycles,v&4?'TXoff':'TXon']);}
      else if(name==='PORTD'){if((v^o)&64)ev.push([c.cycles,'PD6']);}
      else ev.push([c.cycles,'ADC='+v.toString(16)]);
      return h?h(v,old,a,m):undefined;};}
  s.advance(400);return {ev,echo:c.data[0x620]};}
function frames(ev){
  const P=[];
  for(let i=0;i<ev.length;i++){if(ev[i][1]!=='TXon')continue;
    let a=i;while(a>0&&ev[a][1]!=='ADC=0')a--;let z=i+1;while(z<ev.length&&ev[z][1]!=='ADC=0')z++;
    if(z===ev.length||ev[a][1]!=='ADC=0')continue;const t=ev[i][0];
    const l=ev.slice(a,z).map(x=>[x[0]-t,x[1]]);const off=l.findIndex(x=>x[1]==='TXoff');
    P.push({t,first:l[off+1][0],list:l.slice(0,off+6).map(x=>x.join(':')).join(' ')});} // up to the 5th conversion
  const F=[];let cur=[P[0]];
  for(let i=1;i<P.length;i++){if(Math.abs(P[i].first-P[i-1].first-32)<=2)cur.push(P[i]);else{if(cur.length===14)F.push(cur);cur=[P[i]];}}
  return F;}
const R=run(X+'/x3_reference/x3_335_firmware_full.hex',12000);
execSync(`cd ${__dirname} && avr-gcc -mmcu=atmega328p -DF_CPU=20000000UL -DPW=${pw} -DPER=${Math.round(1e6/freq)} -DECHO=${R.echo} -Os hw_test.c fj_hw.c -o hw.elf && avr-objcopy -O ihex hw.elf hw.hex`);
const O=frames(R.ev),N=frames(run(__dirname+'/hw.hex',50).ev);
let all=0,ok=0;
for(let f=0;f<Math.min(O.length,N.length);f++)for(let p=0;p<14;p++){all++;
  const gap=p?O[f][p].t-O[f][p-1].t===N[f][p].t-N[f][p-1].t:true;
  if(O[f][p].list===N[f][p].list&&gap)ok++;}
console.log('pulse',pw,'freq',freq,'echo',R.echo,': identical pulses',ok,'of',all);
process.exit(ok===all&&all?0:1);
