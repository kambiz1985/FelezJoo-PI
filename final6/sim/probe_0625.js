const fs=require('fs'),path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require('./felezsim.js');
function loadEep(){const e=new Uint8Array(1024).fill(255);
 for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)e[a+i]=parseInt(l.substr(9+2*i,2),16);}return e;}
function run(hex,symf,orig,label){
 const s=new FelezSim({hex,symbols:symf,eeprom:loadEep(),skipDataSeed:true});
 Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5});
 const adv=ms=>{for(let t=0;t<ms;t+=10)s.advance(10);};
 const rd=()=> orig? s.cpu.data[0x625] : s.cpu.data[NOTEOFF];
 adv(14000); const boot=rd();
 s.key('OK',true); adv(120); s.key('OK',false);
 for(let i=0;i<20;i++){ if(s.lcdText().join('|').includes('Volume'))break; s.key('DOWN',true); adv(200); s.key('DOWN',false); adv(300); }
 // RIGHT x3 with polling on digit
 for(let k=0;k<3;k++){ s.key('RIGHT',true); let t=0; const want=String(3+k);
   while(t<2000 && !new RegExp('Volume\\s+'+want+'\\b').test(s.lcdText()[1])){adv(50);t+=50;} s.key('RIGHT',false); adv(250); }
 const atVol=s.lcdText().join('|');
 s.key('OK',true); {let t=0; while(t<8000 && s.lcdText().join('|').includes('Volume')){adv(50);t+=50;}} s.key('OK',false); adv(800);
 console.log(label,'boot [0x625]=',boot,'| at Volume:',atVol,'| after exit [0x625]=',rd(),'EE7=',s.eepromBackend.memory[7],'LCD',JSON.stringify(s.lcdText()));
}
const NOTEOFF=parseInt(process.argv[2],16);
run(X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json',true,'ORACLE');
run(path.join(__dirname,'../hex/x3_335_clone_final.hex'),path.join(__dirname,'symbols_fw.json'),false,'CLONE');
