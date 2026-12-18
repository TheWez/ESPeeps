#include "paint.h"
#include "stairs.h"
namespace flat {
// 5 x 7 uppercase, one bit per column. Thicken by one pixel on the touch bar.
static const uint8_t font[][7]={
    {14,17,17,31,17,17,17},{30,17,17,30,17,17,30},{15,16,16,16,16,16,15},
    {30,17,17,17,17,17,30},{31,16,16,30,16,16,31},{31,16,16,30,16,16,16},
    {15,16,16,23,17,17,15},{17,17,17,31,17,17,17},{14,4,4,4,4,4,14},
    {7,2,2,2,2,18,12},{17,18,20,24,20,18,17},{16,16,16,16,16,16,31},
    {17,27,21,21,17,17,17},{17,25,25,21,19,19,17},{14,17,17,17,17,17,14},
    {30,17,17,30,16,16,16},{14,17,17,17,21,18,13},{30,17,17,30,20,18,17},
    {15,16,16,14,1,1,30},{31,4,4,4,4,4,4},{17,17,17,17,17,17,14},
    {17,17,17,17,17,10,4},{17,17,17,21,21,21,10},{17,17,10,4,10,17,17},
    {17,17,10,4,4,4,4},{31,1,2,4,8,16,31},
    {14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,2,4,8,31},
    {30,1,1,14,1,1,30},{2,6,10,18,31,2,2},{31,16,16,30,1,1,30},
    {14,16,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},
    {14,17,17,15,1,1,14},{0,4,4,0,4,4,0},{6,9,8,28,8,8,31},
    {0,4,4,31,4,4,0},{0,0,0,31,0,0,0},{1,1,2,4,8,16,16},
    {8,4,2,1,2,4,8},{2,4,8,16,8,4,2}
};
void Canvas::big(int x,int y,const char *s,Color color) const {
    if(!sees(y,y+13))return;
    for(;*s;s++,x+=12){
        int glyph=*s>='A'&&*s<='Z'?*s-'A':*s=='-'?39:-1;
        if(glyph<0)continue;
        for(int r=0;r<7;r++)for(int i=0;i<5;i++)
            if(font[glyph][r]&(16>>i))rect(x+2*i,y+2*r,2,2,color);
    }
}
void Canvas::text(int x,int y,const char *s,Color color,bool bold) const {
    if(!sees(y,y+6)) return;
    for(;*s;s++,x+=bold?8:6) {
        int glyph=(*s>='A'&&*s<='Z') ? *s-'A' : (*s>='0'&&*s<='9') ? 26+*s-'0' :
            *s==':'?36:*s=='$'?37:*s=='+'?38:*s=='-'?39:*s=='/'?40:*s=='>'?41:*s=='<'?42:-1;
        if(glyph<0) continue; // $ is the single-byte key for a pound sign
        for(int r=0;r<7;r++) {
            int bits=font[glyph][r];
            for(int i=0;i<5;i++) if(bits&(16>>i)) rect(x+i,y+r,bold?2:1,1,color);
        }
    }
}

// Icons share a palette and have a 20 x 18 drawing area.
static const Color iconColors[]={
    ink,c(0xffd678),c(0xff943a),c(0xb14a36),ivory,c(0x99d557),c(0x5f303a),
    c(0x419bf4),c(0x70e9fc),c(0xceffff),c(0xff607c),c(0xaa3e67),c(0xe2c0ff),
    c(0x9b80e3),c(0x6956a7),white
};
static const char* const burger[]={
    ".......aaaaaa.......",
    ".....aabbbbbbaa.....",
    "....abbeebbbebbca...",
    "...abbbbbebbbbbcca..",
    "..acbebbbbbebbbcca..",
    "..accccccccccccdca..",
    "..adddddddddddddda..",
    "...aaaaaaaaaaaaaa...",
    "..afffaaffffaffffa..",
    "...aafbbbaafbbbaa...",
    "..aggggbbaabbbggga..",
    "..aggggggbbbggggga..",
    "...aaaaaaaaaaaaaa...",
    "..abccccccccccccca..",
    "..acbbbbbcccccccda..",
    "...adddddddddddda...",
    "....aaaaaaaaaaaa...."
};
static const char* const drink[]={
    ".............aaaaa..",
    "............akkkka..",
    "...........aklaaa...",
    "..........akla......",
    "...aaaaaaaaaaaaaa...",
    "...ajjjjjjkljjjja...",
    "...ap....akl...ja...",
    "...aj.bbbakabbbja...",
    "....ajbbbbbbbbja....",
    "....apcbbeebbbja....",
    "....apcbbebccbja....",
    "....ajbbbcccbbja....",
    ".....ajccccccja.....",
    ".....ajcccccdja.....",
    ".....ajbccdddja.....",
    ".....ajjjjjjjja.....",
    "......aaaaaaaa......"
};
static const char* const moon[]={
    ".......aaaa.........",
    ".....aabbea....b....",
    "....abbeea....beb...",
    "...abebba......b....",
    "..abebcba...........",
    "..aebbcca..e........",
    ".abbbbcca.beb.......",
    ".aebbbcca..e........",
    ".abbbcbbca..........",
    ".abbbbbbcaa......aa.",
    "..abcbbbbcaaaaaaaba.",
    "..abbbbbbbbbbbbbca..",
    "...abbcbbbbbbbbcca..",
    "....acbbbbbbbbcca...",
    ".....acccbbbccca....",
    "......aacccccaa.....",
    "........aaaaa......."
};
static const char* const pad[]={
    ".....aaaaa.aaaaa....",
    "....aooooa.aooooa...",
    "...aammmmmammmmma...",
    "...apppmmmmmmppmmaa.",
    "..apmmmmmmmmmmmmmma.",
    "..ammmaammmmmmkmmna.",
    "..ammaaaammmmkmlmna.",
    ".apmaaaaaammmmlmmnna",
    ".ammaaaaammmhiimmmna",
    ".anmmmaammmmhimmnona",
    ".anmmmmmnnnnmmmnnona",
    ".anmmnnaaaaaannnmnoa",
    ".annnoa......aonnnoa",
    "..aooa........aoooa.",
    "...aa..........aaa.."
};
namespace {
const Color edges[]={c(0xff9c54),c(0x4dcaff),c(0x70e5cc),c(0x9ab5ff),gold,c(0xfd8d88),lilac,pink};

// Text operations used by both the ESP32 and the freestanding WebAssembly build.
struct Label {
    char s[31]={};
    int n=0;
    Label& put(const char *t){while(*t&&n<30)s[n++]=*t++;return *this;}
    Label& num(int v,int len=1){
        if(v>9||len>1)num(v/10,len-1);
        if(n<30)s[n++]=char('0'+v%10);
        return *this;
    }
};
void laptop(const Canvas& p,int x,int y){
    p.round(x-8,y-7,16,13,ink);p.rect(x-7,y-6,14,11,lightBlue);
    p.rect(x-6,y-5,12,9,c(0x3966b8));p.rect(x-5,y-4,8,1,mint);
    p.rect(x-4,y-2,7,1,ivory);p.rect(x-4,y,4,1,aqua);
    p.round(x-10,y+5,20,4,ink);p.rect(x-9,y+6,18,1,white);p.rect(x-7,y+7,14,1,mist);
}
void tube(const Canvas& p,int x,int y){
    p.line(x-4,y-8,x-1,y-5,mist);p.line(x+3,y-8,x,y-5,mist);
    p.round(x-9,y-5,19,13,ink);p.round(x-8,y-4,17,10,lilac);
    p.rect(x-7,y-3,12,8,navy);p.rect(x-6,y-2,10,6,c(0x3dbbee));
    p.rect(x-6,y+2,10,2,aqua);p.rect(x-4,y,2,1,white);p.rect(x-2,y-1,4,1,white);
    p.rect(x+6,y-2,2,2,ink);p.rect(x+6,y+1,2,2,rose);
    p.rect(x-6,y+8,3,1,ink);p.rect(x+4,y+8,3,1,ink);
}
void cushion(const Canvas& p,int x,int y,bool bed=false) {
    Color fabric=bed?c(0x907ddd):rose;
    p.round(x-8,y-7,17,12,ink); p.round(x-7,y-6,15,10,fabric);
    p.rect(x-6,y-6,13,1,peach); p.rect(x-1,y-5,1,6,brick);
    p.round(x-10,y-1,21,9,ink);p.round(x-9,y,19,6,brick);
    p.rect(x-8,y,17,4,fabric);p.rect(x-6,y,13,2,peach);
    p.rect(x-7,y+7,2,2,ink);p.rect(x+6,y+7,2,2,ink);
}
void paw(const Canvas& p,int x,int y) {
    for(int k=0;k<4;k++) {
        int u=x-8+4*k,v=y-(k==0||k==3?4:8);
        p.round(u,v,4,6,ink);p.rect(u+1,v+1,2,4,gold);
    }
    p.round(x-6,y+1,12,7,ink); p.round(x-4,y-2,8,7,ink);
    p.round(x-5,y+2,10,5,peach);p.round(x-3,y-1,6,5,peach);
    p.rect(x-2,y+1,4,2,pink);p.rect(x-3,y+2,6,2,pink);
}
void miniShop(const Canvas& p,int x,int y) {
    p.rect(x-8,y-4,17,12,ink);p.rect(x-7,y-3,15,10,ivory);
    p.rect(x-5,y+1,5,6,caramel);p.rect(x+2,y+1,4,4,aqua);
    p.round(x-9,y-7,19,8,ink);p.rect(x-7,y-6,15,1,gold);
    for(int i=0;i<5;i++)p.rect(x-7+3*i,y-5,3,5,i%2?ivory:rose);
}
}
void icon(const Canvas& p,int i,int x,int y){
    if(!p.sees(y-9,y+10))return;
    switch(i){
    case Eat: p.sprite(x-10,y-8,1,burger,17,iconColors); break;
    case Drink: p.sprite(x-10,y-8,1,drink,17,iconColors); break;
    case Sleep: p.sprite(x-10,y-8,1,moon,17,iconColors); break;
    case Play: p.sprite(x-10,y-7,1,pad,15,iconColors); break;
    case Work:laptop(p,x,y);break;
    case Rest:cushion(p,x,y);break;
    case TV:tube(p,x,y);break;
    case Pet:paw(p,x,y);break;
    case Toilet:
        p.round(x-8,y-8,8,12,ink);p.rect(x-7,y-7,6,9,ivory);p.rect(x-7,y-5,6,1,mist);
        p.rect(x-6,y-4,2,1,sea);p.rect(x-7,y+1,5,8,ink);p.rect(x-6,y+1,4,7,mist);
        p.round(x-5,y-1,14,7,ink);p.rect(x-4,y,12,2,white);
        p.round(x-3,y+2,10,3,lightBlue);p.rect(x-4,y+5,7,4,ink);p.rect(x-4,y+4,6,4,ivory);
        p.line(x,y-2,x+6,y-7,ink,3);p.line(x,y-2,x+6,y-7,lightBlue);
        break;
    case Shower:
        p.line(x-7,y-7,x-2,y-2,ink,5);p.line(x-7,y-7,x-2,y-2,mist,3);
        p.line(x-5,y,x+1,y-6,ink,5);p.line(x-5,y,x+1,y-6,lightBlue,3);
        for(int k=0;k<3;k++){
            p.line(x-3+3*k,y+2-k*2,x-2+3*k,y+4-k*2,aqua);
            p.line(x-2+4*k,y+6-2*k,x-1+4*k,y+8-2*k,c(0x79aceb));
        }
        p.star(x+6,y-6,white); break;
    case Call:
        p.round(x-6,y-9,12,19,ink);p.round(x-5,y-8,10,17,pink);
        p.rect(x-4,y-6,8,12,c(0x613878));p.dot(x,y+7,white);
        p.rect(x-3,y-3,2,4,rose);p.rect(x+1,y-3,2,4,rose);p.rect(x-2,y-2,4,4,pink);
        p.rect(x-1,y+2,2,1,rose);p.star(x+8,y-4,ivory);break;
    case Read:
        for(int a=0;a<2;a++){
            int u=x-9+a*9;p.round(u,y-6,10,13,ink);p.rect(u+1,y-5,8,11,teal);
            p.rect(u+1,y-4,7,8,ivory);p.rect(u+2,y-2,5,1,caramel);p.rect(u+2,y,4,1,caramel);
        }
        p.rect(x-1,y+3,2,5,rose);break;
    case Water:
        p.round(x-4,y-4,12,12,ink);p.round(x-3,y-3,10,10,teal);p.rect(x-2,y-2,8,2,mint);
        p.round(x-1,y-8,8,5,ink);p.round(x,y-7,6,4,mint);p.rect(x+1,y-6,4,2,sea);
        p.line(x-3,y+2,x-8,y-4,mint,3);p.rect(x-9,y+1,2,3,aqua);p.dot(x-8,y+5,aqua);break;
    case Window:
        p.rect(x-8,y-7,17,15,ink);p.rect(x-7,y-6,15,13,lilac);
        p.rect(x-6,y+2,13,4,navy);p.rect(x+3,y-2,3,6,navy);p.round(x-5,y-5,4,4,gold);
        p.rect(x,y-6,1,13,ivory);p.rect(x-7,y-1,15,1,ivory);p.rect(x-9,y+7,19,2,peach);break;
    default: miniShop(p,x,y);break;
    }
}

namespace {
void tile(const Canvas& p,int x,int y,int w,int h,bool selected,Color accent){
    p.round(x+1,y+1,w-2,h-2,selected?accent:c(0x201e30));
    p.round(x+2,y+2,w-4,h-5,selected?c(0x504056):c(0x353046));
    p.rect(x+3,y+2,w-6,1,selected?accent:c(0x63546e));
    p.rect(x+3,y+h-4,w-6,1,c(0x272338));
}
void header(const Canvas& p){
    const char* const days[]={"MON","TUE","WED","THU","FRI","SAT","SUN"};
    int m=g.home.clock/20;
    if(m>=360&&m<1140){
        p.round(8,7,10,10,amber);p.round(9,8,8,8,gold);p.rect(10,8,4,1,ivory);
        for(int dx=-1;dx<=1;dx+=2){
            p.rect(12+dx*8,11,2,2,gold);p.rect(12,11+dx*8,2,2,gold);
            for(int dy=-1;dy<=1;dy+=2)p.rect(12+dx*6,11+dy*6,2,2,peach);
        }
    }else icon(p,Sleep,13,11);
    p.text(27,8,days[g.home.day%7],lilac);
    Label clock;clock.num(m/60,2).put(":").num(m%60,2);
    p.text(49,8,clock.s,ivory);
    Color speed=g.fast?mint:c(0x9b96b8);
    for(int j=0;j<2;j++) for(int k=0;k<4;k++) p.rect(84+j*5+k,8+k,1,8-2*k,speed);
    tile(p,98,0,71,24,false,gold);
    miniShop(p,110,11);
    Label money;money.put("$").num(g.home.money);
    p.text(120,8,money.s,gold);
    p.text(157,8,"+",ivory);
    bool work=g.goal==Work;
    p.round(171,1,68,22,work?gold:c(0x378b87));
    p.round(172,2,66,19,work?c(0x674948):c(0x22545f));
    p.rect(174,2,62,1,work?gold:mint);
    laptop(p,185,11);
    p.text(199,8,g.doing(Work)?"STOP":"WORK",work?gold:ivory,true);
}

const char* feeling(){
    const char* const low[]={"HUNGRY","THIRSTY","NEEDS THE LOO","NEEDS A SHOWER","TIRED","NEEDS A BREAK","BORED","LONELY"};
    int i=0;
    for(int j=1;j<8;j++)if(g.home.needs[j]<g.home.needs[i])i=j;
    return g.home.needs[i]<400?low[i]:g.ticks<65?"HELLO":g.home.money==0&&g.home.earned==0?"TAP WORK TO EARN":"FEELING GOOD";
}
void status(const Canvas& p){
    p.rect(0,Bar,W,23,c(0x292436));p.rect(0,Bar,W,1,c(0x88718b));
    p.round(3,Bar+2,22,20,c(0x64455a));
    portrait(p,14,Bar+3);
    Label msg;
    Color fg=ivory;
    if(g.noteTime){
        fg=gold;
        switch(g.notice){
        case Payday:msg.put("PAY +$").num(g.amount);break;
        case Meal:msg.put("MEAL -$3");break;
        case FreeMeal:msg.put("TOAST ON THE HOUSE");break;
        case Raise:msg.put("RAISE  $").num(g.amount).put("/H");break;
        case BookDone:msg.put("BOOKS READ  ").num(g.amount);break;
        case Bloom:msg.put("IN BLOOM");fg=mint;break;
        case Purchase:msg.put("BOUGHT  -$").num(g.amount);break;
        case Short:msg.put("NEED $").num(g.amount).put(" MORE");fg=pink;break;
        case On:msg.put("PLACED");break;
        case Off:msg.put("STORED");break;
        case Returning:msg.put(g.home.petName()).put(" TO BED");break;
        case Dressed:msg.put(outfits[g.home.clothes.worn].name);if(g.amount)msg.put(" -$").num(g.amount);break;
        case Speed:msg.put("SPEED  ").num(g.amount).put("X");break;
        default: break;
        }
    }else if(g.page==Extras){
        msg.put("BOOKS ").num(g.home.books).put("  $").num(g.home.wage()*4).put("/H");fg=mint;
    }else if(g.stair>=0)msg.put(g.facing==flight(g.stair).dir()?"GOING UPSTAIRS":"GOING DOWNSTAIRS");
    else if(g.goal==Pet)msg.put(g.walking?"GOING TO ":"PETTING ").put(g.home.petName());
    else if(g.walking&&g.goal==Drink)msg.put("OFF TO THE FRIDGE");
    else if(g.walking)msg.put("GOING TO ").put(places[g.goal].label);
    else if(g.goal==Work)msg.put("WORKING  $").num(g.home.wage()*4).put("/H");
    else if(g.goal==Idle)msg.put(feeling());
    else if(g.goal==Eat&&g.toastMeal)msg.put("MAKING TOAST");
    else if(g.goal==Drink&&g.elapsed()<juice::closed)msg.put("GETTING JUICE");
    else msg.put(places[g.goal].activity);
    const char *who=g.home.resident();
    int n=lengthOf(who);
    if(n+msg.n<=21){
        p.text(30,Bar+8,who,mint);p.rect(34+n*6,Bar+10,2,2,c(0x99788c));
        p.text(41+n*6,Bar+8,msg.s,fg);
    }else{
        p.text(30,Bar+2,who,mint);
        p.text(30,Bar+11,msg.s,fg);
    }
    if(g.timeLeft>0){
        p.rect(29,Bar+19,132,2,ink);
        p.rect(29,Bar+19,132*g.elapsed()/g.duration,2,g.goal==Work?gold:mint);
    }
    p.round(169,Bar+2,69,20,c(0x53435f));
    p.rect(171,Bar+2,65,1,c(0x957797));
    p.text(181,Bar+8,g.page==Needs?"MORE >":"< NEEDS",ivory,true);
}
void needs(const Canvas& p){
    int row=(p.top-Buttons)/32,y=Buttons+row*32;
    for(int j=0;j<4;j++){
        int i=row*4+j,x=j*60;
        bool active=g.active()==i;
        Color accent=edges[i];
        tile(p,x,y,60,32,active,accent);
        int control=(i==TV&&!available(TV))?Play:i;
        icon(p,control,x+12,y+12+(active && (g.ticks/8)%2?1:0));
        const char* label=(i==Sleep&&g.doing(Sleep))?"WAKE":(i==Rest&&g.doing(Rest))?"STOP":places[control].label;
        int len=0;while(label[len])++len;
        // Keep one full pixel of tracking even on six-letter labels.
        int cx=x+39;
        p.text(cx-(len*6-1)/2,y+9,label,active?accent:ivory);
        int v=g.home.needs[i],filled=(v*48+500)/1000;
        p.rect(x+5,y+21,50,7,c(0x1c1a2b));
        p.rect(x+6,y+22,48,4,c(0x56506b));
        p.rect(x+6,y+22,filled,4,(v<240&&(g.ticks/12)%2)?rose:accent);
        p.rect(x+6,y+22,filled,1,v<240?pink:ivory);
        for(int n=1;n<4;n++)p.rect(x+5+12*n,y+22,1,4,c(0x332943));
    }
}
void extras(const Canvas& p){
    int row=(p.top-Buttons)/32,y=Buttons+row*32;
    for(int j=0;j<3;j++){
        int i=row*3+j,x=j*80;
        Action a=i<5?extraActions[i]:Idle;
        tile(p,x,y,80,32,a!=Idle&&g.goal==a,mint);
        if(i==5)hangerIcon(p,x+14,y+15,gold);else icon(p,a,x+14,y+15);
        if(!available(a))p.text(x+70,y+5,"+",gold);
        p.text(x+(i==2?24:28),y+12,i<5?places[a].label:"STYLE",i<5?ivory:gold,true);
    }
}
}
void hud(const Canvas& p){
    p.rect(0,p.top,W,Band,c(0x191827));
    if(p.top<Top)header(p);
    else if(p.top<Buttons)status(p);
    else if(g.page==Needs)needs(p);
    else if(g.page==Extras)extras(p);
}

void balloon(const Canvas& p,int x,int y,int mood){
    bool large=mood>=Want && mood<=Want+Work;
    int w=large?24:18,h=large?22:16;
    int l=x-w/2,t=y-h;
    if(!p.sees(t-1,y+4)) return;
    p.round(l+1,t-1,w-2,h+2,ink); p.round(l-1,t+1,w+2,h-2,ink);
    p.round(l+1,t,w-2,h,ivory); p.round(l,t+1,w,h-2,ivory);
    p.rect(x-2,y+1,5,1,ink); p.rect(x-2,y+2,3,1,ink); p.dot(x-2,y+3,ink);
    p.rect(x-1,y,3,1,ivory); p.rect(x-1,y+1,2,1,ivory);
    if(large) icon(p,mood-Want,x,t+h/2);
    else if(mood==Heart){
        const char* const heart[]={
            ".aaa..aaa.","akkkakkkka","apkkkkkkka","akkkkkkkka",
            "alkkkkkkla",".alkkkkla.","..alkkla..","...alla...","....aa...."
        };
        p.sprite(x-5,t+4,1,heart,9,iconColors);
    } else if(mood==Greet) {
        p.text(x-5,t+5,"HI",ink);
    } else {
        p.rect(x-2,t+4,7,2,ink); p.rect(x-2,t+5,1,6,ink);
        p.rect(x+4,t+5,1,5,ink); p.round(x-5,t+9,4,3,ink); p.round(x+1,t+8,4,3,ink);
    }
}

void drawPrompt(int top,uint16_t *out,const char *msg){
    Canvas p{top,out};
    int n=0; while(msg[n]) ++n;
    int w=n*8+16;
    p.round(120-w/2,146,w,25,ink); p.round(121-w/2,147,w-2,23,ivory);
    p.text(121-n*4,155,msg,ink,true);
}
void drawCalibration(int top,uint16_t *out,int target){
    Canvas p{top,out};
    p.rect(0,0,W,H,c(0x242038));
    p.text(41,126,"TOUCH THE GOLD CROSS",ivory,true);
    p.text(78,171,"BOOT TO CANCEL",c(0xd7c6ee));
    for(int i=0;i<3;i++) p.round(103+i*12,148,9,5,i<target?mint:i==target?amber:c(0x625473));
    const int points[3][2]={{22,22},{217,22},{22,297}};
    int x=points[target][0],y=points[target][1];
    p.rect(x-10,y-1,21,3,amber); p.rect(x-1,y-10,3,21,amber); p.dot(x,y,white);
}
}
