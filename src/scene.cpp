#include "paint.h"

namespace flat {
void drawBand(int top,uint16_t *out,int hide){
    if(names.field){welcome(Canvas{top,out});return;}
    if(g.page==Wardrobe){drawWardrobe(Canvas{top,out});return;}
    if(g.editing() && (g.page==Shop||g.page==Builder||top<Top||top>=Bar)){decorateUI(Canvas{top,out});return;}
    if(top<Top||top>=Bar){hud(Canvas{top,out});return;}
    Canvas p{top-Top,out};
    house(p);furnishings(p);roomLayers(p,hide);
    if(g.page==Placing)outlinePlan(p);
    if(g.editing())return;
    if(g.doing(Work)&&g.noteTime>0&&g.notice==Payday){
        int y=g.y-44-(55-g.noteTime)/4,x=limit(g.x-12,1,W-31);
        p.round(x,y-3,g.amount>=10?30:24,13,ink);
        char amt[]={'+','$',char('0'+g.amount%10),0,0};
        if(g.amount>=10){amt[2]='1';amt[3]='0';}
        p.text(x+3,y,amt,amber);
    }
    if(g.markerTime) {
        int d=11-g.markerTime;
        for(int sign=-1;sign<=1;sign+=2){
            p.rect(g.markerX+sign*d,g.markerY-1,2,3,ivory);
            p.rect(g.markerX-1,g.markerY+sign*d,3,2,ivory);
        }
    }
    if(g.doing(Toilet)&&!(hide&1))privacyBlind(p);
}
}
