// From claud/c:  node trace_echo.js && gcc test_echo.c -o t && ./t < echo.txt
const fs=require('fs'), X=__dirname+'/../../firmware/x3clone';
const {FelezSim}=require(X+'/sim/felezsim.js');
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
const out=[],seen={};
for(const fbSatUs of [6,10,14,20]) for(const fbDecay of [4,10,20]) for(const fbAmp of [150,400,900]){
  const s=new FelezSim({hex:X+'/x3_reference/x3_335_firmware_full.hex',symbols:X+'/sim/symbols_x3.json',eeprom:eep,skipDataSeed:true});
  Object.assign(s.stim,{fbSatUs,fbAmp,fbDecay,fbSign:-1,noise:4});
  const c=s.cpu,d=c.data,tick=c.tick.bind(c);let tab=null,echo=null;
  c.tick=()=>{if(c.pc===0xbcc/2){tab=[];for(let i=0;i<100;i++)tab.push(d[0x46f+2*i]|(d[0x470+2*i]<<8));}
    if(c.pc===0xc9a/2&&echo===null)echo=d[0x620];return tick();};
  for(let k=0;k<40&&echo===null;k++)s.advance(250);
  if(echo===null){console.log('not reached',fbSatUs,fbDecay,fbAmp);continue;}
  seen[echo]=(seen[echo]||0)+1;out.push(echo+' '+tab.join(' '));}
fs.writeFileSync('echo.txt',out.join('\n'));console.log('echo values seen',seen);
