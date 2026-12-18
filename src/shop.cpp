#include "game.h"
namespace flat {
Editor ed;
Fitting fitting;
const Outfit outfits[Looks]={
    {"MIDNIGHT",0},{"BOARDWALK",8},{"BUTTERCUP",12},{"BOOK CLUB",16},
    {"GARDENER",20},{"MOONBEAM",24},{"RAINY DAY",28},{"STARLIGHT",40}
};
void openWardrobe(){
    if(names.field||g.page==Wardrobe)return;
    fitting={g.page==Shop?Shop:Needs,int(g.home.clothes.worn),0,false};
    g.page=Wardrobe;
}
void wardrobeTap(int x,int y){
    if(y<30){
        if(x<66)g.page=fitting.origin;
        return;
    }
    if(y<178){
        if(x<56||x>=184)fitting.look=(fitting.look+(x<56?Looks-1:1))%Looks;
        else fitting.side=!fitting.side;
        return;
    }
    if(y<198)return;
    if(y<278){fitting.look=(y-198)/40*4+x/60;return;}
    if(x<80){fitting.side=!fitting.side;return;}
    const int id=fitting.look;
    Closet& closet=g.home.clothes;
    const int price=closet.owns(id)?0:outfits[id].price;
    if(price>g.home.money){
        exitShop();if(g.goal!=Work)request(Work);
        return;
    }
    bool changed=closet.worn!=id;
    if(price){g.home.money-=price;closet.bought|=1u<<id;}
    closet.worn=id;
    exitShop();
    if(changed){
        g.noteTime=52;g.notice=Dressed;g.amount=price;
        g.mood=Heart;g.moodTime=28;
    }
}
const char* const groups[6]={"LOUNGE","STUDY","BEDROOM","PLANTS AND LIGHTS","RUGS AND ART","WALL DECOR"};
// Grouped by rows in the six catalogue pages. Widths are also collision bounds.
const Item items[Count]={
    {"TUB CHAIR",Seat,33,29,12,1},{"LOVEBIRD",Seat,50,28,20,0},{"CHESTER",Seat,66,31,38,3},
    {"TUBE TV",Screen,27,28,14,2},{"CINEMA",Screen,43,33,32,4},{"PANORAMA",Screen,57,36,54,5},
    {"BOOK CART",Shelves,24,23,10,3},{"OAK STACK",Shelves,32,41,24,0},{"LIBRARY",Shelves,48,42,42,1},
    {"LAPTOP",Office,45,33,0,5},{"HOME OFFICE",Office,50,36,40,2},{"DUAL PRO",Office,62,39,75,4},
    {"CAMP BED",Mattress,56,19,0,2},{"OAK FRAME",Mattress,66,25,30,0},{"CANOPY",Mattress,76,42,62,3},
    {"CAT PAD",Nest,23,9,10,3},{"CAT BASKET",Nest,29,14,26,0},{"CAT TOWER",Nest,31,42,44,4},
    {"CACTUS",Plant,13,21,6,0},{"PALM",Plant,24,34,14,1},{"BLOSSOM",Plant,29,39,28,3},
    {"MUSHROOM",Lamp,17,22,8,0},{"LINEN LAMP",Lamp,18,38,16,5},{"ARC LAMP",Lamp,25,42,26,2},
    {"BATH MAT",Carpet,29,6,5,2},{"WOVEN RUG",Carpet,54,7,18,1},{"KILIM",Carpet,83,8,26,0},
    {"MOUNTAINS",Print,23,26,8,1},{"WAVE",Print,32,22,12,2},{"SUNSET",Print,40,25,19,3},
    {"FAIRY LIGHTS",Hanging,60,11,12,5},{"WALL CLOCK",Hanging,17,17,9,0},{"LEDGE",Hanging,33,16,15,1},
    {"BUNTING",Hanging,49,13,8,3},{"ARCH MIRROR",Hanging,19,29,17,5},{"NEON HEART",Hanging,27,22,20,3}
};
int findItem(Type type){
    for(int i=0;i<Count;i++)if(items[i].type==type && g.home.slots[i].placed())return i;
    return -1;
}
int Save::wage() const {
    int desk=slots[11].placed()?2:slots[10].placed()?1:0;
    return 5+desk+(books>=9?3:books/3);
}
bool isWall(int id){return items[id].type==Print || items[id].type==Hanging;}
static bool exclusive(Type t){return t<=Nest;}
bool replaces(int id,int other){
    return other==id || (exclusive(items[id].type) && items[id].type==items[other].type);
}
static int layer(int id){return isWall(id)?0:items[id].type==Carpet?1:2;}
int roomAt(int x,int y){
    return roomOn(x,y<77?2:y<141?1:0,layout());
}
bool allowed(int id,Slot s,const Save& home){
    if(id<0 || id>=Count || !s.placed() || s.color>=6)return false;
    const Room r=roomFor(s.room,home.plan);
    if(!spaceFor(id,s,home.plan))return false;
    const Item &it=items[id];
    int left=s.x-it.w/2;
    if(left<r.left || left+it.w>r.right+1)return false;
    if(isWall(id)){
        if(s.lift<24 || s.lift+it.h>56)return false;
    }else if(s.lift)return false;
    for(int j=0;j<Count;j++){
        Slot other=home.slots[j];
        if(other.room!=s.room || replaces(id,j)) continue;
        if((layer(id)==1)!=(layer(j)==1))continue;
        int l=other.x-items[j].w/2;
        if(left>=l+items[j].w+1||l>=left+it.w+1)continue;
        if(s.lift>=other.lift+items[j].h+1||other.lift>=s.lift+it.h+1)continue;
        return false;
    }
    return true;
}
bool validLayout(const Save& home){
    if(!validPlan(home.plan))return false;
    int counts[6]={};
    for(int i=0;i<Count;i++){
        const Slot &s=home.slots[i];
        if(s.room>7 || s.color>=6)return false;
        if(!s.placed())continue;
        if(!allowed(i,s,home))return false;
        Type t=items[i].type;
        if(exclusive(t)&&++counts[t]>1)return false;
    }
    return counts[Mattress]==1 && counts[Office]==1 && home.slots[BasicDesk].room && home.slots[BasicBed].room;
}
void furnish(const OldHome *v2){
    g.home.slots[BasicBed]=Slot{45,1,2,0};
    g.home.slots[BasicDesk]=Slot{178,2,5,0};
    if(v2){
        // Previous upgrades become owned, stowed items in the starter flat.
        const int ids[]={30,25,16,10};
        for(int i=0;i<4;i++)if(v2->owned&(1<<i)){
            int j=ids[i];g.home.slots[j]=Slot{0,Stored,uint8_t(items[j].color),0};
        }
    }
}
bool available(Action a) {
    if(a==TV)return findItem(Screen)>=0;
    if(a==Read)return findItem(Shelves)>=0;
    if(a==Water)return findItem(Plant)>=0;
    return true;
}
bool screenSeat(){
    int tv=findItem(Screen),seat=findItem(Seat);
    return tv>=0&&seat>=0&&g.home.slots[tv].room==g.home.slots[seat].room;
}
void refreshPlaces(){
    refreshBuilding();
    auto locate=[](Action a,int id,int offset,int dir){
        if(id<0)return;
        Slot s=g.home.slots[id];
        places[a].level=s.floor();places[a].x=limit(s.x+offset,16,224);places[a].facing=dir;
    };
    int bed=findItem(Mattress),desk=findItem(Office),seat=findItem(Seat),tv=findItem(Screen);
    int books=findItem(Shelves),plant=findItem(Plant);
    int chair=items[desk].w/2-11;
    locate(Sleep,bed,0,-1);locate(Work,desk,chair,-1);
    locate(Rest,seat>=0?seat:bed,0,1);
    if(books>=0)locate(Read,books,g.home.slots[books].x>202?-6:5,1);
    if(plant>=0){
        const Slot& s=g.home.slots[plant];int d=s.x>203?1:-1;
        locate(Water,plant,-16*d,d);
    }
    if(tv>=0){
        const Slot& s=g.home.slots[tv];
        int at=screenSeat()?seat:tv;
        int dir=screenSeat()?(g.home.slots[seat].x<s.x?1:-1):(s.x<60? -1:1);
        locate(TV,at,screenSeat()?0:-dir*(items[tv].w/2+12),dir);
        locate(Play,at,screenSeat()?0:-dir*(items[tv].w/2+12),dir);
    }else locate(Play,desk,chair,-1);
}
int itemAt(int x,int y){
    int best=-1,score=999;
    for(int i=0;i<Count;i++){
        Slot s=g.home.slots[i];
        if(!s.placed())continue;
        int dx=absolute(x-s.x)-items[i].w/2,dy=y-s.y();
        if(dx>3 || dy>4 || dy< -items[i].h-3)continue;
        int n=(dx>0?dx:0)+absolute(dy+items[i].h/2);
        if(n<score){score=n;best=i;}
    }
    return best;
}
void actOnItem(int i){
    static const Action use[]={Rest,TV,Read,Work,Sleep,Pet,Water,Idle,Idle,Idle,Idle};
    if(i<0||i>=Count)return;
    Action a=use[items[i].type];
    if(a==Pet&&g.goal!=Pet&&kitty.lift==0){
        sendCatHome();g.notice=Returning;g.noteTime=45;return;
    }
    if(a==Water){
        int d=g.home.slots[i].x>203?1:-1;
        places[a].x=g.home.slots[i].x-16*d;places[a].facing=d;
        places[a].level=g.home.slots[i].floor();
    }
    if(a!=Idle)request(a);
}

namespace {
void warn(int error){ed.warning=error;ed.timeout=43;}
// Fit to the nearest free span in the requested room. For a wall item try
// the tapped height first, then search higher or lower clear sections.
bool fit(int room,int x,int y){
    if(room<1||room>7||room==Stored)return false;
    int i=ed.id;
    const Item &it=items[i];const Room r=roomFor(room,layout());
    int lo=r.left+it.w/2,hi=r.right+1-it.w+it.w/2;
    if(hi<lo)return false;
    int centre=limit(x,lo,hi), h0=isWall(i)?24:0,h1=isWall(i)?56-it.h:0;
    int lift=limit(199-64*r.floor-y-it.h/2,h0,h1);
    Slot trial=ed.ghost;trial.room=room;
    for(int dy=0;dy<=h1-h0;dy++)for(int sign=-1;sign<=1;sign+=2){
        int h=lift+sign*dy;
        if(h<h0||h>h1||(!dy&&sign==1))continue;
        trial.lift=h;
        for(int dx=0;dx<=hi-lo;dx++)for(int d=-1;d<=1;d+=2){
            int u=centre+dx*d;
            if(u<lo||u>hi||(!dx&&d==1))continue;
            trial.x=u;
            if(allowed(i,trial,g.home)){ed.ghost=trial;ed.timeout=0;return true;}
        }
    }
    return false;
}
void select(int i){
    ed.id=i;ed.category=i/6;ed.timeout=0;
    ed.origin=g.page;
    g.page=Preview;
    const Item &it=items[i];
    ed.ghost=g.home.slots[i];
    if(ed.ghost.placed())return;
    if(!ed.ghost.room)ed.ghost.color=it.color;
    int old=exclusive(it.type)?findItem(it.type):-1;
    int first=it.type==Office||it.type==Shelves?2:it.type==Mattress?1:3;
    if(old>=0){
        Slot prev=g.home.slots[old];
        if(fit(prev.room,prev.x,prev.y()-40))return;
    }
    for(int j=0;j<6;j++){
        int r=j<4?1+(first-1+j)%4:j+2;
        Room zone=roomFor(r,layout());
        int x=it.type==Screen?211:it.type==Nest?114:it.type==Plant?99:(zone.left+zone.right)/2;
        if(fit(r,x,199-64*zone.floor-(isWall(i)?45:0)))return;
    }
    ed.ghost.room=0;warn(1);
}
void commit(bool store){
    int i=ed.id;
    Slot current=g.home.slots[i];
    int price=current.room?0:items[i].price;
    if(store){
        if(!current.placed()||items[i].type==Office||items[i].type==Mattress)return;
    }else{
        if(!allowed(i,ed.ghost,g.home)){warn(1);return;}
        if(price>g.home.money){warn(2);return;}
    }
    Place old=places[g.goal];
    if(store)g.home.slots[i].room=Stored;
    else{
        for(int j=0;j<Count;j++)if(replaces(i,j)&&g.home.slots[j].placed())g.home.slots[j].room=Stored;
        g.home.money-=price;g.home.slots[i]=ed.ghost;
    }
    if(items[i].type==Nest)nestChanged();
    refreshPlaces();
    const Place &dest=places[g.goal];
    if(g.goal!=Idle && (!available(g.goal)||old.x!=dest.x||old.level!=dest.level||old.facing!=dest.facing)){
        // End the old pose. Stair travel still has a real destination.
        if(g.walking){if(!available(g.goal))request(Stroll,false);}
        else {g.goal=Idle;g.timeLeft=g.duration=0;g.requested=false;g.pause=90;}
    }
    exitShop();
    g.noteTime=42;g.notice=price?Purchase:store?Off:On;g.amount=price;
}
}
void openShop(int category){
    ed={};ed.category=limit(category,0,5);g.page=Shop;
}
void exitShop(){g.page=Needs;g.noteTime=0;ed.timeout=0;}
void shopTouch(int x,int y){
    if(g.page==Placing||g.page==Builder){buildingTap(x,y);return;}
    if(g.page==Shop){
        if(y<30){if(x<66)exitShop();return;}
        if(y<64){ed.category=(ed.category+(x<84?5:1))%6;return;}
        if(y<280){select(ed.category*6+2*((y-64)/72)+x/120);return;}
        if(x<66){g.page=Arrange;ed.timeout=0;}
        else if(x<126)openWardrobe();
        else if(x<180){ed.timeout=0;g.page=Builder;}
        else {g.page=Paint;ed.selectedRoom=3;ed.paint=g.home.paint;}
        return;
    }
    if(y<Top){
        if(x<62){g.page=g.page==Preview?ed.origin:Shop;ed.timeout=0;}
        else if(x>180)exitShop();
        return;
    }
    if(y<Bar){
        int v=y-Top,room=roomAt(x,v);
        if(g.page==Arrange){
            int id=itemAt(x,v);
            if(id>=0)select(id);else warn(3);
        }else if(g.page==Paint){
            if(room)ed.selectedRoom=room;else warn(4);
        }else if(!fit(room,x,v))warn(room?1:4);
        return;
    }
    if(g.page==Arrange){
        if(y>=267){if(x<120)g.page=Shop;else exitShop();}
        return;
    }
    if(y<249)return;
    if(y<285){
        ed.timeout=0;
        if(g.page==Paint){
            int shift=(ed.selectedRoom-1)*3;
            ed.paint=(ed.paint&~(7<<shift))|((x/40)<<shift);
        }else ed.ghost.color=x/40;
        return;
    }
    if(g.page==Paint){
        if(x<100)ed.paint=g.home.paint;
        else{g.home.paint=ed.paint;exitShop();}
        return;
    }
    if(x<74){
        if(!ed.ghost.placed()){warn(1);return;}
        int d=x<37?-1:1;
        Slot s=ed.ghost;
        for(int j=4;j>0;j--){
            s.x=ed.ghost.x+j*d;
            if(allowed(ed.id,s,g.home)){ed.ghost=s;ed.timeout=0;return;}
        }
        warn(1);return;
    }
    if(x<140){
        if(g.home.slots[ed.id].placed()&&items[ed.id].type!=Mattress&&items[ed.id].type!=Office)commit(true);
        else {g.page=ed.origin;ed.timeout=0;}
    }else if(!ed.ghost.placed()){
        g.page=Arrange;ed.timeout=0;
    }else if(!g.home.slots[ed.id].room && g.home.money<items[ed.id].price){
        exitShop();if(g.goal!=Work)request(Work);
    }else commit(false);
}
}
