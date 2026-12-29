#include "../main/rc_usb_protocol.h"
#include <assert.h>
#include <stdio.h>
#include <string>
RcUsbOp parse(const std::string& s) {
 char buf[RC_USB_LINE_MAX+8];memset(buf,0,sizeof(buf));
 if(s.size()>=sizeof(buf))return RcUsbOp::Invalid;
 memcpy(buf,s.c_str(),s.size());return rcUsbParse(buf).op;
}
int main(){
 const std::string n="0123456789abcdef",lock="fedcba9876543210",code="ZRC2.B."+std::string(86,'A');
 assert(parse("ZRCUSB1 INFO "+n)==RcUsbOp::Info);
 assert(parse("ZRCUSB1 BEGIN "+n+" "+lock)==RcUsbOp::Begin);
 assert(parse("ZRCUSB1 END "+n+" "+lock)==RcUsbOp::End);
 assert(parse("ZRCUSB1 WRITE "+n+" "+lock+" B B4A64A77A275 "+code)==RcUsbOp::Write);
 assert(parse("ZRCUSB1 WRITE "+n+" "+lock+" T B4A64A77A275 "+std::string(86,'A'))==RcUsbOp::Write);
 assert(parse("ZRCUSB1 ERASE "+n)==RcUsbOp::Invalid);
 assert(parse("ZRCUSB1 INFO "+n+" extra")==RcUsbOp::Invalid);
 assert(parse("ZRCUSB1 INFO "+n+" ")==RcUsbOp::Invalid);
 assert(parse("ZRCUSB1  INFO "+n)==RcUsbOp::Invalid);
 assert(parse("ZRCUSB1 BEGIN "+n+" invalid")==RcUsbOp::Invalid);
 assert(parse("ZRCUSB1 WRITE "+n+" "+lock+" X B4A64A77A275 "+code)==RcUsbOp::Invalid);
 assert(parse("ZRCUSB1 WRITE "+n+" "+lock+" B b4a64a77a275 "+code)==RcUsbOp::Invalid);
 assert(parse("ZRCUSB1 WRITE "+n+" "+lock+" B B4A64A77A275 "+std::string(111,'A'))==RcUsbOp::Invalid);
 assert(parse("ZRCUSB1 WRITE "+n+" "+lock+" B B4A64A77A275 "+std::string(86,'!'))==RcUsbOp::Invalid);
 assert(parse("ZRCUSB1 INFO "+std::string(251,'a'))==RcUsbOp::Invalid);
 puts("PASS: USB protocol valid frames, malformed frames, bounds, nonce, product, MAC and forbidden operations");
}
