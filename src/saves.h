#pragma once
#include "game.h"
#include <string.h>

namespace saves {
using flat::Save;
constexpr uint32_t interval=600000u, retryDelay=30000u;
constexpr uint32_t magic=0x574C5332u;

// A flash save starts a new generation. SD-only updates increment its
// revision without updating NVS. The game clock can wrap or run at 3x,
// so it cannot provide a reliable ordering between these two media.
constexpr unsigned OldRecordBytes=flat::OldSaveBytes+16,NamedRecordBytes=flat::NamedSaveBytes+16,
                   WardrobeBytes=flat::WardrobeSaveBytes+16;
inline bool recordLength(unsigned size){
    return size==OldRecordBytes||size==NamedRecordBytes||size==WardrobeBytes||size==sizeof(Save)+16;
}
struct Record {
    uint32_t tag,generation,revision;
    Save home;
    uint32_t crc;
    uint32_t checksum(unsigned bytes=sizeof(Record)-4) const {
        uint32_t v=0xffffffffu;
        const uint8_t *p=reinterpret_cast<const uint8_t*>(this);
        for(unsigned i=0;i<bytes;i++){
            v^=p[i];
            for(int j=0;j<8;j++)v=(v>>1)^(0xedb88320u & (0u-(v&1u)));
        }
        return ~v;
    }
    // The CRC immediately followed the available fields in 3.2–3.5.
    // Validate those exact bytes before zero-extending the new fields.
    bool decode(unsigned bytes){
        if(bytes==sizeof(Record))return good();
        if(!recordLength(bytes))return false;
        uint32_t previous;
        memcpy(&previous,reinterpret_cast<const uint8_t*>(this)+bytes-4,4);
        if(tag!=magic || checksum(bytes-4)!=previous)return false;
        if(bytes==OldRecordBytes)home.names={};
        if(bytes<WardrobeBytes)home.clothes={};
        flat::defaultPlan(home);crc=checksum();return good();
    }
    bool good() const {return tag==magic&&checksum()==crc&&flat::valid(home);}
    bool newer(const Record &b) const {
        return generation!=b.generation?generation>b.generation:revision>b.revision;
    }
};
static_assert(sizeof(Record)==sizeof(Save)+16,"Unexpected record padding");
enum ReadResult {Missing, Present, Occupied};
enum Reason {None, Routine, Decor, Wages, Retry, Manual, Initial, Rename, OutfitChange};
inline const char* name(Reason r){
    static const char* const labels[]={"none","timer","decor","wages","retry","manual","initial","names","outfit"};
    return labels[r];
}

struct Journal {
    Record current={};
    uint32_t last=0,failedAt=0,writes=0;
    bool card=false,failed=false;
    Reason reason=None;
    const char* medium() const {return card?"SD":"FLASH";}
    Reason due(uint32_t now,const flat::State& state) const {
        if(failed)return now-failedAt>=retryDelay?Retry:None;
        const Save &a=state.home,&b=current.home;
        if(memcmp(&a.names,&b.names,sizeof(a.names)))return Rename;
        if(a.clothes.bought!=b.clothes.bought||a.clothes.worn!=b.clothes.worn)return OutfitChange;
        if(a.paint!=b.paint || memcmp(&a.plan,&b.plan,sizeof(a.plan)) || memcmp(a.slots,b.slots,sizeof(a.slots)))return Decor;
        // Stopping or redirecting a paid shift keeps the completed quarters.
        if(state.goal!=flat::Work && (a.earned!=b.earned || a.money!=b.money || a.shifts!=b.shifts))
            return Wages;
        return now-last>=interval?Routine:None;
    }
    void accept(const Record &r,bool sd,Reason why,uint32_t now){
        current=r;card=sd;last=now;reason=why;failed=false;
        if(why!=None)writes++;
    }
    // Alternate between A and B. Never truncate the newest valid copy
    // or overwrite an unrelated file or folder in a reserved path.
    template<class Media> bool useCard(Media &io,const Save &home,Reason why,uint32_t now,bool loading){
        Record read={},best={};int latest=-1;
        bool usable[2]={};
        for(int n=0;n<2;n++){
            ReadResult result=io.readCard(n,read);
            usable[n]=result!=Occupied;
            if(result==Present&&read.good()&&(latest<0||read.newer(best))){
                best=read;latest=n;
            }
        }
        if(latest>=0 && loading && !current.newer(best)){
            accept(best,true,None,now);return true;
        }
        // An unexpected, newer card inserted mid-game stays untouched.
        if(latest>=0 && best.newer(current))return false;
        int target=latest>=0?1-latest:(usable[0]?0:1);
        if(!usable[target])return false;
        Record next={magic,current.generation,current.revision+1,home,0};
        next.crc=next.checksum();
        if(!io.writeCard(target,next)||io.readCard(target,read)!=Present||
           !read.good()||memcmp(&read,&next,sizeof(next)))return false;
        accept(read,true,why,now);return true;
    }
    template<class Media> bool flash(Media &io,const Save &home,Reason why,uint32_t now){
        Record next={magic,current.generation+1,0,home,0},check={};
        next.crc=next.checksum();
        if(io.writeFlash(next)&&io.readFlash(check)&&check.good()&&!memcmp(&next,&check,sizeof(next))){
            accept(check,false,why,now);return true;
        }
        failed=true;failedAt=now;return false;
    }
    // 'initial' has already gone through the v1/v2/v3 migration logic.
    template<class Media> void begin(Media &io,const Save& initial,bool haveLegacy,uint32_t now){
        Record r={};
        const bool haveFlash=io.readFlash(r)&&r.good();
        if(!haveFlash){r={magic,0,0,initial,0};r.crc=r.checksum();}
        accept(r,false,None,now);
        if(io.mount()){
            bool ok=useCard(io,r.home,Initial,now,true);
            io.unmount();
            if(ok)return;
        }
        if(!haveFlash&&!haveLegacy)flash(io,initial,Initial,now);
    }
    template<class Media> bool save(Media &io,const Save& home,Reason why,uint32_t now){
        if(!failed && !memcmp(&current.home,&home,sizeof(home))){
            last=now;return true;
        }
        if(io.mount()){
            bool ok=useCard(io,home,why,now,false);
            io.unmount();
            if(ok)return true;
        }
        return flash(io,home,why,now);
    }
};
}
