#pragma once
#include <stddef.h>
#include <stdint.h>
#include <string.h>

// USB-only ASCII protocol. Commands are bounded, exact and newline terminated.
// Fresh request nonce for correlation; a separate temporary service token locks
// motion during provisioning. No command contains a private signing key.
constexpr size_t RC_USB_LINE_MAX = 240;
enum class RcUsbOp { Invalid, Info, Begin, Write, End };
struct RcUsbCommand {
  RcUsbOp op=RcUsbOp::Invalid;
  const char *nonce=nullptr,*session=nullptr,*product=nullptr,*mac=nullptr,*code=nullptr;
};
inline bool rcUsbHex(const char* s,size_t len,bool uppercase=false) {
  if(!s||strlen(s)!=len)return false;
  for(size_t i=0;i<len;i++) {
    char c=s[i];
    if(!((c>='0'&&c<='9')||(c>='A'&&c<='F')||(!uppercase&&c>='a'&&c<='f')))return false;
  }
  return true;
}
inline bool rcUsbLicenseToken(const char *s) {
  if(!s||strlen(s)<86||strlen(s)>110)return false;
  for(const char *p=s;*p;p++) {
    char c=*p;
    if(!((c>='A'&&c<='Z')||(c>='a'&&c<='z')||(c>='0'&&c<='9')||c=='+'||c=='/'||c=='='||c=='.'))return false;
  }
  return true;
}
inline RcUsbCommand rcUsbParse(char *line) {
  RcUsbCommand c;
  if(!line||strlen(line)>=RC_USB_LINE_MAX)return c;
  char *v[8];size_t n=0;char *p=line;
  while(*p) {
    if(n==8||*p==' ')return c;
    v[n++]=p;
    while(*p&&*p!=' ')++p;
    if(*p){*p++=0;if(!*p)return c;}
  }
  if(n<3||strcmp(v[0],"ZRCUSB1")||!rcUsbHex(v[2],16))return c;
  c.nonce=v[2];
  if(n==3&&!strcmp(v[1],"INFO"))c.op=RcUsbOp::Info;
  else if(n==4&&rcUsbHex(v[3],16)) {
    c.session=v[3];
    if(!strcmp(v[1],"BEGIN"))c.op=RcUsbOp::Begin;
    else if(!strcmp(v[1],"END"))c.op=RcUsbOp::End;
  } else if(n==7&&!strcmp(v[1],"WRITE")&&rcUsbHex(v[3],16)&&
            (strcmp(v[4],"B")==0||strcmp(v[4],"T")==0)&&
            rcUsbHex(v[5],12,true)&&rcUsbLicenseToken(v[6])) {
    c.op=RcUsbOp::Write;c.session=v[3];c.product=v[4];c.mac=v[5];c.code=v[6];
  }
  return c;
}
