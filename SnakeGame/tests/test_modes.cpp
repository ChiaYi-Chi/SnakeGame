#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "game_manager.h"
using namespace SnakeGame;
static void fin(GameManager& g){ if(g.getState()==STATE_NAMEENTRY) g.nameConfirm(); }
static const int DX[4]={0,0,-1,1}, DY[4]={-1,1,0,0};
static int bfs(const GameManager& g, bool wrap){
  position h=g.getSnake().getBody(0), f=g.getFood().getPosition();
  static int prev[GRID_H][GRID_W]; memset(prev,-1,sizeof prev);
  static int qx[GRID_W*GRID_H],qy[GRID_W*GRID_H]; int qh=0,qt=0; qx[qt]=h.X;qy[qt++]=h.Y; prev[h.Y][h.X]=9;
  while(qh<qt){int x=qx[qh],y=qy[qh++];
    if(x==f.X&&y==f.Y){ while(true){int d=prev[y][x]; int px=x-DX[d],py=y-DY[d]; if(wrap){px=(px+GRID_W)%GRID_W;py=(py+GRID_H)%GRID_H;} if(px==h.X&&py==h.Y) return d; x=px;y=py;} }
    for(int d=0;d<4;d++){position n; n.X=x+DX[d]; n.Y=y+DY[d];
      if(wrap){n.X=(n.X+GRID_W)%GRID_W;n.Y=(n.Y+GRID_H)%GRID_H;}
      if(n.X<0||n.Y<0||n.X>=GRID_W||n.Y>=GRID_H||prev[n.Y][n.X]!=-1) continue;
      bool b=g.getSnake().IsOnBody(n); for(int o=0;o<g.getObstacleCount();o++) if(g.getObstacle(o).IsHit(n)) b=true;
      if(g.getBoss().IsEnable()&&g.getBoss().IsOnBody(n)) b=true;
      if(b) continue; prev[n.Y][n.X]=d; qx[qt]=n.X;qy[qt++]=n.Y;}}
  return -1;
}
static void play(GameManager& g, int maxTicks, bool wrap){
  for(int t=0;t<maxTicks;t++){
    fin(g); GameState st=g.getState();
    if(st==STATE_WIN||st==STATE_GAMEOVER||st==STATE_TIMEUP) return;
    if(st!=STATE_RUNNING){ g.start(); continue; }
    int d=bfs(g,wrap); if(d>=0) g.changeDirection((Direction)d);
    g.tickClock(g.getTimerInterval()); g.update();
  }
}
int main(){
  GameManager g;
  assert(g.getState()==STATE_MENU && g.getMenuIndex()==0);
  // menu navigation
  g.changeDirection(DIR_UP); assert(g.getMenuIndex()==2);
  g.changeDirection(DIR_DOWN); g.changeDirection(DIR_DOWN); assert(g.getMenuIndex()==1);
  g.changeDirection(DIR_LEFT); g.changeDirection(DIR_LEFT); assert(g.getDifficulty()==DIFF_EASY);
  g.changeDirection(DIR_RIGHT); assert(g.getDifficulty()==DIFF_NORMAL);
  assert(g.getState()==STATE_MENU); // direction keys must not start the game in the menu
  // ---- CLASSIC
  g.backToMenu(); while(g.getMenuIndex()!=MODE_CLASSIC) g.menuMove(1);
  g.start(); assert(g.getMode()==MODE_CLASSIC && g.getState()==STATE_READY && g.getLives()==1);
  assert(g.getSnake().getBody(0).X==GRID_W/2 && g.getObstacleCount()==0 && g.getTimerInterval()==140);
  g.start(); for(int i=0;i<100;i++) g.update();  // straight right: wraps, no death
  assert(g.getState()==STATE_RUNNING);
  printf("classic wrap ok\n");
  g.cheatSkip(); assert(g.getSpeedLevel()==2 && g.getTimerInterval()==132);
  for(int i=0;i<20;i++) g.cheatSkip(); assert(g.getSpeedLevel()==10 && g.getTimerInterval()==140-72);
  // self crash ends classic immediately
  g.start(); g.backToMenu(); g.start(); g.start(); g.cheatGrow(4); for(int i=0;i<4;i++) g.update();
  g.changeDirection(DIR_DOWN); g.update(); g.changeDirection(DIR_LEFT); g.update(); g.changeDirection(DIR_UP); g.update();
  fin(g); assert(g.getState()==STATE_GAMEOVER);
  // autopilot classic, score-based level up
  g.start(); play(g, 3000, true);
  printf("classic autopilot: score %d level %d state %d\n", g.getScore(), g.getSpeedLevel(), g.getState());
  assert(g.getSpeedLevel()==(g.getScore()/50+1>10?10:g.getScore()/50+1));
  // ---- TIME ATTACK
  g.backToMenu(); g.menuMove(1); assert(g.getMenuIndex()==MODE_TIMEATTACK);
  g.menuChangeDifficulty(1); assert(g.getDifficulty()==DIFF_HARD);
  g.start(); assert(g.getMode()==MODE_TIMEATTACK && g.getTimeLeftMs()==90000 && g.getTimerInterval()==115);
  g.tickClock(1000); assert(g.getTimeLeftMs()==90000); // clock stopped while READY
  g.start(); g.tickClock(1000); assert(g.getTimeLeftMs()==89000);
  g.togglePause(); g.tickClock(5000); assert(g.getTimeLeftMs()==89000); g.togglePause();
  g.cheatTimeAlmostUp(); assert(g.getTimeLeftMs()==5000);
  g.cheatToggleInvincible(); for(int i=0;i<60;i++){ g.tickClock(100); g.update(); } g.cheatToggleInvincible();
  fin(g); assert(g.getState()==STATE_TIMEUP && g.getTimeLeftMs()==0);
  // border is a wall in time attack
  g.start(); g.start(); for(int i=0;i<40 && g.getState()==STATE_RUNNING;i++) g.update();
  fin(g); assert(g.getState()==STATE_GAMEOVER);
  g.start(); play(g, 100000, false);
  printf("time attack autopilot: score %d state %d (8=timeup)\n", g.getScore(), g.getState());
  // ---- LEVEL
  g.backToMenu(); g.menuMove(1); g.menuChangeDifficulty(-1); g.menuChangeDifficulty(-1); g.start();
  assert(g.getMode()==MODE_LEVEL && g.getLives()==3 && g.getStageNumber()==1 && g.getTimerInterval()==170);
  int wins=0;
  for(int k=0;k<30;k++){ g.backToMenu(); g.start(); play(g, 30000, false); if(g.getState()==STATE_WIN) wins++; }
  printf("level autopilot wins %d/30\n", wins); assert(wins>=27);
  printf("best: classic %d, TA %d, level %d\n", g.getHighScore(MODE_CLASSIC), g.getHighScore(MODE_TIMEATTACK), g.getHighScore(MODE_LEVEL));
  g.saveLeaderboards();
  { GameManager g2; assert(g2.getHighScore(MODE_LEVEL)==g.getHighScore(MODE_LEVEL) && g2.getHighScore(MODE_CLASSIC)==g.getHighScore(MODE_CLASSIC)); }
  printf("ALL OK\n");
}
