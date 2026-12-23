// Experiments for the report: run with the real game logic (GameManager etc.)
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <chrono>
#include "game_manager.h"
using namespace SnakeGame;
static void fin(GameManager& g){ if(g.getState()==STATE_NAMEENTRY) g.nameSkip(); }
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
  for(int d=0;d<4;d++){position n; n.X=h.X+DX[d]; n.Y=h.Y+DY[d];
    if(wrap){n.X=(n.X+GRID_W)%GRID_W;n.Y=(n.Y+GRID_H)%GRID_H;}
    if(n.X<0||n.Y<0||n.X>=GRID_W||n.Y>=GRID_H) continue;
    bool b=g.getSnake().willHitSelf(n); for(int o=0;o<g.getObstacleCount();o++) if(g.getObstacle(o).IsHit(n)) b=true;
    if(g.getBoss().IsEnable()&&g.getBoss().IsOnBody(n)) b=true; if(!b) return d;}
  return -1;
}
static void go(GameManager& g, GameMode m, Difficulty d){
  g.backToMenu(); while(g.getMenuIndex()!=m) g.menuMove(1);
  while(g.getDifficulty()!=d) g.menuChangeDifficulty(g.getDifficulty()<d?1:-1);
  g.start();
}
int main(){
  srand(12345);
  GameManager g; const char* dn[3]={"Easy","Normal","Hard"};
  // E1: boss alone (player idle in a 2x2 loop, invincible) -> ticks for the boss to eat 10 food, boss crashes
  printf("E1 boss solo race (20 runs each)\n");
  for(int d=0;d<3;d++){
    long tot=0; int stuns=0, runs=20, minT=1<<30, maxT=0;
    for(int r=0;r<runs;r++){
      go(g,MODE_LEVEL,(Difficulty)d); for(int s=0;s<3;s++){ g.cheatSkip(); g.start(); }
      g.start(); g.cheatToggleInvincible();
      Direction loop[4]={DIR_UP,DIR_RIGHT,DIR_DOWN,DIR_LEFT}; int t=0; bool was=true;
      while(g.getLives()==3 && t<50000){ g.changeDirection(loop[t%4]); g.update(); g.tickClock(g.getTimerInterval()); t++;
        if(was&&!g.getBoss().IsEnable()) stuns++; was=g.getBoss().IsEnable(); }
      g.cheatToggleInvincible(); tot+=t; if(t<minT)minT=t; if(t>maxT)maxT=t;
    }
    printf("  %s: avg %.1f ticks (min %d max %d), self-crashes %d\n", dn[d], tot/(double)runs, minT, maxT, stuns);
  }
  // E2: BFS player vs boss, 100 games per difficulty, starting at the boss stage with 3 lives
  printf("E2 BFS autopilot vs boss (100 games each)\n");
  for(int d=0;d<3;d++){
    int wins=0, reasons[4]={0}, races=0, games=100; long foodLeft=0;
    for(int k=0;k<games;k++){
      go(g,MODE_LEVEL,(Difficulty)d); for(int s=0;s<3;s++){ g.cheatSkip(); g.start(); }
      for(int t=0;t<60000;t++){
        fin(g); GameState st=g.getState();
        if(st==STATE_WIN||st==STATE_GAMEOVER) break;
        if(st==STATE_LIFELOST){ reasons[g.getDeathReason()]++; g.start(); continue; }
        if(st!=STATE_RUNNING){ g.start(); continue; }
        int dd=bfs(g,false); if(dd>=0) g.changeDirection((Direction)dd);
        g.tickClock(g.getTimerInterval()); g.update();
      }
      fin(g);
      if(g.getState()==STATE_GAMEOVER) reasons[g.getDeathReason()]++;
      if(g.getState()==STATE_WIN){ wins++; foodLeft+=g.getLives(); }
    }
    printf("  %s: wins %d/%d, lives lost: crash %d, hit boss %d, boss won race %d, avg lives left when winning %.2f\n",
      dn[d], wins, games, reasons[1], reasons[2], reasons[3], wins? foodLeft/(double)wins:0);
  }
  // E3: full Level Mode with the BFS player (Normal), 100 games
  { int wins=0; long ticks=0; long score=0;
    for(int k=0;k<100;k++){ go(g,MODE_LEVEL,DIFF_NORMAL); int t=0;
      for(;t<80000;t++){ fin(g); GameState st=g.getState(); if(st==STATE_WIN||st==STATE_GAMEOVER) break;
        if(st!=STATE_RUNNING){ g.start(); continue; } int dd=bfs(g,false); if(dd>=0) g.changeDirection((Direction)dd);
        g.tickClock(g.getTimerInterval()); g.update(); }
      fin(g); if(g.getState()==STATE_WIN){wins++; ticks+=t; score+=g.getScore();} }
    printf("E3 full Level Mode (Normal, 100 games): wins %d, avg ticks %.0f, avg score %.0f\n", wins, wins?ticks/(double)wins:0, wins?score/(double)wins:0);
  }
  // E4: item spawn distribution (10000 spawns)
  { int cnt[4]={0}; int N=10000;
    for(int i=0;i<N;i++){ go(g,MODE_CLASSIC,DIFF_NORMAL); g.start(); g.tickClock(6001); cnt[g.getActiveItem()->getType()]++; }
    printf("E4 item spawns (%d): golden %.1f%% slow %.1f%% shrink %.1f%% poison %.1f%%\n", N, cnt[0]*100.0/N, cnt[1]*100.0/N, cnt[2]*100.0/N, cnt[3]*100.0/N); }
  // E5: Time Attack and Classic with the BFS player (Normal), 50 games
  { long sc=0, sc2=0, len=0; int n=50;
    for(int k=0;k<n;k++){ go(g,MODE_TIMEATTACK,DIFF_NORMAL);
      for(int t=0;t<100000;t++){ fin(g); GameState st=g.getState(); if(st==STATE_TIMEUP||st==STATE_GAMEOVER) break;
        if(st!=STATE_RUNNING){ g.start(); continue; } int dd=bfs(g,false); if(dd>=0) g.changeDirection((Direction)dd);
        g.tickClock(g.getTimerInterval()); g.update(); }
      fin(g); sc+=g.getScore(); }
    for(int k=0;k<n;k++){ go(g,MODE_CLASSIC,DIFF_NORMAL);
      for(int t=0;t<4000;t++){ fin(g); GameState st=g.getState(); if(st==STATE_GAMEOVER) break;
        if(st!=STATE_RUNNING){ g.start(); continue; } int dd=bfs(g,true); if(dd>=0) g.changeDirection((Direction)dd);
        g.tickClock(g.getTimerInterval()); g.update(); }
      fin(g); sc2+=g.getScore(); len+=g.getSnake().getLength(); }
    printf("E5 Time Attack avg score %.1f; Classic (4000 ticks cap) avg score %.1f avg length %.1f\n", sc/(double)n, sc2/(double)n, len/(double)n); }
  // E6: speed of AISnake::think and GameManager::update in the boss stage
  { go(g,MODE_LEVEL,DIFF_HARD); for(int s=0;s<3;s++){ g.cheatSkip(); g.start(); } g.start(); g.cheatToggleInvincible();
    auto t0=std::chrono::high_resolution_clock::now(); int N=20000;
    Direction loop[4]={DIR_UP,DIR_RIGHT,DIR_DOWN,DIR_LEFT};
    for(int i=0;i<N;i++){ g.changeDirection(loop[i%4]); g.update(); if(g.getState()!=STATE_RUNNING){ fin(g); g.start(); g.start(); } }
    auto t1=std::chrono::high_resolution_clock::now();
    double us=std::chrono::duration<double,std::micro>(t1-t0).count()/N;
    printf("E6 update() with boss AI: %.1f us per tick (timer interval >= 50 ms)\n", us); }
  printf("sizeof: GameManager %zu bytes, Snake %zu, Leaderboard %zu\n", sizeof(GameManager), sizeof(Snake), sizeof(Leaderboard));
  return 0;
}
