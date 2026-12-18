#include "paint.h"

namespace flat {
namespace {
const Color dusk=c(0x211b31),plum=c(0x443350),card=c(0x372e48),light=c(0x887394);
const Color dim=c(0xbaaaca),lemon=c(0xffcf78),lagoon=c(0x255856);
void skyline(const Canvas &p){
    if(!p.sees(0,41))return;
    p.rect(0,0,W,41,c(0x332a51));
    p.rect(0,18,W,23,c(0x56406b));
    p.rect(0,26,W,15,c(0x965570));
    p.rect(0,32,W,9,c(0xf08a70));
    p.round(12,6,13,13,lemon);p.round(16,4,12,12,c(0x332a51));
    p.star(36,9,white);p.star(205,13,lemon);p.star(226,5,ivory);
    for(int i=0;i<9;i++)p.dot(13+i*26,2+(i*7)%6,dim);
    for(int i=0;i<19;i++){
        int x=i*13, y=(i<3||i>15?20:32)+(i*5%9);
        p.rect(x,y,12,41-y,dusk);p.rect(x+3,y-2,5,2,dusk);
        for(int u=x+2;u<x+12;u+=4)for(int v=y+3;v<39;v+=5)
            if((u+v)%3)p.rect(u,v,2,3,(u+v)%4?c(0x955875):lemon);
    }
    p.rect(0,39,240,2,dusk);
    p.big(49,14,"WELCOME HOME",ink);
    p.big(49,12,"WELCOME",ivory);p.big(145,12,"HOME",lemon);
}
void field(const Canvas& p,int y,int index){
    if(!p.sees(y,y+41))return;
    const bool selected=names.field==index, person=index==1;
    const Color accent=person?mint:lemon;
    const char *value=person?names.draft.resident:names.draft.cat;
    const int n=lengthOf(value);
    p.round(8,y+2,224,40,ink);p.round(8,y+1,224,39,selected?accent:plum);
    p.round(10,y+3,220,35,selected?(person?c(0x223f48):c(0x4c3638)):card);
    p.round(14,y+6,29,29,person?c(0xb17765):c(0x8874a4));
    p.rect(16,y+7,25,1,person?peach:lilac);
    if(person)portrait(p,29,y+12);
    else catPortrait(p,29,y+11);
    p.text(51,y+7,person?"RESIDENT":"CAT",selected?accent:dim);
    if(selected&&names.replace)p.round(49,y+16,12*n+4,17,person?c(0x327a75):c(0x895639));
    p.big(52,y+18,value,ivory);
    if(selected&&!names.replace&&n<NameMax&&(names.ticks/10)%2==0)
        p.rect(52+12*n,y+18,2,14,accent);
    // A pencil marks both editable rows.
    int x=210;
    p.line(x,y+23,x+7,y+16,ink,5);
    p.line(x,y+22,x+7,y+15,selected?accent:dim,3);
    p.rect(x-2,y+23,2,2,ivory);p.rect(x+7,y+13,3,3,pink);
    p.rect(x-3,y+27,13,1,selected?accent:light);
}
void key(const Canvas& p,int x,int y,int k){
    const bool down=names.pressed==k&&names.ticks<4;
    const Color accent=names.field==1?mint:lemon;
    p.round(x+1,y+2,30,30,c(0x100e21));
    p.round(x+1,y+1,30,28,down?accent:k==8?c(0x703a52):plum);
    p.rect(x+3,y+1,26,1,down?white:k==8?pink:c(0x79618a));
    if(k==8){
        Color fg=down?ink:ivory;
        p.line(x+6,y+15,x+11,y+10,fg);p.line(x+6,y+15,x+11,y+20,fg);
        p.rect(x+11,y+10,13,1,fg);p.rect(x+11,y+20,13,1,fg);p.rect(x+23,y+10,1,11,fg);
        p.line(x+14,y+13,x+18,y+17,fg);p.line(x+14,y+17,x+18,y+13,fg);
    }else{
        const char s[]={char(k),0};
        p.big(x+11,y+8,s,down?ink:ivory);
    }
}
void button(const Canvas& p,int x,int w,const char *s,bool main,bool held=false){
    p.round(x,280,w,34,ink);
    p.round(x,278,w,33,main?mint:held?ivory:light);
    p.round(x+1,279,w-2,30,main?lagoon:held?lemon:card);
    p.text(x+w/2-4*lengthOf(s)+1,291,s,main?mint:held?ink:ivory,true);
}
}
void welcome(const Canvas& p){
    p.rect(0,p.top,W,Band,dusk);
    skyline(p);
    field(p,41,1);field(p,84,2);
    if(p.sees(130,144)){
        const char *help=names.warning==1?"USE LETTERS AT BOTH ENDS":
            names.warning==2?"11 CHARACTERS MAXIMUM":
            names.replace?"TYPE TO REPLACE THE NAME":"TAP A NAME TO SWITCH";
        p.text(121-3*lengthOf(help),133,help,names.warning?pink:dim);
    }
    if(p.sees(146,273)){
        for(int row=0;row<4;row++){
            int y=146+row*32;
            if(!p.sees(y,y+31))continue;
            for(int col=0;col<7;col++){
                int i=row*7+col;
                key(p,8+col*32,y,i==27?8:i==26?'-':'A'+i);
            }
        }
    }
    if(p.sees(278,314)){
        bool again=g.home.names.chosen();
        button(p,8,65,again?"CANCEL":"RESET",false);
        button(p,77,61,"SPACE",false,names.pressed==' '&&names.ticks<4);
        button(p,142,90,again?"SAVE":"START >",true);
    }
}
}
