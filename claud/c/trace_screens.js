// From claud/c:  node trace_screens.js && gcc test_screens.c -o t && ./t < sc.txt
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
const open={};let view=null,st=null;
const start=(k,inp,col)=>{open[k]={inp,col:col||0,cells:Array(16).fill(32)};};
const stop=k=>{const o=open[k];if(o){out.push([k,...o.inp,...o.cells].join(' '));delete open[k];}};
c.tick=()=>{const pc=c.pc*2,Y=w(28);
  if(view!==null&&(pc===0x3bfc||pc===0x78e))d[0x626]=view;                 // test hooks
  if(st&&pc===0x78e){d[0x627]=st[0];d[0x641]=st[1];d[4]=st[2]&255;d[5]=st[2]>>8;}
  if(pc===0x78e)start('S',[d[0x626],d[0x627],d[0x641],w(4),w(8)]);
  if(pc===0x4520)start('B',[w(Y+0x16c)],12);
  if(pc===0x3a4e)start('L',[w(2),w(10),d[16],d[17],w(Y+40),w(0x61d)]);
  if(pc===0x3bfc){if(d[0x626]===1)start('V',[w(2)]);else if(d[0x626]===2)start('A',[w(Y+50),w(Y+48),w(Y+46),w(Y+0x16a),w(Y+0x168),w(Y+0x166)]);}
  const o=Object.values(open).pop();
  if(o&&pc===0x478a)o.col=d[Y];
  if(o&&pc===0x47d4){if(o.col<16)o.cells[o.col]=d[26];o.col++;}
  if(pc===0x856)stop('S'); if(pc===0x457e)stop('B'); if(pc===0x3bb6)stop('L');
  if(pc===0x3de2){stop('V');stop('A');}
  return tick();};
const go=(amp,tau,sign,ms)=>{s.stim.tgt=null;s.advance(600);s.stim.tgt={amp,tau,sign};s.advance(ms);};
for(const [volts,v] of [[16.2,1],[15.1,2],[14.8,0],[17.6,1],[20.0,2]]){
  s.stim.batVolts=volts;view=v;
  go(40,60,1,900);go(90,110,-1,3000);go(3,40,1,1500);go(5,60,-1,1500);
}
view=null;
for(const [v,x] of [[0,[15,20,200]],[0,[5,20,200]],[0,[15,5,200]],[0,[15,20,50]],[0,[30,99,999]],[1,null],[2,null],[0,null]]){
  view=v;st=x;s.stim.tgt=null;s.key('UP',true);s.advance(300);s.key('UP',false);s.advance(900);}
fs.writeFileSync('sc.txt',out.join('\n'));console.log('records',out.length);
