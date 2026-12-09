#pragma once
#include <stdint.h>
enum Mood : uint8_t { NORMAL, HAPPY, ANGRY, TIRED, SURPRISED, SLEEP, LOVE, DIZZY, BORED, CURIOUS, WINK, YAWN, SQUINT, JOY };
enum IdleStage : uint8_t { ACTIVE, CALM, BORED_STAGE, TIRED_STAGE, SLEEP_STAGE };
inline IdleStage idleStage(uint32_t elapsed) {
  if(elapsed >= 600000UL) return SLEEP_STAGE;
  if(elapsed >= 300000UL) return TIRED_STAGE;
  if(elapsed >= 120000UL) return BORED_STAGE;
  if(elapsed >= 30000UL) return CALM;
  return ACTIVE;
}
struct TapSequence {
  uint32_t first=0,last=0;
  uint8_t count=0;
  void clear(){count=0;}
  uint8_t press(uint32_t now){
    if(!count || now-last>1400UL || now-first>12000UL){count=0;first=now;}
    last=now;
    if(count<255) ++count;
    return count;
  }
};
inline Mood tapMood(uint8_t count) {
  return count>=10?DIZZY:count>=4?ANGRY:count==2?SURPRISED:HAPPY;
}
inline bool canLove(uint8_t count){return count<4;}
