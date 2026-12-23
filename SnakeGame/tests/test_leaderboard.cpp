#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#include "game_manager.h"
using namespace SnakeGame;
int main(){
  // ---- Leaderboard class alone
  Leaderboard lb; assert(lb.getCount()==0 && lb.getBest()==0 && !lb.IsQualified(0) && lb.IsQualified(1));
  int sc[12]={50,30,90,30,10,70,20,80,60,40,5,100};
  for(int i=0;i<12;i++){ char n[16]; sprintf(n,"p%d",i); int r=lb.insert(n,sc[i]); if(i==10) assert(r==-1); }
  assert(lb.getCount()==10 && lb.getBest()==100);
  for(int i=0;i<9;i++) assert(lb.getEntry(i).score>=lb.getEntry(i+1).score);
  assert(lb.getEntry(9).score==20); // 10 and 5 dropped
  // ties: newer goes after older
  assert(!strcmp(lb.getEntry(7).name,"p1") && !strcmp(lb.getEntry(8).name,"p3"));
  assert(lb.getRankOf(30)==9 && !lb.IsQualified(20) && lb.IsQualified(21));
  // save / load round trip with spaces in names, unsorted file is sorted on load
  lb.insert("Ann Lee", 75); lb.save("t_rank.txt");
  Leaderboard lb2; lb2.load("t_rank.txt"); assert(lb2.getCount()==10);
  for(int i=0;i<10;i++){ assert(lb2.getEntry(i).score==lb.getEntry(i).score && !strcmp(lb2.getEntry(i).name,lb.getEntry(i).name)); }
  FILE* f=fopen("t_rank2.txt","w"); fprintf(f,"10 a\n300 b c\n\ngarbage\n-5 neg\n120 dd\r\n"); fclose(f);
  Leaderboard lb3; lb3.load("t_rank2.txt"); assert(lb3.getCount()==3 && lb3.getBest()==300 && !strcmp(lb3.getEntry(0).name,"b c") && !strcmp(lb3.getEntry(1).name,"dd"));
  Leaderboard lb4; lb4.load("no_such_file.txt"); assert(lb4.getCount()==0);
  printf("Leaderboard class ok\n");

  // ---- name entry through GameManager
  system("rm -f snake_rank_*.txt");
  {
    GameManager g; assert(g.getHighScore(MODE_CLASSIC)==0);
    // menu -> leaderboard view
    g.showLeaderboards(); assert(g.getState()==STATE_LEADERBOARD && g.getViewMode()==MODE_CLASSIC);
    g.changeDirection(DIR_RIGHT); assert(g.getViewMode()==MODE_TIMEATTACK);
    g.changeDirection(DIR_LEFT); g.changeDirection(DIR_LEFT); assert(g.getViewMode()==MODE_LEVEL);
    g.start(); assert(g.getState()==STATE_MENU);
    // classic game: score 0 crash -> no name entry
    g.start(); g.start(); g.cheatGrow(4); for(int i=0;i<4;i++) g.update();
    g.changeDirection(DIR_DOWN); g.update(); g.changeDirection(DIR_LEFT); g.update(); g.changeDirection(DIR_UP); g.update();
    assert(g.getState()==STATE_GAMEOVER && g.getLastRank()==-1);
    // eat some food with invincible, then crash
    g.start(); g.start(); g.cheatToggleInvincible();
    for(int t=0;t<3000 && g.getScore()<50;t++){ position h=g.getSnake().getBody(0), fp=g.getFood().getPosition();
      Direction d= fp.X>h.X?DIR_RIGHT: fp.X<h.X?DIR_LEFT: fp.Y>h.Y?DIR_DOWN:DIR_UP; g.changeDirection(d); g.update(); }
    g.cheatToggleInvincible(); int s=g.getScore(); assert(s>=50);
    g.cheatGrow(4); for(int i=0;i<6;i++){ g.changeDirection(DIR_RIGHT); g.update(); }
    g.changeDirection(DIR_DOWN); g.update(); g.changeDirection(DIR_LEFT); g.update(); g.changeDirection(DIR_UP); g.update();
    assert(g.getState()==STATE_NAMEENTRY && g.getFinalState()==STATE_GAMEOVER && g.IsNewRecord() && g.getPendingRank()==0);
    g.start(); g.update(); assert(g.getState()==STATE_NAMEENTRY);   // Space / ticks do nothing while typing
    const char* typed="  Bob Lin!_99xyzLONG";
    for(const char* p=typed;*p;p++) g.nameAddChar(*p);
    printf("typed: '%s'\n", g.getTypedName());
    assert(!strcmp(g.getTypedName(),"Bob Lin_99xy"));   // no leading space, '!' rejected, max 12
    g.nameBackspace(); g.nameBackspace(); assert(!strcmp(g.getTypedName(),"Bob Lin_99"));
    g.nameConfirm(); assert(g.getState()==STATE_GAMEOVER && g.getLastRank()==0 && g.getHighScore()==s);
    assert(!strcmp(g.getLeaderboard(MODE_CLASSIC).getEntry(0).name,"Bob Lin_99"));
    // empty name -> "Player"; skip -> not saved
    g.start(); g.start(); g.cheatToggleInvincible();
    for(int t=0;t<2000 && g.getScore()<20;t++){ position h=g.getSnake().getBody(0), fp=g.getFood().getPosition();
      Direction d= fp.X>h.X?DIR_RIGHT: fp.X<h.X?DIR_LEFT: fp.Y>h.Y?DIR_DOWN:DIR_UP; g.changeDirection(d); g.update(); }
    g.cheatToggleInvincible(); g.cheatGrow(4); for(int i=0;i<6;i++){ g.changeDirection(DIR_RIGHT); g.update(); }
    g.changeDirection(DIR_DOWN); g.update(); g.changeDirection(DIR_LEFT); g.update(); g.changeDirection(DIR_UP); g.update();
    assert(g.getState()==STATE_NAMEENTRY && !g.IsNewRecord() && g.getPendingRank()==1);
    g.nameAddChar(' '); g.nameConfirm(); assert(g.getLastRank()==1 && !strcmp(g.getLeaderboard(MODE_CLASSIC).getEntry(1).name,"Player"));
    // time attack: time up -> name entry -> skip
    g.backToMenu(); g.menuMove(1); g.start(); g.start(); g.cheatToggleInvincible();
    for(int t=0;t<2000 && g.getScore()<10;t++){ position h=g.getSnake().getBody(0), fp=g.getFood().getPosition();
      Direction d= fp.X>h.X?DIR_RIGHT: fp.X<h.X?DIR_LEFT: fp.Y>h.Y?DIR_DOWN:DIR_UP; g.changeDirection(d); g.update(); }
    g.cheatTimeAlmostUp(); g.tickClock(6000);
    assert(g.getState()==STATE_NAMEENTRY && g.getFinalState()==STATE_TIMEUP);
    g.nameAddChar('Z'); g.nameSkip(); assert(g.getState()==STATE_TIMEUP && g.getLastRank()==-1 && g.getHighScore()==0 && !g.IsNewRecord());
    // level mode: cheat through all stages -> WIN -> name entry
    g.backToMenu(); g.menuMove(1); g.start();
    for(int s2=0;s2<4;s2++){ g.cheatSkip(); if(g.getState()==STATE_STAGECLEAR) g.start(); }
    assert(g.getState()==STATE_NAMEENTRY && g.getFinalState()==STATE_WIN);
    g.nameAddChar('W'); g.nameConfirm(); assert(g.getState()==STATE_WIN && g.getLastRank()==0);
    g.start(); assert(g.getState()==STATE_READY && g.getStageNumber()==1);
  }
  // files written and reloaded by a new GameManager
  {
    GameManager g2;
    assert(g2.getLeaderboard(MODE_CLASSIC).getCount()==2 && g2.getLeaderboard(MODE_TIMEATTACK).getCount()==0 && g2.getLeaderboard(MODE_LEVEL).getCount()==1);
    assert(!strcmp(g2.getLeaderboard(MODE_LEVEL).getEntry(0).name,"W"));
  }
  system("cat snake_rank_classic.txt snake_rank_level.txt");
  printf("ALL OK\n");
}
