#include "../main/rc_ota_format.h"
#include <assert.h>
#include <stdio.h>
void put32(uint8_t *p,uint32_t n){p[0]=n>>24;p[1]=n>>16;p[2]=n>>8;p[3]=n;}
int main(){
 uint8_t h[RC_HEADER_LEN]={};memcpy(h,"ZRCOTA1\n",8);h[8]='B';put32(h+12,2000001);put32(h+16,512);
 uint32_t seq=0,n=0;
 assert(rcVersionSequence("2.0.1")==2000001);assert(!rcVersionSequence("2.01.0"));assert(!rcVersionSequence("2.0.1000"));assert(!rcVersionSequence("v2.0.0"));
 assert(rcHeaderValid(h,'B',2000000,seq,n)&&seq==2000001&&n==512);
 assert(!rcHeaderValid(h,'T',2000000,seq,n));assert(!rcHeaderValid(h,'B',2000001,seq,n));assert(!rcHeaderValid(h,'B',0,seq,n));
 put32(h+16,RC_MAX_IMAGE+1);assert(!rcHeaderValid(h,'B',2000000,seq,n));
 put32(h+16,512);h[9]=1;assert(!rcHeaderValid(h,'B',2000000,seq,n));h[9]=0;
 uint8_t app[112]={};app[0]=0xe9;app[32]=0x32;app[33]=0x54;app[34]=0xcd;app[35]=0xab;
 memcpy(app+48,"2.0.1",6);memcpy(app+80,"RC_Bus",7);
 assert(rcImagePrefixValid(app,"RC_Bus",2000001));assert(!rcImagePrefixValid(app,"rc_dumptruck",2000001));assert(!rcImagePrefixValid(app,"RC_Bus",2000002));
 puts("PASS: header, image identity, semver, product, size and downgrade rejection");
}
