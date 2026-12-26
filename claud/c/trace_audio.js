// From claud/c:  node trace_audio.js && gcc test_audio.c -o t -lm && ./t < au.txt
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
const c=s.cpu,d=c.data,w=a=>d[a]|(d[a+1]<<8),tick=c.tick.bind(c),out=[];
let force=null,pend=null;
const inp=()=>{const Y=w(28);return [w(0x53f),w(0x53d),w(Y+0x16c),w(4),d[19],d[0x654],d[0x63f],d[0x63e],d[0x625],d[17],d[Y+0x16f]];};
const st=()=>{const Y=w(28);return [d[0xb0],d[0xb1],d[0xb3],d[0x47],d[0x62b],d[Y+0x16e],w(Y),d[Y+0x173]];};
c.tick=()=>{const pc=c.pc*2;
  if(force&&(pc===0x3564||pc===0x2a6e)){d[0x654]=force[0];d[0x63f]=force[1];d[0x63e]=force[2];}  // test hook
  if(pc===0x3564)pend=[1,0,...inp(),...st()];
  else if(pc===0x37e0)pend=[2,0,...inp(),...st()];
  else if(pc===0x2a6e)pend=[3,d[0x61f],...inp(),...st()];
  else if(pend&&((pend[0]===1&&pc===0x37c0)||(pend[0]===2&&(pc===0x384e||pc===0x3a36))||(pend[0]===3&&(pc===0x2abc||pc===0x2abe)))){
    out.push(pend[0]!==3||out.length%3===0?[...pend,...st()].join(' '):'');pend=null;}
  return tick();};
const T=[[40,60,1],[60,150,1],[60,90,-1],[35,200,-1],[25,45,1],[90,20,1]];
let i=0;
for(let mode=1;mode<=12;mode++)for(const [voice,hum] of [[1,0],[1,3],[0,5]]){
  force=[mode,voice,hum];const [amp,tau,sign]=T[i++%T.length];
  s.stim.tgt=null;s.advance(600);s.stim.tgt={amp,tau,sign};s.advance(700);}
fs.writeFileSync('au.txt',out.filter(x=>x).join('\n'));console.log('records',out.filter(x=>x).length);
