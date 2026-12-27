// From claud/c:  node trace_keys.js && gcc test_keys.c -o t && ./t < keys.txt
const fs=require('fs'), X=__dirname+'/../../firmware/x3clone';
const {FelezSim}=require(X+'/sim/felezsim.js');
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
const s=new FelezSim({hex:X+'/x3_reference/x3_335_firmware_full.hex',symbols:X+'/sim/symbols_x3.json',eeprom:eep,skipDataSeed:true});
Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:3});
s.advance(12000);
const c=s.cpu,d=c.data,tick=c.tick.bind(c),out=[];let p=null,v=null;
c.tick=()=>{const pc=c.pc*2;
  if(pc===0x422c)p={a:d[0x627],f:d[0x62b],i:d[0x61f],r:(d[0x26]>>3&1)^1,l:(d[0x26]>>5&1)^1};
  if(pc===0x42c8&&p){out.push(['S',p.a,p.f,p.i,p.r,p.l,d[0x627],d[0x61f]].join(' '));p=null;}
  if(pc===0x42fc)out.push(['T',d[0x627],d[17]].join(' '));
  if(pc===0x3bc4)v=d[0x626];
  if(pc===0x3bda&&v!==null){out.push(['V',v,d[0x626]].join(' '));v=null;}
  return tick();};
const press=(keys,ms,gap)=>{keys.forEach(k=>s.key(k,true));s.advance(ms);keys.forEach(k=>s.key(k,false));s.advance(gap||2500);console.log(keys.join('+'),ms,'sens',d[0x627]);};
press(['RIGHT'],60);press(['RIGHT'],2500);press(['LEFT'],60);press(['LEFT'],6000);press(['LEFT'],900);
press(['RIGHT'],700);press(['RIGHT','LEFT'],800);press(['RIGHT'],5000);press(['LEFT'],1300);
press(['UP'],100);press(['UP'],100);press(['UP'],100);press(['UP'],1500);
fs.writeFileSync('keys.txt',out.join('\n'));console.log('records',out.length);
