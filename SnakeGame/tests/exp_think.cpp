#include <stdio.h>
#include <chrono>
#include "ai_snake.h"
#include "stage.h"
using namespace SnakeGame;
int main(){
  static bool blocked[GRID_H][GRID_W];
  for(int y=0;y<GRID_H;y++) for(int x=0;x<GRID_W;x++) blocked[y][x]=StageLibrary::IsWall(3,x,y);
  AISnake boss; position s=StageLibrary::getBossStart(3); boss.init(s,3,DIR_LEFT);
  for(int i=0;i<3;i++){ position p=boss.getBody(i); blocked[p.Y][p.X]=1; }
  position far; far.X=1; far.Y=26;   // far corner: long BFS
  int N=20000;
  auto t0=std::chrono::high_resolution_clock::now();
  for(int i=0;i<N;i++) boss.think(blocked, far, 0);
  auto t1=std::chrono::high_resolution_clock::now();
  printf("think(), path to far corner: %.1f us per call\n", std::chrono::duration<double,std::micro>(t1-t0).count()/N);
  // unreachable target: wall the target in -> BFS explores everything + flood fill for each neighbor
  position box; box.X=19; box.Y=13;   // inside the 4x4 center block (a wall cell) -> unreachable
  t0=std::chrono::high_resolution_clock::now();
  for(int i=0;i<N;i++) boss.think(blocked, box, 0);
  t1=std::chrono::high_resolution_clock::now();
  printf("think(), unreachable target (worst case, BFS + flood fill): %.1f us per call\n", std::chrono::duration<double,std::micro>(t1-t0).count()/N);
}
