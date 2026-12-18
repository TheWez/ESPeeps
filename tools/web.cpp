// A very small WASM bridge. The desktop build runs the ESP32 game's own
// software renderer, right down to the RGB565 colour quantisation.
#include "../src/game.h"
using namespace flat;
static uint16_t pixels[W*H];
static Save saved;
extern "C" {
void start_game(){
    LegacySave old{saved.version,saved.clock,{saved.needs[0],saved.needs[1],saved.needs[2],saved.needs[3]}};
    OldHome v2={};
    if(saved.version==0x574c0201)__builtin_memcpy(&v2,&saved,sizeof(v2));
    start(&saved,&old,&v2);
    if(!g.home.names.chosen())editNames();
}
void type_name(int key){nameKey(key);}
const char* read_name(int which){return which?g.home.petName():g.home.resident();}
void press(int x,int y){ tap(x,y); }
void advance(int frames) { while(frames-->0){int n=g.fast&&!g.editing()&&!names.field?3:1;while(n-->0)step();} }
// The optional mask gives the layer tests a reference image at the
// same tick, keeping the other actor in its current position.
uint16_t *frame(int hide){
    for(int i=0;i<H;i+=Band) drawBand(i,pixels+i*W,hide);
    return pixels;
}
Save *snapshot(){ saved=g.home; return &saved; }
int info(int i) {
    const int values[]={g.goal,g.x,g.y,g.walking,g.timeLeft,g.home.clock,g.level,g.stair,g.moodTime,g.home.money,g.home.books,g.page,g.fast,g.home.day,g.home.paint,g.home.earned,g.home.wage(),g.home.bloom,g.notice,g.noteTime,ed.category,ed.id,ed.ghost.room,ed.ghost.x,ed.ghost.color,ed.ghost.lift,ed.warning,ed.timeout,g.home.shifts,valid(g.home),catX(),catY(),g.rise,g.facing,names.field,fitting.look,g.home.clothes.worn,g.home.clothes.bought,kitty.level,kitty.stair,kitty.rise,kitty.facing,kitty.moving,kitty.napping,kitty.lift,fitting.side,build.part,finishCost(),g.home.plan.flip,g.walkFrame,g.stride};
    return values[limit(i,0,50)];
}
void set_time(int m){ g.home.clock=limit(m,0,1439)*20; }
void choose(int action){ if(action>=0 && action<Idle) request(Action(action)); }
}
