// Usage: node tools/build-web.cjs [working-directory] [output.html]
const fs = require('node:fs'), path=require('node:path');
const root = path.join(__dirname,'..');
const work = path.resolve(process.argv[2]||path.join(root,'.pio','web'));
fs.mkdirSync(work,{recursive:true});
const wasm = path.join(work,'espeeps.wasm');
const zig = process.env.ZIG||'zig';
const lib = JSON.parse(require('node:child_process').execFileSync(zig,['env'],{encoding:'utf8'})).lib_dir;
const flags = ['clang','-cc1','-triple','wasm32-unknown-unknown','-emit-obj','-std=c++11',
    '-Oz','-Wall','-Wextra','-fno-rtti','-ffreestanding','-target-feature','+bulk-memory',
    '-isystem',path.resolve(lib,'include')];
const symbols = ['start_game','press','advance','frame','snapshot','info','set_time','choose','type_name','read_name'];
const sources = ['tools/web.cpp','src/game.cpp','src/building.cpp','src/house.cpp','src/build-ui.cpp','src/cat.cpp','src/wardrobe.cpp','src/hud.cpp','src/welcome.cpp','src/resident.cpp','src/layers.cpp','src/scene.cpp','src/shop.cpp','src/furniture.cpp','src/catalogue.cpp'];
const run = args=>require('node:child_process').execFileSync(zig,args,{cwd:root,stdio:'inherit'});
const objects=sources.map(src=>{
    const obj=path.join(work,path.basename(src)+'.o');
    run([...flags,src,'-o',obj]);
    return obj;
});
run(['wasm-ld','--no-entry','--export-memory','--strip-all',...symbols.map(s=>'--export='+s),...objects,'-o',wasm]);
const web=path.join(__dirname,'player.html');
if(fs.existsSync(web)){
    const target = path.resolve(process.argv[3]||path.join(root,'ESPeeps.html'));
    const html = fs.readFileSync(web,'utf8').replace('@@WASM@@',fs.readFileSync(wasm).toString('base64'));
    fs.writeFileSync(target,html);
    console.log('Saved '+target);
}
