// From claud/c:  node trace_balance.js && gcc test_balance.c -o t && ./t < bal.txt
const fs=require('fs'), X=__dirname+'/../../firmware/x3clone';
const {FelezSim}=require(X+'/sim/felezsim.js');
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
const out=[];
for(const [fbSatUs,fbDecay,fbAmp,noise] of [[10,10,400,0],[10,10,400,2],[10,10,400,4],[14,10,400,0],[20,10,900,0],[6,10,150,2],[10,4,900,0]]){
  const s=new FelezSim({hex:X+'/x3_reference/x3_335_firmware_full.hex',symbols:X+'/sim/symbols_x3.json',eeprom:eep,skipDataSeed:true});
  Object.assign(s.stim,{fbSatUs,fbAmp,fbDecay,fbSign:-1,noise});
  s.advance(12000);
  const c=s.cpu,d=c.data,w=a=>d[a]|(d[a+1]<<8),tick=c.tick.bind(c);let r=null;
  const state=()=>{const Y=w(28);return [w(10),d[0x62a],d[0x624],d[0x61b],d[0x61c],w(Y+40),d[Y+0x172],d[Y+0x175],d[0x619],d[0x61a],
    ...Array.from({length:100},(_,i)=>w(0x54f+2*i))];};
  c.tick=()=>{const pc=c.pc*2;
    if(pc===0x858)r={before:state(),delay:0,off:0,lcd:' '.repeat(16)};
    if(r){if(pc===0xbcc)r.tab=Array.from({length:100},(_,i)=>w(0x46f+2*i));
      if(pc===0xd64){r.delay=d[0x62b];r.off=d[0x641];}
      if(pc===0xd8e)r.lcd=s.lcdText()[1];
      if(pc===0x449c){out.push([d[0x620],r.delay,r.off,...[...r.lcd.padEnd(16)].map(x=>x.charCodeAt(0)),...r.tab,...r.before,...state()].join(' '));r=null;}}
    return tick();};
  for(let k=0;k<5;k++){s.key('DOWN',true);s.advance(60);s.key('DOWN',false);s.advance(4000);}
  console.log(fbSatUs,fbDecay,fbAmp,noise,'balances',out.length,JSON.stringify(s.lcdText()));}
fs.writeFileSync('bal.txt',out.join('\n'));
