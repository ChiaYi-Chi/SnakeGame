#include <stdio.h>
#include <assert.h>
#include "game_manager.h"
using namespace SnakeGame;
static void fin(GameManager& g){ if(g.getState()==STATE_NAMEENTRY) g.nameConfirm(); }
// steer the snake onto the active item with simple greedy moves (invincible on)
static bool reachItem(GameManager& g){
  for(int t=0;t<400;t++){
    const Item* it=g.getActiveItem(); if(!it) return false;
    position h=g.getSnake().getBody(0), f=it->getPosition();
    Direction cur=g.getSnake().getDirection(), want;
    if(f.X>h.X) want=DIR_RIGHT; else if(f.X<h.X) want=DIR_LEFT; else if(f.Y>h.Y) want=DIR_DOWN; else want=DIR_UP;
    bool opp=(want==DIR_LEFT&&cur==DIR_RIGHT)||(want==DIR_RIGHT&&cur==DIR_LEFT)||(want==DIR_UP&&cur==DIR_DOWN)||(want==DIR_DOWN&&cur==DIR_UP);
    if(opp) want=(cur==DIR_LEFT||cur==DIR_RIGHT)?DIR_DOWN:DIR_RIGHT;
    g.changeDirection(want); g.update();
    if(g.getLastItemMsgMs()>0 && !g.getActiveItem()) return true;
  }
  return false;
}
int main(){
  GameManager g; while(g.getMenuIndex()!=MODE_CLASSIC) g.menuMove(1);
  g.start(); g.start(); g.cheatToggleInvincible();
  assert(g.getActiveItem()==NULL && g.getTimerInterval()==140);
  // B cycles through the 4 kinds
  ItemType order[4]={ITEM_GOLDEN,ITEM_SLOW,ITEM_SHRINK,ITEM_POISON};
  for(int k=0;k<4;k++){ g.cheatSpawnItem(); assert(g.getActiveItem() && g.getActiveItem()->getType()==order[k]); }
  // --- Golden: +30, +1 length
  g.cheatSpawnItem(); assert(g.getActiveItem()->getType()==ITEM_GOLDEN);
  int s0=g.getScore(), L0=g.getSnake().getLength();
  assert(reachItem(g)); g.update();
  printf("golden: score %d->%d len %d->%d\n", s0,g.getScore(),L0,g.getSnake().getLength());
  assert(g.getScore()==s0+30 || g.getScore()==s0+40); // +10 if a normal food was eaten on the way
  // --- Speed Down: +5, interval +40 for 5 s
  g.cheatSpawnItem(); assert(g.getActiveItem()->getType()==ITEM_SLOW);
  assert(reachItem(g));
  int base=g.getTimerInterval()-40; assert(g.getSpeedEffect().timeLeftMs==5000);
  g.tickClock(4900); assert(g.getTimerInterval()==base+40);
  g.tickClock(200); assert(g.getTimerInterval()==base && g.getSpeedEffect().timeLeftMs==0);
  printf("speed down ok (interval %d -> %d)\n", base+40, base);
  // --- Shrink: length -3 min 3
  g.cheatGrow(10); for(int i=0;i<10;i++) g.update(); int L1=g.getSnake().getLength();
  g.cheatSpawnItem(); assert(g.getActiveItem()->getType()==ITEM_SHRINK);
  assert(reachItem(g)); printf("shrink: %d -> %d\n", L1, g.getSnake().getLength());
  assert(g.getSnake().getLength()==L1-3 || g.getSnake().getLength()==L1-2);
  // --- Poison: -10, faster 5 s, +3 length
  int sc=g.getScore(); int b2=g.getTimerInterval();
  g.cheatSpawnItem(); assert(g.getActiveItem()->getType()==ITEM_POISON);
  assert(reachItem(g));
  printf("poison: score %d->%d interval %d->%d\n", sc, g.getScore(), b2, g.getTimerInterval());
  assert(g.getTimerInterval()<b2);
  // shrink floor at 3
  g.newGame(); g.start();
  g.cheatSpawnItem(); g.cheatSpawnItem(); g.cheatSpawnItem(); // golden(5th),slow,shrink ... ensure shrink
  while(g.getActiveItem()->getType()!=ITEM_SHRINK) g.cheatSpawnItem();
  assert(reachItem(g)); g.update(); assert(g.getSnake().getLength()>=3);
  // poison never makes score negative
  g.newGame(); g.start(); while(!g.getActiveItem()||g.getActiveItem()->getType()!=ITEM_POISON) g.cheatSpawnItem();
  if(reachItem(g)) assert(g.getScore()>=0);
  // item expires after 6 s; next random item appears after 6-10 s
  g.newGame(); g.start(); g.cheatSpawnItem(); assert(g.getActiveItem());
  g.tickClock(5900); assert(g.getActiveItem()); g.tickClock(200); assert(!g.getActiveItem());
  g.tickClock(5900); assert(!g.getActiveItem()); g.tickClock(4200); assert(g.getActiveItem());
  // nothing counts while paused
  g.togglePause(); int life=g.getActiveItem()->getLifeMs(); g.tickClock(3000); assert(g.getActiveItem()->getLifeMs()==life); g.togglePause();
  // random spawn distribution
  int cnt[4]={0}; for(int i=0;i<4000;i++){ g.newGame(); g.start(); g.tickClock(6001); cnt[g.getActiveItem()->getType()]++; }
  printf("random items: golden %d slow %d shrink %d poison %d\n",cnt[0],cnt[1],cnt[2],cnt[3]);
  // items never overlap snake / food / walls at spawn (level mode)
  g.backToMenu(); while(g.getMenuIndex()!=MODE_LEVEL) g.menuMove(1); g.start();
  for(int s=0;s<STAGE_COUNT;s++){
    g.start();
    for(int k=0;k<300;k++){ g.cheatSpawnItem(); const Item* it=g.getActiveItem(); position p=it->getPosition();
      assert(!g.getSnake().IsOnBody(p) && !g.getFood().IsHit(p));
      for(int o=0;o<g.getObstacleCount();o++) assert(!g.getObstacle(o).IsHit(p)); }
    g.cheatSkip(); if(g.getState()==STATE_STAGECLEAR) g.start();
  }
  printf("objects alive: %d\n", GameObject::getObjectCount());
  printf("ALL OK\n");
}
