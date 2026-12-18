#include "paint.h"
#include "stairs.h"
namespace flat {
namespace {
const Color plum=c(0x221d31),slate=c(0x39314b),rim=c(0x665974),pine=c(0x17645d);
void label(const Canvas& p,int x,int y,const char* s,Color col,bool bold=false){
    p.text(x-lengthOf(s)*(bold?4:3)+1,y,s,col,bold);
}
void key(const Canvas& p,int x,int y,int w,int h,const char* title,int mode=0){
    p.round(x+2,y+2,w-4,h-4,rim);
    p.round(x+2,y+2,w-4,h-6,mode==1?pine:mode==2?gold:slate);
    p.rect(x+4,y+2,w-8,1,mode==1?mint:mode==2?ivory:mist);
    label(p,x+w/2,y+(h-8)/2,title,mode==2?ink:ivory,true);
}
void cash(char *s,int value){
    *s++='$';for(int n=1000;n;n/=10)if(value>=n||n==1)*s++=char('0'+value/n%10);
    *s=0;
}
// Miniature fittings on the build menu use the selected finishes.
void symbol(const Canvas& p,int i,int x,int y){
    Color a=i<Units?finishSwatch(i,g.home.plan.finish[i]).mid:gold;
    if(i==Fridge){
        p.round(x-6,y-11,13,22,a);p.rect(x-6,y-4,13,1,ink);
        p.rect(x+3,y-2,1,6,navy);p.star(x-2,y,rose);
    }else if(i==Cabinets){
        p.rect(x-10,y-9,21,7,a);p.rect(x-10,y+2,21,8,a);
        for(int v=-9;v<=2;v+=11){
            p.rect(x,v,1,7,ink);p.dot(x-2,v+4,gold);p.dot(x+2,v+4,gold);
        }
        p.rect(x-10,y+2,21,1,ivory);
    }else if(i==Dining){
        p.rect(x-10,y,21,3,a);p.rect(x-8,y+2,2,8,peach);p.rect(x+7,y+2,2,8,peach);
        p.rect(x-2,y-5,5,5,teal);p.star(x,y-7,mint);
    }else if(i==RailCloset){
        p.rect(x-8,y-10,17,21,a);p.rect(x-6,y-8,13,14,ink);
        for(int j=0;j<3;j++)p.rect(x-5+j*4,y-5,3,10-j,swatches[j+1].bright);
        p.rect(x-2,y+7,5,1,gold);
    }else if(i==Cubicle){
        p.rect(x-6,y-9,2,19,mist);p.rect(x-6,y-9,11,1,lightBlue);
        p.round(x+1,y-8,7,4,a);
        for(int j=0;j<3;j++)p.rect(x+1+3*j,y-3+2*(j%2),1,6,aqua);
        p.rect(x-8,y+8,18,2,white);
    }else if(i==WC){
        p.rect(x+3,y-9,6,11,ivory);p.round(x-7,y,14,6,white);
        p.rect(x-3,y+5,9,5,mist);p.rect(x-8,y-1,13,2,a);p.dot(x+5,y-7,teal);
    }else if(i==Basin){
        p.rect(x-8,y,17,10,a);p.rect(x-9,y-3,19,4,ivory);
        p.rect(x,y-9,2,6,mist);p.rect(x-4,y-9,5,1,white);p.rect(x,y+1,1,9,ink);
    }else if(i==Glass){
        p.round(x-7,y-10,15,21,a);p.round(x-5,y-8,11,17,lightBlue);
        p.line(x-4,y+2,x+3,y-5,white,2);p.star(x+6,y-9,ivory);
    }else if(i<=UpperStair){
        for(int j=0;j<5;j++){
            int d=g.home.plan.flip&(1<<(i-Units))?-1:1;
            p.rect(x+(j-2)*4*d-3,y+6-4*j,6,3,peach);
            p.rect(x+(j-2)*4*d-3,y+6-4*j,6,1,ivory);
        }
    }else if(i<Parts){
        p.rect(x-10,y-9,20,18,swatches[i-LowerWall+1].mid);
        p.rect(x,y-10,4,20,ink);p.rect(x+1,y-10,2,20,peach);
        p.rect(x-8,y+2,5,2,white);p.rect(x-6,y,1,6,white);
    }else {
        p.rect(x-10,y+2,20,6,teal);p.round(x-10,y-5,20,8,mint);
        p.rect(x-7,y+8,2,2,peach);p.rect(x+6,y+8,2,2,peach);
    }
}
void menu(const Canvas& p){
    key(p,0,0,65,30,"< SHOP");
    label(p,120,12,"BUILD",gold,true);
    char price[7];cash(price,g.home.money);label(p,208,12,price,mint,true);
    for(int i=0;i<14;i++){
        int x=(i%2)*120,y=32+(i/2)*36;
        if(!p.sees(y,y+35))continue;
        p.round(x+2,y+1,116,34,i<8?rim:sea);
        p.round(x+3,y+2,114,32,i<8?slate:c(0x2e4053));
        p.round(x+6,y+4,28,28,plum);symbol(p,i,x+20,y+18);
        const char* text=i==13?"FURNITURE":fixtures[i].name;
        p.text(x+38,y+9,text,ivory);
        p.text(x+38,y+21,i<2?"FINISHES":i<8?"MOVE / TINT":i<10?"MOVE / FLIP":i<13?"PARTITION":"ARRANGE",i<2?gold:i<8?mist:mint);
    }
    key(p,0,284,120,36,"WALL PAINT");key(p,120,284,120,36,"DONE",1);
}
}
void outlinePlan(const Canvas& p){
    int i=build.part;
    const Plan& plan=build.draft;
    int x,b;
    if(i<Units){x=plan.unit[i].x;b=plan.unit[i].y()-fixtures[i].lift;}
    else if(i<=UpperStair){x=plan.stairs[i-Units]+22;b=base[i-Units];}
    else{x=plan.wall[i-LowerWall];b=base[i-LowerWall];}
    int radius=fixtures[i].width/2+2;
    int top=b-fixtures[i].height;
    for(int k=0;k<4;k++){
        int u=x+(k&1?radius:-radius),v=k&2?b+1:top;
        int a=u-(k&1?4:0),d=v-(k&2?4:0);
        p.rect(a-1,v-1,7,4,ink);p.rect(u-1,d-1,4,7,ink);
        p.rect(a,v,5,2,mint);p.rect(u,d,2,5,mint);
    }
}
void buildingUI(const Canvas& p){
    if(g.page==Builder){menu(p);return;}
    int i=build.part;
    const Plan& h=build.draft;
    int price=finishCost();
    if(p.top<Top){
        key(p,0,0,60,24,"< BACK");label(p,119,8,fixtures[i].name,gold,true);
        char value[7];cash(value,g.home.money);label(p,212,8,value,mint,true);return;
    }
    if(ed.timeout)label(p,120,238,ed.warning==2?"EARN MORE AT WORK":"NO SPACE / MOVE ANOTHER PIECE",pink);
    else if(i<2){
        static const char* const finishes[2][6]={
            {"CREAM","LAGOON","ICE BLUE","ROSE RETRO","PLUM","HONEY RETRO"},
            {"TEAL","SAGE GLASS","DENIM","ROSE OAK","PLUM GLASS","HONEY OAK"}
        };
        p.text(6,238,"TAP TO MOVE",mist);label(p,170,238,finishes[i][h.finish[i]],gold);
    }
    else label(p,120,238,i<Units?"TAP A FLOOR TO MOVE  /  PICK A COLOUR":"TAP TO MOVE ALONG THIS FLOOR",mint);
    if(i<Units){
        for(int k=0;k<6;k++){
            int x=k*40;
            Swatch s=finishSwatch(i,k);
            p.round(x+2,250,36,33,h.finish[i]==k?ivory:rim);
            p.round(x+4,252,32,29,plum);p.round(x+5,253,30,16,s.mid);
            p.rect(x+6,253,28,3,s.bright);p.rect(x+6,267,28,2,s.dark);
            bool owned=i>=2||(g.home.plan.owned[i]&(1<<k));
            label(p,x+20,272,owned?"FREE":i?"$10":"$6",owned?mint:gold);
            if(h.finish[i]==k){p.line(x+14,261,x+18,265,ink,3);p.line(x+18,265,x+25,257,ink,3);}
        }
    }else if(i<=UpperStair)key(p,2,249,236,36,"FLIP DIRECTION",1);
    else label(p,120,263,"LEAVE SPACE FOR FURNITURE",ivory);
    key(p,0,285,38,35,"<");key(p,38,285,38,35,">");key(p,76,285,68,35,"RESET");
    char pay[10]="BUY ";cash(pay+4,price);
    key(p,144,285,96,35,price?pay:"APPLY",price?2:1);
}
}
