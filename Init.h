#include <stdio.h>
#define SIZE 10

void menu(int [][SIZE]);
void getIntInput(int*);
void arr2Zero(int [][SIZE]);
void printArr(int [][SIZE]);
int getRand();
void flipBit(int, int, int[][SIZE]);
void someMoves(int[][SIZE]);
int checkBit(int [][SIZE], int);
void moveBit(int, int [][SIZE]);
void mazeStart(int [][SIZE]);
int isStuck(int [][SIZE]);
//BONUS!
void mazeify(int [][SIZE]);
void flip2Bit(int, int, int [][SIZE]);
void solverStart(int [][SIZE]);
void solver(int arr2in[][SIZE]);
int solverCheck(int [][SIZE], int);
void moveSolver(int [][SIZE], int);
int solvStuck(int [][SIZE]);
void savePoint(int [][SIZE]);
void printAllSaves();
void unStuckYourself(int [][SIZE]);
int cur_row;
int cur_col;
int numIter=0;
int stuckCount=0;
struct iter
{
  int y;
  int x;
  int pos[SIZE][SIZE];
};

struct iter iters[SIZE*SIZE];

void display()
{
  printf("Please choose a number corresponding to one of the following options\n");
  printf("Enter 0 to exit\n");
  printf("1. Generate a path\n");
  printf("2. Convert the path into a maze\n");
  printf("3. Solve the maze\n");
  printf("Please note, it is intended that you complete these steps in order\n");
}