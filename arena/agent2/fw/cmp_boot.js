// From claud/fw:  node cmp_boot.js [pulse_us] [freq_hz] [fbSatUs] [fbDecay] [fbAmp]
// Builds the power-up firmware and compares balance pulses, screens and Delay with the original.
const fs=require('fs'),{execSync}=require('child_process'),X=__dirname+'/../../firmware/x3clone';
const {FelezSim}=require(X+'/sim/felezsim.js');
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
const [pw,freq,fbSatUs,fbDecay,fbAmp]=[160,200,10,10,400].map((d,i)=>+(process.argv[2+i]||d));
execSync(`cd ${__dirname} && avr-gcc -mmcu=atmega328p -DF_CPU=20000000UL -DFJ_T0=520 -Os fj_main.c fj_boot.c fj_hw.c fj_lcd_hw.c fj_search.c -lm -o fw.elf && avr-objcopy -O ihex fw.elf fw.hex`);
function run(hex){
  const e=eep.slice();e[0]=freq&255;e[1]=freq>>8;e[2]=pw&255;e[3]=pw>>8;
  const s=new FelezSim({hex,symbols:X+'/sim/symbols_x3.json',eeprom:e,skipDataSeed:true});
  Object.assign(s.stim,{fbSatUs,fbAmp,fbDecay,fbSign:-1,noise:0});
  const c=s.cpu,ev=[],screens=[];
  for(const [addr,name] of [[0x7a,'ADC'],[0x25,'PORTB']]){const h=c.writeHooks[addr];
    c.writeHooks[addr]=(v,old,a,m)=>{const o=c.data[addr];
      if(name==='PORTB'){if((v^o)&4)ev.push([c.cycles,v&4?'TXoff':'TXon']);}
      else ev.push([c.cycles,'ADC='+v.toString(16)]);
      return h?h(v,old,a,m):undefined;};}
  let prev='';
  for(let t=20;t<=12000;t+=20){s.advance(20);const x=s.lcdText().join('|');if(x!==prev){screens.push([t,x]);prev=x;}}
  return {ev,screens};}
function pulses(ev){const P=[];for(let i=0;i<ev.length&&P.length<14;i++){if(ev[i][1]!=='TXon')continue;
  let a=i;while(a>0&&ev[a][1]!=='ADC=0')a--;const t=ev[i][0];const l=ev.slice(a,i).map(x=>(x[0]-t)+':'+x[1]);
  let k=i,n=0;while(n<7&&k<ev.length){l.push((ev[k][0]-t)+':'+ev[k][1]);if(ev[k][1].startsWith('ADC=d'))n++;k++;}
  P.push({t,list:l.join(' ')});}return P;}
const O=run(X+'/x3_reference/x3_335_firmware_full.hex'),N=run(__dirname+'/fw.hex');
const a=pulses(O.ev),b=pulses(N.ev);let ok=0;const bad=[];
for(let p=0;p<14;p++){const g=p?a[p].t-a[p-1].t===b[p].t-b[p-1].t:true;if(a[p]&&b[p]&&a[p].list===b[p].list&&g)ok++;else bad.push(p);}
console.log('pulse',pw,'freq',freq,'fb',fbSatUs,fbDecay,fbAmp,': balance pulses identical',ok,'of 14',bad.length?'differ: '+bad:'');
// screens: every text that stays for more than 250 ms, up to the first search screen
const cut=S=>{const out=[];for(const v of S){out.push(v);if(/(Balancing|Coil Error) +\d/.test(v[1]))break;}return out;};
const stable=S=>S.filter((v,i)=>i===S.length-1||S[i+1][0]-v[0]>250);
const so=stable(cut(O.screens)),sn=stable(cut(N.screens));
const same=so.length===sn.length&&so.every((v,i)=>v[1]===sn[i][1]);
const dt=same?Math.max(...so.map((v,i)=>Math.abs(v[0]-sn[i][0]))):-1;
console.log(' screens',so.length,'/',sn.length,same?'same text, max time difference '+dt+' ms':'DIFFERENT');
if(!same){console.log(' o',JSON.stringify(so));console.log(' n',JSON.stringify(sn));}
