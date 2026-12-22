#include <math.h>
#include <cassert>
#include <iostream>
using byte=unsigned char;
unsigned long clockMs;
unsigned long millis(){return clockMs;}
struct Port{
 void begin(int){}
 int available(){return 0;}
 char read(){return 0;}
 template<class T>void print(T x,int=0){std::cout<<x;}
 void println(const char*s){std::cout<<s<<"\n";}
} Serial;
#include "Mixer/Mixer.ino"
bool send(const char*s){char b[48];return command(strcpy(b,s));}
int main(){
 setup();assert(fabs(spacing()-4.338375)<.00001);
 assert(!send("AUTO_MIX:10"));assert(send("SIM_STAGE:2"));assert(send("AUTO_MIX:10"));
 clockMs=1500;loop();assert(ticks==100);clockMs=3250;loop();assert(state==STIR&&ticks==260);
 clockMs=13000;loop();assert(state==DONE);assert(send("STOP"));assert(state==MANUAL);
 assert(send("SET_PHASE:360")&&ticks==400);assert(!send("SET_PHASE:361"));
 assert(send("SET_MASS:13")&&!send("AUTO_MIX:1"));assert(send("SET_MASS:2")&&send("AUTO_MIX:1"));
 assert(send("SIM_V:8"));loop();assert(state==MANUAL);
}
