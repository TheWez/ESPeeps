#include "paint.h"
namespace flat {
namespace {
const Color plum=c(0x201d31),slate=c(0x36304a),rim=c(0x655579),pine=c(0x196061);
void centre(const Canvas& p,int x,int y,const char *str,Color color,bool bold=false){
    int n=0;while(str[n])n++;
    p.text(x-(n*(bold?8:6)-1)/2,y,str,color,bold);
}
void money(char* out,int n){
    *out++='$';
    for(int i=1000;i;i/=10)if(n>=i||i==1)*out++=char('0'+n/i%10);
    *out=0;
}
void button(const Canvas& p,int x,int y,int w,int h,const char *label,int mode=0){
    if(!p.sees(y,y+h))return;
    Color bg=mode==0?slate:mode==1?pine:mode==2?gold:c(0x55374b);
    Color edge=mode==0?rim:mode==1?mint:mode==2?ivory:pink;
    p.round(x+2,y+2,w-4,h-4,mode==2?caramel:mode==1?sea:c(0x50435e));
    p.round(x+2,y+2,w-4,h-6,bg);p.rect(x+4,y+2,w-8,1,edge);
    centre(p,x+w/2,y+(h-8)/2,label,mode==2?ink:mode==3?pink:ivory,true);
}
void catalog(const Canvas& p){
    if(p.top<64){
        button(p,0,0,64,30,"< HOME");
        centre(p,120,11,"FURNISH",ivory,true);
        char cash[8];money(cash,g.home.money);
        p.round(175,3,62,23,c(0x493448));centre(p,206,11,cash,gold,true);
        p.rect(0,30,W,33,c(0x433956));p.rect(0,30,W,1,rim);
        for(int j=0;j<2;j++){
            int x=j?222:17,dir=j?-1:1;
            p.line(x+2*dir,41,x-4*dir,47,gold,3);p.line(x-4*dir,47,x+2*dir,53,gold,3);
        }
        centre(p,120,38,groups[ed.category],ivory,true);
        for(int i=0;i<6;i++)p.round(87+i*11,53,8,4,i==ed.category?gold:c(0x867090));
    }
    for(int a=0;a<6;a++){
        int x=(a%2)*120,y=64+(a/2)*72;
        if(!p.sees(y,y+71))continue;
        int i=ed.category*6+a;const auto& it=items[i];const auto& slot=g.home.slots[i];
        bool owned=slot.room,can=g.home.money>=it.price;
        p.round(x+2,y+1,116,70,owned?sea:can?rim:c(0x514460));
        p.round(x+3,y+2,114,68,owned?c(0x213a49):slate);
        p.round(x+4,y+3,112,42,owned?c(0x385363):c(0x494058));
        p.rect(x+5,y+43,110,2,owned?sea:c(0x5f4d63));
        renderItem(p,i,x+60,y+43,owned?slot.color:it.color,true);
        centre(p,x+60,y+48,it.name,ivory,true);
        char price[8];money(price,it.price);
        const char *label=slot.placed()?"IN ROOM":owned?"STORED":price;
        centre(p,x+60,y+59,label,owned?mint:can?gold:c(0xe9a2af));
        if(owned){p.line(x+9,y+10,x+12,y+13,mint,2);p.line(x+12,y+13,x+17,y+7,mint,2);}
    }
    button(p,0,281,66,39,"ARRANGE",1);button(p,66,281,60,39,"STYLE",0);
    button(p,126,281,54,39,"BUILD",2);button(p,180,281,60,39,"PAINT",1);
}
void swatchBar(const Canvas& p,int n,bool wall){
    for(int i=0;i<6;i++){
        int x=40*i+3,y=251;Swatch s=swatches[i];
        p.round(x,y,34,31,i==n?ivory:rim);
        p.round(x+1,y+1,32,29,plum);
        p.round(x+3,y+3,28,25,wall?wallPaint(ed.selectedRoom,i):s.mid);
        if(!wall){p.rect(x+4,y+3,26,5,s.bright);p.rect(x+4,y+23,26,5,s.dark);}
        if(i==n){
            p.line(x+10,y+15,x+15,y+20,ink,4);p.line(x+15,y+20,x+24,y+11,ink,4);
            p.line(x+10,y+14,x+15,y+19,white,2);p.line(x+15,y+19,x+24,y+10,white,2);
        }
    }
}
}
void decorateUI(const Canvas& p){
    p.rect(0,p.top,W,Band,plum);
    if(g.page==Builder||g.page==Placing){buildingUI(p);return;}
    if(g.page==Shop){catalog(p);return;}
    const auto &it=items[ed.id];const auto &slot=g.home.slots[ed.id];
    bool paint=g.page==Paint,move=g.page==Arrange;
    if(p.top<Top){
        button(p,0,0,62,24,"< BACK");
        if(paint||move)centre(p,120,8,paint?"WALL PAINT":"ARRANGE",gold,true);
        else{
            const char* const benefit[]={"REST FASTER","WATCH TV","READ FOR RAISES","EARN MORE","SLEEP FASTER","CAT BED","WATER FOR BLOOMS","LIGHTING","FLOOR DECOR","WALL ART","WALL DECOR"};
            char pay[18]="";const char* tip=benefit[it.type];
            if(it.type==Nest){
                pay[0]='F';pay[1]='O';pay[2]='R';pay[3]=' ';
                const char* pet=g.home.petName();
                for(int k=0;pet[k];k++)pay[4+k]=pet[k];
                tip=pay;
            }
            if(it.type==Office){
                int wage=4*(5+ed.id-BasicDesk+limit(g.home.books/3,0,3));
                money(pay,wage);pay[3]='/';pay[4]='H';tip=pay;
            }else if(ed.id==BasicBed)tip="SLEEP";
            else if(!slot.room&&it.type<=Nest&&findItem(it.type)>=0&&it.type!=Mattress&&it.type!=Office)tip="SWAP / KEEP OLD";
            centre(p,120,3,it.name,gold,true);
            centre(p,120,14,tip,mint);
        }
        button(p,180,0,60,24,"EXIT");
        return;
    }
    p.rect(0,Bar,W,1,rim);
    const char* const errors[]={"","NO SPACE / TRY ANOTHER ROOM","NOT ENOUGH CASH","TAP A PIECE OF FURNITURE","PICK A ROOM"};
    if(ed.timeout>0)centre(p,120,238,errors[ed.warning],pink);
    else if(move)centre(p,120,238,"TAP ANY PIECE TO EDIT IT",mint);
    else if(paint){
        p.text(7,238,"TAP ROOM",mist);centre(p,121,238,roomFor(ed.selectedRoom,layout()).name,mint);p.text(206,238,"FREE",gold);
    }else if(!ed.ghost.placed())centre(p,120,238,"MAKE SPACE IN ARRANGE",pink);
    else{
        p.text(6,238,"TAP TO MOVE",mist);
        centre(p,119,238,roomFor(ed.ghost.room,layout()).name,mint);
        char price[8];money(price,it.price);
        centre(p,201,238,slot.room?"OWNED":price,slot.room||g.home.money>=it.price?gold:pink,true);
    }
    if(move){
        centre(p,120,252,"MOVE / RECOLOUR / STORE",ivory);
        button(p,0,267,120,53,"CATALOGUE");button(p,120,267,120,53,"DONE",1);
        return;
    }
    if(paint){
        swatchBar(p,(ed.paint>>((ed.selectedRoom-1)*3))&7,true);
        button(p,0,285,100,35,"UNDO");button(p,100,285,140,35,"APPLY",1);return;
    }
    swatchBar(p,ed.ghost.color,false);
    button(p,0,285,37,35,"<");button(p,37,285,37,35,">");
    bool store=slot.placed()&&it.type!=Mattress&&it.type!=Office;
    button(p,74,285,66,35,store?"STORE":"BACK",store?3:0);
    char buy[12]="BUY ";money(buy+4,it.price);
    bool rich=g.home.money>=it.price;
    if(!ed.ghost.placed())button(p,140,285,100,35,"ARRANGE",1);
    else button(p,140,285,100,35,slot.room?"PLACE":rich?buy:"WORK",slot.room||!rich?1:2);
}
}
