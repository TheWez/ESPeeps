#include "stairs.h"

namespace flat {
State g;
// The first eight places correspond to needs and to the primary touch grid.
Place places[] = {
    // serial, display label, activity, feet x, floor, direction, seconds
    {"eat",   "EAT",   "HAVING A MEAL",   95,1, 1,12},
    {"drink", "JUICE", "SIPPING JUICE",   29,1,-1, 8},
    {"toilet","TOILET","IN THE BATHROOM",223,1,-1, 9},
    {"shower","SHOWER","SHOWERING",      188,1, 1,18},
    {"sleep", "SLEEP", "ASLEEP",          47,2,-1,40},
    {"rest",  "REST",  "RELAXING",       151,0, 1,22},
    {"tv",    "TV",    "WATCHING TV",    162,0, 1,24},
    {"call",  "CALL",  "CALLING A FRIEND",88,2,1,25},
    {"work",  "WORK",  "WORKING",        176,2,-1,60},
    {"read",  "READ",  "READING",        152,0, 1,25},
    {"play",  "PLAY",  "GAMING",         162,0, 1,26},
    {"pet",   "PET CAT","PETTING CAT", 140,0,-1,12},
    {"water", "WATER", "WATERING PLANT", 112,0,-1, 9},
    {"window","VIEW",  "CITY WATCHING",   80,2,-1,15},
    {"hello", "HELLO", "WAVING HELLO",    21,0, 1, 6},
    {"stroll","STROLL","STRETCHING",     183,0, 1, 9},
    {"idle",  "HOME",  "AT HOME",          0,0, 1, 0},
    {"stairs","STAIRS","ON THE LANDING", 105,1, 1, 3}
};
const Action extraActions[5]={Read,Play,Pet,Water,Window};
namespace {
constexpr uint32_t saveTag=0x574c0301;

int randomBelow(int n) {
    g.seed=1664525u*g.seed+1013904223u;
    return int((g.seed>>12)%n);
}
void emote(int kind,int ticks){g.mood=kind;g.moodTime=ticks;}
void announce(Notice n,int amount=0,int ticks=48){
    g.notice=n;g.noteTime=ticks;g.amount=amount;
}
void add(int i,int delta) {
    int &v=g.home.needs[i]; v=limit(v+delta,0,1000);
}
int lowest(){
    int index=0;
    for(int i=1;i<NeedCount;i++) if(g.home.needs[i]<g.home.needs[index]) index=i;
    return index;
}
void arrive(){
    g.walking=false;
    g.facing=places[g.goal].facing;
    g.timeLeft=g.duration=places[g.goal].seconds*20;
    if(g.goal==Sleep && !g.requested) g.timeLeft=g.duration=1200;
    g.moodTime=0;
    if(g.goal==Hello) emote(Greet,55);
    if(g.goal==Pet) emote(Heart,36);
    // Everyday meals come from the pantry. Autonomy never spends the
    // player's decorating budget, even when the screen runs unattended.
    if(g.goal==Eat)g.toastMeal=(g.ticks/10)%2;
}

// Stair progress is independent of the destination. A new order while on
// the stairs can reverse direction without jumping to either landing.
void move() {
    const Place &p=places[g.goal];
    if (g.stair>=0) {
        int i=g.stair;
        const int d=p.level>i ? 1 : -1;
        const Flight& flight=flat::flight(i);
        g.rise=limit(g.rise+d,0,Flight::duration);
        g.x=flight.x(g.rise);
        g.y=base[i]-Flight::rise(g.rise);
        g.facing=flight.dir()*d;
        if (g.rise==0 || g.rise==Flight::duration) {
            g.level=i+(g.rise==Flight::duration);
            g.stair=-1;
            g.walkFrame=3;g.stride=0;
        }
    } else {
        int dst=p.x;
        if(p.level>g.level) dst=flight(g.level).bottom;
        if(p.level<g.level) dst=flight(g.level-1).top;
        int dx=dst-g.x;
        if(dx){
            if(g.facing*dx<0){g.walkFrame=4;g.stride=0;}
            g.facing=dx>0?1:-1;g.x+=limit(dx,-2,2);
        }
        // Ease the pose in and out over four ticks. Travel time and
        // destination stay independent of the length of the stride.
        int remaining=(absolute(dst-g.x)+1)/2;
        g.stride=limit(g.stride+1,0,limit(remaining,0,4));
        if(g.x==dst) {
            if(p.level==g.level) {
                if(g.goal==Pet&&kitty.moving)return;
                arrive();return;
            }
            bool up=p.level>g.level;
            g.stair=g.level-(up?0:1);
            g.rise=up?0:Flight::duration;
            g.facing=flight(g.stair).dir()*(up?1:-1);
        }
    }
    g.walkFrame=(g.walkFrame+1)%16;
}


void decide() {
    const int low=lowest(),hour=g.home.clock/1200;
    if(g.home.needs[low]<335){request(Action(low),false);return;}
    if((hour>=23 || hour<5) && g.home.needs[Sleep]<700){request(Sleep,false);return;}
    // Work is player-directed. Never invent a visit to missing furniture.
    static const Action routine[]={Read,Window,Call,Stroll,Water,Pet,Play,Hello,Rest,TV,Pet,Read};
    for(int i=0;i<20;i++){
        Action a=routine[randomBelow(sizeof(routine)/sizeof(*routine))];
        if(available(a)&&(places[a].x!=g.x||places[a].level!=g.level)){request(a,false);return;}
    }
    request(g.x==21?Window:Hello,false);
}

void endTask(bool finished){
    if(finished){
        if(g.goal<Work)add(g.goal,1000);
        if(g.goal==Work){g.home.shifts=limit(g.home.shifts+1,0,999999);}
        if(g.goal==Read) {
            int prev=g.home.wage();
            g.home.books=limit(g.home.books+1,0,9999);
            if(g.home.wage()!=prev) announce(Raise,g.home.wage()*4,75);
            else announce(BookDone,g.home.books,56);
        }
        if(g.goal==Water){g.home.bloom=Day;announce(Bloom);}
        if(g.requested || randomBelow(3)==0) emote(Heart,46);
    } else emote(Heart,25);
    g.goal=Idle; g.pause=90+randomBelow(121); g.walking=false;
    g.requested=false;g.duration=g.timeLeft=0;
}

// Quarter-hour pay is credited in RAM. Ending the shift saves it. Pip keeps
// its partial benefit, but only a finished book contributes to a pay rise.
void perform(){
    int t=g.elapsed()+1;
    switch(g.goal){
        case Eat: add(Eat,5); if(t%4==0)add(Toilet,-1);break;
        case Drink: add(Drink,7);add(Toilet,-1);break;
        case Toilet: add(Toilet,6); if(t%3==0)add(Shower,-1);break;
        case Shower: add(Shower,3); if(t%3==0)add(Rest,1);break;
        case Sleep: add(Sleep,findItem(Mattress)==BasicBed?2:3); if(t%2==0)add(Rest,1);break;
        case Rest: add(Rest,findItem(Seat)<0?2:4);if(t%2==0)add(Sleep,1);break;
        case TV: add(TV,findItem(Screen)-1);if(t%2==0)add(Rest,1);break;
        case Call: add(Call,2); if(t%3==0)add(TV,1);break;
        case Play: add(TV,2); if(t%4==0)add(Rest,1);break;
        case Pet: add(Call,findItem(Nest)>=0?4:3);add(TV,1);break;
        case Read: add(TV,1); if(t%3==0)add(Rest,1);break;
        case Window: case Water: if(t%2==0) add(TV,1);break;
        case Work:
            if(t%5==0)add(Sleep,-1);
            if(t%6==0)add(TV,-1);
            if(t%(findItem(Office)>BasicDesk?8:4)==0)add(Rest,-1);
            if(t%300==0){
                int wage=g.home.wage();
                g.home.money=limit(g.home.money+wage,0,9999);
                g.home.earned=limit(g.home.earned+wage,0,9999999);
                announce(Payday,wage,55);
            }
            break;
        default: break;
    }
    if(--g.timeLeft==0){endTask(true);return;}
    // Pip takes care of urgent needs herself while the display is unattended.
    if(!g.requested && t%20==0) {
        int low=lowest();
        if(g.home.needs[low]<120 && low!=g.goal && g.goal>=Work) request(Action(low),false);
    }
}
}

NameEditor names={};
namespace {
bool isLetter(int c){return c>='A'&&c<='Z';}
bool correctName(const char *s){
    if(!isLetter(s[0]))return false;
    for(int i=1;i<=NameMax;i++){
        if(!s[i])return isLetter(s[i-1]);
        if(!isLetter(s[i]) && ((s[i]!=' '&&s[i]!='-')||!isLetter(s[i-1])))return false;
    }
    return false;
}
void selectName(int field){
    names.field=field;names.replace=true;names.warning=0;names.pressed=0;
}
}
void editNames(){
    if(g.editing())return;
    names={};
    names.draft=g.home.names.chosen()?g.home.names:Names{"PIP","TOAST"};
    selectName(1);
}
void nameKey(int key){
    if(!names.field)return;
    if(key==27){ // Cancel a rename, or restore the two starter names.
        if(g.home.names.chosen())names={};else editNames();
        return;
    }
    if(key==9){selectName(3-names.field);return;}
    if(key==13){
        if(!correctName(names.draft.resident)||!correctName(names.draft.cat)){
            names.field=correctName(names.draft.resident)?2:1;
            names.warning=1;names.replace=false;return;
        }
        g.home.names=names.draft;names={};return;
    }
    char *s=names.field==1?names.draft.resident:names.draft.cat;
    int n=lengthOf(s);
    names.warning=0;
    if(key>='a'&&key<='z')key-=32;
    names.pressed=key;names.ticks=0;
    if(key==8){
        if(n)s[n-1]=0;
        names.replace=false;return;
    }
    if(!isLetter(key)&&key!='-'&&key!=' ')return;
    if(!isLetter(key)&&(names.replace||!n||!isLetter(s[n-1])||n>=NameMax-1)){
        names.warning=1;return;
    }
    if(names.replace){for(int i=0;i<=NameMax;i++)s[i]=0;n=0;names.replace=false;}
    if(n>=NameMax){names.warning=2;return;}
    s[n]=char(key);s[n+1]=0;
}
void nameTap(int x,int y){
    if(x<8||x>=232)return;
    if(y>=40&&y<126){
        selectName(y<83?1:2);
    }else if(y>=146&&y<274){
        int k=(y-146)/32*7+(x-8)/32;
        nameKey(k==27?8:k==26?'-':'A'+k);
    }else if(y>=278&&y<315){
        nameKey(x<76?27:x<141?' ':13);
    }
}

bool valid(const Save& s){
    if((s.names.resident[0]||s.names.cat[0]) &&
       (!correctName(s.names.resident)||!correctName(s.names.cat)))return false;
    if(!s.clothes.valid() || s.version!=saveTag || s.clock<0 || s.clock>=Day || s.day<0 || s.day>1000000 ||
       s.money<0 || s.money>9999 || s.books<0 || s.books>9999 || s.bloom<0 || s.bloom>Day ||
       s.earned<0 || s.earned>9999999 || s.shifts<0 || s.shifts>999999 || !validLayout(s)) return false;
    for(int i=0;i<7;i++)if(((s.paint>>(3*i))&7)>5)return false;
    for(int n:s.needs) if(n<0 || n>1000) return false;
    return true;
}
void start(const Save *restore,const LegacySave *legacy,const OldHome *v2){
    Save s={saveTag,18*1200,{710,520,850,635,835,570,625,790},0,0,0,0,0,0,0,{},{},{},{}};
    bool migrated=v2 && v2->version==0x574c0201 && v2->clock>=0 && v2->clock<Day;
    Save imported={};
    if(restore){
        imported=*restore;
        if(imported.version==saveTag&&!imported.plan.wall[0])defaultPlan(imported);
    }
    bool existing=restore && valid(imported);
    if(existing)s=imported;
    else if(migrated){
        s.clock=v2->clock;s.day=limit(v2->day,0,1000000);
        s.money=limit(v2->money,0,9999);s.books=limit(v2->books,0,9999);
        for(int i=0;i<8;i++)s.needs[i]=limit(v2->needs[i],0,1000);
    }else if(legacy && legacy->version==0x574c0002 && legacy->clock>=0 && legacy->clock<Day){
        s.clock=legacy->clock;
        const int map[]={Eat,Drink,Sleep,TV};
        for(int i=0;i<4;i++) s.needs[map[i]]=limit(legacy->needs[i],0,1000);
    }
    names={};g={};g.home=s;g.seed=uint32_t(s.clock)+uint32_t(s.day)*Day+1397u;
    ed={};if(!existing){furnish(migrated?v2:nullptr);defaultPlan(g.home);}refreshPlaces();
    g.level=0;g.x=absolute(g.home.plan.wall[0]-160)<10?177:160;g.y=base[0];g.facing=1;
    g.goal=Idle;g.stair=-1;g.pause=150;
    startCat();fitting={};
    emote(Heart,72);
}
void request(Action next,bool fromPlayer){
    if(names.field || next<0 || next==Idle || next>Stairs)return;
    if(next==TV&&!available(TV))next=Play;
    if(!available(next)){
        if(fromPlayer)openShop(next==Read?1:3);
        return;
    }
    if(fromPlayer){g.page=Needs;g.noteTime=0;}
    if(fromPlayer && g.doing(next) && (next==Sleep||next==Work||next==Rest)){
        endTask(false);return;
    }
    if(next==g.goal && next!=Stairs && (g.timeLeft || g.walking)){
        if(fromPlayer) emote(Heart,28);
        return;
    }
    if(next==Pet)meetCat();
    if(!g.walking){g.walkFrame=4;g.stride=0;}
    g.goal=next;g.requested=fromPlayer;
    g.walking=true;g.duration=g.timeLeft=0;g.pause=0;
    if(fromPlayer) emote(next<=Work?Want+int(next):Heart,38);
    else g.moodTime=0;
}

void tap(int x,int y){
    if(x<0||y<0||x>=W||y>=H)return;
    if(names.field){nameTap(x,y);return;}
    if(g.page==Wardrobe){wardrobeTap(x,y);return;}
    if(g.editing()){shopTouch(x,y);return;}
    if(y<Top){
        if(x<98){g.fast=!g.fast;announce(Speed,g.fast?3:1,27);}
        else if(x<169)openShop();
        else request(Work);
        return;
    }
    if(y>=Buttons){
        int row=(y-Buttons)/32;
        if(g.page==Needs) request(Action(row*4+x/60));
        else if(g.page==Extras){
            int i=row*3+x/80;
            if(i<5)request(extraActions[i]);
            else openWardrobe();
        }
        return;
    }
    if(y>=Bar){
        if(x<28){editNames();return;}
        if(x>=166 || g.page!=Needs){g.page=g.page==Needs?Extras:Needs;g.noteTime=0;}
        else {g.affection=40;emote(Heart,40);add(Call,30);}
        return;
    }
    y-=Top;
    g.markerX=x;g.markerY=y;g.markerTime=10;
    if(absolute(x-catX())<=11&&absolute(y-catY()+6)<=9&&
       !architectureInFront(x,y,kitty.stair)){request(Pet);return;}
    int hit=itemAt(x,y);
    if(g.doing(Sleep)&&hit==findItem(Mattress)){request(Sleep);return;}
    int flight=stairsAt(x,y),unit=fixtureAt(x,y);
    if(flight>=0 && hit<0 && unit<0){
        // Tap a staircase to cross it. A second tap during travel turns
        // Pip around from the exact tread she is standing on.
        bool up=g.stair==flight?places[g.goal].level<=flight:g.level<=flight;
        const Flight& f=flat::flight(flight);
        Place &dst=places[Stairs];
        dst.x=up?f.top:f.bottom;dst.level=flight+int(up);
        dst.facing=f.dir()*(up?1:-1);
        request(Stairs);return;
    }
    if(unit==RailCloset||unit==Glass){openWardrobe();return;}
    if(!architectureInFront(x,y,g.stair) && absolute(x-g.x)<=9 && y<=g.y && y>=g.y-40 && !g.doing(Sleep) &&
       !g.doing(Toilet) && !g.doing(Shower)){
        g.affection=42;emote(Heart,42);add(Call,40);return;
    }
    if(hit>=0){actOnItem(hit);return;}
    if(unit>=0){
        const Action actions[Units]={Drink,Eat,Eat,Idle,Shower,Toilet,Idle,Idle};
        request(actions[unit]);return;
    }
    if(y<77){if(x<layout().wall[2])request(Window);else openShop(1);}
    else if(y<143)request(x>=layout().wall[1]?Shower:Eat);
    else if(x<layout().wall[0])request(Hello);
    else if(x>=layout().wall[0]+3)openShop();
    else request(Stroll);
}

void step(){
    if(names.field){++names.ticks;return;}
    if(g.page==Wardrobe){++fitting.ticks;return;}
    if(g.editing()){if(ed.timeout>0)--ed.timeout;return;}
    ++g.ticks;stepCat();
    if(++g.home.clock>=Day){g.home.clock=0;g.home.day=(g.home.day+1)%1000001;}
    if(g.home.bloom>0)--g.home.bloom;
    if(g.noteTime>0)--g.noteTime;
    if(g.moodTime>0)--g.moodTime;
    if(g.markerTime>0)--g.markerTime;
    if(g.affection>0)--g.affection;
    const int rates[]={17,13,21,31,35,23,22,28};
    for(int i=0;i<NeedCount;i++) if(g.ticks%rates[i]==0)add(i,-1);
    if(g.walking){move();return;}
    if(g.timeLeft>0){perform();return;}
    if(g.pause==60){
        int low=lowest();
        if(g.home.needs[low]<370) emote(Want+low,54);
        else if(randomBelow(3)==0) emote(Notes,40);
    }
    if(--g.pause<=0)decide();
}
}
