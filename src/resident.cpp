#include "paint.h"
#include "stairs.h"

namespace flat {
const Fabric fabrics[Looks]={
    {c(0x121221),c(0x212138),c(0x303047),c(0x51516b),c(0x45435e)},
    {c(0x123656),c(0x155e73),c(0x229999),c(0x55dcce),ivory},
    {c(0x96452e),c(0xd47829),c(0xffb538),c(0xffdd68),white},
    {c(0x561f3e),c(0x8a2548),c(0xc43d55),c(0xf96a74),ivory},
    {c(0x153c41),c(0x1f6054),c(0x40855c),c(0x8abf71),c(0xf2ce92)},
    {c(0x492f73),c(0x7855a8),c(0xa282d2),c(0xdab3f3),lightBlue},
    {c(0x853c23),c(0xd76821),c(0xff9a28),c(0xffd862),c(0xff6152)},
    {c(0x492161),c(0x772e89),c(0xb34daf),c(0xe289ea),gold}
};
namespace {
const Color palette[]={
    ink,c(0x472236),c(0x7b332d),c(0xba5334),c(0xef8650),
    c(0xffb47e),c(0xffd6a0),c(0xc56450),c(0xff896d),ivory,
    teal,sea,mint,c(0x394673),c(0x697ca3),white,navy,amber,
    c(0xe35571),c(0xff97a1),c(0x773849),c(0x462c53)
};
// The fringe, crown and highlights share a continuous honey-blonde ramp.
const Color pip[]={
    c(0x482233),c(0x80412e),c(0xb26034),c(0xe49147),c(0xffc565),c(0xffe49c), // a-f
    c(0xffceaa),c(0xe89074),c(0xff8f7d),c(0xe26267),c(0x351d2d),             // g-k
    c(0x31594c),c(0x86ae72),white,c(0x9c5044),c(0x9d394b)                  // l-p
};
const char* const smile[]={
    "....aaaaa....",
    "..abcdeddba..",
    ".abdeefeedca.",
    ".acdefedefda.",
    "acdededeedeca",
    "adedcdedcddca",
    "acdhhhchhhgda",
    "adgakgggkagda",
    "acdglngnlggca",
    "acdipgggpigda",
    "adcogppjggoda",
    "acdboggggobca",
    "adcb.ohho.bda"
};
const char* const profile[]={
    "....aaaaa....",
    "..abcddedba..",
    ".acdeeeefeda.",
    ".adefdeefedca",
    "adedeeddededa",
    "aceddcdchcdca",
    "adedcgghhhga.",
    "acddhhggkkga.",
    "adecohggnlgho",
    "acdcchggiggo.",
    "adedcbhggjpa.",
    "acdccbohggga.",
    "adccba.ohho.."
};
const char* const bread[]={
    "..aaaaaa..",".aregerrea.","arreereera","ahhhhhhhha",
    ".ammmllma.","ahhhhrhhha","arrrrrrrra",".aaaaaaaa."
};
void head(const Canvas& p,int x,int y,int d,bool closed,bool front){
    p.sprite(x-6*d,y,d,front?smile:profile,13,pip);
    if(!closed)return;
    for(int sign=front?-1:1;sign<=1;sign+=2){
        int u=x+(front?2:3)*sign*d;
        p.rect(u-1,y+7,3,1,pip[6]);
        p.rect(u-1,y+8,3,1,pip[10]);
    }
}
// Hair is drawn in two layers. Only the ends follow the previous step.
void hairBack(const Canvas& p,int x,int y,int d,bool front,int drift){
    static const char* const strands[]={
        "adedba","adccba","acddca","acecca","adecca","adedba","acdcba",
        "adecba","adcca.",".edb..",".cda..","..b...","...b.."
    };
    for(int j=0;j<13;j++){
        int trail=(drift*j+5)/12;
        if(!front&&j>4)trail++;
        p.sprite(x-(6+trail)*d,y+11+j,d,strands+j,1,pip);
        if(front)p.sprite(x+6*d,y+11+j,-d,strands+j,1,pip);
    }
}
void hairFront(const Canvas& p,int x,int y,int d,bool front){
    static const char* const curl[]={
        "dedb","cedb","cdca","dedb","dec.","edb.","dca.","cb..","a..."
    };
    if(front){
        p.sprite(x-5*d,y+11,d,curl,9,pip);
        p.sprite(x+5*d,y+11,-d,curl,9,pip);
    }else p.sprite(x-4*d,y+10,d,curl,8,pip);
}

// Hip-local coordinates. Positive u always points in the facing direction.
struct Pose {
    const Canvas& p;
    int x,y,d,id;
    int X(int u) const {return x+u*d;}
    void rect(int u,int v,int w,int h,Color col) const {
        p.rect(X(u)-(d<0?w-1:0),y+v,w,h,col);
    }
    void segment(int u,int v,int u2,int v2,int size,Color col) const {
        // Even brush widths need one extra pixel when mirrored.
        int bias=d<0 && !(size&1);
        p.line(X(u)+bias,y+v,X(u2)+bias,y+v2,col,size);
    }
    void leg(int hip,int knee,int ky,int ankle,int ay,bool near,int roll=0) const {
        const Fabric& f=fabrics[id];
        const bool tights=id==BookClub||id==RainyDay;
        const bool trousers=id==Gardener||id==Moonbeam;
        Color leg=near?pip[6]:c(0xda876c),shade=near?pip[7]:pip[14],edge=c(0x602c37);
        if(tights){
            leg=near?c(0x514963):c(0x30283e);shade=c(0x372d51);edge=ink;
        }else if(trousers){
            leg=near?f.mid:f.shadow;shade=near?f.light:f.mid;edge=f.deep;
        }
        // Narrow at the ankle and distinguish the far leg even at crossing.
        segment(hip,0,knee,ky,4,edge);
        segment(knee,ky,ankle,ay,4,edge);
        segment(hip,0,knee,ky,2,leg);
        segment(hip-1,0,knee-1,ky,1,shade);
        segment(knee,ky,ankle,ay,2,leg);
        segment(knee-1,ky,ankle-1,ay,1,shade);
        if(trousers){
            segment(hip+1,0,knee+1,ky,1,leg);
            segment(knee+1,ky,ankle+1,ay,1,leg);
            rect(ankle-1,ay-1,3,1,f.trim);
            if(id==Moonbeam){
                rect(knee,ky,1,1,ivory);
                rect((knee+ankle)/2,(ky+ay)/2,1,1,ivory);
            }else rect(knee-1,ky-2,2,2,f.shadow);
        }
        if(id==Boardwalk){
            int mid=(hip+knee)/2,my=ky/2;
            segment(hip,0,mid,my,5,c(0x233655));
            segment(hip,0,mid,my,3,near?c(0x5175a4):c(0x344c79));
            rect(mid-1,my+1,3,1,near?lightBlue:mist);
        }
        const bool flat=id==Midnight||id==Starlight;
        Color shoe=flat?(near?f.mid:f.deep):id==Moonbeam?pink:near?white:mist;
        if(tights){
            shoe=id==BookClub?c(0x904430):c(0xcc3441);
            int top=ay-(id==RainyDay?5:3);
            rect(ankle-2,top,4,ay-top+2,ink);
            rect(ankle-1,top,3,ay-top+2,shoe);
            rect(ankle-1,top,3,1,id==RainyDay?pink:peach);
            rect(ankle-1,top+1,1,ay-top,near?rose:c(0x6f2836));
        }
        // Heel first on contact, then roll through to the toe before lift.
        rect(ankle-2,ay+1,3,2,ink);
        rect(ankle-1,ay+1,2,1,shoe);
        rect(ankle+1,ay+1+roll,3,2,ink);
        rect(ankle+1,ay+1+roll,2,1,shoe);
        rect(ankle+2,ay+1+roll,1,1,id==Starlight?gold:flat?f.light:shoe);
        if(!flat&&!tights)rect(ankle,ay,2,1,shoe);
    }

    void dress(bool seated,bool kneeling,int drift,int lean) const {
        const auto& f=fabrics[id];
        Color cloth[]={ink,f.deep,f.shadow,f.mid,f.light,f.trim,pip[6],pip[7],ivory};
        static const char* const shirt[]={
            "....ahha...",
            "..abhgghba.",
            ".acddhhddca",
            ".adddbbddda",
            ".acddddddda",
            ".acdddcddca",
            "..acddccca.",
            "..acddddca.",
            "..abccccba."
        };
        // The upper body leans into a step. The belt stays at the hip.
        for(int i=0;i<9;i++){
            int shift=lean*(8-i)/8;
            p.sprite(X(-5+shift),y-13+i,d,shirt+i,1,cloth);
        }
        int q=lean/2;
        if(id==Boardwalk){
            for(int i=-9;i<=-6;i+=2)rect(-3+q,i,8,1,ivory);
            rect(-3,-5,7,1,ivory);
        }
        if(id==Gardener){
            rect(-3+q,-10,8,4,ivory);rect(-2+q,-11,1,5,f.shadow);rect(3+q,-11,1,5,f.shadow);
            rect(-2+q,-8,6,4,f.mid);rect(-2+q,-8,1,1,gold);rect(3+q,-8,1,1,gold);
            rect(q,-7,3,2,f.shadow);rect(q,-7,3,1,f.light);
        }
        if(id==Moonbeam){
            rect(q,-9,1,6,f.trim);rect(-3,-4,7,1,f.trim);
            rect(q+2,-9,2,2,gold);rect(q+3,-9,1,1,f.mid);
            rect(q-2,-6,1,1,white);
        }
        if(id==Gardener||id==Boardwalk||id==Moonbeam){
            Color shade=id==Boardwalk?navy:f.shadow;
            Color top=id==Boardwalk?c(0x557fb0):f.mid;
            rect(-4,-4,9,5,ink);rect(-3,-4,7,5,shade);
            rect(-2,-3,6,3,top);rect(-3,-4,7,1,id==Moonbeam?f.trim:f.deep);
            if(id==Boardwalk){rect(-1,-4,3,1,ivory);rect(0,-3,1,1,gold);}
            return;
        }
        if(id==RainyDay){
            rect(-5,-4,11,8,f.deep);rect(-4,-4,9,7,f.mid);rect(-4,2,9,1,f.shadow);
            rect(1,-10,1,13,f.deep);
            for(int i=-9;i<=1;i+=3)rect(2,i,1,1,ivory);
            rect(-3,-2,3,3,f.shadow);rect(-3,-2,3,1,f.light);
            rect(-4+q,-11,9,1,f.trim);
            return;
        }
        if(id==BookClub){
            rect(-1+q,-10,4,5,ivory);rect(q,-10,2,1,caramel);
            rect(1+q,-9,1,3,f.mid);rect(-3,-5,7,1,f.light);
            cloth[3]=c(0x714464);cloth[2]=c(0x472d4b);cloth[1]=c(0x30223c);
        }
        if(id==Starlight){
            rect(-2+q,-10,6,1,f.light);rect(1+q,-10,1,2,gold);
            rect(-3,-5,7,1,gold);
        }
        if(id==Buttercup){
            rect(-3,-5,7,1,f.deep);
            p.star(X(2+q),y-8,white);rect(2+q,-8,1,1,caramel);
        }
        if(seated||kneeling){
            static const char* const lap[]={
                "..abccddcba........","..acddddccbaaa.....",".abccddcdddddbaa...",
                ".acddcddcdddddcba..","acddccddcddcccddca.","acccbddcccccbbccba.",
                "abbcccccbbcccccba..",".aabbbbaaabbbaa....","...aaaa...aaa......"
            };
            int u=kneeling?-7:-5;
            p.sprite(X(u),y-4,d,lap,9,cloth);
            if(id!=Midnight)for(int k=0;k<3;k++)rect(u+3+4*k,-1+k%2*2,2,1,f.trim);
            return;
        }
        static const char* const skirt[]={
            "...abcccccba...","...acddcdcda...","..abddccdcdba..",
            "..acddcddccda..","..acddcddccda..",".abddbcddcdcba.",
            ".acddbcddcddca.",".acddbcddcddca.",".acdccdedccdda.",
            "abddccdddcddcba","accbccdddbcddca","abbcbcccccbbcba",
            ".aaabbcccbbaaa.","....aaaaaaa...."
        };
        int length=id==Starlight?18:id==BookClub?10:13;
        for(int i=0;i<length;i++){
            int shift=(drift*i*i)/(length-1)/(length-1);
            int row=(i*13+(length-1)/2)/(length-1);
            p.sprite(X(-7+shift),y-4+i,d,skirt+row,1,cloth);
            if(id==BookClub){
                if(i==3||i==6)rect(-5+shift,i-4,11,1,f.mid);
                if(i>1&&i<length-1)for(int j=-3;j<=3;j+=3)rect(j+shift,i-4,1,1,f.shadow);
            }else if(id==Buttercup&&(i==3||i==7)){
                for(int j=i==3?-2:-4;j<=4;j+=4){
                    p.star(X(j+shift),y-4+i,ivory);rect(j+shift,i-4,1,1,f.shadow);
                }
            }else if(id==Starlight){
                if(i==length-3)rect(-5+shift,i-4,11,1,gold);
                if(i==3||i==7||i==11){
                    rect(shift+(i==3?2:i==7?-3:1),i-4,1,1,white);
                    rect(shift+(i==3?-2:i==7?3:-4),i-4,1,1,gold);
                }
            }
        }
    }

    void arm(int elbow,int ey,int hand,int hy,bool near=true,int shoulder=-3) const {
        const auto& f=fabrics[id];
        int start=near?shoulder:-shoulder;
        bool bare=id==Buttercup||id==Starlight,tee=id==Boardwalk;
        bool linen=id==Gardener;
        Color skin=near?pip[6]:pip[7],skinEdge=near?pip[14]:pip[1];
        Color sleeve=linen?(near?ivory:peach):near?f.mid:f.deep;
        Color trim=linen?white:f.light;
        segment(start,-10,elbow,ey,4,bare?skinEdge:f.deep);
        segment(elbow,ey,hand,hy,4,bare||tee?skinEdge:f.deep);
        segment(start,-10,elbow,ey,2,bare?skin:sleeve);
        segment(elbow,ey,hand,hy,2,bare||tee?skin:sleeve);
        if(near&&!bare){
            segment(start-1,-11,elbow-1,ey-1,1,trim);
            if(tee)rect(elbow-1,ey-1,2,1,ivory);
            else segment(elbow-1,ey,hand-1,hy,1,linen?peach:f.shadow);
        }
        if(!bare&&!tee)rect(hand-1,hy,2,1,linen?peach:f.deep);
        p.round(X(hand)-1,y+hy-1,3,4,skinEdge);
        rect(hand-1,hy,2,2,skin);
    }
};

// Work in the same local coordinates as the hands so the straw lines up
// with Pip's mouth on either side of the fridge, even as she breathes.
void drinkJuice(const Pose& a,int t){
    if(t<juice::take){
        int reach=limit(t-juice::open+5,0,10);
        a.arm(-4+reach/2,-4,reach-2,1-reach*3/5);
        return;
    }
    // Three sips. Leave a short rest between lifts, then lower the glass.
    int age=limit(t-juice::closed,0,125),phase=age%42;
    int lift=limit(phase<18?phase/2:(32-phase)/2,0,5);
    int grab=limit(juice::closed-t,0,12);
    int u=7+grab/8-lift/4,v=-6-lift-grab/3;
    int fill=age<18?5:age<60?3:age<102?2:0;
    a.rect(u,v,7,8,ink);
    a.rect(u+1,v+1,5,6,c(0xc0e5e9));
    if(fill){
        a.rect(u+1,v+7-fill,5,fill,c(0xff8126));
        a.rect(u+1,v+7-fill,5,1,gold);
    }
    a.rect(u+1,v+1,1,5,white);
    a.rect(u+2,v+6,3,1,fill?amber:ivory);
    a.rect(u,v,7,1,white);
    // Bent cherry-red straw and the hand wrapped round the near rim.
    a.rect(u+3,v-4,1,7,brick);a.rect(u+2,v-4,1,4,rose);
    a.rect(u-2,v-4,5,1,brick);a.rect(u-1,v-4,3,1,rose);
    a.arm(-1+lift/2,-3-lift/2,u,v+4);
}

// Contact, weight transfer, passing and push-off, sampled at 20 Hz. Each
// floor tick advances the body two pixels. The stance foot moves back by
// exactly that amount locally, so the shoe holds its spot in the room.
struct Step {
    int8_t knee,ky,ankle,lift,roll;
};
const Step walkCycle[16]={
    { 4, 8, 7,0,-1},{ 4, 8, 5,0, 0},{ 4, 8, 3,0, 0},{ 3, 9, 1,0, 0},
    { 2, 9,-1,0, 0},{ 1, 9,-3,0, 0},{-1, 9,-5,0, 0},{-2, 9,-7,1, 1},
    {-3, 8,-9,1, 1},{-2, 8,-9,3, 1},{ 0, 8,-8,4, 1},{ 2, 8,-6,5, 1},
    { 4, 8,-3,5, 1},{ 5, 7, 0,4, 0},{ 6, 7, 4,3, 0},{ 5, 8, 7,1,-1}
};
// Arms trail the shoulder turn. Phase zero is a forward heel strike on
// this side, so the hand is behind the hip. The other side is half a
// cycle away. The forearm folds a little further on the forward stroke.
struct Swing {int8_t shoulder,elbow,ey,wrist,wy;};
const Swing armCycle[16]={
    {-1,-6,-5,-8, 0},{-1,-6,-5,-8, 0},{-1,-4,-5,-6, 1},{-1,-3,-4,-4, 2},
    { 0,-2,-4,-1, 2},{ 0, 0,-4, 2, 2},{ 1, 1,-4, 5, 1},{ 1, 2,-5, 7, 0},
    { 1, 3,-5, 8,-1},{ 1, 3,-5, 8,-1},{ 1, 2,-5, 7, 0},{ 1, 1,-4, 5, 1},
    { 0,-1,-4, 2, 2},{ 0,-2,-4,-1, 2},{-1,-3,-4,-4, 1},{-1,-4,-5,-6, 0}
};
int blendStride(int rest,int full){
    return (rest*(4-g.stride)+full*g.stride)/4;
}
void walkArm(const Pose& a,int stride,bool near,bool stairs,bool uphill){
    int phase=(stride+(near?0:8))%16;
    const Swing& pose=armCycle[phase];
    int side=near?-1:1,turn=pose.shoulder;
    if(stairs){
        // Shorter strokes on stairs, elbows bent for balance.
        int reach=uphill?3:1;
        a.arm(side+pose.elbow*2/3+reach,pose.ey,side+pose.wrist*2/3+reach,
              pose.wy-2-(uphill?1:0),near,-1-turn*side);
    }else{
        a.arm(blendStride(side*5,pose.elbow),pose.ey,
              blendStride(near?-4:6,pose.wrist),blendStride(1,pose.wy),
              near,blendStride(-3,-1-turn*side));
    }
}

// One shoe holds the tread while the other travels two risers. The four
// swing phases run backwards on the way down, keeping contact in world space.
void stairLegs(const Pose& pose) {
    const Flight& f=flight(g.stair);
    int tick=g.rise+Flight::perStep/2;
    int planted=tick/Flight::perStep;
    int phase=tick%Flight::perStep;
    int start=limit(planted-1,0,Flight::steps);
    int end=limit(planted+1,0,Flight::steps);
    static const int advance[]={0,1,4,7},lift[]={0,4,5,3};
    for(int i=0;i<2;i++){
        bool moving=i!=(planted&1);
        int sx=f.treadX(planted),sy=f.treadY(g.stair,planted);
        if(moving){
            const int t=advance[phase];
            sx=(f.treadX(start)*(8-t)+f.treadX(end)*t+4)/8;
            sy=(f.treadY(g.stair,start)*(8-t)+f.treadY(g.stair,end)*t+4)/8-lift[phase];
            if(planted==0){sx=f.treadX(0);sy=base[g.stair]-phase+1;}
            if(planted==Flight::steps){sx=f.treadX(end);sy=base[g.stair+1]+2-phase;}
        }
        int hip=i?-1:1;
        int ankle=(sx-pose.x)*pose.d-1;
        int ay=sy-pose.y-2;
        int bend=limit(20-ay,1,8);
        int knee=(hip+ankle)/2+bend;
        int ky=limit(ay/2+(ankle<0?1:-1),2,9);
        pose.leg(hip,knee,ky,ankle,ay,i!=0);
    }
}
void sleep(const Canvas& p) {
    int id=findItem(Mattress);
    if(id<0)return;
    Slot a=g.home.slots[id];int u=a.x-items[id].w/2,b=a.y();
    int lift=(g.ticks/30)&1;
    Swatch k=swatches[a.color];
    p.round(u+4,b-19,15,7,pip[0]);p.round(u+5,b-18,13,5,pip[3]);
    head(p,u+13,b-24+lift,1,true,false);
    p.round(u+18,b-16,19,7,ink);p.round(u+19,b-15,16,5,fabrics[g.home.clothes.worn].shadow);
    p.round(u+14,b-14,13,4,ink);p.rect(u+16,b-13,9,2,fabrics[g.home.clothes.worn].mid);p.rect(u+14,b-13,3,2,pip[6]);
    for(int i=0;i<11;i++){
        int x=u+25-i/3,y=b-20+i+lift;
        p.rect(x,y,11+i,1,i==0?ink:i==1?k.bright:k.mid);
        p.dot(x-1,y,ink);p.dot(x+1,y,k.trim);p.dot(x+3,y,k.dark);
    }
    for(int i=0;i<3;i++){
        int t=(g.ticks+i*20)%60;
        if(t<52) {
            int x=u+20+t/4, y=b-34-t/3;
            p.text(x+1,y+1,"Z",ink);p.text(x,y,"Z",ivory);
        }
    }
}
void comic(const Canvas& p,int x,int y){
    static const char* const pages[]={
        "aaaaa...aaaaa","ammmmaaammmma","aljjjmamjjjla","aljgglalggjla",
        "alkkklalkkkla","alkkklalkkkla","aaaaalaaalaaa",".....aaa....."
    };
    p.sprite(x,y,1,pages,8,palette);
}
void showerCurtain(const Canvas& p){
    const int i=Cubicle;
    const Spot& a=layout().unit[i];
    int u=a.x-fixtures[i].width/2,b=a.y(),w=fixtures[i].width;
    int t=g.elapsed();
    Swatch s=finishSwatch(i,layout().finish[i]);
    p.rect(u+1,b-45,w-2,42,s.mid);
    for(int j=0;j<4;j++){
        int x=u+2+5*j;
        p.rect(x,b-45,2,42,s.bright);p.rect(x+2,b-45,1,42,s.dark);
        p.dot(x,b-45,white);
    }
    for(int j=0;j<9;j++){
        int k=(t+7*j)%32;
        p.rect(u+2+2*j,b-40+k,1,2,lightBlue);
    }
    for(int j=0;j<3;j++){
        int k=(t/2+7*j)%19;
        p.round(u+2+5*j,b-26-k,4,4,ivory);p.rect(u+3+5*j,b-25-k,2,2,aqua);
    }
}
// The toilet can be on either side of any floor. Keep the cord on
// the side with the most space, within reach of the standing pose.
Room wcRoom(){
    const Plan& h=layout();
    const Spot& a=h.unit[WC];
    return roomFor(roomOn(a.x,a.level,h),h);
}
int ceiling(const Room& r){return r.floor==2?7:base[r.floor]-56;}
constexpr int grip=11, tug=14, release=24, down=35, up=21;
void pullBlind(const Pose& arms,int t){
    const Canvas& p=arms.p;
    // The brass handle tracks the hand through the pull, then springs
    // up behind the cloth. The arm comes back to rest as the hem passes.
    int y=-17+limit((t-tug)*15/(release-tug),0,15);
    if(t>release)y=-2-limit((t-release)*3,0,15);
    int u=9;
    int x=arms.X(u);
    int start=ceiling(wcRoom())+2,end=arms.y+y;
    p.rect(x-1,start,2,end-start,ink);
    p.rect(x,start,1,end-start,gold);
    p.round(x-2,end-2,5,6,ink);
    p.rect(x-1,end-1,3,4,amber);p.rect(x-1,end-1,1,3,ivory);
    if(t<grip){
        static const int8_t reach[][4]={
            {-5,-5,-4,1},{-4,-5,-2,1},{-3,-5,0,0},{-2,-5,2,-1},
            {-1,-5,4,-3},{0,-5,6,-5},{1,-5,7,-7},{2,-6,8,-10},
            {3,-7,9,-12},{4,-9,9,-14},{4,-11,9,-16}
        };
        const int8_t* a=reach[t];
        arms.arm(a[0],a[1],a[2],a[3],true,-3+3*t/grip);
    }else if(t<=release){
        arms.arm(4,limit(y+5,-12,-5),u,y,true,0);
        p.dot(x,end+2,gold);
    }else{
        int k=limit(t-release,0,8);
        arms.arm(4-9*k/8,-5,9-13*k/8,-2+3*k/8,true,-3*k/8);
    }
}
}

// Final foreground pass, separate from the narrow sprite mask. A single
// nine-second activity clock drives the arm, roller, hold and return.
void privacyBlind(const Canvas& p){
    const Room r=wcRoom();
    int t=g.elapsed(),b=base[r.floor],top=ceiling(r);
    if(!p.sees(top,b))return;
    int l=r.left,w=r.right-l+1,mid=l+w/2;
    int phase=limit(t-tug,0,down-tug);
    if(g.timeLeft<up)phase=g.timeLeft*(down-tug)/up;
    // Smooth acceleration and braking, with the bottom rail as the
    // reference point for the stitched pattern as it unrolls.
    constexpr int n=down-tug,den=n*n*n;
    int eased=phase*phase*(3*n-2*phase);
    int hem=top+4+((b-top-4)*eased+den/2)/den;
    const Color edge=c(0x173549),cloth=c(0x34727c),light=c(0x438892),
                fold=c(0x296070),stitch=c(0x83c4bc),oak=c(0xa45837);
    p.rect(l,top,w,hem-top+1,edge);
    p.rect(l+1,top,w-2,hem-top,cloth);
    // A linen weave, piped edges and small repeats of the evening stars.
    for(int y=p.top;y<p.top+Band;y++){
        if(y<top+4||y>hem-4)continue;
        int v=hem-y;
        if(v%6==1||v%6==2)p.rect(l+1,y,w-2,1,v%6==1?fold:light);
        for(int i=0;i<2;i++){
            int x=i?r.right-3:l+2;
            p.dot(x,y,fold);p.dot(x+1,y,stitch);
        }
        if(v==6||v==8)p.rect(l+2,y,w-4,1,stitch);
        if(v<11)continue;
        for(int x=l+8+(v/12%2)*6;x<=r.right-6;x+=12){
            int j=v%12;
            if(j==4)p.rect(x-1,y,3,1,stitch);
            if(j==3||j==5)p.dot(x,y,stitch);
            if(j==10)p.dot(x-3,y,light);
        }
    }
    // The badge rides on the fabric, cropped where it rolls into the case.
    int badge=hem-(b-top)/2-7;
    // The first row below the ceiling starts a new eight-pixel band.
    if(p.top>top&&badge+15>=top+4){
        int half=w>=35?13:9;
        p.round(mid-half,badge,2*half+1,16,edge);
        p.round(mid-half+1,badge+1,2*half-1,14,ivory);
        p.rect(mid-half+2,badge+13,2*half-3,1,peach);
        p.text(mid-(half==13?3:5),badge+3,"WC",ink);
        if(half==13){
            p.round(mid-10,badge+4,5,5,brick);
            p.rect(mid-9,badge+5,3,2,rose);p.dot(mid-9,badge+5,white);
        }
    }
    p.rect(l,hem-3,w,4,ink);
    p.rect(l+1,hem-2,w-2,2,oak);p.rect(l+2,hem-2,w-4,1,peach);
    p.rect(mid-3,hem-3,7,3,caramel);p.rect(mid-2,hem-3,5,2,gold);
    p.rect(l,top,w,4,ink);p.rect(l+1,top+1,w-2,2,oak);
    p.rect(l+2,top+1,w-4,1,peach);
    p.rect(l+1,top+1,2,2,gold);p.rect(r.right-2,top+1,2,2,gold);
}

// The wardrobe, name card and room share the same face and outfit art.
void modelOutfit(const Canvas& p,int id,bool side,unsigned ticks){
    int x=19,y=25,breath=(ticks/34)%2;
    Pose legs{p,x,y,1,id}, top{p,x,y+breath,1,id};
    hairBack(p,x,breath,1,!side,0);
    legs.leg(2,3,9,side?4:3,17,false);legs.leg(-2,-3,9,-3,17,true);
    top.arm(side?5:6,-5,side?5:6,1,false);
    top.dress(false,false,0,0);
    head(p,x,breath,1,ticks%89>=86,!side);
    top.arm(side?-3:-7,-5,side?-2:-4,side?1:-2);
    hairFront(p,x,breath,1,!side);
}
void portrait(const Canvas& p,int x,int y) {
    const auto& f=fabrics[g.home.clothes.worn];
    p.round(x-7,y+12,15,6,f.deep);p.round(x-6,y+13,13,5,f.mid);
    p.rect(x-2,y+12,5,2,pip[7]);p.rect(x-1,y+14,3,1,f.light);
    head(p,x,y,1,(names.field?names.ticks:g.ticks)%91>87,true);
    for(int dir=-1;dir<=1;dir+=2){
        p.rect(x+dir*5-1,y+12,3,5,pip[1]);p.rect(x+dir*5,y+12,1,5,pip[3]);
        p.rect(x+dir*4,y+12,1,3,pip[4]);p.dot(x+dir*5,y+17,pip[0]);
    }
}
void actor(const Canvas& p,Thought& overlay) {
    bool wc=g.doing(Toilet);
    if(wc && g.elapsed()>=down && g.timeLeft>=up)return;
    if(g.doing(Shower)){
        if(p.sees(g.y-47,g.y)) showerCurtain(p);
        return;
    }
    if(g.doing(Sleep)) {
        if(p.sees(g.y-54,g.y)) sleep(p);
        return;
    }
    if(!p.sees(g.y-73,g.y+2)) return;
    const bool eating=g.doing(Eat), pc=g.doing(Work)||(g.doing(Play)&&findItem(Screen)<0), play=g.doing(Play)&&!pc, read=g.doing(Read);
    const bool rest=g.doing(Rest),tv=g.doing(TV),call=g.doing(Call),drinking=g.doing(Drink);
    const bool crouch=g.doing(Pet)&&kitty.lift<18;
    const bool seat=eating||pc||rest||((tv||play)&&screenSeat());
    int t=g.elapsed();
    const bool climbing=g.stair>=0;
    const bool uphill=climbing&&g.facing==flight(g.stair).dir();
    const bool moving=(g.walking&&g.stride>0)||climbing;
    // Match arm phase to the alternation of the actual supporting tread.
    int stride=climbing?((uphill?g.rise:Flight::duration-g.rise)*2+12)%16:g.walkFrame;
    static const int8_t height[]={19,18,18,19,20,20,20,19};
    static const int8_t sway[]={-1,-2,-2,-1,0,1,1,0};
    int x=g.x, ground=g.y, d=g.facing;
    if(wc){
        Room room=wcRoom();
        d=x-room.left<room.right-x?1:-1;
    }
    int hipY=ground-(climbing?17:moving?blendStride(19,height[stride%8]):19);
    if(seat) hipY=ground-(pc?11:eating?10:12);
    if(crouch) hipY=ground-8;
    int bounce=!moving&&!wc?int(g.ticks%66>33):0;
    int lean=crouch?3:rest?-3:uphill?2:moving?1:0;
    if((wc&&t>=6&&t<23)||(drinking&&t>=4&&t<juice::shut))lean=1;
    int hx=x+lean*d,hy=hipY-25+bounce+(rest||crouch?2:0);
    bool blink=rest || (g.ticks%89)<3 || (crouch && g.ticks%67<20);
    bool greeting=!wc && !drinking && !call && !seat && !moving && !crouch && (g.affection || g.doing(Hello) || g.ticks<50);
    bool front=greeting||call||(!moving&&g.goal==Idle);
    if(!climbing && !seat) {
        p.rect(x-8,ground,17,1,c(0x553032));
        if(!wc)p.rect(x-5,ground+1,11,1,c(0x724232));
    }
    hairBack(p,hx,hy,d,front,moving?2+sway[(stride+6)%8]/2:0);
    Pose body{p,x,hipY,d,g.home.clothes.worn};
    if(seat) {
        body.leg(2,9,1,rest?14:11,ground-hipY-2,false);
        body.leg(-2,6,2,rest?10:6,ground-hipY-2,true);
    }else if(crouch) {
        body.leg(1,7,-1,5,6,false);
        body.leg(-2,3,4,-5,6,true);
    }else if(climbing){
        stairLegs(body);
    }else if(moving) {
        for(int i=0;i<2;i++){
            const Step& step=walkCycle[(stride+(i?0:8))%16];
            int idle=i?-3:3;
            body.leg(i?-1:1,blendStride(idle,step.knee),step.ky,
                     blendStride(idle,step.ankle),ground-hipY-2-blendStride(0,step.lift),
                     i,g.stride==4?step.roll:0);
        }
    }else{
        body.leg(2,3,9,3,17,false);body.leg(-2,-3,9,-3,17,true);
    }
    Pose arms{p,x,hipY+bounce,d,g.home.clothes.worn};
    if(greeting) arms.arm(9,-7,9+(g.ticks/5)%3,-14,false);
    else if(drinking){
        int reach=limit(t<juice::open?t:juice::closed-t,0,juice::pull);
        arms.arm(5+reach/2,-5,6+reach/2,1-reach,false);
    }
    else if(seat||crouch) arms.arm(7,-5,10,-6,false);
    else if(moving)walkArm(arms,stride,false,climbing,uphill);
    else arms.arm(5,-5,6,1,false);
    arms.dress(seat,crouch,climbing?2:moving?sway[stride%8]:0,lean);
    head(p,hx,hy,d,blink,front);
    if(!call)hairFront(p,hx,hy,d,front);
    if(wc){
        pullBlind(arms,t);
    }else if(rest){
        p.round(x+1,hipY-6,12,7,ink);p.round(x+2,hipY-5,10,5,c(0xffca82));
        arms.arm(-3,-3,3,-5);
        if((t%72)<52) {p.text(x+8,hy-1-t%72/6,"Z",ink);p.text(x+7,hy-2-t%72/6,"Z",ivory);}
    }else if(tv){
        int aim=t%105<14?2:0;
        arms.rect(4,-7-aim,11,5,ink);arms.rect(6,-6-aim,7,2,c(0x7e7a96));
        arms.rect(13,-6-aim,1,1,rose);arms.arm(-1,-3,5,-4-aim);
    }else if(call){
        p.round(x-8,hy+6,5,10,ink);p.rect(x-7,hy+7,3,8,pink);
        p.rect(x-7,hy+8,2,2,ink);
        arms.arm(-2,-6,-6,-12);
        if(t%35<18){p.dot(x-10,hy+9,ivory);p.rect(x-12,hy+8,1,3,ivory);}
        if(t%90<40 && !g.moodTime)balloon(p,x-7,hy-4,(t/90)%2?Heart:Greet);
    }else if(eating){
        int phase=t%55;
        int lift=limit((phase<26?phase:52-phase)/3,0,6);
        if(!g.toastMeal)p.sprite(x+6,hipY-11-lift,1,bread,8,palette);
        else {p.round(x+6,hipY-11-lift,8,8,caramel);p.rect(x+7,hipY-10-lift,6,6,ivory);}
        arms.arm(0,-4-lift/2,7,-7-lift);
        if(phase>=22 && phase<30) p.dot(x+6,hy+11,amber);
    } else if(drinking){
        drinkJuice(arms,t);
    } else if(play){
        int j=(t/4)%2;
        arms.rect(4,-7+j,11,6,ink);arms.rect(5,-6+j,9,4,c(0x756285));
        arms.rect(11,-5+j,1,1,rose);arms.rect(12,-4+j,1,1,mint);
        arms.arm(0,-3,5,-4+j);arms.rect(13,-5+j,3,3,peach);
    } else if(read) {
        comic(p,x+4,hipY-11+bounce);
        arms.arm(-2,-4,5,-5);
        if((g.ticks%90)<12) p.rect(x+8,hipY-11+bounce,3,6,ivory);
    } else if(pc) {
        arms.arm(-1,-4,9,-6-((t/3)%2));
        p.rect(x-17,ground-17,9,1,c(0x576180));p.rect(x-16,ground-18,8,1,ivory);
    } else if(g.doing(Pet)) {
        arms.arm(4,crouch?-4:-12,10,(crouch?-3-kitty.lift:-16)-(t/5)%2);
        if((t%75)<38)balloon(p,limit(catX()+9*d,12,W-13),catY()-20-t%75/7,Heart);
    } else if(g.doing(Water)) {
        int v=(t/10)%2-4;
        arms.rect(4,v-3,10,8,ink);arms.rect(5,v-2,8,6,teal);
        arms.segment(13,v+1,18,v-3,3,ink);arms.segment(13,v+1,18,v-3,1,mint);
        arms.rect(3,v-6,5,5,ink);arms.rect(4,v-5,3,3,mint);
        arms.arm(0,-3,4,-8);
        for(int i=0;i<3;i++)arms.rect(19-i,v-2+(t+i*4)%11,1,2,aqua);
    }else if(moving){
        walkArm(arms,stride,true,climbing,uphill);
    }else{
        arms.arm(-5,-5,-4,1);
    }
    if(g.moodTime>0) {
        const int q=int((g.ticks/9)%2);
        overlay={limit(hx+7*d,13,W-14),hy-5-q,g.mood};
    }
}

// White blaze, bib, mittens and a white tail tip on a charcoal coat.
namespace {
const Color coat[]={
    c(0x100f1b),c(0x222030),c(0x413e54),c(0x77718b),white,
    c(0xcdccd6),c(0xff95a4),c(0xa4dc85),c(0xffd27b)
};
const char* const tux[]={
    "....a......a.",
    "....aa....aa.",
    "....agaaaaga.",
    "....abccbbba.",
    "....abbbebba.",
    "....ahbbebha.",
    "....abbegeba.",
    "....aafeeea..",
    "...acbbeefa..",
    "..acbbbeefa..",
    ".acbbabfea...",
    ".abbbabfba...",
    ".abbbabbba...",
    ".aabaababaa..",
    "..afeaefeef.."
};
}
void catPortrait(const Canvas& p,int x,int y){
    static const char* const face[]={
        "..a.........a..",
        "..aa.......aa..",
        "..aga.....aga..",
        "..aggaaaaagga..",
        "..abbbcccbbba..",
        ".abcbbbbbbbcca.",
        ".abbbbbeebbbba.",
        ".abhhbbebbhhba.",
        ".abbhbbeebhbba.",
        ".abbbbeeebbbba.",
        "..abfeegeefba..",
        "dddfefeaefefddd",
        "..aafeeeeeaa...",
        "...abfeeefba...",
        "..acbbeeebbaa..",
        "..abbbbeebcba..",
        "..abbbbebbbba..",
        "..aaaaaaaaaaa.."
    };
    p.sprite(x-7,y,1,face,18,coat);
}
namespace {
void tail(const Canvas& p,int x,int y,int d,bool high){
    int wave=(g.ticks/5)%12;
    if(wave>6)wave=12-wave;
    int top=y-(high?9:3)-wave/2;
    int tip=x-(high?4:6)*d;
    int arc=tip-(1+wave/3)*d;
    // The bend travels up the tail, with a small white hook at the tip.
    p.line(x,y,tip,y-1,coat[0],2);
    p.line(tip,y-1,arc,y-3,coat[0],2);
    p.line(arc,y-3,arc,top+1,coat[0],2);
    p.line(arc,top+1,tip,top-1,coat[0],2);
    p.line(x,y-1,tip,y-2,coat[2]);
    p.line(arc,top+1,arc,y-3,coat[2]);
    p.rect(tip-1,top-2,2,2,coat[5]);
    p.dot(tip,top-2,white);
}
void walkingCat(const Canvas& p,int x,int y,int d){
    // The front and rear legs straddle two steps. Each landing paw holds
    // its tread while the partner swings forward to the next one.
    const bool stairs=kitty.stair>=0;
    int slope=stairs?kitty.climb:0;
    int bob=(kitty.phase%8==3||kitty.phase%8==4)?1:0;
    auto X=[=](int u){return x+u*d;};
    auto pair=[&](int end,bool far){
        const int hip=end*4,v=y-6-end*slope*4-bob;
        int toe=X(hip),touch=y;
        if(stairs){
            const Flight &f=flight(kitty.stair);
            const int time=kitty.rise+end*slope*4;
            const int n=(time+2+8)/4-2, part=(time+10)%4;
            int i=limit(n,0,12);
            toe=f.treadX(i);touch=f.treadY(kitty.stair,i);
            if(far!=bool(n&1)){
                int a=limit(n-1,0,12),b=limit(n+1,0,12);
                toe=(f.treadX(a)*(4-part)+f.treadX(b)*part)/4;
                touch=(f.treadY(kitty.stair,a)*(4-part)+f.treadY(kitty.stair,b)*part)/4;
                if(a!=b)touch-=part==2?4:part?2:0;
            }
        }else{
            const int phase=(kitty.phase+(end<0?4:0)+(far?8:0))%16;
            const int swing[]={4,3,2,1,0,-1,-2,-3,-4,-4,-3,-1,1,3,4,4};
            toe=X(hip+swing[phase]);if(phase>=8&&phase<15)touch-=phase>9&&phase<14?2:1;
        }
        int joint=(X(hip)+toe)/2+(end<0?d:-d);
        int bend=(v+touch)/2;
        p.line(X(hip),v,joint,bend,coat[0],2);
        p.line(joint,bend,toe,touch-1,coat[0],2);
        if(!far)p.line(X(hip),v,joint,bend,coat[2]);
        p.rect(toe-(d<0),touch-1,2,2,far?coat[5]:white);
        p.dot(toe+d,touch-1,coat[0]);
    };
    pair(-1,true);pair(1,true);
    int by=y-8-bob;
    tail(p,X(-5),by+4*slope,d,true);
    // A higher haunch, tucked belly and narrow white bib.
    for(int u=-6;u<=5;u++){
        int v=by-u*slope;
        int top=v-(u<-1?3:2),h=(u<-2?6:5);
        if(u==-6||u==5){top++;h--;}
        if(u>2)h++;
        p.rect(X(u),top,1,h,coat[0]);
        if(u>-6&&u<5){
            p.rect(X(u),top+1,1,h-2,u>2?coat[5]:coat[1]);
            p.dot(X(u),top+1,coat[2]);
            if(u==4)p.rect(X(u),top+2,1,2,white);
        }
    }
    pair(-1,false);pair(1,false);
    static const char* const head[]={
        "a....a..","aa..aa..","agaaba..","abbbbba.",
        "abcbeba.","abbhaeba","abbbeeeg",".abeeef.","..aefa.."
    };
    int hy=by-7-4*slope;
    p.sprite(X(3),hy,d,head,9,coat);
    if(g.ticks%110<3)p.dot(X(6),hy+5,coat[1]);
}
void curledCat(const Canvas& p,int x,int y,int d){
    static const char* const snooze[]={
        "........a....a.","....aaa.abaaaba",
        "..accccaagbbaga",".acbbbbbbbbebba",
        "acbbbbbbbaaeaba","abbbbbbbbeegefa",
        "acccbbbbbfeeea.",".aabbbbbeefea..",
        "...aaaaaaaaa..."
    };
    int rise=(g.ticks/28)%2;
    p.sprite(x-7*d,y-8-rise,d,snooze,9,coat);
    p.round(x-6,y-2,11,3,coat[0]);p.rect(x-4,y-2,6,1,coat[2]);
    p.rect(x+3*d-1,y-2,2,2,ivory);
    int h=(g.ticks/4)%24;
    if(h<17)p.text(x+4*d,y-16-h/2,"Z",h<12?ivory:mist);
}
}
void cat(const Canvas& p){
    int cy=catY(),cx=catX(),dir=kitty.facing;
    if(!p.sees(cy-27,cy+3))return;
    if(kitty.stair<0 && !kitty.lift)p.rect(cx-7,cy+1,15,1,c(0x553231));
    if(kitty.moving){walkingCat(p,cx,cy,dir);return;}
    if(kitty.napping){curledCat(p,cx,cy,dir);return;}
    int x=cx-6*dir,y=cy-14;
    tail(p,cx-4*dir,cy-1,dir,false);
    int bob=(g.ticks/45)%2;
    p.sprite(x,y+bob,dir,tux,9,coat);
    p.sprite(x,y+9,dir,tux+9,6,coat);
    if(g.ticks%72<4||g.doing(Pet)){
        p.dot(x+5*dir,y+5+bob,coat[2]);p.dot(x+10*dir,y+5+bob,coat[2]);
    }
}
}
