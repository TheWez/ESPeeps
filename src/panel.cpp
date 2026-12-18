#include "panel.h"

namespace hardware {
using namespace flat;

bool Calibration::valid() const {
    return (swap==0 || swap==1) && l>=-1200&&r>=-1200&&t>=-1200&&b>=-1200 &&
        l<=5300&&r<=5300&&t<=5300&&b<=5300 && absolute(r-l)>1950&&absolute(b-t)>1950;
}
Pad Calibration::toScreen(Pad raw,bool flipped) const {
    int a=swap?raw.y:raw.x, b0=swap?raw.x:raw.y;
    int x=limit((a-l)*(W-1)/(r-l),0,W-1);
    int y=limit((b0-t)*(H-1)/(b-t),0,H-1);
    return flipped?Pad{W-1-x,H-1-y}:Pad{x,y};
}
bool Calibration::learn(Pad points[3],bool flipped) {
    // The three targets are at (22,22), (217,22), (22,297).
    bool rotated=absolute(points[1].y-points[0].y)>absolute(points[1].x-points[0].x);
    if(rotated) for(int i=0;i<3;i++) points[i]={points[i].y,points[i].x};
    if(absolute(points[0].x-points[2].x)>460 || absolute(points[0].y-points[1].y)>460) return false;
    int x0=(points[0].x+points[2].x)/2, x1=points[1].x;
    int y0=(points[0].y+points[1].y)/2, y1=points[2].y;
    int dx=(x1-x0)*22/(W-45),dy=(y1-y0)*22/(H-45);
    Calibration candidate;
    candidate.l=flipped?x1+dx:x0-dx; candidate.r=flipped?x0-dx:x1+dx;
    candidate.t=flipped?y1+dy:y0-dy; candidate.b=flipped?y0-dy:y1+dy;
    candidate.swap=rotated;
    if(!candidate.valid()) return false;
    *this=candidate;
    return true;
}

void Panel::begin(uint32_t hz) {
    lcd.beginTransaction(SPISettings(hz,MSBFIRST,SPI_MODE3));
    digitalWrite(CS,LOW);
}
void Panel::end() {
    digitalWrite(CS,HIGH);
    lcd.endTransaction();
}
void Panel::command(uint8_t cmd) {
    digitalWrite(DC,LOW);
    lcd.write(cmd);
    digitalWrite(DC,HIGH);
}
void Panel::send(uint8_t cmd,int value) {
    begin(); command(cmd);
    if(value>=0) lcd.write(uint8_t(value));
    end();
}
uint8_t Panel::reg(uint8_t cmd,int index) {
    begin(readHz);
    command(cmd);
    for(int i=0;i<index;i++) lcd.transfer(0);
    uint8_t val=lcd.transfer(0);
    end();
    return val;
}
void Panel::orient(bool flip) {
    flipped=flip;
    // This ST7789 panel takes RGB. Rotate using MY and MX only, leaving
    // MADCTL bit 3 clear so red and blue stay in order either way up.
    send(0x36,flipped?0xc0:0x00);
    full=true;
}
void Panel::init(bool flip) {
    pinMode(BL,OUTPUT);
    light(false);
    for(int output: {CS,DC,PEN_CS,4,16,17,5}) {
        pinMode(output,OUTPUT); digitalWrite(output,HIGH);
    }
    pinMode(IRQ,INPUT);
    lcd.begin(14,12,13,CS);
    resumeTouch();
    send(0x01); delay(160);  // software reset
    send(0x11); delay(140);  // exit sleep
    send(0x3a,0x55);         // 16-bit RGB565
    orient(flip);
    send(0x20);              // inversion off
    send(0x13);              // normal display
    send(0x29); delay(30);   // display on
    report();
    Pad initSample;
    touch(initSample);
}

void Panel::window(int x,int y,int width,int height) {
    command(0x2a); lcd.write16(x); lcd.write16(x+width-1);
    command(0x2b); lcd.write16(y); lcd.write16(y+height-1);
}
void Panel::update(int top) {
    // Check 16 x 8 tiles, then send contiguous runs of changed tiles.
    // A 3.75 KiB strip holds the composite pixels before transmission.
    int run=-1;
    for(int tile=0;tile<=W/16;tile++) {
        bool changed=false;
        if(tile<W/16) {
            const uint16_t* row=band+tile*16;
            uint32_t h=2166136261u;
            for(int j=0;j<Band;j++,row+=W) {
                for(int k=0;k<16;k+=2)
                    h=(h^(uint32_t(row[k])|(uint32_t(row[k+1])<<16)))*16777619u;
            }
            auto &last=hashes[top/Band][tile];
            changed=(full || h!=last);
            last=h;
        }
        if(changed) {
            if(run<0) run=tile;
        } else if(run>=0) {
            int x=16*run,w=(tile-run)*16;
            begin();
            window(x,top,w,Band);
            command(0x2c);
            if(w==W) lcd.writePixels(band,sizeof(band));
            else for(int j=0;j<Band;j++) lcd.writePixels(band+j*W+x,w*2);
            end();
            run=-1;
        }
    }
}
void Panel::draw(int calibration,const char *prompt) {
    for(int y=0;y<H;y+=Band) {
        if(calibration<0) drawBand(y,band); else drawCalibration(y,band,calibration);
        if(prompt) drawPrompt(y,band,prompt);
        update(y);
    }
    full=false;
}
void Panel::report() {
    Serial.printf("LCD ID %02X %02X %02X  power=%02X MADCTL=%02X format=%02X IRQ=%d flip=%d\n",
        reg(0xda),reg(0xdb),reg(0xdc),reg(0x0a),reg(0x0b),reg(0x0c),digitalRead(IRQ),flipped);
}
void Panel::test() {
    // Read back actual panel RAM, ignoring the two least significant bits
    // per channel. A floating MISO pin will produce an explicit mismatch.
    int passed=0, total=0;
    for(int y=0;y<H;y+=Band) {
        drawBand(y,band);
        for(int x=10;x<W;x+=20) {
            begin(readHz); window(x,y+6,1,1); command(0x2e);
            lcd.transfer(0);
            int red=lcd.transfer(0);
            int green=lcd.transfer(0);
            int blue=lcd.transfer(0);
            end();
            uint16_t want=band[6*W+x];
            uint16_t got=((red&248)<<8)|((green&252)<<3)|(blue>>3);
            if(total<3) Serial.printf("PIX %d,%d expected=%04X read=%04X\n",x,y+6,want,got);
            if(got==want) ++passed;
            ++total;
        }
    }
    Serial.printf("RAMRD %d/%d\n",passed,total);
}

// Touch and the onboard microSD slot use separate pins. Only the game
// loop touches VSPI. Change its pin mapping with both devices deselected.
SPIClass& Panel::cardBus() {
    digitalWrite(PEN_CS,HIGH);digitalWrite(5,HIGH);
    pen.end();
    pen.begin(18,19,23,5);
    return pen;
}
void Panel::resumeTouch(){
    digitalWrite(5,HIGH);digitalWrite(PEN_CS,HIGH);
    pen.end();
    pen.begin(25,39,32,PEN_CS);
}

int Panel::sample(uint8_t cmd) {
    pen.transfer(cmd);
    return int((pen.transfer16(0)>>3)&4095);
}
static int median(int a,int b,int c){
    if(a>b){int t=a;a=b;b=t;}
    return b<c?b:c<a?a:c;
}
bool Panel::touch(Pad &where) {
    pen.beginTransaction(SPISettings(1500000,MSBFIRST,SPI_MODE0));
    digitalWrite(PEN_CS,LOW);
    int z1=sample(0xb1);
    int z2=sample(0xc1);
    bool active=z1+4095-z2>300 && z1>20;
    int x=0,y=0;
    if(active) {
        sample(0x91);
        int a=sample(0x91),b=sample(0x91),c=sample(0x91);
        x=median(a,b,c);
        sample(0xd1);
        a=sample(0xd1); b=sample(0xd1); c=sample(0xd1);
        y=median(a,b,c);
    }
    sample(0xd0); // power down, restore /PENIRQ
    digitalWrite(PEN_CS,HIGH);
    pen.endTransaction();
    where={x,y};
    return active && x>40 && y>40 && x<4055 && y<4055;
}
}
