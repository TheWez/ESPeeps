#include "stairs.h"

namespace flat {
// The cat moves on its own clock. Its animation and route are transient,
// so walking, dozing and tail movement never schedule a storage write.
CatState kitty;
int catX(){return kitty.x;}
int catY(){
    if(kitty.stair>=0)return base[kitty.stair]-Flight::rise(kitty.rise);
    return base[kitty.level]-kitty.lift;
}
namespace {
int perch(int id){return id==17?27:id==16?6:id==15?3:0;}
int pick(int n){
    kitty.seed=kitty.seed*1664525u+1013904223u;
    return (kitty.seed>>16)%n;
}
void walk(int x,int level,int lift=0){
    if(!lift&&g.goal!=Pet&&absolute(x-layout().wall[level])<8)
        x=layout().wall[level]-10;
    kitty.goalX=x;kitty.goalLevel=level;kitty.goalLift=lift;
    kitty.moving=true;kitty.napping=false;kitty.wait=0;
}
void settle(){
    kitty.moving=false;
    kitty.wait=75+pick(86);
    kitty.napping=kitty.lift>0||pick(5)==0;
    if(kitty.napping)kitty.wait+=80;
    if(g.goal==Pet){
        kitty.facing=-places[Pet].facing;kitty.napping=false;
    }
}
void wander(){
    // A lap alternates visits to the kitchen, window, desk and lounge
    // with a nap at the cat's own bed, wherever the player has put it.
    int next=kitty.route;
    kitty.route=(kitty.route+1)%7;
    switch(next){
        case 0:walk(38+pick(37),1);break;
        case 1:walk(37+pick(42),2);break;
        case 2:walk(151+pick(63),2);break;
        case 3:if(findItem(Nest)>=0){sendCatHome();break;}walk(195+pick(22),0);break;
        case 4:walk(22+pick(27),0);break;
        case 5:walk(128+pick(31),1);break;
        default:
            if(findItem(Nest)>=0){sendCatHome();break;}
            walk(114+pick(50),0);
    }
}
}
void startCat(){
    kitty={};kitty.stair=-1;kitty.facing=1;kitty.x=absolute(layout().wall[0]-124)<8?109:124;
    kitty.wait=100;kitty.seed=g.seed^0x42f82c31u;
    int i=findItem(Nest);
    if(i>=0){
        Slot s=g.home.slots[i];
        kitty.x=kitty.goalX=s.x;kitty.level=kitty.goalLevel=s.floor();kitty.lift=kitty.goalLift=perch(i);
        kitty.facing=s.x>170?-1:1;
    }
    places[Pet].x=kitty.x;places[Pet].level=kitty.level;
}
void sendCatHome(){
    int i=findItem(Nest);
    if(i<0)return;
    Slot nest=g.home.slots[i];
    walk(nest.x,nest.floor(),perch(i));
}
void nestChanged(){
    if(g.goal==Pet){
        // A bed can be moved even during a cuddle. Keep both characters
        // in the room and let the cat drop down on the next tick.
        kitty.goalLift=0;
        return;
    }
    if(findItem(Nest)>=0)sendCatHome();
    else walk(124,0);
}
void meetCat(){
    int x=kitty.x,level=kitty.level,up=0;
    int nest=findItem(Nest);
    if(kitty.lift&&nest>=0&&g.home.slots[nest].x==x&&g.home.slots[nest].floor()==level)
        up=perch(nest);
    if(kitty.stair>=0){
        // Finish the current flight and meet on a clear stretch of floor.
        level=kitty.stair+(kitty.climb>0);
        const Flight f=flight(kitty.stair);
        x=kitty.climb>0?f.top:f.bottom;
        up=0;
    }else if(!up){
        int wall=layout().wall[level];
        if(absolute(x-wall)<10)x=wall+(x<wall?-11:11);
    }
    if(!up&&absolute(x-layout().wall[level])<10)x=layout().wall[level]-11;
    int dir=(x>201||(level==0&&x<=55&&x>=33)||(level==2&&x<=95&&x>=76))?1:-1;
    if(absolute(x-14*dir-layout().wall[level])<8)dir=-dir;
    Place &p=places[Pet];
    p.x=limit(x-dir*14,16,224);p.level=level;p.facing=dir;
    walk(x,level,up);
}
void stepCat(){
    CatState& k=kitty;
    if(!k.moving){
        if(k.lift>k.goalLift)k.lift=limit(k.lift-3,k.goalLift,k.lift);
        if(g.goal==Pet){k.napping=false;return;}
        if(k.wait>0){--k.wait;return;}
        wander();
    }
    k.phase=(k.phase+1)%16;
    if(k.stair>=0){
        const Flight& f=flight(k.stair);
        k.rise+=k.climb;
        k.facing=f.dir()*k.climb;
        k.x=f.x(k.rise);
        if(k.rise==0||k.rise==Flight::duration){
            k.level=k.stair+(k.climb>0);k.stair=-1;
        }
        return;
    }
    if(k.level==k.goalLevel&&k.x==k.goalX){
        k.lift+=limit(k.goalLift-k.lift,-3,3);
        if(k.lift==k.goalLift)settle();
        return;
    }
    if(k.lift){k.lift=limit(k.lift-3,0,k.lift);return;}
    int dst=k.goalX;
    if(k.level<k.goalLevel)dst=flight(k.level).bottom;
    if(k.level>k.goalLevel)dst=flight(k.level-1).top;
    if(k.x!=dst){
        k.facing=dst>k.x?1:-1;
        k.x+=k.facing;
    }
    if(k.x==dst&&k.level!=k.goalLevel){
        k.climb=k.goalLevel>k.level?1:-1;
        k.stair=k.level-(k.climb<0);
        k.rise=k.climb>0?0:Flight::duration;
        k.facing=flight(k.stair).dir()*k.climb;
    }
}
}
