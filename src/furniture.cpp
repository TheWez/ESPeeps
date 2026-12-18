#include "paint.h"

namespace flat {
// A swatch changes the upholstery, glazed ceramic or painted wood. The light
// and dark edges are drawn separately so a recolour keeps its pixel shading.
const Swatch swatches[6]={
    {c(0x803332),c(0xc95439),c(0xff9763),c(0xffd398)},
    {c(0x225059),c(0x348476),c(0x75c696),c(0xd5f5b4)},
    {c(0x314165),c(0x4679ac),c(0x73c3dc),c(0xbef9ff)},
    {c(0x823c59),c(0xcf6480),c(0xfd9f9a),c(0xffd3bf)},
    {c(0x4c3665),c(0x8561a5),c(0xbd92db),c(0xf8d6fc)},
    {c(0x85462f),c(0xcb8036),c(0xf2bc58),c(0xffeca8)}
};
const Color paints[6]={c(0xffba7c),c(0x8ad6a5),c(0x81c9eb),c(0xf1a5c5),c(0xbb99ea),c(0xffde85)};
namespace {
const Color oak=c(0xbd6b37),edge=c(0xf1ac61),walnut=c(0x71352a),chocolate=c(0x4d2731);
const Color forest=c(0x235143),leaf=c(0x528d49),lime=c(0xa6ce63);
struct Piece {
    const Canvas& p;
    int left,y,w;
    Swatch s;
    bool sample;
    // Local sprite coordinates are measured rightwards and upwards from
    // the left foot. All versions share a baseline for seating and bedding.
    void r(int x,int b,int ww,int h,Color k) const {p.rect(left+x,y-b-h+1,ww,h,k);}
    void o(int x,int b,int ww,int h,Color k) const {p.round(left+x,y-b-h+1,ww,h,k);}
    void d(int x,int b,Color k) const {p.dot(left+x,y-b,k);}
    void l(int x,int b,int x2,int b2,Color k,int v=1) const {p.line(left+x,y-b,left+x2,y-b2,k,v);}
    void frame(int x,int b,int ww,int h,Color k,bool soft=true) const {
        if(soft){o(x,b,ww,h,ink);o(x+1,b+1,ww-2,h-2,k);}
        else{r(x,b,ww,h,ink);r(x+1,b+1,ww-2,h-2,k);}
    }
    void plank(int x,int b,int ww) const{
        r(x,b,ww,4,ink);r(x+1,b+1,ww-2,2,oak);r(x+1,b+2,ww-2,1,edge);
        if(ww>10)r(x+ww-9,b+1,5,1,walnut);
    }
    void legs(int x,int b,int ww,int h) const{
        for(int u=x;u<=x+ww-4;u+=ww-4){r(u,b,4,h,ink);r(u+1,b+1,2,h-1,walnut);r(u+1,b+1,1,h-1,oak);}
    }
    void pillow(int x,int b,int width,int h,Color col) const{
        frame(x,b,width,h,chocolate);o(x+1,b+2,width-2,h-3,col);
        r(x+2,b+h-2,width-4,1,ivory);d(x+2,b+2,edge);d(x+width-3,b+h-3,ivory);
    }
    void couch(int style) const{
        int pads=style+1,ht=style==2?28:25;
        legs(3,0,w-6,6);
        frame(3,6,w-6,ht-5,s.dark);
        for(int i=0;i<pads;i++){
            int x=5+(w-10)*i/pads,n=5+(w-10)*(i+1)/pads-x;
            o(x,12,n-1,ht-12,s.mid);r(x+2,ht-1,n-5,1,s.bright);
            if(style==2)for(int a=0;a<2;a++){
                int j=x+4+6*a;
                r(j,20,2,2,s.dark);d(j,19,s.bright);l(j+3,17,j+4,18,s.dark);
            }
        }
        frame(1,3,w-2,10,s.dark);r(3,5,w-6,3,s.mid);
        for(int i=0;i<pads;i++){
            int x=6+(w-12)*i/pads,n=6+(w-12)*(i+1)/pads-x;
            frame(x,8,n+1,6,s.mid);r(x+2,12,n-3,1,s.bright);
        }
        for(int u=0;u<w;u+=w-8){
            frame(u,4,8,14,s.mid);r(u+1,7,1,8,s.bright);
            o(u+1,13,6,4,s.bright);r(u+2,16,4,1,s.trim);
            if(style==2){o(u+2,13,4,3,s.dark);d(u+3,14,gold);}
        }
        if(style>0)pillow(8,13,10,9,c(0xf5c780));
        if(style==2)pillow(w-19,13,11,10,s.trim);
        if(style==0){r(17,19,6,5,s.trim);r(17,19,6,1,s.bright);r(22,16,1,3,s.trim);}
    }
    void bed(int style) const{
        if(style==2){
            legs(0,0,w,40);plank(0,38,w);
            for(int i=0;i<7;i++)o(i*10+3,34,11,5,s.mid);
            for(int j=0;j<2;j++){
                int u=j?w-11:2;
                for(int i=0;i<7;i++)r(u+i,18,1,20,(i%3==0)?s.mid:s.bright);
                r(u,25,7,2,gold);r(u+2,26,3,1,white);
            }
            r(5,39,w-10,1,s.trim);
        }
        if(style){
            legs(1,0,w-2,9);frame(0,7,8,18,oak);r(2,10,2,13,edge);
            frame(1,4,w-2,7,walnut,false);r(2,6,w-4,3,oak);
            for(int u=7;u<w-4;u+=13)r(u,7,7,1,walnut);
        }else{
            for(int j=0;j<2;j++){
                int x=j?w-11:1;l(x,0,x+8,7,ink,3);l(x+8,0,x,7,ink,3);
                l(x,0,x+8,7,mist);l(x+8,0,x,7,mist);d(x+4,3,white);
            }
            r(0,5,w,3,navy);r(1,6,w-2,1,mist);
        }
        frame(2,7,w-4,8,c(0xd2ae93));r(4,11,w-8,3,ivory);
        pillow(5,13,17,6,c(0xffdfb0));
        int start=21;frame(start,6,w-start-3,11,s.dark);
        r(start+1,9,w-start-5,6,s.mid);r(start+2,15,w-start-6,1,s.bright);
        r(start+4,7,2,9,s.bright);r(start+6,7,1,8,s.trim);
        if(style==1)for(int x=32;x<w-6;x+=6)r(x,8,2,8,s.bright);
        if(style==2)for(int x=32;x<w-7;x+=7)p.star(left+x,y-12,s.trim);
        if(style)r(w-5,4,4,11,walnut);
    }
    void stack(int x,int b,int width,int ht) const{
        int u=x,j=0;
        while(u+2<x+width){
            int h=ht-(j*7+b)%4,n=2+(j+b)%3;
            if(u+n>x+width)break;
            Swatch k=swatches[(j*5+b)%6];
            r(u,b,n,h,k.dark);r(u,b,n-1,h,k.mid);r(u,b+h-2,n-1,1,k.trim);
            d(u,b+1,k.bright);u+=n+1;j++;
        }
    }
    void books(int style) const{
        int h=style==0?22:40;
        legs(1,0,w-2,5);frame(1,2,w-2,h-3,walnut,false);r(4,4,w-8,h-5,chocolate);
        for(int i=0;i<2;i++){int x=i?w-4:2;r(x,4,2,h-5,s.mid);r(x,4,1,h-5,s.bright);}
        if(style==0){
            stack(5,7,w-9,11);plank(1,3,w-2);plank(0,17,w);
            o(3,0,4,3,navy);o(w-7,0,4,3,navy);r(5,20,10,2,s.trim);
        }else{
            for(int j=0;j<3;j++){
                int b=j*11+4;
                plank(3,b-2,w-6);
                stack(5,b+2,w-10-(j==1?12:0),9);
                if(j==1){
                    r(w-16,b+2,11,3,s.mid);r(w-15,b+3,9,1,s.trim);
                    r(w-14,b+5,9,3,rose);r(w-13,b+6,7,1,ivory);
                }
            }
            if(style==2){r(w/2,4,3,34,walnut);r(w/2,4,1,34,edge);}
            plank(0,37,w);r(2,39,w-4,1,s.bright);
        }
    }
    void display(int x,int b,int ww,int h,bool tv) const{
        frame(x,b,ww,h,navy);
        int u=x+2,v=b+2,n=ww-4,hh=h-4;
        if(!tv&&(sample||!g.doing(Play)||findItem(Screen)>=0)){
            r(u,v,n,hh,c(0x1469a0));r(u,v+hh-2,n,2,aqua);
            r(u+1,v+1,n-2,hh-4,c(0x228cbe));r(u+2,v+hh-4,n-4,1,lightBlue);
            if(hh>=8){r(u+2,v+hh-6,n/2,1,white);r(u+2,v+1,1+(sample?2:(g.ticks/(g.doing(Work)?2:24))%(n-5)),1,mint);}
            return;
        }
        int t=sample?0:int(g.ticks/3);
        if(!sample&&g.doing(Play)){
            r(u,v,n,hh,c(0x3561ac));
            int f=t%(2*(n-4));if(f>n-4)f=2*(n-4)-f;
            int a=t%(hh-4);
            r(u,v+a,1,4,ivory);r(u+n-1,v+hh-a-4,1,4,amber);r(u+1+f,v+a+1,2,2,white);
            for(int y=1;y<hh;y+=3)d(u+n/2,v+y,aqua);
        }else{
            bool on=!sample&&g.doing(TV);
            r(u,v,n,hh,on?c(0xf08895):c(0x54d9ef));
            r(u,v+hh/3,n,hh/3,on?peach:c(0xbef6ff));
            int q=hh/4;
            o(u+2,v+hh-q-1,q,q,ivory);
            for(int j=0;j<n;j++){
                int height=1+((j+t/12)%11);
                int m=height<=6?height:12-height;
                r(u+j,v,1,hh/4+m*hh/16,on?c(0x7b60ac):c(0x4978ae));
            }
            r(u,v,n,hh/4,on?navy:sea);
            r(u+((t/3)%(n-5)),v+1,5,1,ivory);r(u+n/2,v+hh/4,4,1,aqua);
            if(on){r(u+n/2-2,v+hh/4+1,3,2,rose);d(u+n/2,v+hh/4,amber);}
        }
    }
    void desk(int style)const{
        int ww=w-5;
        legs(1,0,ww-2,15);plank(0,13,ww);
        if(style){
            frame(2,1,13,13,s.dark,false);
            for(int i=0;i<2;i++){r(3,2+i*6,11,5,s.mid);r(7,5+i*6,4,1,s.trim);}
            r(2,15,ww-4,1,s.bright);
            for(int k=0;k<style;k++){
                int u=4+k*18;
                r(u+7,17,4,4,ink);r(u+8,17,1,4,mist);r(u+4,17,10,1,navy);
                display(u,20,style==1?23:18,style==1?16:14,false);
            }
            if(style==2){p.star(left+8,y-37,mint);r(24,17,11,1,ivory);}
            else{r(10,17,15,1,mist);r(32,17,4,5,ivory);}
        }else{
            display(6,18,17,13,false);
            r(5,17,22,2,navy);r(6,18,19,1,mist);r(8,30,13,1,s.bright);
        }
        int u=w-17;
        if(style==0){
            legs(u,0,14,10);plank(u-1,9,16);r(u+12,10,3,13,ink);
            r(u+13,11,1,11,oak);frame(u+10,20,6,7,s.mid);r(u+11,24,4,2,s.bright);r(u,11,14,1,s.mid);
        }else{
            r(u+5,1,4,10,ink);r(u+6,2,1,7,mist);r(u,1,15,2,ink);
            for(int j=0;j<3;j++)o(u+j*6,0,4,3,navy);
            frame(u+8,10,9,style==2?22:17,s.dark);r(u+9,14,6,11,s.mid);
            r(u+9,23,6,2,s.bright);frame(u-1,9,16,5,s.mid);r(u+1,12,11,1,s.bright);
            if(style==2)frame(u+7,28,10,7,s.mid);
        }
    }
    void television(int style)const{
        legs(1,0,w-2,6);frame(1,3,w-2,9,s.dark,false);
        r(3,5,w-6,5,s.mid);
        r(w/2-5,4,10,6,navy);r(w/2-4,8,8,1,mist);d(w/2+2,6,rose);
        r(4,8,5,1,s.trim);r(w-8,8,4,1,s.trim);
        plank(0,10,w);
        if(!style){
            frame(2,14,w-4,14,s.mid);display(3,14,18,14,true);r(w-5,21,2,3,s.trim);d(w-4,18,ink);
        }else{
            r(w/2-3,14,6,4,ink);r(w/2-6,14,12,1,mist);
            display(2,16,w-4,style==1?17:20,true);
            d(w-5,17,mint);
        }
    }
    void nest(int style) const{
        if(style==2){
            plank(0,0,w);r(1,2,w-2,1,s.bright);legs(5,3,w-10,23);
            for(int j=0;j<7;j++)r(6,4+j*3,2,1,edge);
            frame(11,5,17,13,s.mid);o(15,6,9,8,chocolate);
            r(21,27,1,13,walnut);r(12,40,10,2,walnut);r(12,35,1,5,ink);o(10,31,5,5,s.bright);
            frame(1,23,w-3,6,s.mid);r(3,27,w-7,2,s.trim);return;
        }
        int ht=style?14:9;
        frame(0,0,w,ht,style?oak:s.mid);o(2,2,w-4,ht-4,s.trim);
        o(3,3,w-6,ht-6,s.dark);o(1,1,w-2,style?6:4,s.mid);r(2,style?6:4,w-4,1,s.bright);
        if(style)for(int j=3;j<w-2;j+=4){r(j,4,2,1,s.bright);r(j-1,2,2,1,s.dark);}
    }
    void plant(int style) const{
        int m=w/2,b=style==0?7:12;
        if(style==0){
            o(4,6,5,15,forest);r(5,8,2,12,leaf);r(5,10,1,9,lime);
            for(int j=0;j<2;j++){
                int u=j?10:0,v=10+j*2;
                o(u,v,3,6,forest);r(u+1,v+1,1,4,lime);r(j?8:2,v,3,2,forest);
            }
            p.star(left+8,y-19,pink);
        }else if(style==1){
            l(m,b,m,30,forest,2);
            for(int j=0;j<4;j++)for(int dir=-1;dir<=1;dir+=2){
                int v=13+j*4,a=dir<0?1:0,z=j==3?6:10;
                l(m,v,m+dir*(z-3),v+6+a,forest,4);
                l(m+dir*(z-3),v+6+a,m+dir*z,v+4+a,forest,3);
                l(m,v+1,m+dir*(z-3),v+7+a,leaf,3);
                l(m+dir*3,v+5,m+dir*(z-2),v+7+a,lime);
            }
        }else{
            l(m,9,m-2,24,walnut,3);l(m,11,m-1,23,edge);
            l(m-2,20,4,26,walnut,2);l(m-2,20,23,30,walnut,2);
            for(int j=0;j<9;j++){
                int u=4+(j*7)%21,v=24+((j*5)%9);
                if(j==5){u=14;v=34;}
                o(u-4,v-4,9,9,c(0xa74060));o(u-4,v-1,8,6,c(0xe67186));o(u-3,v+1,5,4,pink);
                r(u-3,v+3,2,1,ivory);d(u+2,v,peach);
            }
        }
        int z=style?7:5;
        frame(m-z+2,0,z*2-3,b,s.mid);r(m-z+3,2,2,b-3,s.bright);
        frame(m-z,b-4,z*2+1,5,s.mid);r(m-z+1,b-1,z*2-1,1,s.trim);
        r(m-z+3,1,z*2-6,1,s.dark);
        if(!sample&&g.home.bloom){
            for(int j=-1;j<=1;j++){
                int x=m+j*(style?6:3),h=style?27+j*3:16+j;
                p.star(left+x,y-h,ivory);d(x,h,amber);
            }
        }
    }
    void lamp(int style)const{
        int m=style==2?6:w/2;
        frame(m-6,0,13,4,s.dark);r(m-4,2,9,1,s.bright);
        if(!style){
            frame(5,3,7,11,s.mid);r(6,5,2,6,s.trim);o(0,10,w,8,ink);o(3,14,w-6,8,ink);
            o(1,11,w-2,7,s.mid);o(4,15,w-8,6,s.mid);r(2,11,w-4,2,ivory);
            o(4,16,4,3,s.trim);r(12,14,2,2,s.bright);return;
        }
        r(m-1,3,3,31,ink);r(m,3,1,31,edge);
        if(style==1){
            o(1,21,w-2,5,gold);r(5,22,8,2,ivory);
            for(int b=23;b<38;b++){
                int x=(b-23)/5;r(x,b,w-2*x,1,ink);r(x+1,b,w-2*x-2,1,b==23?s.dark:b==37?s.mid:ivory);
                if(b>=25&&b<=35){r(x+1,b,3,1,s.bright);r(w-x-3,b,2,1,gold);}
            }
            r(w-3,16,1,7,walnut);d(w-3,16,gold);return;
        }
        l(m,33,11,40,ink,3);r(11,39,7,3,ink);l(17,40,19,34,ink,3);
        l(m,33,11,40,edge);r(11,40,7,1,edge);l(17,40,19,34,edge);
        o(15,23,8,9,gold);o(16,24,6,6,ivory);frame(13,27,12,8,s.mid);
        r(15,33,7,1,s.bright);r(14,27,10,1,ivory);
    }
    void rug(int style)const{
        int h=6+style;
        for(int j=0;j<h;j++){
            int u=2+j/2;r(u,j,w-2*u,1,j==0?ink:j==1?s.dark:j==h-1?s.trim:s.mid);
            if(j%2){r(u-2,j,2,1,s.trim);r(w-u,j,2,1,s.trim);}
        }
        for(int u=7;u<w-5;u+=style==2?8:6){
            if(style==2){p.star(left+u,y-4,s.trim);d(u,4,s.dark);d(u+4,4,s.bright);}
            else r(u,3,3,style+1,s.bright);
        }
    }
    void picture(int style,int h)const{
        frame(0,0,w,h,s.dark,false);r(1,1,w-2,h-2,s.bright);r(2,2,w-4,h-4,ivory);
        r(3,3,w-6,h-6,style==2?c(0xf9857e):style==1?c(0x83c3d3):c(0x6595ac));
        o(w-13,h-12,7,7,style?ivory:gold);
        if(!style){
            for(int x=3;x<w-3;x++){
                int ht=12-absolute(x-10);r(x,3,1,ht,navy);if(ht>8)r(x,3+ht-2,1,2,white);
                r(x,3,1,9-absolute(x-17),s.dark);
            }
            for(int j=0;j<4;j++)r(4+j,10,1,4-j,forest);
        }else if(style==1){
            r(3,3,w-6,5,s.dark);o(4,5,15,10,white);o(4,5,15,8,s.mid);
            o(12,7,9,5,c(0x83c3d3));l(13,8,21,5,ivory);l(12,8,7,6,aqua);
            r(6,4,9,1,s.bright);r(20,5,6,1,white);
        }else{
            r(3,9,w-6,3,peach);r(3,3,w-6,6,s.dark);r(24,8,6,1,ivory);r(22,5,10,1,s.bright);
            for(int i=0;i<14;i++)r(3+i,7,1,11-i/2-(i+2)%5,navy);
            for(int i=0;i<2;i++){int u=13+5*i;d(u,17-i,ink);d(u+1,16-i,ink);d(u+2,17-i,ink);}
        }
    }
    void hanging(int style)const{
        if(style==0||style==3){
            for(int j=0;j<w;j++){
                int z=style==0?10:12;
                int h=z-4*j*(w-j)*5/(w*w);
                d(j,h,ink);
                if(j%8!=4)continue;
                if(style==0){
                    o(j-2,h-5,5,5,s.mid);o(j-1,h-4,3,3,s.trim);
                    d(j,h-3,sample||(j+g.ticks/10)%3?white:amber);
                }else{
                    for(int k=0;k<7;k++)r(j-3+k/2,h-k-1,7-k/2*2,1,j%16==4?s.mid:s.trim);
                    r(j-2,h-2,4,1,s.bright);
                }
            }
        }else if(style==1){
            o(0,3,17,11,ink);o(3,0,11,17,ink);o(1,2,15,13,s.mid);o(2,1,13,15,s.mid);
            o(2,4,13,9,ivory);o(4,2,9,13,ivory);for(int i=-1;i<=1;i+=2){d(8,8+5*i,ink);d(8+5*i,8,ink);}
            int dx[]={0,2,4,5,4,2,0,-2,-4,-5,-4,-2},dy[]={5,4,2,0,-2,-4,-5,-4,-2,0,2,4};
            int hr=sample?10:g.home.clock/1200%12,mn=sample?1:g.home.clock/100%12;
            l(8,8,8+dx[hr]*3/4,8+dy[hr]*3/4,ink);l(8,8,8+dx[mn],8+dy[mn],ink);d(8,8,rose);
        }else if(style==2){
            plank(0,1,w);stack(3,5,15,10);frame(19,5,11,11,s.mid,false);o(21,7,7,7,ivory);o(22,8,4,4,s.bright);
            r(1,3,w-2,1,s.bright);
        }else if(style==4){
            for(int i=0;i<4;i++){
                Color col=i==0?ink:i==1?s.bright:i==2?s.dark:c(0x7bc6db);
                r(i,i,w-2*i,21-i,col);o(i,14,w-2*i,12-i,col);o(3+i,19,13-i*2,10-i,col);
            }
            l(4,13,13,22,lightBlue,2);l(6,10,14,18,white);r(3,4,13,1,lightBlue);
        }else{
            const int a[]={13,3,0,0,4,9,13,17,22,26,26,23,13};
            const int b[]={1,10,14,17,20,20,16,20,20,17,14,10,1};
            for(int k=0;k<2;k++)for(int j=0;j<12;j++)l(a[j],b[j],a[j+1],b[j+1],k?s.trim:s.mid,k?1:3);
            p.star(left+5,y-20,white);
        }
    }
};
}
void renderItem(const Canvas& p,int id,int x,int base,int tone,bool sample){
    const auto &it=items[id];
    if(!p.sees(base-it.h-2,base+2))return;
    Piece part{p,x-it.w/2,base,it.w,swatches[tone],sample};
    int style=id%3;
    if(!isWall(id)&&it.type!=Carpet)
        p.round(part.left+1,base-1,it.w-1,3,sample?c(0x1d1f39):c(0x4e2832));
    switch(it.type){
        case Seat:part.couch(style);break;
        case Screen:part.television(style);break;
        case Shelves:part.books(style);break;
        case Office:part.desk(style);break;
        case Mattress:part.bed(style);break;
        case Nest:part.nest(style);break;
        case Plant:part.plant(style);break;
        case Lamp:part.lamp(style);break;
        case Carpet:part.rug(style);break;
        case Print:part.picture(style,it.h);break;
        case Hanging:part.hanging(id-30);break;
    }
}
static void corners(const Canvas& p,int x0,int y0,int x1,int y1,Color k){
    for(int j=0;j<4;j++){
        int x=j&1?x1:x0,y=j&2?y1:y0;
        int u=x-(j&1?5:0),v=y-(j&2?5:0);
        p.rect(u-1,y-1,8,4,ink);p.rect(x-1,v-1,4,8,ink);
        p.rect(u,y,6,2,k);p.rect(x,v,2,6,k);
    }
}
void furnishings(const Canvas& p){
    bool ghost=g.page==Preview && ed.ghost.placed();
    for(int order=0;order<3;order++){
        for(int i=0;i<Count;i++){
            Slot s=g.home.slots[i];
            if(ghost&&replaces(ed.id,i)){
                if(ed.id!=i)continue;
                s=ed.ghost;
            }
            if(!s.placed()||(isWall(i)?0:items[i].type==Carpet?1:2)!=order)continue;
            renderItem(p,i,s.x,s.y(),s.color);
            if(g.page==Arrange){
                int y=s.y()-items[i].h/2;
                p.round(s.x-4,y-4,9,9,ink);p.round(s.x-3,y-3,7,7,mint);
                p.star(s.x,y,ink);
            }
        }
    }
    if(ghost){
        const Item& it=items[ed.id];int u=ed.ghost.x-it.w/2,v=ed.ghost.y();
        corners(p,u-3,v-it.h-2,u+it.w+1,v+2,gold);
    }else if(g.page==Paint){
        const Room r=roomFor(ed.selectedRoom,layout());
        int v=199-64*r.floor;
        corners(p,r.left,v-52,r.right-1,v-5,mint);
    }
}
}
