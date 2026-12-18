#include <Arduino.h>
#include <Preferences.h>
#include "storage.h"

namespace {
using namespace flat;
using hardware::Pad;
hardware::Panel screen;
hardware::Calibration calibration;
Preferences prefs;
bool storageOK=false;
saves::Media media{screen,prefs,storageOK,{}};
saves::Journal journal;
int target=-1;
Pad targets[3];
uint32_t lastTick, lastPoll, lastFrame, lastStatus, frameUs, promptStart;
const char *prompt=nullptr;

void status() {
    int *needs=g.home.needs;
    int stored=0;for(auto s:g.home.slots)if(s.room==Stored)stored++;
    Serial.printf("ESPeeps tick=%lu goal=%s moving=%d x=%d y=%d level=%d left=%d stats=%d,%d,%d,%d,%d,%d,%d,%d money=%d books=%d earnings=%d day=%d page=%d speed=%d time=%02d:%02d frame_us=%lu heap=%u cal=%d stair=%d phase=%d stored=%d build=4.0.4 save=%s writes=%lu reason=%s gen=%lu.%lu crc=%08lx pending=%d naming=%d outfit=%u owned=%u cat=%d,%d flight=%d\n",
        (unsigned long)g.ticks,places[g.goal].name,g.walking,g.x,g.y,g.level,g.timeLeft,
        needs[0],needs[1],needs[2],needs[3],needs[4],needs[5],needs[6],needs[7],
        g.home.money,g.home.books,g.home.earned,g.home.day,g.page,g.fast?3:1,g.home.clock/1200,g.home.clock%1200/20,
        (unsigned long)frameUs,ESP.getFreeHeap(),target,g.stair,g.rise,stored,
        journal.medium(),(unsigned long)journal.writes,saves::name(journal.reason),
        (unsigned long)journal.current.generation,(unsigned long)journal.current.revision,
        (unsigned long)journal.current.crc,journal.failed,names.field,
        unsigned(g.home.clothes.worn),unsigned(g.home.clothes.bought|1),catX(),catY(),kitty.stair);
}
void message(const char *s) {
    prompt=s; promptStart=millis();
}
void save(saves::Reason why=saves::Manual) {
    bool onSD=journal.card;
    if(!journal.save(media,g.home,why,millis())){
        Serial.println("ESPeeps save failed");message("SAVE FAILED");return;
    }
    if(onSD!=journal.card)message(journal.card?"SAVES ON SD":"SAVES ON FLASH");
    if(why==saves::Manual)Serial.printf("Saved %s crc=%08lx\n",journal.medium(),(unsigned long)journal.current.crc);
}
void saveIfDue(){
    saves::Reason why=journal.due(millis(),g);
    if(why!=saves::None)save(why);
}
void rotate() {
    screen.orient(!screen.flipped);
    if(storageOK) prefs.putBool("rotP",screen.flipped);
}
void onPad(Pad raw) {
    if(target>=0) {
        targets[target++]=raw;
        if(target==3) {
            target=-1;
            if(calibration.learn(targets,screen.flipped)) {
                if(storageOK) prefs.putBytes("padP",&calibration,sizeof(calibration));
                message("TOUCH READY");
            } else message("TRY AGAIN");
        }
        return;
    }
    Pad point=calibration.toScreen(raw,screen.flipped);
    bool wasNaming=names.field;
    tap(point.x,point.y);
    if(wasNaming&&!names.field)message(journal.card?"SAVES ON SD":"SAVES ON FLASH");
    saveIfDue();
    Serial.printf("TOUCH %d %d -> %d %d\n",raw.x,raw.y,point.x,point.y);
}
void pollControls(uint32_t now) {
    static bool button=false, held=false, padDown=false;
    static uint32_t buttonTime;
    static int stable=0, released=0;
    static Pad prev;
    bool down=digitalRead(0)==LOW;
    if(down && !button){buttonTime=now;held=false;}
    if(down && !held && now-buttonTime>=1600) {
        held=true;
        target=target<0?0:-1;
        prompt=nullptr;
    }
    if(button && !down && !held && now-buttonTime>40) {
        if(target>=0) target=-1;
        else rotate();
    }
    button=down;
    Pad raw;
    if(screen.touch(raw)) {
        released=0;
        if(absolute(prev.x-raw.x)>120 || absolute(prev.y-raw.y)>120) stable=0;
        prev=raw;
        if(!padDown && ++stable>=2) { padDown=true; onPad(raw); }
    } else {
        stable=0;
        if(!padDown || ++released>=3) padDown=false;
    }
}
void command(const char *line) {
    int x,y;
    if(!strcmp(line,"status")) status();
    else if(!strcmp(line,"sdinfo")){if(media.connect())media.unmount();}
    else if(!strcmp(line,"check")){
        screen.report();
        if(target<0) { screen.draw(); screen.test(); }
    } else if(!strcmp(line,"calibrate")){ target=0; prompt=nullptr; }
    else if(!strcmp(line,"cancel")) target=-1;
    else if(!strcmp(line,"wardrobe")&&!names.field&&!g.editing())openWardrobe();
    else if(!strcmp(line,"shop")&&!names.field) openShop();
    else if(!strcmp(line,"home")&&!names.field) exitShop();
    else if(!strcmp(line,"rotate")) rotate();
    else if(!strcmp(line,"save")) save();
    else if(!strcmp(line,"desk")) request(Work);
    else if(!strcmp(line,"wash")) request(Shower);
    else if(sscanf(line,"tap %d %d",&x,&y)==2) {tap(x,y);saveIfDue();status();}
    else {
        if(!strcmp(line,"juice"))line="drink";
        for(int i=0;i<Idle;i++) if(!strcmp(line,places[i].name)) {request(Action(i));saveIfDue();status();return;}
        Serial.println("Commands: eat drink juice toilet shower sleep rest tv call work read play pet water window hello stroll wardrobe shop home tap X Y status sdinfo check calibrate cancel rotate save");
    }
}
void readConsole() {
    static char line[48];
    static unsigned used=0;
    for(int n=0;n<64 && Serial.available();n++){
        char c=char(Serial.read());
        if(c=='\r'||c=='\n'){
            if(used){line[used]=0;command(line);used=0;}
        } else if(used<sizeof(line)-1 && c>=32 && c<127) line[used++]=c;
    }
}
}

void setup() {
    Serial.begin(115200);
    pinMode(0,INPUT_PULLUP);
    // Keep the existing NVS namespace for progress and calibration.
    storageOK=prefs.begin("windowlight",false);
    Save state={};
    LegacySave old={};
    OldHome v2={};
    hardware::Calibration savedPad;
    if(storageOK) {
        if(prefs.getBytesLength("life3")==OldSaveBytes) prefs.getBytes("life3",&state,OldSaveBytes);
        if(prefs.getBytesLength("life2")==sizeof(v2)) prefs.getBytes("life2",&v2,sizeof(v2));
        if(prefs.getBytesLength("home")==sizeof(old)) prefs.getBytes("home",&old,sizeof(old));
        if(prefs.getBytesLength("padP")==sizeof(savedPad)){
            prefs.getBytes("padP",&savedPad,sizeof(savedPad));
            if(savedPad.valid()) calibration=savedPad;
        } else if(prefs.getBytesLength("pad")==sizeof(savedPad)){
            // Convert a calibrated landscape panel to portrait with USB at bottom.
            prefs.getBytes("pad",&savedPad,sizeof(savedPad));
            if(savedPad.valid()){
                calibration.l=savedPad.b; calibration.r=savedPad.t;
                calibration.t=savedPad.l; calibration.b=savedPad.r;
                calibration.swap=!savedPad.swap;
            }
        }
    }
    screen.init(storageOK && prefs.getBool("rotP",false));
    start(&state,&old,&v2);
    journal.begin(media,g.home,valid(state),millis());
    start(&journal.current.home);
    if(!g.home.names.chosen())editNames();
    Serial.printf("\nESPeeps 4.0.4 NVS=%d save=%s gen=%lu.%lu\n",
        storageOK,journal.medium(),(unsigned long)journal.current.generation,
        (unsigned long)journal.current.revision);
    if(!names.field||journal.failed)message(journal.failed?"SAVE FAILED":journal.card?"SAVES ON SD":"SAVES ON FLASH");
    screen.draw(-1,prompt); screen.light(true);
    lastTick=lastFrame=lastStatus=millis();
    status();
}

void loop() {
    readConsole();
    uint32_t now=millis();
    if(now-lastPoll>=9){lastPoll=now;pollControls(now);now=millis();}
    if(prompt && now-promptStart>=1300) prompt=nullptr;
    if(target>=0) lastTick=now;
    while(now-lastTick>=TickMs) {
        int count=g.fast&&!g.editing()&&!names.field?3:1;
        while(count-->0) step();
        lastTick+=TickMs;
    }
    saveIfDue();
    if(now-lastFrame>=TickMs) {
        lastFrame=now;
        uint32_t begin=micros();
        screen.draw(target,prompt);
        frameUs=micros()-begin;
    }
    if(now-lastStatus>=30000){status();lastStatus=now;}
    delay(1);
}
