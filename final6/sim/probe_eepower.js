/* Power-cycle EEPROM sharing: edit settings on each image (LCD-polling, so both
 * land on identical values), then boot each image on the OTHER image's EEPROM
 * and compare the resulting EEPROM + status line. */
const fs=require('fs'),path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require('./felezsim.js');
function loadEep(f){const e=new Uint8Array(1024).fill(255);
 for(const l of fs.readFileSync(X+'/x3_reference/'+f,'utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)e[a+i]=parseInt(l.substr(9+2*i,2),16);}return e;}
const OX=X+'/x3_reference/x3_335_firmware_full.hex', OS=X+'/sim/symbols_x3.json';
const CX=path.join(__dirname,'../hex/x3_335_clone_final.hex'), CS=path.join(__dirname,'symbols_fw.json');
function mk(hex,sym,eep){const s=new FelezSim({hex,symbols:sym,eeprom:eep,skipDataSeed:true});
 Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5});return s;}
function adv(s,ms){for(let t=0;t<ms;t+=10)s.advance(10);}
function txt(s){return s.lcdText().join('|');}
function holdUntil(s,key,pred,maxMs=6000){s.key(key,true);let t=0;while(t<maxMs&&!pred(txt(s))){adv(s,50);t+=50;}s.key(key,false);adv(s,250);return pred(txt(s));}
function edit(hex,sym,eep){
 const s=mk(hex,sym,eep.slice()); adv(s,14000);
 holdUntil(s,'OK',t=>t.includes('Frequency'));
 // Frequency: hold RIGHT until 210 (poll both rows)
 holdUntil(s,'RIGHT',t=>{const m=t.match(/Frequency\s+(\d+)/);return m && +m[1]>=210;});
 // to Volume row: DOWN until 'Volume' visible, then RIGHT until 4
 holdUntil(s,'DOWN',t=>t.includes('Volume'));
 holdUntil(s,'RIGHT',t=>/Volume\s+4\s/.test(t)||/Volume\s+4$/.test(t.trim())||/Volume\s+4/.test(t));
 // to Ground row: UP until 'Ground' visible then RIGHT until 7
 holdUntil(s,'UP',t=>t.includes('Ground'));
 holdUntil(s,'RIGHT',t=>/Ground\s+7/.test(t));
 const atExit=txt(s);
 holdUntil(s,'OK',t=>t.startsWith('S')&&/F21\d/.test(t));
 adv(s,1500);
 return {ee:Uint8Array.from(s.eepromBackend.memory),lcd:s.lcdText(),atExit};
}
function boot(hex,sym,eep,label){
 const s=mk(hex,sym,Uint8Array.from(eep)); adv(s,14000);
 return {ee:Uint8Array.from(s.eepromBackend.memory),lcd:s.lcdText()};
}
function diff(a,b){const d=[];for(let i=0;i<1024;i++)if((a[i]|0)!==(b[i]|0))d.push(i+':'+(a[i]|0).toString(16)+'/'+(b[i]|0).toString(16));return d;}
for(const ef of ['x3_335_eeprom_full.hex','x3_335_eeprom_demo.hex']){
 const base=loadEep(ef);
 const eo=edit(OX,OS,base), ec=edit(CX,CS,base);
 console.log('==',ef);
 console.log(' edit O atExit:',eo.atExit,'LCD:',JSON.stringify(eo.lcd));
 console.log(' edit C atExit:',ec.atExit,'LCD:',JSON.stringify(ec.lcd));
 console.log(' edit EEPROM diffs:',diff(eo.ee,ec.ee).length,diff(eo.ee,ec.ee).slice(0,8).join(' '));
 const bo=boot(OX,OS,ec.ee), bc=boot(CX,CS,eo.ee);   // cross-shared EEPROMs
 console.log(' cross-boot O-on-C-EE LCD:',JSON.stringify(bo.lcd));
 console.log(' cross-boot C-on-O-EE LCD:',JSON.stringify(bc.lcd));
 console.log(' cross-boot EEPROM diffs:',diff(bo.ee,bc.ee).length,diff(bo.ee,bc.ee).slice(0,8).join(' '));
 console.log(' EE[0..15] O:',Array.from(bo.ee.slice(0,16)).map(x=>x.toString(16)).join(' '));
 console.log(' EE[0..15] C:',Array.from(bc.ee.slice(0,16)).map(x=>x.toString(16)).join(' '));
}
