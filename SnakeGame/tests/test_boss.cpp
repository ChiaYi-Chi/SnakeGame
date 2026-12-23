#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "game_manager.h"
using namespace SnakeGame;
static void fin(GameManager& g){ if(g.getState()==STATE_NAMEENTRY) g.nameConfirm(); }
static const int DX[4]={0,0,-1,1}, DY[4]={-1,1,0,0};
// player autopilot: BFS to food avoiding walls, own body, boss body
static int bfs(const GameManager& g){
  position h=g.getSnake().getBody(0), f=g.getFood().getPosition();
  static int prev[GRID_H][GRID_W]; memset(prev,-1,sizeof prev);
  static int qx[GRID_W*GRID_H],qy[GRID_W*GRID_H]; int qh=0,qt=0; qx[qt]=h.X;qy[qt++]=h.Y; prev[h.Y][h.X]=9;
  while(qh<qt){int x=qx[qh],y=qy[qh++];
    if(x==f.X&&y==f.Y){ while(true){int d=prev[y][x]; int px=x-DX[d],py=y-DY[d]; if(px==h.X&&py==h.Y) return d; x=px;y=py;} }
    for(int d=0;d<4;d++){position n; n.X=x+DX[d]; n.Y=y+DY[d];
      if(n.X<0||n.Y<0||n.X>=GRID_W||n.Y>=GRID_H||prev[n.Y][n.X]!=-1) continue;
      bool b=g.getSnake().IsOnBody(n); for(int o=0;o<g.getObstacleCount();o++) if(g.getObstacle(o).IsHit(n)) b=true;
      if(g.getBoss().IsEnable()&&g.getBoss().IsOnBody(n)) b=true;
      if(b) continue; prev[n.Y][n.X]=d; qx[qt]=n.X;qy[qt++]=n.Y;}}
  // no path: any safe move
  for(int d=0;d<4;d++){position n; n.X=h.X+DX[d]; n.Y=h.Y+DY[d];
    if(n.X<0||n.Y<0||n.X>=GRID_W||n.Y>=GRID_H) continue;
    bool b=g.getSnake().willHitSelf(n); for(int o=0;o<g.getObstacleCount();o++) if(g.getObstacle(o).IsHit(n)) b=true;
    if(g.getBoss().IsEnable()&&g.getBoss().IsOnBody(n)) b=true; if(!b) return d;}
  return -1;
}
static void checkInvariants(const GameManager& g){
  if(g.getState()!=STATE_RUNNING) return;
  const AISnake& b=g.getBoss(); if(!b.IsEnable()) return;
  for(int i=0;i<b.getLength();i++){ position p=b.getBody(i);
    assert(p.X>=0&&p.Y>=0&&p.X<GRID_W&&p.Y<GRID_H);
    for(int o=0;o<g.getObstacleCount();o++) assert(!g.getObstacle(o).IsHit(p));
    if(!g.IsInvincible()) assert(!g.getSnake().IsOnBody(p)); }
}
static void toBoss(GameManager& g, Difficulty d){
  g.backToMenu(); while(g.getMenuIndex()!=MODE_LEVEL) g.menuMove(1);
  while(g.getDifficulty()!=d) g.menuChangeDifficulty(g.getDifficulty()<d?1:-1);
  g.start(); for(int s=0;s<3;s++){ g.cheatSkip(); g.start(); }
}
int main(){
  GameManager g;
  assert(StageLibrary::getStageCount()==4);
  for(int s=0;s<3;s++) assert(!StageLibrary::HasBoss(s)); assert(StageLibrary::HasBoss(3));
  toBoss(g, DIFF_NORMAL);
  assert(g.getStageNumber()==4 && g.HasBoss() && g.getBoss().IsEnable() && g.getState()==STATE_READY);
  assert(g.getBoss().getBody(0).X==31 && g.getBoss().getBody(0).Y==5 && g.getBoss().getBody(1).X==32);
  // stun cheat + respawn after 3 s
  g.start(); g.cheatStunBoss(); assert(!g.getBoss().IsEnable() && g.getBossStunMs()==3000);
  g.tickClock(2900); assert(!g.getBoss().IsEnable()); g.tickClock(200); assert(g.getBoss().IsEnable());
  // boss alone (player invincible, circling in a tiny loop far away): boss must win the race
  for(int diff=0; diff<3; diff++){
    toBoss(g,(Difficulty)diff); g.start(); g.cheatToggleInvincible();
    Direction loop[4]={DIR_UP,DIR_RIGHT,DIR_DOWN,DIR_LEFT}; int stuns=0, ticks=0;
    bool wasEnabled=true;
    while(g.getLives()==3 && ticks<20000){
      g.changeDirection(loop[(ticks/1)%4]); g.update(); g.tickClock(g.getTimerInterval()); ticks++;
      if(wasEnabled && !g.getBoss().IsEnable()) stuns++; wasEnabled=g.getBoss().IsEnable();
      checkInvariants(g);
    }
    g.cheatToggleInvincible();
    printf("diff %d: boss won race in %d ticks, stunned %d times, reason=%d foodEaten=%d bossFood=%d\n",
      diff, ticks, stuns, g.getDeathReason(), g.getFoodEaten(), g.getBossFood());
    assert(g.getLives()==2 && g.getDeathReason()==DEATH_BOSS_WON && g.getBossFood()==0 && g.getFoodEaten()==0);
    assert(g.getState()==STATE_LIFELOST);
  }
  // player autopilot vs boss
  for(int diff=0; diff<3; diff++){
    int wins=0, reasons[4]={0}, games=40;
    for(int k=0;k<games;k++){
      toBoss(g,(Difficulty)diff);
      for(int t=0;t<40000;t++){
        fin(g); GameState st=g.getState();
        if(st==STATE_WIN||st==STATE_GAMEOVER) break;
        if(st==STATE_LIFELOST){ reasons[g.getDeathReason()]++; g.start(); continue; }
        if(st!=STATE_RUNNING){ g.start(); continue; }
        int d=bfs(g); if(d>=0) g.changeDirection((Direction)d);
        g.tickClock(g.getTimerInterval()); g.update(); checkInvariants(g);
      }
      if(g.getState()==STATE_GAMEOVER) reasons[g.getDeathReason()]++;
      if(g.getState()==STATE_WIN) wins++;
    }
    printf("autopilot vs boss diff %d: wins %d/%d  lives lost: crash %d, hit boss %d, boss won %d\n",
      diff, wins, games, reasons[1], reasons[2], reasons[3]);
  }
  // full level run with autopilot (normal)
  printf("ALL OK\n");
}
