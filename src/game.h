#pragma once
#include <stdint.h>

namespace flat {
constexpr int W=240, H=320, Top=24, Scene=208, Band=8, TickMs=50;
constexpr int Bar=Top+Scene, Buttons=256, NeedCount=8;
constexpr int Day=24*60*1000/TickMs;
enum Action {
    Eat, Drink, Toilet, Shower, Sleep, Rest, TV, Call,
    Work, Read, Play, Pet, Water, Window, Hello, Stroll, Idle, Stairs
};
enum Mood { Quiet, Heart, Notes, Greet, Want };
enum Page { Needs, Extras, Shop, Arrange, Preview, Paint, Wardrobe, Builder, Placing };
enum Type { Seat, Screen, Shelves, Office, Mattress, Nest, Plant, Lamp, Carpet, Print, Hanging };
constexpr int Count=36, Stored=5, BasicDesk=9, BasicBed=12;
struct Item { const char *name; Type type; int w,h,price,color; };
struct Slot {
    uint8_t x,room,color,lift;
    bool placed() const {return room>=1 && room<=7 && room!=Stored;}
    int floor() const {return room<3?2:room>5?1:0;}
    int y() const {return (199-64*floor())-lift;}
};
struct Room { const char *name; int left,right,floor; };
struct Editor {
    int category,id,selectedRoom,warning,timeout;
    Page origin;
    Slot ghost;
    int paint;
};

extern const Item items[Count];
extern Editor ed;
extern const char* const groups[6];
enum Notice { None, Payday, Meal, FreeMeal, Raise, BookDone, Bloom, Purchase, Short, On, Off, Speed, Dressed, Returning };
struct Place { const char *name, *label, *activity; int x,level,facing,seconds; };
extern Place places[];
extern const Action extraActions[5];

struct LegacySave { uint32_t version; int clock,needs[4]; };
struct OldHome {
    uint32_t version;
    int clock,needs[NeedCount],day,money,books,owned,shown,bloom,lastShift;
};
constexpr int NameMax=11;
struct Names {
    char resident[NameMax+1],cat[NameMax+1];
    bool chosen() const {return resident[0]&&cat[0];}
};
struct NameEditor {
    Names draft;
    int field; // 0 during play, 1 for the resident, 2 for the cat
    bool replace;
    int warning,pressed;
    unsigned ticks;
};
extern NameEditor names;
void editNames();
void nameKey(int key);
void nameTap(int x,int y);
inline int lengthOf(const char *s){int i=0;while(s[i])i++;return i;}
// The free Midnight dress is implicit, including in pre-wardrobe saves.
enum Look {Midnight, Boardwalk, Buttercup, BookClub, Gardener, Moonbeam, RainyDay, Starlight, Looks};
struct Outfit {const char *name; int price;};
extern const Outfit outfits[Looks];
struct Closet {
    uint16_t bought,worn;
    bool owns(int i) const {return i==Midnight || (bought&(1u<<i));}
    bool valid() const {return bought<(1u<<Looks) && worn<Looks && owns(worn);}
};
struct Fitting {
    Page origin;
    int look;
    unsigned ticks;
    bool side;
};
extern Fitting fitting;
void openWardrobe();
void wardrobeTap(int x,int y);
constexpr int OldSaveBytes=53*4,NamedSaveBytes=59*4;
// Eight independent fittings. A stair is stored by its left edge plus
// its direction. Walls are indexed from the ground floor up.
enum Unit { Fridge, Cabinets, Dining, RailCloset, Cubicle, WC, Basin, Glass, Units };
enum Part { LowerStair=Units, UpperStair, LowerWall, MiddleWall, UpperWall, Parts };
struct Spot {uint8_t x,level;int y() const{return 199-64*level;}};
struct Plan {
    uint8_t wall[3],stairs[2],flip,finish[Units],owned[2];
    Spot unit[Units];
};
struct Blueprint {Plan draft;int part;};
extern Blueprint build;
const Plan& layout();
struct Fixture {const char *name;int width,height,lift;};
extern const Fixture fixtures[Parts];
Room roomFor(int id,const Plan& plan);
int roomOn(int x,int level,const Plan& plan);
int fixtureAt(int x,int y);
int finishCost();
void buildingTap(int x,int y);
void refreshBuilding();
constexpr int WardrobeSaveBytes=240;
struct Save {
    uint32_t version;
    int clock,needs[NeedCount],day,money,books,paint,earned,bloom,shifts;
    Slot slots[Count];
    Names names;
    Closet clothes;
    Plan plan;
    int wage() const;
    const char* resident() const {return names.chosen()?names.resident:"PIP";}
    const char* petName() const {return names.chosen()?names.cat:"TOAST";}
};
static_assert(sizeof(Plan)==32 && sizeof(Save)==68*4 && sizeof(Names)==24 && sizeof(Closet)==4,"Keep the save format aligned with the browser player");
struct State {
    Save home;
    uint32_t ticks,seed;
    int x,y,level,facing,stair,rise,walkFrame,stride;
    Action goal;
    int timeLeft,duration,pause;
    int mood,moodTime,affection;
    int markerX,markerY,markerTime;
    bool walking,requested,fast,toastMeal;
    Page page;
    Notice notice;
    int noteTime,amount;
    int elapsed() const {return duration-timeLeft;}
    bool doing(Action a) const {return goal==a && !walking && timeLeft>0;}
    bool editing() const {return page>=Shop;}
    int active() const {return goal<Work?int(goal):goal==Play||goal==Read?int(TV):goal==Pet?int(Call):-1;}
};
extern State g;
bool valid(const Save& s);
void start(const Save *restore=nullptr,const LegacySave *legacy=nullptr,const OldHome *v2=nullptr);
void furnish(const OldHome *v2);
void refreshPlaces();
void openShop(int category=0);
void shopTouch(int x,int y);
void exitShop();
int findItem(Type type);
int itemAt(int x,int y);
bool validLayout(const Save& s);
void defaultPlan(Save& s);
bool validPlan(const Plan& h);
bool spaceFor(int id,Slot s,const Plan& h);
bool allowed(int id,Slot slot,const Save& s);
bool available(Action a);
bool screenSeat();
struct CatState {
    int x,level,facing,stair,rise,climb,lift;
    int goalX,goalLevel,goalLift,wait,phase,route;
    bool moving,napping;
    unsigned seed;
};
extern CatState kitty;
int catX();
int catY();
void startCat();
void stepCat();
void meetCat();
void sendCatHome();
void nestChanged();
bool isWall(int id);
bool replaces(int id,int other);
int roomAt(int x,int y);
void actOnItem(int id);
void step();
void tap(int x,int y);
void request(Action next,bool fromPlayer=true);
void drawBand(int top,uint16_t *out,int hide=0);
void drawCalibration(int top,uint16_t *out,int target);
void drawPrompt(int top,uint16_t *out,const char *text);
inline int limit(int n,int a,int b){return n<a?a:n>b?b:n;}
inline int absolute(int n){return n<0?-n:n;}
}
