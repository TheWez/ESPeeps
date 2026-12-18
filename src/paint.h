#pragma once
#include "game.h"
namespace flat {
using Color=uint16_t;
constexpr Color c(unsigned rgb) {
    return Color(((rgb>>8)&0xf800)|((rgb>>5)&0x7e0)|((rgb>>3)&31));
}
const Color ink=c(0x231827), ivory=c(0xfff2d2), peach=c(0xffba7a),
    caramel=c(0xa15036), rose=c(0xf9706e), amber=c(0xffbd43),
    aqua=c(0x69dfef), white=c(0xfffdfa), navy=c(0x243352),
    teal=c(0x28b8a1), sea=c(0x116774), mint=c(0x70efd3),
    gold=c(0xffc968),lilac=c(0xc4b4ff),pink=c(0xff8fae),mist=c(0x9abcd3),
    lightBlue=c(0xbaf6ff),brick=c(0xb34f56);
struct Canvas {
    int top;
    Color *data;
    bool sees(int a,int b) const { return a<top+Band && b>=top; }
    inline void dot(int x,int y,Color col) const {
        if(unsigned(y-top)<Band && unsigned(x)<W) data[(y-top)*W+x]=col;
    }
    inline void rect(int x,int y,int w,int h,Color col) const {
        if(!sees(y,y+h-1)) return;
        int x0=x<0?0:x,x1=x+w>W?W:x+w;
        int start=y>top?y:top, end=y+h<top+Band?y+h:top+Band;
        if(x0>=x1) return;
        for(int j=start;j<end;j++){
            Color* row=data+(j-top)*W;
            for(int i=x0;i<x1;i++) row[i]=col;
        }
    }
    void round(int x,int y,int w,int h,Color col) const {
        rect(x+1,y,w-2,h,col); rect(x,y+1,w,h-2,col);
    }
    void line(int x,int y,int u,int v,Color col,int size=1) const {
        int dx=absolute(u-x), dy=absolute(v-y);
        int sx=x<u?1:-1, sy=y<v?1:-1, err=dx-dy;
        for(;;) {
            rect(x-size/2,y-size/2,size,size,col);
            if(x==u && y==v) return;
            int t=err*2;
            if(t>-dy) {err-=dy; x+=sx;}
            if(t<dx) {err+=dx; y+=sy;}
        }
    }
    void sprite(int x,int y,int dir,const char* const* rows,int count,const Color* palette) const {
        int start=limit(top-y,0,count), stop=limit(top+Band-y,0,count);
        for(int j=start;j<stop;j++){
            const char *s=rows[j];
            for(int i=0;s[i];i++) if(s[i]!='.') dot(x+i*dir,y+j,palette[s[i]-'a']);
        }
    }
    void big(int x,int y,const char *s,Color color) const;
    void text(int x,int y,const char *s,Color color,bool bold=false) const;
    void star(int x,int y, Color col) const {
        rect(x-1,y,3,1,col); rect(x,y-1,1,3,col);
    }
};
struct Swatch {Color dark,mid,bright,trim;};
extern const Swatch swatches[6];
extern const Color paints[6];
void renderItem(const Canvas&,int id,int x,int baseline,int tone,bool sample=false);
void furnishings(const Canvas&);
void decorateUI(const Canvas&);
struct Thought {int x,y,mood;};
void actor(const Canvas& p,Thought& overlay);
struct Fabric {Color deep,shadow,mid,light,trim;};
extern const Fabric fabrics[Looks];
void modelOutfit(const Canvas& p,int id,bool side,unsigned ticks);
void drawWardrobe(const Canvas& p);
void bedroomCloset(const Canvas& p,int x,int base,int tone);
// Animation ticks shared by the fridge and the hand reaching inside.
namespace juice {
constexpr int pull=6,open=14,take=19,shut=23,closed=31;
}
void house(const Canvas& p);
void buildingUI(const Canvas& p);
void outlinePlan(const Canvas& p);
Swatch finishSwatch(int i,int tone);
Color wallPaint(int room,int tone);
void hangerIcon(const Canvas& p,int x,int y,Color tone);
void roomLayers(const Canvas& p,int hide);
void portrait(const Canvas& p,int x,int y);
void privacyBlind(const Canvas& p);
void cat(const Canvas& p);
void icon(const Canvas& p,int i,int x,int y);
void hud(const Canvas& p);
void welcome(const Canvas& p);
void catPortrait(const Canvas& p,int x,int y);
void balloon(const Canvas& p,int x,int y,int mood);
}
