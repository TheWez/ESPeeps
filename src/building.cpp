#include "stairs.h"
namespace flat {
Blueprint build;
const Fixture fixtures[Parts]={
    {"FRIDGE",21,43,0},{"CUPBOARDS",46,47,0},{"TABLE",32,27,0},
    {"WARDROBE",26,40,0},{"SHOWER",21,47,0},{"TOILET",17,22,0},
    {"SINK",16,23,0},{"MIRROR",15,19,27},
    {"LOWER STAIRS",45,56,0},{"UPPER STAIRS",45,56,0},
    {"LOUNGE WALL",5,56,0},{"KITCHEN WALL",5,56,0},{"BEDROOM WALL",5,56,0}
};
const Plan& layout(){return g.page==Placing?build.draft:g.home.plan;}
int roomOn(int x,int level,const Plan& h){
    bool left=x<h.wall[level];
    return level==2?(left?1:2):level==1?(left?6:7):(left?4:3);
}
Room roomFor(int id,const Plan& h){
    static const char* const label[]={"","BEDROOM","STUDIO","LOUNGE","HALL","","KITCHEN","BATH"};
    int l=id<3?2:id>5?1:0;
    bool left=id==1||id==4||id==6;
    return Room{label[id],left?7:h.wall[l]+3,left?h.wall[l]-3:232,l};
}
int fixtureAt(int x,int y){
    int hit=-1,nearest=500;
    for(int i=0;i<Units;i++){
        const Spot& a=layout().unit[i];const Fixture& f=fixtures[i];
        int v=a.y()-f.lift-y;
        int dx=absolute(a.x-x);
        if(dx>f.width/2+2||v<-2||v>f.height+2)continue;
        int d=dx+absolute(f.height/2-v);
        if(d<nearest){nearest=d;hit=i;}
    }
    return hit;
}
namespace {
struct Box{int floor,x,w,b,h;};
Box unitBox(const Plan& h,int i){
    if(i<Units){
        const Spot& a=h.unit[i];const Fixture& f=fixtures[i];
        return {a.level,a.x-f.width/2,f.width,f.lift,f.height};
    }
    return {i-Units,h.stairs[i-Units],45,0,56};
}
bool clear(Box a,Box b){
    return a.floor!=b.floor||a.x+a.w<=b.x||b.x+b.w<=a.x||a.b+a.h<=b.b||b.b+b.h<=a.b;
}
bool inside(Box b,const Plan& h){
    if(b.floor<0||b.floor>2||b.x<7||b.x+b.w>233)return false;
    int wall=h.wall[b.floor];
    return b.x+b.w<=wall-2||b.x>=wall+3;
}
bool structure(const Plan& h){
    if(h.flip>3)return false;
    for(int i=0;i<3;i++)if(h.wall[i]<34||h.wall[i]>206)return false;
    for(int i=0;i<Units;i++){
        if(h.finish[i]>=6)return false;
        if(i<2&&(!(h.owned[i]&1)||h.owned[i]>63||!(h.owned[i]&(1<<h.finish[i]))))return false;
    }
    for(int i=0;i<=UpperStair;i++){
        Box a=unitBox(h,i);
        if(!inside(a,h))return false;
        for(int j=0;j<i;j++)if(!clear(a,unitBox(h,j)))return false;
    }
    return true;
}
}
bool spaceFor(int id,Slot s,const Plan& h){
    const Item& it=items[id];
    Box a{s.floor(),s.x-it.w/2,it.w,s.lift,it.h};
    if(!inside(a,h))return false;
    if(it.type!=Carpet)for(int i=0;i<=UpperStair;i++)
        if(!clear(a,unitBox(h,i)))return false;
    return true;
}
bool validPlan(const Plan& h){return structure(h);}
void defaultPlan(Save& home){
    home.plan=Plan{{91,171,106},{40,117},2,{0,0,0,0,0,0,0,0},{1,1},
                   {{18,1},{54,1},{96,1},{88,2},{185,1},{224,1},{205,1},{205,1}}};
    // Old furniture can occupy the new staircase or built-in wardrobe.
    // Refit those pieces, with the bed and desk first, retaining ownership.
    Slot old[Count];
    for(int j=0;j<Count;j++){
        old[j]=home.slots[j];
        if(old[j].placed())home.slots[j].room=Stored;
    }
    for(int pass=0;pass<2;pass++)for(int j=0;j<Count;j++){
        if(!old[j].placed()||old[j].color>=6)continue;
        bool essential=items[j].type==Office||items[j].type==Mattress;
        if(essential!=(pass==0))continue;
        Slot s=old[j];
        if(allowed(j,s,home)){home.slots[j]=s;continue;}
        const int options[]={old[j].room,3,2,1,4,6,7};
        for(int r:options){
            s.room=r;
            for(int d=0;d<2*W;d++){
                int x=old[j].x+((d&1)?-1:1)*((d+1)/2);
                if(x<7||x>232)continue;
                s.x=x;
                if(allowed(j,s,home)){home.slots[j]=s;break;}
            }
            if(home.slots[j].placed())break;
        }
    }
}
void refreshBuilding(){
    const Plan& h=g.home.plan;
    auto place=[&](Action a,int i,int offset,int d){
        const Spot& s=h.unit[i];places[a].level=s.level;
        places[a].x=limit(s.x+offset,12,226);places[a].facing=d;
    };
    place(Eat,Dining,-10,1);
    // Stand on the roomier side, facing the fridge. Step closer in a
    // narrow room so neither Pip nor the glass crosses the partition.
    const Spot& fridge=h.unit[Fridge];
    Room r=roomFor(roomOn(fridge.x,fridge.level,h),h);
    int left=fridge.x-r.left,right=r.right-fridge.x;
    int side=right>=left?1:-1;
    int gap=limit((side>0?right:left)-8,4,11);
    place(Drink,Fridge,side*gap,-side);
    place(Shower,Cubicle,0,1);place(Toilet,WC,0,-1);
    places[Window].x=limit(h.wall[2]/2,18,197);
    places[Stroll].x=limit(183,h.wall[0]+13,222);
    places[Call].x=absolute(h.wall[2]-88)<11?h.wall[2]+14:88;
    places[Hello].x=20;
}
int finishCost(){
    int i=build.part;
    if(i>=2 || (g.home.plan.owned[i]&(1<<build.draft.finish[i])))return 0;
    return i==Fridge?6:10;
}
namespace {
bool fits(const Plan& h){
    if(!structure(h))return false;
    for(int i=0;i<Count;i++){
        Slot s=g.home.slots[i];
        if(s.placed()&&!spaceFor(i,s,h))return false;
    }
    return true;
}
void position(int x,int level,bool precise){
    int id=build.part;
    int maxD=precise?0:W;
    Plan h=build.draft;
    for(int d=0;d<=maxD;d++)for(int dir=-1;dir<=1;dir+=2){
        int u=x+d*dir;
        if(u<7||u>232)continue;
        if(id<Units)h.unit[id]=Spot{uint8_t(u),uint8_t(level)};
        else if(id<=UpperStair){if(u<29||u>210)continue;h.stairs[id-Units]=u-22;}
        else h.wall[id-LowerWall]=u;
        if(fits(h)){
            int previous=id<Units?build.draft.unit[id].x:id<=UpperStair?build.draft.stairs[id-Units]+22:build.draft.wall[id-LowerWall];
            bool sameLevel=id>=Units||level==build.draft.unit[id].level;
            if(u==previous&&sameLevel&&d>3){ed.timeout=45;ed.warning=1;return;}
            build.draft=h;ed.timeout=0;return;
        }
    }
    ed.timeout=45;ed.warning=1;
}
void apply(){
    int price=finishCost();
    if(price>g.home.money){ed.timeout=50;ed.warning=2;return;}
    const Place old=places[g.goal];
    const Plan previous=g.home.plan;
    g.home.money-=price;
    g.home.plan=build.draft;
    const Plan& h=g.home.plan;
    for(Slot& s:g.home.slots)if(s.placed())s.room=roomOn(s.x,s.floor(),h);
    refreshPlaces();
    // A paused climber keeps the same tread in the relocated flight.
    if(g.stair>=0){
        Flight f=flight(g.stair);
        g.x=f.x(g.rise);g.facing=f.dir()*(places[g.goal].level>g.stair?1:-1);
    }
    if(kitty.stair>=0){
        Flight f=flight(kitty.stair);
        kitty.x=f.x(kitty.rise);kitty.facing=f.dir()*kitty.climb;
    }
    if(g.goal==Stairs&&build.part>=LowerStair&&build.part<=UpperStair){
        int i=build.part-LowerStair;
        int oldX=previous.stairs[i];
        if((old.x==oldX||old.x==oldX+44)&&(old.level==i||old.level==i+1)){
            bool up=old.level==i+1;
            places[Stairs].x=up?flight(i).top:flight(i).bottom;
            places[Stairs].facing=flight(i).dir()*(up?1:-1);
        }
    }
    const Place& now=places[g.goal];
    if(!g.walking&&g.goal!=Idle&&(old.x!=now.x||old.level!=now.level||old.facing!=now.facing)){
        g.goal=Idle;g.timeLeft=g.duration=0;g.requested=false;g.pause=70;
    }
    if(g.goal==Idle&&absolute(g.x-h.wall[g.level])<10)g.x=h.wall[g.level]+13;
    if(!kitty.moving&&!kitty.lift&&absolute(kitty.x-h.wall[kitty.level])<8)
        kitty.x=h.wall[kitty.level]-10;
    g.page=Builder;ed.timeout=0;
}
}
void buildingTap(int x,int y){
    if(g.page==Builder){
        if(y<32){if(x<66)g.page=Shop;else if(x>=180)exitShop();return;}
        if(y>=284){
            if(x<120){g.page=Paint;ed.selectedRoom=3;ed.paint=g.home.paint;}
            else exitShop();
            return;
        }
        int tile=(y-32)/36*2+x/120;
        if(tile==13){g.page=Arrange;ed.timeout=0;return;}
        build={g.home.plan,tile};g.page=Placing;ed.timeout=0;
        return;
    }
    if(y<Top){
        if(x<66)g.page=Builder;
        if(x>=180)exitShop();
        ed.timeout=0;return;
    }
    int id=build.part;
    Plan& h=build.draft;
    if(y<Bar){position(x,y-Top<76?2:y-Top<140?1:0,false);return;}
    if(y<249)return;
    if(y<285){
        ed.timeout=0;
        if(id<Units){
            int tone=x/40;h.finish[id]=tone;
            if(id<2)h.owned[id]=g.home.plan.owned[id]|(1<<tone);
        }else if(id<=UpperStair)h.flip^=1<<(id-Units);
        return;
    }
    if(x<76){
        int u=id<Units?h.unit[id].x:id<=UpperStair?h.stairs[id-Units]+22:h.wall[id-LowerWall];
        position(u+(x<38?-1:1),id<Units?h.unit[id].level:0,true);
    }else if(x<144){build.draft=g.home.plan;ed.timeout=0;}
    else apply();
}
}
