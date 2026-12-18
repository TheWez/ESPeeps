#include "paint.h"
#include "stairs.h"

namespace flat {
namespace {
// Softly darken the new woodwork with the light in each room.
struct Finish {
    Color shade,side,oak,edge,brass;
    Finish(){
        int m=g.home.clock/20;
        int k=limit(m<720?(m-300)/7:(1250-m)/7,0,24);
        shade=c(0x381e27);
        auto light=[k](int r,int g,int b){
            return c(((r+k*2)<<16)|((g+k*2)<<8)|(b+k));
        };
        side=light(73,28,25);oak=light(130,45,25);
        edge=light(181,101,50);brass=light(207,146,73);
    }
};
void treads(const Canvas& p,int i,const Finish& w){
    const Flight f=flight(i);int d=f.dir();
    int b=base[i],t=b-56;
    if(!p.sees(t,b))return;
    p.line(f.bottom+4*d,b-1,f.top-d,t+4,w.shade,3);
    for(int n=11;n>=1;n--){
        int y=f.treadY(i,n)+1;
        if(y<t)y=t;
        int h=f.treadY(i,n-1)-y+1;
        int x=f.treadX(n),left=d>0?x-2:x-6;
        if(!p.sees(y,y+h))continue;
        p.rect(left+1,y,7,h,w.shade);p.rect(left+2,y+1,5,h-1,w.side);
        p.rect(left,y,9,2,w.shade);p.rect(left,y,8,1,w.edge);
        p.dot(left+1,y,w.brass);
    }
}
void post(const Canvas& p,int x,int y,int h,const Finish& w){
    p.rect(x-1,y,3,h,w.shade);p.rect(x,y+1,1,h-2,w.oak);
    p.rect(x-2,y+h-3,5,3,w.shade);p.rect(x-1,y+h-3,3,1,w.edge);
    p.rect(x-2,y-1,5,3,w.shade);p.rect(x-1,y-1,3,1,w.edge);
    p.round(x-2,y-5,5,5,w.shade);p.round(x-1,y-4,3,3,w.brass);p.dot(x,y-4,ivory);
}
// The railing is behind someone walking across a room and in front of
// someone on the enclosed staircase. The same geometry draws both passes.
void handrail(const Canvas& p,int i,const Finish& w){
    Flight f=flight(i);
    int b=base[i],t=b-56,d=f.dir();
    if(!p.sees(t,b))return;
    for(int j=0;j<26;j++){
        int x=f.bottom+j*d;
        int y=b-20-(j*64+22)/44;
        if(y<t)continue;
        if(j%5==0){
            int h=base[i]-Flight::rise(j*48/44)-y;
            p.rect(x,y,2,h,w.shade);p.rect(x,y+1,1,h-1,w.side);
        }
        p.rect(x,y,1,3,w.shade);p.dot(x,y,w.brass);p.dot(x,y+1,w.oak);
    }
    post(p,f.bottom,b-20,b+1,w);
}
void landing(const Canvas& p,const Finish& w){
    for(int i=0;i<2;i++){
        Flight f=flight(i);
        int b=base[i+1],x=f.top,d=f.dir();
        if(!p.sees(b-13,b))continue;
        bool clear=true;
        for(const Spot& a:layout().unit)if(a.level==i+1&&absolute(a.x-x)<23)clear=false;
        for(const Slot& a:g.home.slots)if(a.placed()&&a.floor()==i+1&&absolute(a.x-x)<26)clear=false;
        if(!clear)continue;
        for(int j=0;j<=10;j+=5)p.rect(x-d*j,b-10,2,11,w.shade);
        p.rect(x-(d>0?10:0),b-11,12,2,w.shade);
        p.rect(x-(d>0?10:0),b-11,12,1,w.edge);
    }
}
bool tableInFront(int x,int y){
    const Spot& a=layout().unit[Dining];
    int u=x-a.x,h=a.y()-y;
    return (h>=15&&h<=19&&u>=-9&&u<=12)||
           (h>=0&&h<15&&((u>=-7&&u<=-5)||(u>=8&&u<=10)));
}
// Save just the strip under a sprite. After drawing it, restore the
// pixels of the foreground silhouettes, including their current lighting.
// No second framebuffer, alpha buffer or full-size mask is needed.
void actorLayer(const Canvas& p,Thought& overlay,bool pet){
    if(pet?!p.sees(catY()-27,catY()+3):!p.sees(g.y-74,g.y+3))return;
    const int flight=pet?kitty.stair:g.stair;
    const bool masked=pet||(!g.doing(Sleep) && !g.doing(Shower));
    constexpr int span=44;
    Color under[Band*span];
    int start=limit((pet?catX():g.x)-span/2,0,W-span);
    if(masked){
        for(int j=0;j<Band;j++)
            for(int x=0;x<span;x++)under[j*span+x]=p.data[j*W+start+x];
    }
    if(pet)cat(p);else actor(p,overlay);
    if(masked){
        for(int j=0;j<Band;j++){
            int y=p.top+j;
            for(int x=start;x<start+span;x++){
                if(architectureInFront(x,y,flight)||tableInFront(x,y))
                    p.data[j*W+x]=under[j*span+x-start];
            }
        }
    }
}
}

void roomLayers(const Canvas& p,int hide){
    Finish w;
    bool live=!g.editing();
    Thought overlay={0,0,Quiet};
    for(int i=0;i<2;i++)if(p.sees(i?79:143,i?135:199))treads(p,i,w);
    // Draw both climbers behind the rails, then any floor walkers in
    // front. A cat can pass the foot of a stair while its owner climbs.
    if(live){
        if(!(hide&2)&&kitty.stair>=0)actorLayer(p,overlay,true);
        if(!(hide&1)&&g.stair>=0)actorLayer(p,overlay,false);
        
    }
    for(int i=0;i<2;i++)handrail(p,i,w);
    if(live){
        // Keep the cat visible when the two cross on a floor.
        bool near=kitty.stair<0&&!kitty.lift&&!g.doing(Pet);
        if(!(hide&2)&&kitty.stair<0&&!near)actorLayer(p,overlay,true);
        if(!(hide&1)&&g.stair<0)actorLayer(p,overlay,false);
        if(!(hide&2)&&near)actorLayer(p,overlay,true);
    }
    landing(p,w);
    if(overlay.mood!=Quiet)balloon(p,overlay.x,overlay.y,overlay.mood);
}
}
