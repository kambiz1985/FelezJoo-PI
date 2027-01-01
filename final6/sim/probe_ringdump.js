const fs=require('fs'),path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require('./felezsim.js');
function loadEep(){const e=new Uint8Array(1024).fill(255);
 for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)e[a+i]=parseInt(l.substr(9+2*i,2),16);}return e;}
const sym=JSON.parse(fs.readFileSync(path.join(__dirname,'symbols_fw.json'),'utf8')).addr;
function state(s,orig){
 const d=s.cpu.data, dv=s.cpu.dataView;
 if(orig) return {ring:[1,2,3,4,5,6,7,8,9,10].map(i=>dv.getUint16(0x54d+2*i,true)),idx:d[0x62a],wait:d[0x624],thr:d[10]|(d[11]<<8)};
 return {ring:[1,2,3,4,5,6,7,8,9,10].map(i=>dv.getUint16(sym.ring+2*i,true)),idx:d[sym.idx],wait:'?',thr:dv.getUint16(sym.thr,true)};
}
function run(hex,symf,orig,label,changeGround){
 const s=new FelezSim({hex,symbols:symf,eeprom:loadEep(),skipDataSeed:true});
 Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5});
 const adv=ms=>{for(let t=0;t<ms;t+=10)s.advance(10);};
 adv(14000);
 const before=state(s,orig);
 s.key('OK',true); adv(120); s.key('OK',false);
 for(let i=0;i<10;i++){ if(s.lcdText().join('|').includes('Ground'))break; s.key('DOWN',true); adv(200); s.key('DOWN',false); adv(300); }
 const atGround=s.lcdText().join('|');
 if(changeGround){ s.key('RIGHT',true); /* hold until value shows 6 */ let t=0;
   while(t<3000 && !/\b6\b/.test(s.lcdText().join('|'))){adv(50);t+=50;} s.key('RIGHT',false); adv(300); }
 const beforeExit=s.lcdText().join('|');
 s.key('OK',true); {let t=0; while(t<8000 && s.lcdText().join('|').includes('Ground')){adv(50);t+=50;}} s.key('OK',false);
 const atExit=state(s,orig); adv(1500);
 const after=state(s,orig);
 console.log(label,changeGround?'GROUND 5->6':'nochange');
 console.log(' before     ',JSON.stringify(before));
 console.log(' atGround   ',atGround,'| beforeExit:',beforeExit);
 console.log(' atExit      ',JSON.stringify(atExit));
 console.log(' afterExit+1.5s',JSON.stringify(after),'LCD',JSON.stringify(s.lcdText()),'EE12=',s.eepromBackend.memory[12]);
}
const OX=X+'/x3_reference/x3_335_firmware_full.hex', OS=X+'/sim/symbols_x3.json';
const CX=path.join(__dirname,'../hex/x3_335_clone_final.hex'), CS=path.join(__dirname,'symbols_fw.json');
run(OX,OS,true,'ORACLE',true);
run(CX,CS,false,'CLONE',true);
run(OX,OS,true,'ORACLE',false);
run(CX,CS,false,'CLONE',false);
