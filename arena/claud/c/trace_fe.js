// From claud/c:  node trace_fe.js && gcc test_fe.c -o t -lm && ./t < fe.txt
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
let k=null,rec=null;
c.tick=()=>{const pc=c.pc*2,Y=w(28);
  if(pc===0x31c0){if(k!==null)d[0x642]=k;   // test hook: force the setting
    const bits=(w(Y+36)|(w(Y+38)<<16))>>>0;
    rec={in:[w(Y+0x168),w(Y+50),w(Y+0x16a),w(Y+48),bits,d[Y+0x16f],d[0x642],d[0x626],d[Y+0x174],d[Y+0x170]],shown:0,label:0,val:0,sign:0};}
  else if(rec){
    if(pc===0x33e4){const p=d[26]|(d[27]<<8);rec.label=p===0x417?0:1;}
    else if(pc===0x33fe)rec.label=2;
    else if(pc===0x3402)rec.sign=d[Y+19];
    else if(pc===0x342c){rec.shown=1;rec.val=d[0x62b];}
    else if(pc===0x3462){out.push([...rec.in,d[Y+0x170],rec.shown,rec.label,rec.val,rec.sign].join(' '));rec=null;}}
  return tick();};
for(const setting of [null,0,3,30]){k=setting;
  for(const [amp,tau,sign] of [[40,60,1],[60,150,1],[80,35,1],[25,45,1],[60,90,-1],[35,200,-1],[90,20,1],[70,300,1],[50,12,-1]]){
    s.stim.tgt=null;s.advance(700);s.stim.tgt={amp,tau,sign};s.advance(800);}
  console.log('setting',setting,'records',out.length);}
fs.writeFileSync('fe.txt',out.join('\n'));
