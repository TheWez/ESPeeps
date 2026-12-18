#pragma once
#include "game.h"

namespace flat {
// Both flights climb the same 64-pixel storey. Positions and shoe contacts
// use one integer timeline in both directions, including a mid-step reversal.
constexpr int base[]={199,135,71};
struct Flight {
    int bottom,top;
    enum { steps=12, perStep=4, duration=steps*perStep };
    int x(int tick) const {
        return (bottom*(duration-tick)+top*tick+duration/2)/duration;
    }
    int dir() const {return top>bottom?1:-1;}
    static int rise(int tick){return (64*tick+duration/2)/duration;}
    int treadX(int n) const {return x(n*perStep);}
    int treadY(int floor,int n) const {return base[floor]-rise(n*perStep);}
};
inline Flight flight(int i){
    const Plan& h=layout();
    int x=h.stairs[i];
    return (h.flip&(1<<i))?Flight{x+44,x}:Flight{x,x+44};
}
inline int stairsAt(int x,int y){
    for(int i=0;i<2;i++){
        const Flight f=flight(i);
        int u=(x-f.bottom)*f.dir(),v=base[i]-y;
        if(u>=-4&&u<=48&&v>=0&&v<=56&&v<=u*64/44+16)return i;
        if(absolute(x-f.top)<=8&&v>=64&&v<=77)return i;
    }
    return -1;
}
inline bool architectureInFront(int x,int y,int){
    if((y>=72&&y<=78)||(y>=136&&y<=142))return true;
    int floor=y<72?2:y<136?1:0;
    return absolute(x-layout().wall[floor])<=2;
}
}
