#pragma once
#include <Preferences.h>
#include <SdFat.h>
#include "panel.h"
#include "saves.h"

namespace saves {
struct Media {
    hardware::Panel& panel;
    Preferences& prefs;
    bool &nvs;
    bool readFlash(Record &r){
        if(!nvs)return false;
        size_t bytes=prefs.getBytesLength("pip32");
        return recordLength(bytes) &&
               prefs.getBytes("pip32",&r,bytes)==bytes && r.decode(bytes);
    }
    bool writeFlash(const Record &r){
        return nvs && prefs.putBytes("pip32",&r,sizeof(r))==sizeof(r);
    }
    SdFs sd;
    bool connect(){
        SPIClass& spi=panel.cardBus();
        delay(5);
        if(!sd.cardBegin(SdSpiConfig(5, SHARED_SPI | USER_SPI_BEGIN,SD_SCK_MHZ(4),&spi))){
            Serial.printf("SD card not responding, code=%02x data=%02x\n",sd.sdErrorCode(),sd.sdErrorData());
            unmount();return false;
        }
        uint32_t mb=sd.card()->sectorCount()/2048;
        if(!sd.volumeBegin()){
            Serial.printf("SD card %lu MiB, volume not recognised, code=%02x data=%02x\n",
                (unsigned long)mb,sd.sdErrorCode(),sd.sdErrorData());
            unmount();return false;
        }
        Serial.printf("SD card %lu MiB, filesystem=%s\n",(unsigned long)mb,
            sd.fatType()==64?"exFAT":sd.fatType()==32?"FAT32":sd.fatType()==16?"FAT16":"FAT");
        return true;
    }
    bool mount(){
        // Never format a missing, unrecognised or damaged filesystem.
        if(!connect())return false;
        if(sd.exists("/WLIGHT") || sd.mkdir("/WLIGHT"))return true;
        Serial.println("SD save directory unavailable");
        unmount();return false;
    }
    void unmount(){sd.end();panel.resumeTouch();}
    const char *path(int n) const {return n?"/WLIGHT/PIP-B.SAV":"/WLIGHT/PIP-A.SAV";}
    ReadResult readCard(int n,Record& r){
        const char* file=path(n);
        if(!sd.exists(file))return Missing;
        FsFile f;
        if(!f.open(&sd,file,O_RDONLY))return Occupied;
        if(f.isDir()){f.close();return Occupied;}
        uint64_t length=f.fileSize();
        int count=f.read(&r,sizeof(r));
        f.close();
        if(!length)return Missing;
        if(count<4 || r.tag!=magic || length>sizeof(r))return Occupied;
        if(!recordLength(unsigned(length)))return Missing;
        if(count!=int(length))return Occupied;
        return r.decode(count)?Present:Missing;
    }
    bool writeCard(int n,const Record& r){
        FsFile f;
        if(!f.open(&sd,path(n),O_WRONLY|O_CREAT|O_TRUNC)){
            Serial.println("SD save file unavailable");return false;
        }
        bool ok=f.write(&r,sizeof(r))==sizeof(r) && f.sync() && !f.getWriteError();
        ok=f.close()&&ok;
        if(!ok)Serial.println("SD write or sync failed");
        return ok;
    }
};
}
