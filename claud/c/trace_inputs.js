// From claud/c:  node trace_inputs.js && gcc test_inputs.c -o t && ./t < in.txt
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
const arr=(a,n)=>Array.from({length:n},(_,i)=>w(a+2*i));let R=null,S=null;
c.tick=()=>{const pc=c.pc*2;
  if(pc===0x3f4e){const Y=w(28);R=['R',...arr(0x46f,48),d[21],...arr(Y+0xb2,30),...arr(Y+0x76,30),...arr(Y+0x3a,30)];}
  else if(pc===0x414c&&R){const Y=w(28);out.push([...R,w(Y+50),w(Y+48),w(Y+46)].join(' '));R=null;}
  else if(pc===0x2d8a){const Y=w(28);S=['S',...arr(0x46f,48),w(Y+50),w(Y+48),w(Y+46),d[18],...arr(Y+0x13e,20),...arr(Y+0x116,20),...arr(Y+0xee,20)];}
  else if(pc===0x306a&&S){const Y=w(28);out.push([...S,w(Y+0x16a),w(Y+0x168),w(Y+0x166),d[Y+0x174]].join(' '));S=null;}
  return tick();};
for(const [amp,tau,sign] of [[40,60,1],[60,150,1],[80,35,1],[25,45,1],[60,90,-1],[35,200,-1],[90,20,1],[70,300,1],[50,12,-1]]){
  s.stim.tgt=null;s.advance(2500);s.stim.tgt={amp,tau,sign};s.advance(1200);}
fs.writeFileSync('in.txt',out.join('\n'));console.log('records',out.length);
