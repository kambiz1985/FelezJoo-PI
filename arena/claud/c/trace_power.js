// From claud/c:  node trace_power.js && gcc test_power.c -o t && ./t < pw.txt
const fs=require('fs'), X=__dirname+'/../../firmware/x3clone';
const {FelezSim}=require(X+'/sim/felezsim.js');
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
const s=new FelezSim({hex:X+'/x3_reference/x3_335_firmware_full.hex',symbols:X+'/sim/symbols_x3.json',eeprom:eep,skipDataSeed:true});
Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:2});
s.advance(12000);
const c=s.cpu,d=c.data,w=a=>d[a]|(d[a+1]<<8),tick=c.tick.bind(c),out=[];let f=null,adc=0;
const seen={};
c.tick=()=>{const pc=c.pc*2,Y=w(28);
  if(pc===0x44f2)adc=d[30]|(d[31]<<8);
  if(pc===0x451c)out.push(['A',adc,d[30]|(d[31]<<8)].join(' '));
  if(pc===0x4598)f={dv:w(Y+0x16c),old:w(0x543),vol:d[0x63f],flag:w(Y),st:0,beep:0};
  if(f){if(pc===0x45f0)f.st=2; if(pc===0x4680)f.st=1; if(pc===0x4632)f.beep=1;
    if(pc===0x4686){out.push(['P',f.dv,f.old,f.vol,f.flag,f.st,f.beep].join(' '));seen[f.st]=s.lcdText()[1];f=null;}}
  return tick();};
for(const v of (process.argv[2]||'16.2,15,14.5,14.2,13.9,14.0,12,12.1,10.2,9.9,9.8,8.6,8.3,8,14.4,11,7.5,16').split(',').map(Number)){s.stim.batVolts=v;s.advance(700);}
fs.writeFileSync('pw.txt',out.join('\n'));console.log('records',out.length,JSON.stringify(seen));
