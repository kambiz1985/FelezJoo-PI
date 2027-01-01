/* Menu key-sample phase: open menu identically in both images, then hold DOWN
 * starting at a fixed offset after the menu text first appears; record LCD
 * row-change times (1ms grid). Also records first menu-draw completion time.
 *   node probe_menuphase.js [holdDelayMs]
 */
const fs=require('fs'),path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require('./felezsim.js');
function loadEep(){const e=new Uint8Array(1024).fill(255);
 for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)e[a+i]=parseInt(l.substr(9+2*i,2),16);}return e;}
const eep=loadEep();
const symf=path.join(__dirname,'symbols_fw.json');
const holdDelay=+(process.argv[2]||400);
function run(hex,sym,label){
 const s=new FelezSim({hex,symbols:sym,eeprom:eep.slice(),skipDataSeed:true});
 Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5});
 let T=0; const adv=ms=>{for(let t=0;t<ms;t+=1){s.advance(1); T++;}};
 adv(15000);
 s.key('OK',true); adv(120); s.key('OK',false);
 // wait until menu text appears
 let tMenu=-1;
 for(let i=0;i<3000;i++){adv(1); if(s.lcdText()[0].includes('Frequency')){tMenu=T; break;}}
 const t0=T;
 adv(holdDelay);
 s.key('DOWN',true);
 const changes=[]; let prev=s.lcdText().join('|');
 for(let i=0;i<1200;i++){adv(1); const cur=s.lcdText().join('|');
   if(cur!==prev){changes.push((T-t0-holdDelay)+' '+JSON.stringify(s.lcdText())); prev=cur;}}
 console.log(label,'menuTextAt(rel run)=',tMenu,'holdStart=',t0+holdDelay,'firstChanges(ms after hold start):');
 for(const c of changes.slice(0,4))console.log('  ',c);
}
run(X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json','ORACLE');
run(path.join(__dirname,'../hex/x3_335_clone_final.hex'),symf,'CLONE');
