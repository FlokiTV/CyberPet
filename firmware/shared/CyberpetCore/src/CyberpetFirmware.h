#pragma once
#include <Arduino.h>
#ifndef CYBERPET_DEV
#error Defina CYBERPET_DEV como 0 ou 1 no sketch.
#endif
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <CapacitiveSensor.h>
#include "Behavior.h"

Adafruit_SSD1306 oled(128,32,&Wire,-1);
CapacitiveSensor sensor(4,5);
Mood mood=NORMAL;
IdleStage stage=ACTIVE;
TapSequence taps;
bool ready=false, blinking=false;
#if CYBERPET_DEV
bool automatic=true, debugTouch=false;
#endif
bool calibrated=false, candidate=false, touched=false, held=false, wakePending=false, waking=false, releaseSeen=false;
uint8_t happiness=50;
uint32_t nextFrame,nextBlink,blinkStart,nextLook,nextMood,retryAt;
uint32_t nextSample,calEnd,edgeAt,pressAt,releaseAt,reactionEnd,lastInteraction,lastDecay,moodSince;
bool reactionActive=false;
long base=0,noise=0,filtered=0;
#if CYBERPET_DEV
uint32_t sampleAt;
bool sampleFresh=false;
long rawValue=0;
#endif
int16_t x=0,y=0,tx=0,ty=0;
bool due(uint32_t now,uint32_t at){return (int32_t)(now-at)>=0;}
void setMood(Mood m,uint32_t now){
  mood=m;moodSince=now;tx=ty=0;
  nextMood=now+random(5000,12000);
  if(m==SLEEP || m==DIZZY || m==LOVE || m==WINK) blinking=false;
}
void resetTouch(uint32_t now){
  calEnd=now+2200;nextSample=now;base=0;noise=0;filtered=0;
#if CYBERPET_DEV
  rawValue=0;
#endif
  calibrated=false;candidate=false;touched=false;held=false;wakePending=false;waking=false;releaseSeen=false;
  edgeAt=now;releaseAt=now;taps.clear();reactionEnd=now;reactionActive=false;
  lastInteraction=lastDecay=now;stage=ACTIVE;
}
long threshold(){return max(10L,max(base/5,noise*5+4));}
void updateTouch(uint32_t now){
  if(!due(now,nextSample))return;
  nextSample=now+12;
  long raw=sensor.capacitiveSensorRaw(8);
  #if CYBERPET_DEV
  sampleAt=now;sampleFresh=true;rawValue=raw;
  #endif
  if(raw<0){candidate=touched;edgeAt=now;return;}
  if(!calibrated){
    if(!base){base=max(1L,raw);filtered=raw;}
    else {base=(base*7+raw+4)/8;filtered=raw;}
    noise=(noise*7+abs(raw-base)+4)/8;
    if(due(now,calEnd)){calibrated=true;edgeAt=now;}
    return;
  }
  // Mild filtering, separate press/release thresholds, stable edges.
  long high=threshold();
  filtered=(raw-base<=max(4L,high/2))?raw:(filtered+raw+1)/2;
  long delta=filtered-base;
  bool c=delta>(touched?max(4L,high/2):high);
  if(c!=candidate){candidate=c;edgeAt=now;}
  if(candidate!=touched && now-edgeAt>=(candidate?18UL:25UL)){
    touched=candidate;
    if(touched){
      bool wasSleeping=(mood==SLEEP);
      bool newPress=true;
      held=false;pressAt=now;lastInteraction=lastDecay=now;stage=ACTIVE;reactionActive=true;
      if(newPress){
        uint8_t n=taps.press(now);
        Mood m=tapMood(n);
        if(n>=4) happiness=happiness>8?happiness-8:0;
        else happiness=min(100,happiness+8);
        wakePending=wasSleeping && n<4;
        waking=wakePending;
        setMood(wakePending?TIRED:m,now);
        blinking=false;reactionEnd=now+(n>=10?5000UL:n>=4?3200UL:1500UL);
      }
    }else{
      releaseSeen=true;releaseAt=now;lastInteraction=lastDecay=now;
      uint32_t duration=mood==DIZZY?5000UL:mood==ANGRY?3200UL:held?2200UL:1500UL;
      reactionEnd=now+duration;nextMood=reactionEnd;
    }
  }
  if(wakePending && now-moodSince>=950){
    wakePending=false;waking=false;setMood(HAPPY,now);
    reactionEnd=now+1800;nextMood=reactionEnd;nextBlink=now+2000;
  }
  if(touched && candidate && !held && !wakePending && now-pressAt>=1200){
    held=true;
    if(taps.count==1 && canLove(taps.count)){
      happiness=min(100,happiness+12);setMood(LOVE,now);
    }
  }
  if(!touched && !candidate && due(now,reactionEnd) && abs(delta)<high/2){
    base=(base*31+filtered+16)/32;
    noise=(noise*15+abs(delta)+8)/16;
  }
}
bool connectDisplay(){
  for(uint8_t a=0x3C;a<=0x3D;a++){
    Wire.beginTransmission(a);
    if(Wire.endTransmission()==0 && oled.begin(SSD1306_SWITCHCAPVCC,a,true,false)){
      oled.clearDisplay();oled.display();return true;
    }
  }
  return false;
}
void thickLine(int a,int b,int c,int d){
  oled.drawLine(a,b,c,d,SSD1306_WHITE);
  oled.drawLine(a,b+1,c,d+1,SSD1306_WHITE);
}
void spiral(int cx,int cy,uint8_t phase){
  const int8_t px[]={0,4,4,-4,-4,8,8,-8,-8,12,12,-12};
  const int8_t py[]={0,0,4,4,-4,-4,8,8,-8,-8,12,12};
  int ox=cx,oy=cy;
  for(uint8_t i=1;i<12;i++){
    int a=px[i],b=py[i],u,v;
    switch(phase&3){case 1:u=-b;v=a;break;case 2:u=-a;v=-b;break;case 3:u=b;v=-a;break;default:u=a;v=b;}
    thickLine(ox,oy,cx+u,cy+v);ox=cx+u;oy=cy+v;
  }
}
void closedEye(int cx,int cy,bool happy,int openness){
  for(int i=-12;i<=12;i++){
    int yy=cy+(happy?-5+(i*i)/24:5-(i*i)/24)*openness/100;
    oled.fillCircle(cx+i,yy,2,SSD1306_WHITE);
  }
}
void drawEye(int cx,int cy,bool right,int blink,uint32_t now){
  uint32_t age=now-moodSince;
  if(mood==DIZZY){spiral(cx,cy,(now/190)+(right?2:0));return;}
  if(mood==LOVE){
    int r=6+((now/280)%2);
    oled.fillCircle(cx-r,cy-4,r,SSD1306_WHITE);
    oled.fillCircle(cx+r,cy-4,r,SSD1306_WHITE);
    oled.fillTriangle(cx-2*r,cy-3,cx+2*r,cy-3,cx,cy+12,SSD1306_WHITE);return;
  }
  if(mood==SLEEP){closedEye(cx,cy+2,false,100);return;}
  if(mood==YAWN){closedEye(cx,cy,true,100);return;}
  if(mood==WINK && right){closedEye(cx,cy,true,100);return;}
  if(mood==HAPPY){closedEye(cx,cy,true,blink);return;}
  int w=29,h=24;
  if(mood==TIRED) h=waking?min(24,3+(int)(age/45)):10;
  if(mood==BORED){h=13;cy+=4;}
  if(mood==SURPRISED){w=22;h=28;}
  if(mood==CURIOUS){w=right?24:29;h=right?28:18;}
  if(mood==SQUINT){h=right?9:19;}
  if(mood==JOY){w=27;h=25;}
  h=max(2,h*blink/100);
  int l=cx-w/2,t=cy-h/2;
  oled.fillRoundRect(l,t,w,h,min(7,h/2),SSD1306_WHITE);
  if(mood==ANGRY && h>12){
    if(right)oled.fillTriangle(l,t,l+w,t,l,t+10,SSD1306_BLACK);
    else oled.fillTriangle(l,t,l+w,t,l+w,t+10,SSD1306_BLACK);
  }
  if(mood==JOY && h>15){oled.fillCircle(cx+3,cy-3,4,SSD1306_BLACK);}
}
void drawZ(int x0,int y0,int s){
  oled.drawFastHLine(x0,y0,s,SSD1306_WHITE);
  oled.drawLine(x0+s-1,y0,x0,y0+s-1,SSD1306_WHITE);
  oled.drawFastHLine(x0,y0+s-1,s,SSD1306_WHITE);
}
void sleepZ(uint32_t now){
  uint8_t p=(now/220)%9;
  for(uint8_t i=0;i<3;i++){
    uint8_t k=(p+i*3)%9;
    drawZ(96+k*2,18-k*2,3+k/2);
  }
}
void idleUpdate(uint32_t now){
  #if CYBERPET_DEV
  if(!automatic)return;
  #endif
  if(touched || !due(now,reactionEnd))return;
  waking=false;
  if(reactionActive){reactionActive=false;setMood(NORMAL,now);nextBlink=now+random(1800,3500);blinking=false;}
  IdleStage next=idleStage(now-lastInteraction);
  if(now-lastDecay>=60000UL){
    lastDecay=now;happiness=happiness>5?happiness-5:0;
  }
  bool changed=stage!=next;
  stage=next;
  if(stage==SLEEP_STAGE){if(mood!=SLEEP)setMood(SLEEP,now);return;}
  if(!changed && !due(now,nextMood))return;
  uint8_t r=random(100);
  Mood m=NORMAL;
  switch(stage){
    case ACTIVE: m=r<15?HAPPY:r<30?JOY:r<75?NORMAL:r<90?CURIOUS:WINK;break;
    case CALM: m=r<50?NORMAL:r<80?CURIOUS:r<92?SQUINT:WINK;break;
    case BORED_STAGE: m=r<65?BORED:r<85?SQUINT:CURIOUS;break;
    case TIRED_STAGE: m=r<75?TIRED:YAWN;break;
    default:break;
  }
  if(changed && stage==BORED_STAGE)m=BORED;
  if(changed && stage==TIRED_STAGE)m=TIRED;
  setMood(m,now);
  if(m==WINK || m==YAWN)nextMood=now+1100;
  else if(m==HAPPY || m==JOY)nextMood=now+1800;
  else nextMood=now+random(6000,15000);
}
void setup(){
  #if CYBERPET_DEV
  Serial.begin(115200);
  #endif
  Wire.begin();
  digitalWrite(SDA,LOW);digitalWrite(SCL,LOW);Wire.setClock(100000);
  #if defined(WIRE_HAS_TIMEOUT)
    Wire.setWireTimeout(25000,true);
  #endif
  randomSeed(micros()^analogRead(A0));
  sensor.set_CS_Timeout_Millis(8);
  uint32_t now=millis();resetTouch(now);ready=connectDisplay();
  retryAt=now+2000;nextFrame=now;nextLook=now+1400;nextBlink=now+2300;nextMood=now+5000;moodSince=now;
}
#if CYBERPET_DEV
void report(){
  Serial.print(sampleAt);Serial.print(',');
  Serial.print(rawValue);Serial.print(',');
  Serial.print(filtered);Serial.print(',');
  Serial.print(base);Serial.print(',');
  Serial.print(threshold());Serial.print(',');
  Serial.print(candidate);Serial.print(',');
  Serial.print(touched);Serial.print(',');
  Serial.print(taps.count);Serial.print(',');
  Serial.print((uint8_t)mood);Serial.print(',');
  Serial.print((uint8_t)stage);Serial.print(',');
  Serial.println(calibrated);
}
#endif
void loop(){
  uint32_t now=millis();
  #if CYBERPET_DEV
  while(Serial.available()){
    char c=Serial.read();
    if(c>='0'&&c<='9'){automatic=false;setMood((Mood)(c-'0'),now);}
    else if(c>='A'&&c<='D'){automatic=false;setMood((Mood)(10+c-'A'),now);}
    else if(c=='a'){automatic=true;lastInteraction=now;stage=ACTIVE;reactionEnd=now;reactionActive=false;wakePending=waking=false;setMood(NORMAL,now);}
    else if(c=='s'){automatic=true;lastInteraction=now-600000UL;lastDecay=now;stage=SLEEP_STAGE;reactionEnd=now;reactionActive=false;wakePending=waking=false;taps.clear();setMood(SLEEP,now);}
    else if(c=='t'){debugTouch=!debugTouch;}
    else if(c=='T'){debugTouch=true;}
    else if(c=='q'){debugTouch=false;}
    else if(c=='r'){resetTouch(now);}
    else if(c=='?'){report();}
  }
  sampleFresh=false;
  #endif
  updateTouch(now);
  #if CYBERPET_DEV
  if(debugTouch && sampleFresh && Serial && Serial.availableForWrite()>=56)report();
  #endif
  if(!ready){if(due(now,retryAt)){ready=connectDisplay();retryAt=now+2000;}return;}
  idleUpdate(now);
  bool reacting=touched||!due(now,reactionEnd);
  if(due(now,nextLook)){
    bool still=reacting||mood==SLEEP||mood==DIZZY||mood==YAWN;
    tx=still?0:random(-12,13)*16;ty=still?0:random(-2,3)*16;
    nextLook=now+random(1400,3600);
  }
  if(waking||mood==SLEEP||mood==DIZZY||mood==LOVE||mood==WINK||mood==YAWN)blinking=false;
  else if(!blinking&&due(now,nextBlink)){blinking=true;blinkStart=now;}
  int blink=100;
  if(blinking){
    uint32_t a=now-blinkStart;
    if(a<75)blink=100-a*98/75;
    else if(a<115)blink=2;
    else if(a<205)blink=2+(a-115)*98/90;
    else{blinking=false;nextBlink=now+random(1800,5500);}
  }
  if(!due(now,nextFrame))return;
  nextFrame=now+60;x+=(tx-x)/4;y+=(ty-y)/4;
  oled.clearDisplay();
  int lx=mood==SLEEP?31:40+x/16,rx=mood==SLEEP?79:88+x/16;
  drawEye(lx,16+y/16,false,blink,now);drawEye(rx,16+y/16,true,blink,now);
  if(mood==SLEEP)sleepZ(now);
  if(mood==YAWN)oled.drawCircle(64,25,4,SSD1306_WHITE);
  oled.display();
}
