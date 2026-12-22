// Uno serial simulator only. No transducer outputs. Send LF-terminated lines.
#include <stdlib.h>
#include <string.h>
char input[48];
byte used=0;
bool overflowed=false;
int tier=1, ticks=0, pot=0, duration=10;
float temp=25, rh=50, nextT=25, nextH=50, volts=12, mass=1;
unsigned long started, lastSensor, lastReport;
enum Mode {MANUAL,REMOTE,MERGE,STIR,DONE};
Mode state=MANUAL;
float spacing(){return (331.3f+.606f*temp+.0124f*rh)/80;}
float rail(){return int(volts*1023/25+.5)*25.0f/1023;}
const char* verdict(){
  if(rail()<10) return "LOW FORCE";
  if(mass>(tier==1?3:12)) return "OVERWEIGHT";
  return "STABLE";
}
void manual(){state=MANUAL;ticks=pot;}
bool command(char *s){
  if(!strcmp(s,"STOP")){manual();return true;}
  char *p=strchr(s,':');
  if(!p)return false;
  *p++=0;
  char *end;
  double x=strtod(p,&end);
  if(end==p||*end||!isfinite(x))return false;
  if(!strcmp(s,"SET_PHASE")&&x>=0&&x<=360){ticks=int(x/.9+.5);state=REMOTE;}
  else if(!strcmp(s,"SET_MASS")&&x>0&&x<=999) mass=x;
  else if(!strcmp(s,"SIM_STAGE")&&(x==1||x==2)){tier=int(x);manual();}
  else if(!strcmp(s,"SIM_T")&&x>=15&&x<=35) nextT=x;
  else if(!strcmp(s,"SIM_H")&&x>=0&&x<=100) nextH=x;
  else if(!strcmp(s,"SIM_V")&&x>=0&&x<=12) volts=x;
  else if(!strcmp(s,"SIM_POT")&&x>=0&&x<=360){pot=int(x/.9+.5);manual();}
  else if(!strcmp(s,"AUTO_MIX")&&tier==2&&x>=1&&x<=120&&int(x)==x&&verdict()[0]=='S'){
    duration=int(x);started=millis();state=MERGE;ticks=0;
  }else return false;
  return true;
}
void setup(){Serial.begin(115200);}
void loop(){
  while(Serial.available()){
    char c=Serial.read();
    if(c=='\n'){
      input[used]=0;
      if(overflowed||!command(input))Serial.println("ERR");
      overflowed=false;used=0;
    }else if(c!='\r'){
      if(used<sizeof(input)-1)input[used++]=c;else overflowed=true;
    }
  }
  unsigned long now=millis(),dt=now-started;
  if(now-lastSensor>=2000){lastSensor=now;temp=nextT;rh=nextH;}
  if(state==MERGE||state==STIR){
    if(verdict()[0]!='S') manual();
    else if(dt<3000)ticks=(dt*200+1500)/3000;
    else if(dt<3000UL+duration*1000UL){
      state=STIR;ticks=200+round(60*sin((dt%1000)*.0062831853));
    }else{ticks=200;state=DONE;}
  }
  if(now-lastReport>=200){
    lastReport=now;
    Serial.print("T:");Serial.print(temp,1);Serial.print(",H:");Serial.print(rh,1);
    Serial.print(",V:");Serial.print(rail(),2);Serial.print(",P:");Serial.print(ticks*.9,1);
    Serial.print(",N:");Serial.print(spacing(),4);Serial.print(",M:");Serial.print(mass,3);
    Serial.print(",S:");Serial.println(verdict());
  }
}
