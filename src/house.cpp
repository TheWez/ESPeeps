#include "paint.h"
#include "stairs.h"
#ifdef ARDUINO_ARCH_ESP32
#include <stdlib.h>
#include <string.h>
#endif
namespace flat {
namespace {
const Color timber=c(0x734135),maple=c(0xc57948),honey=c(0xf1ad65),
    brass=c(0xf4c976),metal=c(0x40536a),chrome=c(0x98b7c3),porcelain=c(0xfffae6);
Color mix(Color a,Color b,int k){
    uint32_t u=(a|(uint32_t(a)<<16))&0x07e0f81f,v=(b|(uint32_t(b)<<16))&0x07e0f81f;
    uint32_t m=(u+(((v-u)*k)>>5))&0x07e0f81f;
    return Color(m|(m>>16));
}
struct Light {
    int noon,dark;
    Light(){
        int t=g.home.clock/20;
        noon=limit((t<720?t-365:1080-t)/4,0,32);
        dark=limit((t<720?365-t:t-1080)/4,0,32);
    }
    Color tint(Color a,Color b,Color c)const{return mix(mix(b,a,noon),c,dark);}
};
void glazing(const Canvas& p,int x,int bottom,int width,int height,const Light& l,int index){
    int top=bottom-height;
    if(!p.sees(top-4,bottom+4))return;
    int left=x-width/2,right=left+width;
    p.round(left-3,top-3,width+6,height+7,c(0x714547));
    p.round(left-2,top-2,width+4,height+5,ivory);
    p.rect(left-1,top-1,width+2,height+2,metal);
    Color sky=l.tint(c(0x78cced),c(0x9386cc),c(0x232846));
    Color haze=l.tint(c(0xfffbd4),c(0xffbc80),c(0x675887));
    for(int j=0;j<height;j++)
        p.rect(left,top+j,width,1,mix(sky,haze,limit(j*43/height,0,32)));
    if(l.dark>10){
        for(int j=1;j<5;j++)p.dot(left+(j*17)%width,top+1+(3*j)%7,ivory);
        if(index==2){
            p.round(right-10,top+3,5,5,ivory);
            p.round(right-8,top+2,4,5,sky);
        }else p.star(left+width/3,top+6,ivory);
    }else{
        p.rect(left+4,top+5,9,1,ivory);p.rect(left+7,top+4,4,1,ivory);
        p.rect(right-10,top+8,7,1,white);
    }
    for(int n=0;n<2;n++){
        Color blocks=l.tint(n?c(0x6489a6):c(0xa0bbc4),n?c(0x595580):c(0xa3758a),n?c(0x282945):c(0x454069));
        for(int a=0,j=0;a<width;j++){
            int seed=7+j*11+index*7+n*5;
            int w=limit(4+seed%6,1,width-a),h=3+(seed*7%9)+(n?0:4);
            h=limit(h,1,height-6);
            p.rect(left+a,bottom-h,w,h,blocks);
            if(w>=3&&seed%3==0)p.rect(left+a+2,bottom-h-3,1,3,blocks);
            for(int u=1;u<w-1;u+=3)for(int b=2;b<h;b+=3)
                if((u+b+seed)%5<3)p.rect(left+a+u,bottom-b,1,2,l.noon>8?mist:gold);
            a+=w;
        }
    }
    for(int j=0;j<width-18;j+=20)
        p.line(left+9+j,top+1,left+2+j,top+8,l.dark>10?c(0x61628e):c(0xffecd4));
    p.rect(left,top+height/3,width,1,ivory);
    for(int i=1;i<(width>43?3:2);i++){
        int u=left+width*i/(width>43?3:2);
        p.rect(u,top,2,height,timber);p.rect(u,top,1,height,ivory);
    }
    p.rect(left-4,bottom+1,width+8,3,timber);p.rect(left-4,bottom+1,width+8,1,ivory);
    p.rect(left-3,bottom+2,width+6,1,honey);
    // Folded linen and a thin brass curtain rail.
    if(index==1||index==3){
        p.rect(left-6,top-4,width+12,1,timber);
        for(int side=-1;side<=1;side+=2){
            int u=side<0?left-4:right;
            p.round(u-1,top-3,6,height+4,c(0x855465));
            p.rect(u,top-3,4,height+3,c(0xe79478));p.rect(u,top-2,1,height+2,ivory);
            p.rect(u+2,top-2,1,height+1,c(0xb66b60));p.rect(u-1,top+height*2/3,6,2,brass);
        }
    }
}
void pendant(const Canvas& p,int x,int y){
    p.rect(x-3,y,7,2,ink);p.rect(x,y+1,1,5,timber);
    p.round(x-2,y+6,5,5,ivory);
    for(int i=0;i<4;i++){
        p.rect(x-i-2,y+5+i,5+i*2,1,ink);
        if(i<3)p.rect(x-i-1,y+5+i,3+i*2,1,c(0xc56b42));
    }
    p.rect(x-4,y+8,9,1,brass);p.rect(x-1,y+9,3,2,white);
}
void room(const Canvas& p,int r,const Light& l){
    const Room span=roomFor(r,layout());
    int u=span.left,v=span.right,w=v-u+1,b=base[span.floor],top=span.floor==2?6:b-56;
    if(!p.sees(top,b))return;
    int paint=g.page==Paint?ed.paint:g.home.paint;
    Color paper=wallPaint(r,(paint>>(3*(r-1)))&7);
    // Fit windows and the entrance on whichever wall span stays open.
    int left=u,width=w;
    if(span.floor<2){
        int sx=layout().stairs[span.floor];
        if(sx>=u&&sx<=v){
            int before=sx-u-3,after=v-sx-47;
            width=before>=after?before:after;
            if(after>before)left=sx+48;
        }
    }
    int lightX=u+w*(r==3?3:2)/5;
    if(r==6)lightX=limit(layout().unit[Dining].x,u+10,v-10);
    if(r==7)lightX=limit(layout().unit[Basin].x,u+10,v-10);
    if((r==1||r==2||r==3)&&w>=77)lightX=r==2?u+13:v-13;
    int start=limit(p.top,top,b+1),end=limit(p.top+Band,top,b+1);
    Color wall=mix(paper,c(0x242348),l.dark*19/32);
    Color lit=mix(paper,c(0xffe299),l.dark/3+14);
    for(int y=start;y<end;y++){
        int dy=y-top;
        Color *out=p.data+(y-p.top)*W;
        for(int x=u;x<=v;x++){
            int dx=absolute(x-lightX);
            int shade=limit(6-dy,0,6)+limit(5-(x-u),0,5)+limit(4-(v-x),0,4);
            int glow=limit(32-(dx*3+absolute(dy-12))/2,0,32);
            Color col=mix(wall,lit,glow);
            if(r==7&&dy>8&&((x-u)%8==0||dy%6==0))shade+=3;
            if(r==6&&dy>24&&dy<42&&(dy%5==0||((x+dy/5%2*5)%10==0)))shade+=3;
            out[x]=shade?mix(col,c(0x492f46),shade):col;
        }
    }
    if(r==4||r==3||r==1){
        Color panel=mix(wall,timber,6);
        p.rect(u,b-14,w,10,panel);
        p.rect(u,b-15,w,1,mix(wall,ivory,14));
        for(int x=u+4;x<v;x+=11)p.rect(x,b-13,1,10,mix(panel,timber,5));
    }
    p.rect(u,b-4,w,4,timber);p.rect(u,b-4,w,1,honey);p.rect(u,b-3,w,2,maple);
    p.rect(u,b-1,w,2,c(0x995531));p.rect(u,b,w,1,honey);
    if(width>=42&&r!=6&&r!=7&&r!=4){
        int ww=limit(width/2,26,r==3?57:46);
        int x=left+limit(width*(r==2?3:2)/5,ww/2+6,width-ww/2-7);
        glazing(p,x,b-(r==1?20:r==3?19:26),ww,r==2?26:29,l,r);
        lightX=r==2?u+13:v-13;
        if(w<77)return;
    }
    if(r==4&&width>=26){
        int x=left+2;
        p.rect(x,b-46,23,46,ink);p.rect(x+1,b-45,21,45,honey);
        p.rect(x+2,b-44,19,44,c(0x387273));p.rect(x+3,b-43,17,1,mint);
        p.rect(x+5,b-40,13,14,metal);p.rect(x+6,b-39,11,12,l.tint(aqua,peach,lilac));
        p.rect(x+11,b-39,1,12,metal);p.rect(x+6,b-34,11,1,metal);
        p.rect(x+5,b-21,13,17,c(0x214951));p.rect(x+6,b-20,11,14,c(0x386469));
        p.rect(x+16,b-24,4,2,brass);
    }
    if(w>27)pendant(p,lightX,top);
}
void slab(const Canvas& p,int y){
    p.rect(0,y,W,7,ink);p.rect(3,y+1,W-6,4,timber);
    p.rect(3,y+1,W-6,1,honey);p.rect(4,y+2,W-8,1,maple);
    for(int i=10;i<236;i+=29){p.rect(i,y+1,1,4,c(0x58313a));p.dot(i+2,y+3,honey);}
    p.rect(6,y+5,W-12,1,c(0x492d3d));
}
void shell(const Canvas& p){
    Light l;
    p.rect(0,p.top,W,Band,ink);
    for(int i=1;i<=7;i++)if(i!=5)room(p,i,l);
    const int joists[]={0,72,136,200};
    for(int y:joists)if(p.sees(y,y+6))slab(p,y);
    for(int side=0;side<=233;side+=233){
        p.rect(side,p.top,7,Band,ink);
        for(int i=p.top/4;i<p.top/4+2;i++){
            p.rect(side+1,i*4,5,3,i%3?c(0xa65942):c(0x874037));
            p.rect(side+1,i*4,5,1,c(0xc57452));p.dot(side+1+(i%2)*3,i*4+1,peach);
        }
    }
    for(int i=0;i<3;i++){
        int x=layout().wall[i],b=base[i],t=i==2?6:b-56;
        p.rect(x-2,t,5,b-t+1,ink);p.rect(x-1,t,3,b-t,timber);
        p.rect(x-1,t,1,b-t,honey);p.rect(x-1,b-6,3,5,maple);
        p.rect(x-1,t,3,3,maple);
    }
}
// The door foreshortens within the footprint of the fridge, so it can
// open against a wall. Twin-door finishes keep the freezer drawer shut.
void openFridge(const Canvas& p,int x,int t,Swatch s,bool twin){
    int tick=g.elapsed();
    if(tick<=juice::pull||tick>=juice::closed)return;
    int angle=limit(tick-juice::pull,0,juice::open-juice::pull);
    if(tick>juice::shut)angle=juice::closed-tick;
    int y=t+(twin?1:16),height=twin?29:25;
    if(!p.sees(y,y+height-1))return;
    p.rect(x-9,y,19,height,metal);
    p.rect(x-8,y+1,17,height-2,c(0x89bac5));
    p.rect(x-7,y+2,15,height-5,c(0xd3fbf4));
    p.rect(x-4,y+1,9,2,white);
    int shelf=y+(twin?17:13);
    p.rect(x-8,shelf,17,2,metal);p.rect(x-8,shelf,17,1,white);
    // Orange carton with a folded top and a green leaf, beside a jar.
    int carton=x+g.facing*3,jar=x-g.facing*3;
    p.rect(carton-2,shelf-8,5,8,caramel);
    p.rect(carton-1,shelf-10,3,2,ivory);
    p.rect(carton-1,shelf-10,3,1,teal);
    p.rect(carton-2,shelf-8,5,7,amber);
    p.rect(carton-1,shelf-8,3,5,ivory);
    p.rect(carton,shelf-7,2,1,sea);
    p.rect(carton-1,shelf-6,2,2,c(0xff7825));
    p.rect(jar-2,shelf-5,5,5,brick);p.rect(jar-2,shelf-6,5,2,sea);
    p.rect(jar-1,shelf-3,3,2,ivory);
    p.round(x-5,shelf+3,6,5,sea);p.rect(x-4,shelf+3,4,2,mint);
    p.round(x+1,shelf+4,5,4,rose);p.rect(x+3,shelf+3,1,2,sea);
    p.rect(x-7,shelf+7,15,2,chrome);p.rect(x-7,shelf+7,15,1,white);
    auto door=[&](int side,int width){
        int edge=x+side*9;
        int handle=edge-side*(width-1);
        p.rect(side>0?handle:edge,y,width,height,s.dark);
        p.rect(side>0?handle+1:edge,y+1,width-1,height-2,s.mid);
        p.rect(edge,y+2,1,height-4,s.bright);
        p.rect(handle,y+(twin?9:4),1,9,s.trim);
    };
    if(twin){
        door(-1,10-angle);door(1,10-angle);
    }else door(g.facing,19-2*angle);
}
void fittingArt(const Canvas& p,int i){
    const Plan& h=layout();
    const Spot a=h.unit[i];const Fixture& f=fixtures[i];
    int x=a.x,b=a.y()-f.lift,t=b-f.height+1,u=x-f.width/2,w=f.width;
    if(!p.sees(t-1,b+1))return;
    int tone=h.finish[i];
    Swatch s=finishSwatch(i,tone);
    if(i!=Glass)p.rect(u,b,w,1,ink);
    switch(i){
    case Fridge:
        p.round(u,t,w,43,ink);p.round(u+1,t+1,w-2,40,s.dark);
        if(tone==2||tone==4){
            // Twin doors, recessed water dispenser and a freezer drawer.
            p.rect(u+1,t+1,9,29,s.mid);p.rect(u+11,t+1,9,29,s.mid);
            p.rect(u+2,t+2,1,27,s.bright);p.rect(u+12,t+2,7,1,s.bright);
            for(int v=8;v<=12;v+=4)p.rect(u+v,t+10,1,10,ivory);
            p.rect(u+3,t+11,4,8,metal);p.rect(u+4,t+12,2,1,aqua);p.rect(u+4,t+16,2,2,white);
            p.round(u+1,t+31,19,10,s.mid);p.rect(u+5,t+32,11,1,s.trim);
            p.rect(u+5,t+33,11,1,s.dark);break;
        }
        for(int j=0;j<2;j++){
            int y=t+(j?16:1),n=j?25:14;
            p.round(u+1,y,18,n,s.mid);p.rect(u+2,y+1,16,1,s.trim);
            p.rect(u+2,y+2,1,n-3,s.bright);p.rect(u+17,y+2,2,n-3,s.dark);
            p.rect(u+14,y+4,2,j?10:6,metal);p.rect(u+14,y+4,1,j?9:5,ivory);
        }
        if(tone==3||tone==5){
            p.rect(u+2,t+1,16,1,s.mid);p.rect(u+4,t+2,10,1,s.trim);
            p.rect(u+14,t+5,2,7,s.mid);p.rect(u+14,t+20,2,10,s.mid);
            p.rect(u+4,t+7,8,2,s.trim);
            for(int j=0;j<2;j++){
                int v=t+12+6*j;
                p.rect(u+11,v,7,2,s.dark);p.rect(u+10,v,7,1,brass);
            }
            for(int j=0;j<4;j++)p.rect(u+5+3*j,b-5,1,3,s.dark);
            break;
        }
        p.rect(u+5,t+20,6,7,ivory);p.rect(u+6,t+23,4,1,caramel);p.rect(u+6,t+25,3,1,caramel);
        p.rect(u+7,t+19,2,2,rose);p.star(u+5,t+6,sea);p.star(u+10,t+9,rose);
        p.rect(u+5,b-3,6,1,s.dark);break;
    case Cabinets:
        for(int k=0;k<2;k++){
            int y=k?t:b-17;
            p.rect(u,y,46,18,ink);p.rect(u+1,y+1,44,16,s.dark);
            for(int j=0;j<4;j++){
                int a=u+1+11*j;
                p.rect(a,y+1,10,15,s.mid);p.rect(a,y+1,10,1,s.bright);
                p.rect(a+1,y+2,1,12,s.bright);p.rect(a+2,y+13,7,1,s.dark);
                if(k&&(tone==1||tone==4)){
                    p.rect(a+2,y+3,6,9,s.dark);p.rect(a+3,y+4,4,7,chrome);
                    p.line(a+3,y+8,a+6,y+5,lightBlue);p.rect(a+2,y+7,6,1,s.dark);
                }
                if(tone==2||tone==5){
                    if(!k)for(int m=0;m<2;m++)p.rect(a+1,y+5+m*5,9,1,s.dark);
                    p.rect(a+3,y+3,5,1,brass);
                    if(!k){p.rect(a+3,y+8,5,1,brass);p.rect(a+3,y+13,5,1,brass);}
                    continue;
                }
                if(tone==3)p.rect(a+4,y+2,1,11,s.dark);
                p.rect(a+(j%2?2:7),y+(k?10:3),2,2,timber);
                p.dot(a+(j%2?2:7),y+(k?10:3),brass);
            }
        }
        p.rect(u,b-20,46,3,metal);p.rect(u,b-20,46,2,ivory);
        p.rect(u+15,b-19,17,19,metal);p.rect(u+16,b-18,15,4,chrome);
        p.rect(u+17,b-13,13,10,ink);p.rect(u+18,b-11,11,7,c(0x36314a));
        p.rect(u+19,b-12,9,1,ivory);
        for(int j=0;j<4;j++)p.rect(u+17+j*4,b-17,2,2,j?metal:rose);
        p.rect(u+16,b-22,12,2,ink);p.round(u+18,b-26,9,5,brick);
        p.rect(u+18,b-26,9,1,honey);p.rect(u+26,b-25,5,1,ink);
        p.rect(u+3,b-22,9,2,timber);p.round(u+4,b-25,4,4,rose);p.dot(u+6,b-26,sea);
        p.rect(u+36,b-25,5,5,teal);p.line(u+37,b-25,u+36,b-28,timber);
        p.line(u+39,b-24,u+41,b-28,timber);
        if(g.doing(Eat))for(int j=0;j<3;j++){
            int k=(g.ticks+6*j)%17;p.rect(u+19+3*j+k%3,b-27-k/2,1,2,white);
        }
        break;
    case Dining:
        for(int d=0;d<2;d++){
            int a=u+(d?23:0);
            p.rect(a,b-12,9,3,timber);p.rect(a,b-12,9,1,s.bright);
            p.rect(a,b-11,2,12,s.dark);p.rect(a+7,b-11,2,12,s.dark);
            p.rect(a+(d?7:0),b-24,2,13,ink);p.rect(a+(d?7:0),b-23,2,9,s.mid);
        }
        p.rect(u+9,b-17,3,18,timber);p.rect(u+24,b-17,3,18,timber);
        p.rect(u+10,b-16,1,16,honey);p.rect(u+25,b-16,1,16,honey);
        p.rect(u+7,b-19,22,4,ink);p.rect(u+7,b-19,22,1,s.trim);p.rect(u+8,b-18,20,2,s.mid);
        p.rect(u+8,b-20,9,1,ivory);p.round(u+21,b-24,4,5,sea);
        p.rect(u+22,b-26,2,3,teal);p.dot(u+22,b-24,white);break;
    case RailCloset:bedroomCloset(p,x,b,h.finish[i]);break;
    case Cubicle:
        p.rect(u,t,w,47,metal);p.rect(u+1,t+1,w-2,44,c(0x8cc6cc));
        for(int j=1;j<6;j++)p.rect(u+1,t+7*j,19,1,c(0x72b3bc));
        p.rect(u+4,t+6,1,27,metal);p.rect(u+4,t+6,7,1,metal);
        p.round(u+8,t+7,6,3,metal);p.rect(u+8,t+9,6,1,ivory);
        p.round(u+3,t+27,4,4,ivory);p.dot(u+4,t+28,teal);
        p.rect(u+13,t+1,6,43,s.mid);
        p.rect(u+15,t+2,1,42,s.bright);p.rect(u+18,t+2,1,42,s.dark);
        p.rect(u+12,t+1,1,43,white);
        p.line(u+11,t+14,u+6,t+21,ivory);p.line(u+10,t+19,u+7,t+24,ivory);
        p.rect(u,t+43,w,3,porcelain);p.rect(u+1,t+45,w-2,1,chrome);break;
    case WC:
        p.round(u+9,t,8,13,metal);p.rect(u+10,t+1,6,11,porcelain);
        p.rect(u+12,t+2,3,1,chrome);p.rect(u+5,b-8,8,9,metal);p.rect(u+6,b-7,6,7,porcelain);
        p.round(u+1,b-10,14,7,metal);p.round(u+2,b-9,12,5,porcelain);
        p.rect(u,b-11,14,2,s.dark);p.rect(u,b-11,14,1,s.mid);
        p.rect(u+4,b-1,10,2,chrome);break;
    case Basin:
        p.rect(u,t+6,w,17,ink);p.rect(u+1,t+7,14,15,s.mid);
        p.rect(x,t+7,1,15,s.dark);p.rect(x-3,t+9,2,1,s.trim);p.rect(x+2,t+9,2,1,s.trim);
        p.rect(u,t+4,w,3,porcelain);p.rect(u,t+7,w,1,chrome);
        p.rect(x,t,2,4,metal);p.rect(x-3,t,4,1,metal);p.rect(u+2,t+2,3,2,rose);break;
    case Glass:
        p.round(u,t,w,19,s.dark);p.round(u+1,t+1,w-2,17,s.bright);
        p.round(u+2,t+2,w-4,15,metal);p.rect(u+3,t+3,w-6,13,c(0xb3e7e7));
        p.line(u+9,t+4,u+3,t+10,white);p.line(u+11,t+6,u+6,t+11,ivory);
        p.rect(u+2,t+17,w-4,1,s.trim);break;
    }
}
}
Color wallPaint(int room,int tone){
    static const Color neutral[]={ivory,c(0xf0b8a7),c(0x89b7c0),c(0xf5ca96),c(0xb5c4a5),ivory,c(0xffdaab),c(0x97ced2)};
    return tone?paints[tone]:neutral[room];
}
Swatch finishSwatch(int i,int tone){
    if(tone)return swatches[tone];
    if(i==Fridge||i==WC)return {c(0x937c77),c(0xffebcf),ivory,white};
    if(i==Cabinets||i==Basin)return {c(0x254756),c(0x426a70),c(0x6c9d94),ivory};
    if(i==Cubicle)return {c(0x366580),c(0x5aa9ba),lightBlue,white};
    return {timber,maple,honey,ivory};
}
void house(const Canvas& p){
#ifdef ARDUINO_ARCH_ESP32
    // Cache the static walls one strip at a time. Moving the plan, changing
    // the paint or the sunlight invalidates only the matching cache key.
    struct BandCache {Color* pixels;Plan plan;int paint,light;bool tried;};
    static BandCache bands[Scene/Band]={};
    BandCache& cache=bands[p.top/Band];
    int paint=g.page==Paint?ed.paint:g.home.paint;
    Light sun;
    int light=sun.noon-sun.dark;
    constexpr int bytes=W*Band*sizeof(Color);
    if(!cache.tried){
        cache.tried=true;cache.light=100;
        cache.pixels=static_cast<Color*>(malloc(bytes));
    }
    if(cache.pixels&&light==cache.light&&paint==cache.paint&&!memcmp(&cache.plan,&layout(),sizeof(Plan))){
        memcpy(p.data,cache.pixels,bytes);
    }else{
        shell(p);
        if(cache.pixels){
            cache.paint=paint;cache.plan=layout();cache.light=light;
            memcpy(cache.pixels,p.data,bytes);
        }
    }
#else
    shell(p);
#endif
    for(int i=0;i<Units;i++)fittingArt(p,i);
    if(!g.editing()&&g.doing(Drink)&&g.elapsed()<juice::closed){
        const Spot& a=layout().unit[Fridge];
        int tone=layout().finish[Fridge];
        openFridge(p,a.x,a.y()-fixtures[Fridge].height+1,finishSwatch(Fridge,tone),tone==2||tone==4);
    }
}
}
