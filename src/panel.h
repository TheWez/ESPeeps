#pragma once
#include <Arduino.h>
#include <SPI.h>
#include "game.h"

namespace hardware {
struct Pad { int x,y; };
struct Calibration {
    int l=3830, r=280, t=245, b=3770, swap=1;
    bool valid() const;
    Pad toScreen(Pad raw,bool flipped) const;
    bool learn(Pad points[3],bool flipped);
};
class Panel {
    SPIClass lcd{HSPI};
    SPIClass pen{VSPI};
    static constexpr int CS=15, DC=2, BL=21, PEN_CS=33, IRQ=36;
    alignas(4) uint16_t band[flat::W*flat::Band];
    uint32_t hashes[flat::H/flat::Band][flat::W/16]={};
    bool full=true;
    static constexpr uint32_t writeHz=40000000, readHz=2000000;
    void begin(uint32_t hz=writeHz);
    void end();
    void command(uint8_t cmd);
    void send(uint8_t cmd,int value=-1);
    uint8_t reg(uint8_t cmd,int index=0);
    void window(int x,int y,int width,int height);
    void update(int top);
    int sample(uint8_t cmd);
public:
    bool flipped=false;
    void init(bool flip);
    void orient(bool flip);
    SPIClass& cardBus();
    void resumeTouch();
    bool touch(Pad &where);
    void draw(int calibration=-1,const char *prompt=nullptr);
    void report();
    void test();
    void light(bool on) { digitalWrite(BL,on?HIGH:LOW); }
};
}
