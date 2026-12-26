// From claud/c:  node trace_lcd.js && gcc test_lcd.c -o t -lm && ./t < lcd.txt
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
let force=null,B=null,I=null,col=0,cells=Array(16).fill(32),lab=null,sign=0;
c.tick=()=>{const pc=c.pc*2;
  if(force!==null&&pc===0x31c0)d[0x642]=force;   // test hook
  if(pc===0x37c0){const Y=w(28);B=['B',w(0x53d),d[17],w(Y+0x34),w(Y+0x36),w(Y+0x38),d[20],d[0x431]];cells.fill(32);}
  if(pc===0x31b2){cells.fill(32);cells.splice(0,3,73,68,58);I=true;lab=null;}
  if((B||I)&&pc===0x478a)col=d[w(28)];
  if((B||I)&&pc===0x47d4){if(col<16)cells[col]=d[26];col++;}
  if(pc===0x33e4)lab=(d[26]|(d[27]<<8))===0x417?0:1; if(pc===0x33fe)lab=2;
  if(pc===0x3402)sign=d[w(28)+19];
  if(I&&pc===0x3462){if(lab!==null)out.push(['I',d[w(28)+0x16f],lab,d[0x62b],sign,...cells].join(' '));I=null;}
  if(B&&pc===0x3a14){out.push([...B,...cells].join(' '));B=null;}
  return tick();};
for(const setting of [null,0,7]){force=setting;
  for(const [amp,tau,sign_] of [[40,60,1],[60,150,1],[80,35,1],[25,45,1],[60,90,-1],[35,200,-1],[20,90,1],[70,300,1],[95,110,-1]]){
    s.stim.tgt=null;s.advance(700);s.stim.tgt={amp,tau,sign:sign_};s.advance(800);}}
fs.writeFileSync('lcd.txt',out.join('\n'));console.log('records',out.length);
