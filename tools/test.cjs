// Run after build-web.cjs. Exercises the firmware game code in WebAssembly.
const fs=require('node:fs'), path=require('node:path'), assert=require('node:assert/strict');
const filename=process.argv[2]||path.join(__dirname,'..','.pio','web','espeeps.wasm');
const mod=new WebAssembly.Module(fs.readFileSync(filename));
function boot(){
    let w=new WebAssembly.Instance(mod).exports;
    w.start_game();w.type_name(13);return w;
}
function saved(w){return new Int32Array(w.memory.buffer,w.snapshot(),53);}
// Names share a checkpoint with the rest of the home. Drafts never do.
{
    const w=new WebAssembly.Instance(mod).exports;
    const name=i=>{const p=new Uint8Array(w.memory.buffer,w.read_name(i),12);return String.fromCharCode(...p.slice(0,p.indexOf(0)));};
    const type=s=>{for(const c of s)w.type_name(c.charCodeAt(0));};
    const submit=()=>w.press(187,297);
    const key=i=>w.press(24+32*(i%7),162+32*Math.floor(i/7));
    const words=()=>new Int32Array(w.memory.buffer,w.snapshot(),59);
    w.start_game();assert.equal(w.info(34),1);w.frame();
    const original=[...words()];w.advance(12000);w.choose(8);
    assert.deepEqual([...words()],original);assert.equal(w.info(0),16);
    w.press(32,295);submit();
    assert.equal(name(0),'PIP');assert.equal(name(1),'TOAST');assert.equal(w.info(34),0);
    // Load a v3.3 save, with a full apartment payload and an empty suffix.
    const legacy=words();legacy.fill(0,53);legacy[11]=101;legacy[12]=9;legacy[13]=4;
    const keep=[...legacy].slice(0,53);
    w.start_game();assert.equal(w.info(34),1);
    w.press(84,65); // Selecting the already active field still replaces the default.
    for(const i of [22,8,11,11,14,22])key(i);
    w.press(92,101);assert.equal(w.info(34),2);
    for(const i of [14,19,8,18,27,18])key(i);
    assert.deepEqual([...words()].slice(0,53),keep);
    submit();assert.equal(w.info(34),0);
    assert.deepEqual([name(0),name(1)],['WILLOW','OTIS']);
    assert.deepEqual([...words()].slice(0,53),keep);
    const named=[...words()];w.start_game();assert.equal(w.info(34),0);
    assert.deepEqual([...words()],named);
    w.press(15,244);assert.equal(w.info(34),1);
    type('A');w.type_name(8);submit();assert.equal(w.info(34),1);
    type('Mary-Jane');w.type_name(9);type('Mr Bean');
    w.press(35,299);assert.deepEqual([...words()],named);
    w.press(14,244);type('Mary-Jane');w.type_name(9);type('Mr Bean');submit();
    assert.deepEqual([name(0),name(1)],['MARY-JANE','MR BEAN']);
    w.choose(11);w.advance(41);const t=w.info(4);assert.ok(t>0);
    w.press(14,244);type('abcdefghijklm');w.type_name(9);type('cat-');submit();
    assert.equal(w.info(34),2);w.advance(999);assert.equal(w.info(4),t);
    type('Light');w.type_name(13);w.frame();
    assert.equal(w.info(34),0);assert.equal(w.info(4),t);
    assert.deepEqual([name(0),name(1)],['ABCDEFGHIJK','CAT-LIGHT']);
    words();w.start_game();assert.equal(name(1),'CAT-LIGHT');assert.equal(w.info(9),101);
    console.log('First launch, defaults, touch typing, name length, blanks, cancellation, pause, v3.3 migration and reload passed.');
}

function reach(w,action){
    for(let n=0;n<350&&w.info(3);n++)w.advance(1);
    assert.equal(w.info(3),0,'failed to reach '+action);
    assert.equal(w.info(0),action);
    assert.ok(w.info(4)>0);
    w.frame();
}
function finish(w,action){
    reach(w,action);
    w.advance(w.info(4));
    assert.equal(w.info(0),16);
}
function snapshot(w,hide=0){
    const frame=new Uint16Array(w.memory.buffer,w.frame(hide),240*320);
    return frame.slice(24*240,232*240);
}
function slot(w,id){const v=saved(w)[17+id];return [v&255,v>>>8&255,v>>>16&255,v>>>24];}
const price=[12,20,38,14,32,54,10,24,42,0,40,75,0,30,62,10,26,44,6,14,28,8,16,26,5,18,26,8,12,19,12,9,15,8,17,20];
function fund(w,value=500){saved(w)[11]=value;w.start_game();}
function catalogue(w){
    w.press(133,10);assert.equal(w.info(11),2);
}
function select(w,id){
    catalogue(w);
    for(let n=0;n<Math.floor(id/6);n++)w.press(218,46);
    assert.equal(w.info(20),Math.floor(id/6));
    w.press((id%2)*120+60,99+(Math.floor(id%6/2))*72);
    assert.equal(w.info(11),4);assert.equal(w.info(21),id);
}
function buy(w,id,x,y,color){
    let paid=slot(w,id)[1]?0:price[id],cash=w.info(9);
    select(w,id);
    if(x!==undefined)w.press(x,y);
    if(color!==undefined)w.press(16+40*color,269);
    assert.ok(w.info(22)>0,'no space '+id);
    const expected=[w.info(23),w.info(22),w.info(24),w.info(25)];
    w.press(186,304);assert.equal(w.info(11),0);
    assert.equal(w.info(9),cash-paid);assert.deepEqual(slot(w,id),expected);
    assert.equal(w.info(29),1);
    return expected;
}
{
    const w=boot();assert.equal(w.info(9),0);
    assert.deepEqual([...saved(w)].slice(17).map((k,i)=>k?i:null).filter(n=>n!==null),[9,12]);
    assert.equal(w.info(29),1);
    saved(w).set([0x574c0002,15501,507,518,613,454]);w.start_game();
    assert.deepEqual([...saved(w)].slice(1,10),[15501,507,518,850,635,613,570,454,790]);
    const v2=[0x574c0201,14000,777,600,444,555,601,533,298,777,4,123,3,15,4,300,2];
    saved(w).set(v2);w.start_game();w.type_name(13);
    assert.deepEqual([...saved(w)].slice(1,13),v2.slice(1,13));assert.equal(w.info(16),6);
    for(const i of [30,25,16,10]){
        assert.equal(slot(w,i)[1],5);buy(w,i);
    }
    assert.equal(w.info(9),123);assert.equal(w.info(16),7);
    const valid=[...saved(w)];w.start_game();assert.deepEqual([...saved(w)],valid);
    saved(w)[17+12]=0;w.start_game();assert.equal(w.info(9),0);
    saved(w)[2]=-1;w.start_game();assert.equal(saved(w)[2],710);
}
for(let i=0;i<8;i++){
    const w=boot();w.press(30+60*(i%4),272+32*(i>>2));reach(w,i===6?10:i);
    const before=saved(w)[i+2];
    w.advance(w.info(4)-1);w.frame();assert.ok(saved(w)[i+2]>before);
    w.advance(1);assert.equal(saved(w)[i+2],1000);
    const s=[...saved(w)];w.advance(500);w.start_game();assert.deepEqual([...saved(w)],s);
}
for(const [x,y,activity] of [[113,138,0],[54,144,0],[18,134,1],[225,145,2],[187,135,3],[46,87,4],[169,73,8],[126,219,11],[53,55,13],[24,201,14]]){
    const w=boot();w.press(x,y);reach(w,activity);
}
for(const [i,activity] of [9,10,11,12,13].entries()){
    const w=boot();w.press(210,245);assert.equal(w.info(11),1);w.frame();
    w.press(40+(i%3)*80,270+(i>=3?32:0));
    if(i===0||i===3){assert.equal(w.info(11),2);assert.equal(w.info(20),i?3:1);}
    else reach(w,activity);
}
{
    const w=boot();w.press(202,200);assert.equal(w.info(11),2);
    w.press(14,48);assert.equal(w.info(20),5);w.press(198,45);assert.equal(w.info(20),0);
    w.press(183,94);w.press(63,267);w.press(115,197);w.frame();
    const time=w.info(5);w.advance(4200);assert.equal(w.info(5),time);
    w.press(206,306);assert.equal(w.info(9),0);assert.equal(slot(w,1)[1],0);
    reach(w,8);w.advance(299);assert.equal(w.info(9),0);w.advance(1);assert.equal(w.info(9),5);
    w.press(202,9);assert.equal(w.info(0),16);assert.equal(w.info(9),5);
    w.press(202,9);finish(w,8);assert.equal(w.info(28),1);assert.equal(w.info(9),25);
    buy(w,1,146,184,2);assert.equal(w.info(9),5);
    w.press(149,201);reach(w,5);
    catalogue(w);w.press(42,300);assert.equal(w.info(11),3);
    w.press(145,206);assert.equal(w.info(21),1);
    w.press(190,123);assert.equal(w.info(26),1);
    w.press(40,67);assert.equal(w.info(26),1);assert.equal(w.info(22),3);
    w.press(218,185);const x=w.info(23);w.press(14,306);assert.equal(w.info(23),x-4);
    w.press(219,267);w.press(172,302);assert.equal(slot(w,1)[2],5);
    assert.equal(w.info(9),5);assert.equal(w.info(0),16);
    select(w,1);w.press(87,302);assert.equal(slot(w,1)[1],5);
    buy(w,1);assert.equal(w.info(9),5);assert.equal(slot(w,1)[2],5);
    w.choose(0);finish(w,0);assert.equal(w.info(9),5);
}
for(let id=0;id<36;id++){
    const w=boot();fund(w);const before=snapshot(w);
    select(w,id);w.press(19,264);w.frame();w.press(216,9);
    assert.equal(w.info(9),500);assert.deepEqual(snapshot(w),before);
    const a=buy(w,id,163,187,(id+1)%6);w.frame();
    assert.equal(a[1],3);assert.equal(a[2],(id+1)%6);
    const s=[...saved(w)];w.start_game();assert.deepEqual([...saved(w)],s);
    buy(w,id);assert.equal(w.info(9),500-price[id]);
    if(id>=27){assert.ok(a[3]>=24);w.frame();}
    if(id===9||id===12){select(w,id);w.press(100,303);assert.equal(w.info(11),2);assert.ok(slot(w,id)[1]<5);}
}
console.log('Migration, eight needs, object interactions, all 36 items, move, store, preview, pause and purchases passed.');
{
    const w=boot();fund(w,800);
    buy(w,12,140,196);buy(w,9,210,198,1);
    w.press(137,212);reach(w,4);assert.equal(w.info(6),0);
    w.press(205,193);reach(w,8);assert.equal(w.info(6),0);
    w.press(203,9);buy(w,6,162,67);w.press(161,84);finish(w,9);
    for(let i=1;i<9;i++){w.choose(9);finish(w,9);assert.equal(w.info(16),5+Math.floor((i+1)/3));}
    buy(w,10,186,71);assert.equal(w.info(16),9);
    buy(w,11,187,70);assert.equal(w.info(16),10);
    assert.equal(slot(w,10)[1],5);assert.equal(slot(w,9)[1],5);
    w.choose(8);reach(w,8);w.advance(310);w.frame();assert.equal(w.info(15),10);
    w.advance(w.info(4));assert.equal(w.info(15),40);
    buy(w,9,201,73);assert.equal(w.info(16),8);assert.equal(slot(w,11)[1],5);
    buy(w,14,150,198);w.choose(4);reach(w,4);w.frame();assert.equal(w.info(6),0);
    buy(w,13,56,66);assert.equal(w.info(0),16);assert.equal(slot(w,14)[1],5);
    buy(w,1,149,189);buy(w,4,209,191);
    w.press(210,198);reach(w,6);assert.equal(w.info(1),149);
    w.advance(480);assert.equal(saved(w)[8],1000);
    buy(w,2,135,185);assert.equal(slot(w,1)[1],5);
    select(w,17);assert.equal(w.info(22),4);w.press(220,10);catalogue(w);w.press(35,302);assert.equal(w.info(11),3);
    w.press(161,84);assert.equal(w.info(21),6);w.press(103,301);assert.equal(slot(w,6)[1],5);
    buy(w,17,153,60);
    for(let n=0;w.info(42)&&n<625;n++)w.advance(1);
    assert.equal(w.info(38),2);assert.equal(w.info(44),27);
    w.press(w.info(30),w.info(31)+21);reach(w,11);assert.equal(w.info(6),2);
    const plant=buy(w,18,29,203);w.press(plant[0],211);finish(w,12);assert.equal(w.info(17),28800);
    w.frame();w.advance(28800);w.frame();assert.equal(w.info(29),1);
}
{
    const w=boot();const old=snapshot(w);
    catalogue(w);w.press(205,300);w.press(60,270);w.press(211,12);
    assert.equal(w.info(14),0);assert.deepEqual(snapshot(w),old);
    catalogue(w);w.press(205,300);assert.equal(w.info(11),5);
    const colors=[[49,58,1],[179,59,2],[164,194,3],[54,188,5],[85,140,3],[203,140,1]];
    for(const [x,y,t]of colors){w.press(x,y);w.press(t*40+20,262);w.frame();}
    w.press(190,304);assert.equal(w.info(14),1+2*8+3*64+5*512+3*(1<<15)+(1<<18));
    assert.notDeepEqual(snapshot(w),old);const latest=snapshot(w);saved(w);w.start_game();assert.deepEqual(snapshot(w),latest);
    for(let k=0;k<24;k++){w.set_time(k*60);w.frame();}
    w.press(11,11);const t=w.info(5);w.advance(5);assert.equal(w.info(5)-t,15);
    w.choose(8);while(w.info(7)<0)w.advance(1);
    w.choose(14);w.advance(120);assert.equal(w.info(6),0);
}
for(let furnished=0;furnished<=1;furnished++){
    const w=boot();
    if(furnished){
        fund(w,500);
        for(const id of [1,4,6,19,16,29,30,25])buy(w,id);
    }
    const cash=w.info(9);
    let minimum=1000;
    for(let k=0;k<7*1440;k++){
        w.advance(20);
        if(k%111===0)w.frame();
        assert.ok(w.info(0)!==8&&w.info(11)===0);
        assert.equal(w.info(9),cash);
        const s=saved(w);minimum=Math.min(minimum,...s.slice(2,10));
        assert.ok(w.info(1)>=11&&w.info(1)<=225&&w.info(2)>=71&&w.info(2)<=199);
        assert.equal(w.info(29),1);
    }
    console.log((furnished?'Furnished':'Starter')+' week, lowest need '+minimum+'/1000, books '+w.info(10));
    assert.equal(w.info(13),7);assert.ok(minimum>0);assert.equal(w.info(15),0);
}
{
    const w=boot();fund(w,9000);
    let seed=38291;
    const rand=n=>((seed=(Math.imul(seed,1664525)+1013904223)>>>0)>>>8)%n;
    for(let i=0;i<1200;i++){
        const id=rand(36);select(w,id);w.press(rand(240),rand(208)+24);w.press(rand(240),262);
        if(rand(3)===0)w.press(rand(74),301);
        if(rand(4)===0&&slot(w,id)[1])w.press(100,303);else w.press(180,303);
        if(w.info(11)>=2)w.press(w.info(11)===2?14:201,8);
        assert.equal(w.info(11),0);assert.equal(w.info(29),1);
        w.choose(rand(16));if(w.info(11)===2)w.press(15,10);
        w.advance(rand(530));w.frame();
        assert.equal(w.info(29),1);
        if(i%10===0){const s=[...saved(w)];w.start_game();assert.deepEqual([...saved(w)],s);}
    }
}
console.log('Moving activities, desk and book raises, painting, night lighting, autonomy and 1,200 random edits passed.');

// The free dress follows a migrated 3.4 save. Previewing and turning
// must not alter the wallet, the clock, the active job or the cat.
{
    const w=boot();
    const choose=i=>w.press(30+60*(i%4),218+(i>>2)*40);
    const open=()=>{w.press(86,76);assert.equal(w.info(11),6);};
    const wear=()=>w.press(173,299);
    const looks=[0,8,12,16,20,24,28,40];
    function pick(){return [w.info(5),w.info(9),w.info(30),w.info(31),w.info(36),w.info(37)];}
    assert.equal(w.info(36),0);
    open();const start=pick();w.press(20,101);assert.equal(w.info(35),7);
    const front=snapshot(w);w.press(41,294);assert.equal(w.info(45),1);assert.notDeepEqual(snapshot(w),front);
    w.advance(100);assert.deepEqual(pick(),start);wear();
    assert.equal(w.info(0),8);assert.equal(w.info(9),0);assert.equal(w.info(37),0);
    finish(w,8);assert.equal(w.info(9),20);
    w.press(200,243);w.press(204,304);assert.equal(w.info(11),6);
    choose(2);wear();assert.equal(w.info(36),2);assert.equal(w.info(9),8);
    w.snapshot();w.start_game();assert.equal(w.info(36),2);assert.equal(w.info(9),8);
    catalogue(w);w.press(123,302);assert.equal(w.info(11),6);choose(1);w.press(25,10);
    assert.equal(w.info(11),2);assert.equal(w.info(9),8);w.press(25,10);
    open();choose(1);wear();assert.equal(w.info(9),0);assert.equal(w.info(36),1);
    open();choose(2);wear();assert.equal(w.info(36),2);assert.equal(w.info(9),0);
    fund(w,500);
    for(let i=0;i<8;i++){
        open();choose(i);const cost=i<=2?0:looks[i];const cash=w.info(9);
        w.frame();wear();assert.equal(w.info(9),cash-cost);assert.equal(w.info(36),i);
        w.snapshot();w.start_game();assert.equal(w.info(36),i);w.frame();
        open();choose(i);wear();assert.equal(w.info(9),cash-cost);
        for(const a of [8,0,11,5,4]){w.choose(a);reach(w,a);w.frame();}
    }
    assert.equal(w.info(37),254);
    console.log('Eight looks, preview, pause, price checks, earnings, costume poses, reload and free changes passed.');
}
// Track the cat independently. Compare each flight with an unobstructed
// copy to check tread masks, and ask for a cuddle in mid-climb.
{
    const w=boot(),levels=new Set(),flights=new Set();
    w.choose(8);
    let px=w.info(30),py=w.info(31),active=0;
    for(let i=0;i<1800;i++){
        w.advance(1);
        const x=w.info(30),y=w.info(31),s=w.info(39);
        assert.ok(Math.abs(x-px)<=1&&Math.abs(y-py)<=2);
        assert.ok(y>=71&&y<=199&&x>=12&&x<=230);
        px=x;py=y;
        if(s<0)levels.add(w.info(38));
        else {
            flights.add(s+':'+w.info(41));
            const a=snapshot(w),b=snapshot(w,2);
            let visible=0;
            for(let v=y-26;v<=y+2;v++)for(let u=x-14;u<=x+14;u++){
                if(a[v*240+u]===b[v*240+u])continue;
                visible++;
                assert.ok(!(v>=72&&v<=78)&&!(v>=136&&v<=142)&&!(v>=143&&u>=89&&u<=93&&s===0),JSON.stringify({u,v,x,y,s,i}));
            }
            if(visible)active++;
        }
    }
    assert.equal(flights.size,4);assert.equal(levels.size,3);assert.ok(active>80);
    for(let flight=0;flight<2;flight++){
        const v=boot();v.choose(8);
        for(let j=0;j<1000&&(v.info(39)!==flight||v.info(40)<14);j++)v.advance(1);
        assert.equal(v.info(39),flight);v.choose(11);reach(v,11);
        assert.equal(v.info(39),-1);assert.equal(v.info(6),v.info(38));
        assert.equal(Math.abs(v.info(1)-v.info(30)),14);
        const x=v.info(30);v.advance(80);assert.equal(v.info(30),x);
        v.choose(1);v.advance(300);assert.notDeepEqual([v.info(30),v.info(31)],[x,199-64*(flight+1)]);
    }
    console.log('Cat travel, all floors, four stair directions, occlusion, meeting and release passed.');
}

// Compare the front layer with an unobstructed frame at identical lighting.
// Once the speech bubble clears, Pip must never overwrite a solid cutaway.
{
    const w=boot();w.advance(80);w.set_time(1085);
    const crossed=[0,0,0,0];let behind=0;
    function travel(a){
        w.choose(a);
        for(let n=0;n<360&&w.info(3);n++){
            w.set_time(1085);const frame=snapshot(w),reference=snapshot(w,1);
            const stair=w.info(7),x=w.info(1),y=w.info(2);
            if(stair>=0)crossed[stair+(a===14?2:0)]++;
            if(w.info(8)===0){
                function identical(l,t,r,b){
                    for(let v=t;v<=b;v++)for(let u=l;u<=r;u++){
                        if(frame[v*240+u]!==reference[v*240+u])
                          assert.fail('Foreground changed at '+u+','+v+' with Pip at '+x+','+y);
                    }
                }
                identical(52,136,151,142);identical(92,72,171,78);
                identical(104,28,108,71);identical(169,82,173,135);
                identical(89,143,93,199);identical(87,116,108,120);
                identical(117,60,128,61);
                if(stair===0){
                    identical(89,143,93,199);
                    identical(39,179,41,196);
                    if(x>73&&y>145)behind++;
                }
                if(stair===1)identical(160,115,162,134);
            }
            w.advance(1);
            assert.ok(Math.abs(w.info(1)-x)<=2&&Math.abs(w.info(2)-y)<=2);
        }
        assert.equal(w.info(3),0);assert.equal(w.info(0),a);
    }
    travel(13);travel(2);travel(7);travel(14);
    assert.deepEqual(crossed,[48,144,48,48]);assert.ok(behind>0);
}
for(let i=0;i<2;i++){
    const w=boot();
    if(i===1){w.press(76,202);reach(w,17);}
    function stairs(){if(i)w.press(147,132);else w.press(76,202);}
    stairs();for(let n=0;w.info(7)<0&&n<190;n++)w.advance(1);
    assert.equal(w.info(7),i);w.advance(19);
    const before=[w.info(1),w.info(2)];w.advance(1);
    stairs();w.advance(1);assert.deepEqual([w.info(1),w.info(2)],before);
    reach(w,17);assert.equal(w.info(6),i);
    stairs();reach(w,17);assert.equal(w.info(6),i+1);
    stairs();reach(w,17);assert.equal(w.info(6),i);
}
console.log('Layer pixels, wall crossings, stair taps, both directions and mid-flight reversals passed.');

// Check actual pixels on both directions of the 16-tick walk. At each
// heel strike the bright and shaded hands lead the opposite calf.
{
    const w=boot();
    for(const d of [-1,1]){
        w.choose(d<0?14:15);w.advance(4);
        let contact=0;
        for(let n=0;n<16;n++){
            const img=snapshot(w,2),x=w.info(1),y=w.info(2);
            const at=(u,v)=>img[(y+v)*240+x+d*u];
            if(n%8===0){
                contact=x+7*d;
                assert.deepEqual([at(8,-20),at(-8,-19),at(6,-5),at(-7,-5)],
                    n?[0xec8e,0xfe75,0xfe75,0xdc2d]:[0xfe75,0xec8e,0xdc2d,0xfe75]);
            }
            assert.equal(img[y*240+contact+(n%8===7?d:0)],0x20c4,'sliding foot');
            w.advance(1);
        }
    }
    console.log('Opposite arm and leg, heel contact, weight transfer and toe-off passed in both directions.');
}
function editor(w,id){
    if(w.info(11)!==7){catalogue(w);w.press(152,301);}
    assert.equal(w.info(11),7);w.frame();
    w.press(45+120*(id%2),49+36*(id>>1));
    assert.equal(w.info(11),8);assert.equal(w.info(46),id);
}
function confirm(w){w.press(187,302);assert.equal(w.info(11),7);assert.equal(w.info(29),1);}
function done(w){w.press(192,302);assert.equal(w.info(11),0);}
function plan(w){return [...new Uint8Array(w.memory.buffer,w.snapshot()+240,32)];}
{
    const w=boot(),start=plan(w),time=w.info(5);
    editor(w,0);w.press(141,266);w.press(175,302);assert.equal(w.info(11),8);
    assert.deepEqual(plan(w),start);w.press(20,12);done(w);
    fund(w,500);
    for(const i of [0,1]){
        const price=i?10:6;
        for(let c=1;c<6;c++){
            const before=w.info(9);editor(w,i);
            w.press(40*c+18,266);w.frame();assert.equal(w.info(47),price);
            confirm(w);assert.equal(w.info(9),before-price);
            assert.equal(plan(w)[6+i],c);
        }
        editor(w,i);w.press(51,262);assert.equal(w.info(47),0);confirm(w);
        assert.equal(plan(w)[14+i],63);
    }
    const original=plan(w);
    editor(w,2);w.press(141,189);w.advance(500);w.frame();w.press(24,11);
    assert.deepEqual(plan(w),original);assert.equal(w.info(5),time);
    // Put an entire bathroom downstairs, stacking the mirror over the basin.
    for(const [i,x] of [[4,118],[5,204],[6,166],[7,166]]){
        editor(w,i);w.press(x,199);w.press(84,269);confirm(w);
        assert.deepEqual(plan(w).slice(16+2*i,18+2*i),[x,0]);
    }
    done(w);
    for(const [x,y,action] of [[118,188,3],[204,207,2]]){
        w.press(x,y);reach(w,action);assert.equal(w.info(6),0);
        assert.ok(Math.abs(w.info(1)-x)<=4);
    }
    w.press(166,209);assert.equal(w.info(0),2); // Sink no longer requests a drink.
    w.press(166,186);assert.equal(w.info(11),6);w.press(22,12);
    editor(w,2);w.press(199,125);confirm(w);done(w);
    w.choose(0);reach(w,0);assert.equal(w.info(1),189);assert.equal(w.info(6),1);
    editor(w,9);w.press(101,128);w.press(100,270);confirm(w);
    assert.equal(plan(w)[4],79);assert.equal(plan(w)[5],0);
    for(const [id,x] of [[10,101],[11,143],[12,145]]){
        editor(w,id);w.press(x,135);confirm(w);
        assert.equal(plan(w)[id-10],x);
    }
    done(w);const before=plan(w);w.start_game();assert.deepEqual(plan(w),before);
    assert.equal(w.info(9),420);
    // Empty kitchen floor space can now be furnished too.
    const plant=buy(w,18,158,135);assert.equal(plant[1],7);
    w.choose(12);reach(w,12);assert.equal(w.info(6),1);
    console.log('Finish checkout, budget, cancellation, all partitions, relocated bathroom, new kitchen and six room colours passed.');
}
{
    const w=boot();w.choose(8);
    while(w.info(7)<0)w.advance(1);
    w.advance(14);const rise=w.info(32);
    editor(w,8);w.press(171,206);w.press(67,266);confirm(w);done(w);
    assert.equal(w.info(32),rise);assert.equal(w.info(33),-1);
    assert.equal(w.info(1),193-Math.round(rise*44/48));
    reach(w,8);assert.equal(w.info(6),2);
    for(let n=0;n<1900&&w.info(39)!==0;n++)w.advance(1);
    assert.equal(w.info(39),0);w.advance(6);const phase=w.info(40);
    editor(w,8);w.press(62,200);w.press(22,266);confirm(w);done(w);
    assert.equal(w.info(40),phase);assert.equal(w.info(30),40+Math.round(phase*44/48));
    for(let j=0;j<64;j++)w.advance(1);
    assert.notEqual(w.info(39),0);
    console.log('Moving and flipping occupied flights keeps each climber on the same step.');
}

// Exercise compact and crowded layouts in both editor and gameplay.
{
    const w=boot();fund(w,1200);let seed=89;
    const rnd=n=>((seed=(Math.imul(seed,1664525)+1013904223)>>>0)>>>8)%n;
    for(let j=0;j<420;j++){
        const i=rnd(13);editor(w,i);
        w.press(rnd(240),24+rnd(208));w.press(5+rnd(228),266);
        if(j%7===0)w.press(3+rnd(66),297);
        w.frame();confirm(w);done(w);
        if(j%11===0){
            const data=[...new Uint8Array(w.memory.buffer,w.snapshot(),272)];
            w.start_game();
            assert.deepEqual([...new Uint8Array(w.memory.buffer,w.snapshot(),272)],data);
        }
        w.choose(rnd(9));w.advance(12+rnd(85));w.frame();
        assert.equal(w.info(29),1);
    }
    w.choose(4);reach(w,4);
    console.log('420 layout edits, validity, save round trips and interrupted journeys passed.');
}

// A drink always follows the fridge, from a tap, the needs panel or an
// autonomous decision. Check the doors and glass with either facing.
{
    const w=boot();w.press(205,148);assert.equal(w.info(0),16);
    w.press(89,271);reach(w,1);assert.equal(w.info(1),29);
    w.advance(16);const lit=snapshot(w,3);
    catalogue(w);w.advance(500);w.press(21,12);
    assert.deepEqual(snapshot(w,3),lit);
    w.choose(0);assert.notDeepEqual(snapshot(w,3),lit);
    finish(w,0);assert.equal(saved(w)[2],1000);
    for(const [tone,x,level] of [[0,18,1],[1,217,0],[2,220,2],[3,21,0],[4,106,0],[5,218,2]]){
        const v=boot(),bottom=199-64*level;
        fund(v,60);editor(v,0);v.press(x,bottom+4);v.press(40*tone+18,266);confirm(v);
        if(tone===5){editor(v,12);v.press(206,75);confirm(v);}
        done(v);
        const h=plan(v);assert.deepEqual(h.slice(16,18),[x,level]);assert.equal(h[6],tone);
        v.start_game();
        const money=v.info(9);
        v.press(x,bottom-4);reach(v,1);
        const pos=v.info(1),dir=v.info(33);
        assert.equal(v.info(6),level);assert.equal(Math.sign(x-pos),dir);
        assert.ok(Math.abs(x-pos)<=11);
        const closed=snapshot(v,3);
        const fridge=image=>{
            const crop=[];
            // Exclude the sky-lit wall behind the two rounded corners.
            for(let y=bottom-41;y<=bottom;y++)crop.push(...image.subarray(y*240+x-10,y*240+x+11));
            return crop;
        };
        v.advance(15);
        assert.notDeepEqual(fridge(snapshot(v,3)),fridge(closed));
        v.advance(29);
        assert.deepEqual(fridge(snapshot(v,3)),fridge(closed));
        const orange=()=>snapshot(v,2).filter(pixel=>pixel===0xfc04).length;
        const full=orange();assert.ok(full>0);
        v.advance(94);assert.ok(orange()<full);
        v.advance(v.info(4));assert.equal(saved(v)[3],1000);assert.equal(v.info(9),money);
        saved(v)[3]=110;v.start_game();v.advance(151);reach(v,1);
        assert.equal(v.info(1),pos);assert.equal(v.info(6),level);
        finish(v,1);assert.equal(v.info(9),money);
    }
    console.log('Fridge taps, juice button, automatic thirst, six fridge finishes, mirrored sips, pause and interruption passed.');
}

// The roller blind must follow the actual toilet, including rooms much
// wider than the 44-pixel character mask. Compare the live result against
// the unoccluded room on the same tick, with the cat in the same place.
{
    const testBlind=(x,level,partition)=>{
        const w=boot(),bottom=199-64*level,top=level===2?7:bottom-56;
        if(x!==224||level!==1){
            editor(w,5);w.press(x,bottom+10);confirm(w);
            if(partition){editor(w,10+level);w.press(partition,bottom+4);confirm(w);}
            done(w);
        }
        const h=plan(w),wall=h[level],left=x<wall?7:wall+3,right=x<wall?wall-3:232;
        assert.deepEqual(h.slice(26,28),[x,level]);
        if(partition)assert.equal(wall,partition);
        w.choose(2);reach(w,2);
        assert.equal(w.info(4),180);
        let closed,previous=0;
        const ink=0x20c4;
        for(let tick=0;tick<180;tick++){
            if(tick<=36||tick===100||tick>=159){
                const image=snapshot(w),bare=snapshot(w,1);
                // No change to the neighbours, exterior or structural beams.
                const area=[];
                for(let y=0;y<208;y++){
                    const within=y>=top&&y<=bottom;
                    const start=240*y;
                    for(let u=0;u<240;u++){
                        if(within&&u>=left&&u<=right)area.push(image[start+u]);
                        else if(image[start+u]!==bare[start+u])
                            assert.fail('Blind overran room at '+u+','+y+' on tick '+tick);
                    }
                }
                const width=right-left+1;
                let drop=0;
                // Every point along the bottom rail has a dark outline.
                for(let y=0;y<=bottom-top;y++){
                    if(area[y*width]!==ink)continue;
                    if(area.slice(y*width,y*width+width).every(v=>v===ink))drop=y;
                }
                if(tick<=35)assert.ok(drop>=previous);
                if(tick>=159)assert.ok(drop<=previous);
                if(tick===24)assert.ok(drop>15&&drop<bottom-top-6);
                if(tick>=35&&tick<=159){
                    assert.equal(drop,bottom-top);
                    if(closed)assert.deepEqual(area,closed);
                    closed=area;
                }
                previous=drop;
            }
            w.advance(1);
        }
        assert.ok(previous<=5);
        assert.equal(w.info(0),16);
        assert.equal(saved(w)[4],1000);
    };
    testBlind(224,1);          // starter bathroom
    testBlind(103,0);          // wide room with the cord on the right
    testBlind(218,2,206);      // narrowest possible room on the taller top floor
    testBlind(18,0);           // covers a staircase as well
    const w=boot();w.choose(2);reach(w,2);w.advance(55);
    const covered=snapshot(w);catalogue(w);w.advance(200);w.press(20,15);
    assert.deepEqual(snapshot(w),covered);
    w.choose(3);w.advance(3);
    assert.notEqual(snapshot(w)[135*240+176],0x20c4);
    reach(w,3);
    console.log('Blind pull, complete coverage, return, pausing and interruption on all three floors passed.');
}
