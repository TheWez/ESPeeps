#include "paint.h"

namespace flat {
namespace {
const Color plum=c(0x221e32),slate=c(0x39304a),edge=c(0x675270),shadow=c(0x442637),
   mahogany=c(0x7a4040),wood=c(0xab5f47),oak=c(0xde905a),pearl=c(0xffddab);
void centre(const Canvas& p,int x,int y,const char* text,Color col,bool bold=false){
    p.text(x-lengthOf(text)*(bold?4:3)+1,y,text,col,bold);
}
void price(char* s,int value){
    *s++='$';
    for(int t=1000;t;t/=10)if(value>=t||t==1)*s++=char('0'+value/t%10);
    *s=0;
}
void key(const Canvas& p,int x,int y,int w,int h,const char* text,Color bg,Color fg,Color top){
    p.round(x,y+2,w,h,ink);p.round(x,y,w,h-1,bg);
    p.rect(x+2,y,w-4,1,top);
    centre(p,x+w/2,y+(h-9)/2,text,fg,true);
}
void shelf(const Canvas& p,int x,int y,int w){
    p.rect(x,y,w,5,shadow);p.rect(x+1,y+1,w-2,2,wood);
    p.rect(x+1,y+1,w-2,1,oak);p.rect(x+2,y+3,w-4,1,mahogany);
}
void rail(const Canvas& p,int x,int y,int n,int space,int length){
    p.rect(x-3,y-1,n*space+5,3,shadow);p.rect(x-2,y,n*space+3,1,gold);
    const int samples[]={BookClub,Buttercup,Gardener,Boardwalk,Starlight};
    for(int j=0;j<n;j++){
        const Fabric &f=fabrics[samples[j%5]];
        int a=x+j*space,h=length-j%3*3,b=space/2;
        p.rect(a+b,y-1,1,5,ivory);
        p.line(a+b,y+3,a-1,y+6,peach);
        p.line(a+b,y+3,a+space+1,y+6,peach);
        p.round(a-1,y+5,space+3,h+2,ink);
        p.rect(a,y+6,space+1,h,f.shadow);
        p.rect(a+1,y+7,b+1,h-2,f.mid);
        p.rect(a+1,y+8,1,h-5,f.light);
        if(space>=7){
            p.line(a+1,y+7,a-1,y+h-2,f.mid,3);
            p.rect(a+b,y+6,2,h-8,f.light);p.rect(a+b+2,y+6,1,h-7,f.deep);
            p.rect(a,y+h+3,space,1,f.trim);
        }
    }
}
void wardrobeScene(const Canvas& p){
    p.rect(0,28,W,150,c(0x7d4563));
    for(int x=0;x<240;x+=12){
        p.rect(x,28,9,121,c(0x8c5067));p.rect(x+1,28,1,121,c(0xa16174));
    }
    p.rect(0,143,W,8,shadow);p.rect(0,144,W,2,oak);
    for(int i=0;i<4;i++){
        p.rect(0,150+i*7,W,7,mahogany);p.rect(0,150+i*7,W,5,wood);
        p.rect(0,150+i*7,W,1,oak);
        for(int k=0;k<6;k++)p.rect(44*k+(i%2)*23,150+i*7,1,6,mahogany);
    }
    // An open timber rail and a row of shoe boxes.
    p.rect(2,33,58,122,shadow);p.rect(6,38,50,112,c(0x613344));
    for(int x=3;x<=54;x+=51){p.rect(x,36,5,117,wood);p.rect(x,36,1,117,peach);}
    shelf(p,0,32,62);shelf(p,4,56,52);shelf(p,4,131,52);shelf(p,1,149,59);
    rail(p,10,65,5,8,55);
    for(int i=0;i<2;i++){
        int x=10+i*21;
        p.round(x,43,19,13,ink);p.rect(x+1,45,17,10,i?sea:brick);
        p.rect(x,44,19,3,i?mint:pink);p.rect(x+6,49,7,3,ivory);
        p.rect(x+7,50,5,1,caramel);
        p.round(x,141,19,8,ink);p.round(x+1,142,17,6,i?lilac:peach);
        p.rect(x+6,144,6,1,mahogany);
    }
    // Vanity, folded clothes, perfume and a hanging lamp.
    p.rect(185,111,52,41,shadow);p.rect(187,111,48,40,wood);
    shelf(p,182,108,58);
    for(int y=114;y<=140;y+=13){
        p.rect(189,y,44,10,mahogany);p.rect(190,y,42,9,oak);
        p.rect(191,y,40,1,peach);p.round(207,y+3,9,5,shadow);p.rect(208,y+4,7,2,gold);
    }
    for(int i=0;i<3;i++){
        auto f=fabrics[5-i];
        p.round(216+i,102-i*6,20-i,6,ink);p.round(217+i,103-i*6,18-i,4,f.mid);
        p.rect(220+i,103-i*6,14-i,1,f.light);
    }
    p.round(189,49,30,32,shadow);p.round(191,51,26,28,oak);
    p.rect(193,53,22,24,ivory);p.rect(194,54,20,22,c(0x58425f));
    p.star(204,64,pearl);p.star(200,58,white);p.star(210,70,lilac);
    p.rect(228,28,2,23,shadow);p.round(225,51,8,8,gold);
    for(int i=0;i<8;i++)p.rect(225-i,44+i,8+i*2,1,i==7?ink:gold);
    p.star(229,55,white);
    for(int i=0;i<2;i++){
        int x=189+i*12,y=94+i*5;
        p.rect(x+3,y-4,5,4,ink);p.rect(x+4,y-3,3,3,gold);
        p.round(x,y,11,108-y,ink);p.round(x+1,y+1,9,106-y,i?aqua:pink);
        p.rect(x+2,y+2,2,4,white);
    }
    // Dressing mirror with light bulbs and a reflection on the glass.
    p.round(61,29,118,136,shadow);p.round(63,30,114,133,oak);
    p.round(66,32,108,128,mahogany);p.round(70,33,100,125,pearl);
    p.round(71,34,98,123,c(0x56405d));
    p.round(73,36,94,119,c(0xba8182));p.rect(73,62,94,91,c(0xcf9191));
    p.rect(73,86,94,69,c(0xe4a18f));p.rect(73,118,94,37,c(0xf1b27e));
    for(int i=0;i<2;i++){
        int x=i?172:67;
        for(int v=40;v<159;v+=16){
            p.round(x-3,v-3,7,7,shadow);p.round(x-2,v-2,5,5,gold);
            p.round(x-1,v-1,3,3,ivory);
        }
    }
    p.line(74,64,98,40,pearl,2);p.line(74,74,101,47,pearl);
    p.line(139,151,162,128,pearl,2);p.line(147,151,163,135,pearl);
    p.star(155,54,ivory);p.star(84,113,ivory);
    p.round(61,162,118,13,shadow);p.round(65,160,110,14,brick);
    p.rect(74,162,92,10,pink);p.round(90,165,59,6,c(0x83374d));
    for(int j=0;j<2;j++){
        int x=j?218:21,d=j?-1:1;
        p.round(x-15,77,31,31,ink);p.round(x-13,79,27,26,slate);
        p.line(x+4*d,85,x-3*d,92,ivory,3);p.line(x-3*d,92,x+4*d,99,ivory,3);
    }
}
void mirror(const Canvas& p){
    // Reuse one small band for the same RGB565 sprite that walks at home.
    // Screen bands do not line up with the 3x preview, so render each
    // contributing band once and copy only the visible rows.
    constexpr int top=34,scale=3;
    static Color strip[Band*W];
    int first=limit((p.top-top)/scale,0,45),last=limit((p.top+Band-1-top)/scale,0,45);
    for(int v=first;v<=last;v+=Band){
        for(int row=0;row<Band;row++)for(int x=0;x<38;x++)strip[row*W+x]=0;
        modelOutfit(Canvas{v,strip},fitting.look,fitting.side,fitting.ticks);
        for(int j=v;j<=last&&j<v+Band;j++)for(int x=0;x<38;x++){
            Color pixel=strip[(j-v)*W+x];
            if(pixel)p.rect(62+x*scale,top+j*scale,scale,scale,pixel);
        }
    }
}
// Tiny garment illustrations for the eight swatches.
void thumbnail(const Canvas& p,int x,int y,int id){
    const auto& f=fabrics[id];
    int n=id==Buttercup||id==Boardwalk?5:10;
    for(int side=-1;side<2;side+=2){
        Color cloth=id==Gardener?ivory:f.mid;
        p.line(x+side*4,y+2,x+side*8,y+n,ink,5);
        p.line(x+side*4,y+2,x+side*8,y+n,cloth,3);
        p.dot(x+side*8,y+n,f.light);
    }
    p.round(x-6,y,13,11,ink);p.rect(x-5,y+1,11,9,f.mid);
    p.rect(x-4,y+2,2,6,f.light);p.rect(x+4,y+1,2,8,f.shadow);
    p.round(x-3,y-1,7,4,f.deep);
    if(id==Midnight||id==Buttercup||id==BookClub||id==Starlight){
        int hem=id==Starlight?10:8;
        for(int j=0;j<hem;j++){
            int k=5+j/2;
            p.rect(x-k-1,y+9+j,k*2+3,1,ink);
            p.rect(x-k,y+9+j,k*2+1,1,id==BookClub?c(0x664066):f.mid);
            p.rect(x-k+1,y+9+j,2,1,f.light);p.rect(x+k-3,y+9+j,2,1,f.shadow);
        }
        p.rect(x-5,y+8,11,1,id==Starlight?gold:f.deep);
        p.rect(x-5-hem/2,y+9+hem,11+hem,1,ink);
        if(id==Buttercup||id==Starlight){
            p.star(x+3,y+12,f.trim);p.star(x-3,y+14,f.trim);
            p.rect(x-1,y+5,2,2,f.trim);
        }
        if(id==BookClub){
            p.rect(x-2,y+2,5,6,ivory);p.rect(x-6,y+13,13,1,rose);
            for(int i=-4;i<=4;i+=4)p.rect(x+i,y+9,1,7,brick);
        }
    }else if(id==RainyDay){
        p.rect(x-6,y+8,13,10,ink);p.rect(x-5,y+8,11,9,f.mid);
        p.rect(x,y+2,1,15,f.deep);p.rect(x-5,y+2,11,2,rose);
        for(int i=5;i<16;i+=3)p.dot(x+1,y+i,ivory);
    }else{
        for(int j=0;j<2;j++){
            int u=x-6+j*7,h=id==Boardwalk?6:10;
            p.rect(u,y+9,6,h,ink);p.rect(u+1,y+9,4,h-1,id==Boardwalk?c(0x5175a4):f.mid);
            p.rect(u+1,y+7+h,4,1,f.trim);
        }
        if(id==Boardwalk)for(int j=3;j<=8;j+=2)p.rect(x-5,y+j,11,1,ivory);
        if(id==Moonbeam){p.star(x+2,y+4,ivory);p.star(x-3,y+9,gold);}
        if(id==Gardener){p.rect(x-2,y+1,5,3,ivory);p.rect(x-3,y+5,7,4,f.shadow);p.rect(x-3,y+5,7,1,f.light);}
    }
}
}
void drawWardrobe(const Canvas& p){
    const int id=fitting.look;
    const Closet &bag=g.home.clothes;
    bool owned=bag.owns(id),wearing=id==bag.worn;
    int cost=outfits[id].price;
    bool shortfall=!owned&&g.home.money<cost;
    p.rect(0,p.top,W,Band,plum);
    if(p.top<178&&p.top+Band>28){wardrobeScene(p);mirror(p);}
    if(p.top<28){
        p.rect(0,0,W,28,plum);
        key(p,3,2,57,23,fitting.origin==Shop?"< SHOP":"< HOME",slate,ivory,edge);
        centre(p,120,10,"WARDROBE",ivory,true);
        char balance[8];price(balance,g.home.money);
        p.round(180,3,57,21,c(0x4e3549));centre(p,208,10,balance,gold,true);
    }
    if(p.sees(178,197)){
        p.rect(0,178,W,20,plum);p.text(8,184,outfits[id].name,ivory,true);
        char diff[16]="NEED ";price(diff+5,shortfall?cost-g.home.money:0);
        char costText[8];price(costText,cost);
        const char *label=wearing?"WEARING":owned?"OWNED":shortfall?diff:costText;
        p.text(232-6*lengthOf(label),184,label,owned?mint:shortfall?pink:gold);
    }
    for(int i=0;i<Looks;i++){
        int y=198+40*(i/4),x=60*(i%4);
        if(!p.sees(y,y+39))continue;
        bool have=bag.owns(i);
        p.round(x+2,y,56,39,i==id?gold:have?sea:edge);
        p.round(x+4,y+2,52,35,i==id?c(0x654348):have?c(0x294050):slate);
        p.round(x+7,y+4,46,21,i==Midnight?c(0x88728c):c(0x524462));
        thumbnail(p,x+30,y+5,i);
        char amount[8];price(amount,outfits[i].price);
        centre(p,x+30,y+28,i==bag.worn?"ON":have?"OWNED":amount,have?mint:g.home.money<outfits[i].price?pink:gold);
        if(i==bag.worn){p.line(x+6,y+7,x+9,y+10,mint,2);p.line(x+9,y+10,x+14,y+5,mint,2);}
    }
    if(p.sees(278,319)){
        key(p,3,282,73,34,"TURN",slate,ivory,edge);
        char buy[20]="BUY + WEAR ";price(buy+11,cost);
        if(!owned&&!shortfall)key(p,80,282,157,34,buy,gold,ink,ivory);
        else key(p,80,282,157,34,wearing?"DONE":shortfall?"GO TO WORK":"WEAR",c(0x23575b),mint,mint);
    }
}
void hangerIcon(const Canvas& p,int x,int y,Color tone){
    p.line(x-3,y-5,x-2,y-7,tone,2);p.rect(x-2,y-8,5,2,tone);
    p.line(x+3,y-6,x,y-2,tone,2);
    p.line(x,y-2,x-9,y+4,tone,2);p.line(x,y-2,x+9,y+4,tone,2);
    p.rect(x-9,y+4,19,2,tone);
}
void bedroomCloset(const Canvas& p,int x,int y,int tone){
    if(!p.sees(y-40,y))return;
    Swatch s=finishSwatch(RailCloset,tone);
    p.rect(x-13,y-38,26,39,ink);p.rect(x-12,y-37,24,36,s.mid);
    p.rect(x-10,y-35,20,27,shadow);p.rect(x-13,y-39,26,2,s.dark);
    p.rect(x-12,y-39,24,1,s.trim);
    rail(p,x-9,y-32,4,5,17);
    p.rect(x-12,y-9,24,3,s.bright);
    p.rect(x-11,y-6,22,5,s.mid);p.rect(x-11,y-6,22,1,s.trim);
    p.rect(x-3,y-5,6,2,s.dark);p.rect(x-2,y-5,4,1,gold);
}
}
