const fs=require('fs'),path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require('./felezsim.js');
function loadEep(){const e=new Uint8Array(1024).fill(255);
 for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)e[a+i]=parseInt(l.substr(9+2*i,2),16);}return e;}
const s=new FelezSim({hex:path.join(__dirname,'../hex/x3_335_clone_final.hex'),symbols:path.join(__dirname,'symbols_fw.json'),eeprom:loadEep(),skipDataSeed:true});
Object.assign(s.stim,{fbSatUs:10,fbAmp:800,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5});
const D=s.cpu.data, w16=a=>D[a]|(D[a+1]<<8);
for(let t=0;t<14000;t+=50)s.advance(50);
s.stim.fbDecay=7;
for(let t=0;t<2000;t+=50)s.advance(50);
console.log('LCD',JSON.stringify(s.lcdText()));
console.log('mean',w16(0x47e),w16(0x480),w16(0x482),'refv',w16(0x484),w16(0x486),w16(0x488));
console.log('histn',D[0x47d],'hidx',D[0x47c],'id',D[0x479],'fecnt',D[0x47a],'felabel',D[0x478],'view',D[0x5bb],'sig_u8',D[0x462]);
console.log('ref[0][0..5]',[0,1,2,3,4,5].map(i=>w16(0x4f9+2*i)));
