#pragma once
#include <stdint.h>
#include <stddef.h>
#include <string.h>

// Wire protocol: fixed 52-byte signed header, 64-byte ECDSA P-256 raw
// signature (r || s), then exactly imageSize bytes of an ESP32 app image.
constexpr size_t RC_HEADER_LEN = 52;
constexpr size_t RC_PACKAGE_PREFIX = 116;
constexpr uint32_t RC_MAX_IMAGE = 0x1F0000;
inline uint32_t rcBe32(const uint8_t* b) {
  return (uint32_t(b[0])<<24)|(uint32_t(b[1])<<16)|(uint32_t(b[2])<<8)|uint32_t(b[3]);
}
inline uint32_t rcVersionSequence(const char* v) {
  uint32_t out=0;
  for (int i=0;i<3;i++) {
    if (*v<'0'||*v>'9') return 0;
    if (*v=='0' && v[1]>='0' && v[1]<='9') return 0;
    uint32_t x=0; int digits=0;
    while (*v>='0'&&*v<='9') { if (++digits>3) return 0; x=x*10+(*v++-'0'); }
    out=out*1000+x;
    if (i<2) { if (*v++!='.') return 0; }
    else if (*v) return 0;
  }
  return out;
}
inline bool rcHeaderValid(const uint8_t* h,char product,uint32_t installed,uint32_t& seq,uint32_t& imageSize) {
  if (memcmp(h,"ZRCOTA1\n",8)||h[8]!=product||h[9]||h[10]||h[11]) return false;
  seq=rcBe32(h+12); imageSize=rcBe32(h+16);
  return installed>=2000000 && seq>installed && seq<=999999999 && imageSize>=256 && imageSize<=RC_MAX_IMAGE;
}
inline bool rcImagePrefixValid(const uint8_t* p,const char* project,uint32_t seq) {
  if(p[0]!=0xE9||p[12]||p[13]||p[32]!=0x32||p[33]!=0x54||p[34]!=0xCD||p[35]!=0xAB) return false;
  char version[33],name[33];
  memcpy(version,p+48,32);version[32]=0;memcpy(name,p+80,32);name[32]=0;
  return memchr(p+48,0,32)&&memchr(p+80,0,32)&&strcmp(name,project)==0&&rcVersionSequence(version)==seq;
}
