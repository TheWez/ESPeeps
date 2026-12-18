// Host-side tests for the same journal and simulation as the board.
// Compile with src/game.cpp, src/cat.cpp, src/building.cpp and src/shop.cpp using a C++11 compiler.
#include "../src/saves.h"
#undef NDEBUG
#include <assert.h>
#include <stdio.h>
using namespace saves;
using namespace flat;

struct FakeMedia {
    Record flash={},slots[2]={};
    int flashWrites=0,cardWrites=0;
    bool present=false,locked=false,torn=false,badFlash=false,mounted=false;
    int occupied=-1;
    bool mount(){assert(!mounted);mounted=present;return mounted;}
    void unmount(){assert(mounted);mounted=false;}
    ReadResult readCard(int i,Record& r){
        assert(mounted);
        if(i==occupied)return Occupied;
        r=slots[i];return r.tag?Present:Missing;
    }
    bool writeCard(int i,const Record& r){
        assert(mounted&&i!=occupied);if(locked)return false;
        slots[i]=r;cardWrites++;
        if(torn)slots[i].home.clock^=1;
        return true;
    }
    bool readFlash(Record& r){r=flash;return flash.tag!=0;}
    bool writeFlash(const Record& r){
        assert(!mounted);if(badFlash)return false;
        flash=r;flashWrites++;return true;
    }
};
void waitFor(Action a){
    for(int i=0;i<370&&g.walking;i++)step();
    assert(g.doing(a));
}
int main(){
    start();
    const Save legacy=g.home;
    {
        Record last={magic,5,8,legacy,0};
        last.home.money=47;last.home.names=Names{"SOPHIE","INK"};
        last.home.clothes={6,2};
        last.home.slots[18]=Slot{53,4,1,0};
        uint32_t crc=last.checksum(252);
        uint8_t bytes[256]={};memcpy(bytes,&last,252);memcpy(bytes+252,&crc,4);
        Record old={};memcpy(&old,bytes,256);
        assert(old.decode(256)&&old.good()&&old.home.clothes.owns(2));
        assert(old.home.slots[18].placed()&&old.home.plan.stairs[0]==40);
        FakeMedia io;io.present=true;io.slots[0]=old;
        Journal j;j.begin(io,legacy,true,0);start(&j.current.home);
        tap(135,12);tap(152,302);tap(39,46);tap(145,265);
        assert(g.page==Placing&&j.due(30,g)==saves::None);
        tap(184,304);assert(j.due(40,g)==Decor&&g.home.money==41);
        assert(j.save(io,g.home,Decor,40)&&io.cardWrites==1&&!io.flashWrites);
        Journal resume;resume.begin(io,legacy,true,60);start(&resume.current.home);
        assert(g.home.plan.finish[Fridge]==3&&g.home.clothes.worn==2);
        assert(g.home.money==41&&!strcmp(g.home.resident(),"SOPHIE"));
        tap(135,12);tap(152,302);tap(39,192);tap(150,263);tap(180,300);
        assert(resume.due(70,g)==Decor&&g.home.plan.flip==3);
        io.present=false;assert(resume.save(io,g.home,Decor,80));
        Journal again;again.begin(io,legacy,true,90);start(&again.current.home);
        assert(g.home.plan.flip==3&&g.home.plan.finish[Fridge]==3);
        puts("3.5 imports, new plan checkout, SD restart and flash fallback passed.");
        start();
    }
    {
        // Read a packed 3.4 record and exercise an entire outfit purchase
        // on SD, a restart, a free change and a restart on flash.
        Record last={magic,3,7,legacy,0};
        last.home.money=33;last.home.books=6;
        last.home.names=Names{"ELSIE","PATCH"};
        uint32_t crc=last.checksum(248);
        uint8_t data[252]={};
        memcpy(data,&last,248);memcpy(data+248,&crc,4);
        Record old={};memcpy(&old,data,252);
        assert(old.decode(252)&&old.good()&&old.home.clothes.owns(Midnight));
        assert(!old.home.clothes.owns(BookClub));
        assert(old.home.money==33&&old.home.books==6&&!strcmp(old.home.petName(),"PATCH"));
        Record corrupt={};data[232]^=1;memcpy(&corrupt,data,252);
        assert(!corrupt.decode(252));
        FakeMedia io;io.present=true;io.slots[1]=old;
        Journal j;j.begin(io,legacy,true,0);start(&j.current.home);
        tap(86,75);assert(g.page==Wardrobe);tap(208,213);
        assert(fitting.look==BookClub&&j.due(40,g)==saves::None);
        tap(160,297);
        assert(j.due(60,g)==OutfitChange&&g.home.money==17&&g.home.clothes.worn==BookClub);
        assert(j.save(io,g.home,OutfitChange,60)&&io.cardWrites==1&&!io.flashWrites);
        Journal restart;restart.begin(io,legacy,true,0);start(&restart.current.home);
        assert(g.home.clothes.worn==BookClub&&g.home.money==17&&g.home.clothes.owns(BookClub));
        openWardrobe();tap(161,297);assert(restart.due(40,g)==saves::None);
        openWardrobe();tap(20,213);tap(162,297);
        assert(restart.due(80,g)==OutfitChange&&g.home.money==17);
        io.present=false;assert(restart.save(io,g.home,OutfitChange,80));
        Journal plain;plain.begin(io,legacy,true,100);start(&plain.current.home);
        assert(g.home.clothes.worn==Midnight&&g.home.clothes.owns(BookClub)&&!plain.card);
        openWardrobe();tap(208,213);tap(162,297);
        assert(g.home.money==17&&g.home.clothes.worn==BookClub&&!strcmp(g.home.resident(),"ELSIE"));
        g.home.clothes.worn=8;assert(!valid(g.home));start();
        puts("3.4 migration, outfit checkout, SD restart, flash fallback and free re-wear passed.");
    }
    {
        // A byte-for-byte 3.3 checkpoint, including its old CRC position.
        static_assert(OldRecordBytes==228 && NamedRecordBytes==252 && WardrobeBytes==256 && sizeof(Record)==288,"save sizes");
        Record previous={magic,2,2,legacy,0};
        previous.home.money=101;previous.home.books=9;
        uint32_t crc=previous.checksum(224);
        uint8_t old[228]={};
        memcpy(old,&previous,224);memcpy(old+224,&crc,4);
        Record converted={};
        memcpy(&converted,old,228);
        assert(converted.decode(228)&&converted.good()&&!converted.home.names.chosen());
        assert(converted.generation==2 && converted.revision==2);
        assert(converted.home.money==101&&converted.home.books==9);
        Record bad={};old[32]^=1;memcpy(&bad,old,228);
        assert(!bad.decode(228)&&!bad.decode(227));
        FakeMedia io;io.present=true;io.slots[1]=converted;
        Journal j;j.begin(io,legacy,true,0);
        start(&j.current.home);editNames();
        assert(!io.cardWrites&&!io.flashWrites);
        for(const char *s="RUBY";*s;s++)nameKey(*s);
        nameKey(9);
        for(const char *s="SOCKS";*s;s++)nameKey(*s);
        step();assert(j.due(20,g)==saves::None);
        nameKey(13);assert(j.due(40,g)==Rename);
        assert(j.save(io,g.home,Rename,40));
        assert(io.cardWrites==1&&io.flashWrites==0&&io.slots[1].good());
        Journal resume;resume.begin(io,legacy,true,60);
        assert(!strcmp(resume.current.home.names.cat,"SOCKS"));
        assert(!strcmp(resume.current.home.names.resident,"RUBY"));
        assert(resume.current.home.money==101&&resume.current.home.books==9);
        assert(resume.current.revision==3);
        start(&resume.current.home);editNames();nameKey(13);
        assert(resume.due(100,g)==saves::None);
        editNames();nameKey('M');nameKey(9);nameKey('B');nameKey(13);
        io.present=false;
        assert(resume.save(io,g.home,Rename,120)&&io.flashWrites==1);
        Journal off;off.begin(io,legacy,true,140);
        assert(!strcmp(off.current.home.names.resident,"M")&&!strcmp(off.current.home.names.cat,"B"));
        assert(off.current.home.money==101&&off.current.home.books==9);
        start();
        puts("3.3 checkpoint migration, checksum rejection, rename, SD reload and flash fallback passed.");
    }
    {
        FakeMedia io;Journal j;
        j.begin(io,legacy,true,0);
        assert(j.writes==0&&!j.card);
        g.home.books++;g.home.bloom=10;g.home.day++;
        assert(j.due(599999,g)==saves::None);
        assert(j.due(600000,g)==Routine);
        assert(j.save(io,g.home,Routine,600000));
        assert(io.flashWrites==1);
        assert(j.save(io,g.home,Manual,700000)&&io.flashWrites==1);
        j.last=0xffff0000u;
        assert(j.due(j.last+599999u,g)==saves::None&&j.due(j.last+600000u,g)==Routine);
        j.last=0;
        request(Work);waitFor(Work);
        for(int i=0;i<1199;i++){step();assert(j.due(i*50,g)==saves::None);}
        step();assert(j.due(60000,g)==Wages);
        assert(j.save(io,g.home,Wages,60000)&&io.flashWrites==2);
        assert(j.due(60001,g)==saves::None);
        request(Work);waitFor(Work);
        for(int i=0;i<300;i++)step();
        request(Work);assert(j.due(80000,g)==Wages);
        j.save(io,g.home,Wages,80000);
        request(Work);waitFor(Work);
        for(int i=0;i<300;i++)step();
        request(Drink);assert(j.due(100000,g)==Wages);
        j.save(io,g.home,Wages,100000);
        tap(133,10);tap(170,97);assert(j.due(100010,g)==saves::None);
        int before=g.home.money;tap(195,304);
        assert(g.home.money==before-20&&j.due(100050,g)==Decor);
        j.save(io,g.home,Decor,100050);
        assert(io.flash.home.money==g.home.money&&j.due(100051,g)==saves::None);
        tap(133,10);tap(170,97);tap(195,304);assert(j.due(100080,g)==saves::None);
    }
    {
        FakeMedia io;Journal j;io.present=true;
        j.begin(io,legacy,true,0);
        assert(j.card&&io.flashWrites==0&&io.cardWrites==1&&io.slots[0].good());
        Save a=legacy;a.money=55;
        j.save(io,a,Wages,100);assert(io.slots[1].good()&&io.cardWrites==2);
        Journal reboot;reboot.begin(io,legacy,true,0);
        assert(reboot.current.home.money==55&&reboot.writes==0);
        io.slots[1].home.clock^=1;
        Journal recover;recover.begin(io,legacy,true,0);
        assert(recover.card&&recover.current.home.money==legacy.money);
        io.torn=true;assert(recover.save(io,a,Wages,500));
        assert(!recover.card&&io.flash.good()&&io.flashWrites==1&&io.slots[0].good());
        io.torn=false;
        Journal migrate;migrate.begin(io,legacy,true,0);
        assert(migrate.card&&migrate.current.home.money==55&&io.flashWrites==1);
        a.money=80;io.present=false;
        assert(migrate.save(io,a,Wages,600)&&io.flashWrites==2&&!migrate.card);
        io.present=true;Journal newer;newer.begin(io,legacy,true,0);
        assert(newer.card&&newer.current.home.money==80);
        io.locked=true;a.money=87;
        assert(newer.save(io,a,Wages,700)&&!newer.card&&io.flash.home.money==87);
        io.badFlash=true;a.money=89;
        assert(!newer.save(io,a,Wages,800));assert(newer.failed);
        assert(newer.due(30799,g)==saves::None&&newer.due(30800,g)==Retry);
        io.badFlash=false;io.locked=false;
        assert(newer.save(io,a,Retry,30800)&&!newer.failed&&newer.card);
        assert(newer.current.home.money==89);
        io.present=false;Journal absent;absent.begin(io,legacy,true,0);
        assert(!absent.card&&absent.current.home.money==87);
        io.present=true;io.occupied=0;
        Journal safe;safe.begin(io,legacy,true,0);
        a.money=90;safe.save(io,a,Wages,1000);
        assert(!io.mounted);
    }
    for(int speed=1;speed<=3;speed+=2){
        FakeMedia io;Journal j;start();
        g.home.slots[6]=Slot{215,2,0,0};g.home.slots[18]=Slot{104,3,0,0};
        assert(valid(g.home));refreshPlaces();
        j.begin(io,g.home,true,0);
        for(uint32_t t=50;t<=86400000;t+=50){
            for(int k=0;k<speed;k++)step();
            Reason why=j.due(t,g);
            if(why!=saves::None){assert(why==Routine);assert(j.save(io,g.home,why,t));}
        }
        assert(io.flashWrites==144&&io.cardWrites==0);
        printf("24 hours at %dx: %d flash saves\n",speed,io.flashWrites);
    }
    puts("Timer, shift, purchases, migration, alternating card slots, CRC recovery, removal, fallback, write failure and retry passed.");
}
