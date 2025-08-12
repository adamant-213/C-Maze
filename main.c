 #include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include "Init.h"
/*
  Adam Berndt
  CIT 315
  Lab 6 
  Oct 10, 2022
*/
int main(void)
{
  time_t t;  srand((unsigned) time(&t)); 
  int arr2d[SIZE][SIZE];
  int con = 1; int *ptrCon = &con;
  printf("Hello welcome to my program\n");
  while(con!=0)
  {
    menu(arr2d);
    printf("Would you like to run again? Enter any number for yes, 0 for no.\n");
    getIntInput(ptrCon);
    if(con==0){printf("Goodbye!\n");}
  }
}

/*
Function: menu
Desc: Called by main, this serves as the main launchpoint for the program
Inputs: arr2In - 2 dimensional array
Return: None
*/
void menu(int arr2d[][SIZE])
{
  int ui = 4; 
  int gen=0, mfy=0;
  int *in = &ui;
  while(ui != 0)
  {
    display();
    getIntInput(in);
    switch(ui)
    {
      case 0: 
        continue; 
      case 1: 
        mazeStart(arr2d);system("clear");
        printf("Print final path\n");printArr(arr2d);
        gen=1; mfy=0;
        break;
      case 2: 
        if(gen==1){
          system("clear");
          mazeify(arr2d);printArr(arr2d);
          mfy=1;}
        else{printf("Generate a path first!\n");}
          break;
      case 3: 
        if(mfy==1){
          solverStart(arr2d); system("clear");
          printArr(arr2d);
          gen=0; mfy=0;}
        else{printf("Please make a new maze first!\n");}
          break;
      default:
        printf("Please pick from the available options\n");
        break;
    }
  //printAllSaves();
  printf("Enter any number to continue, 0 to discard current maze.\n"); getIntInput(in);
  }  
  
}

/*
Function: mazeStart
Desc: Called by menu, this function generates a path 
      of 1's through a grid of all 0's
Inputs: arrIn - 2 dimensional array of all 0's to be modified 
Return: None
*/
void mazeStart(int arrIn[][SIZE])
{
  cur_row = 0; cur_col = 0;
  arr2Zero(arrIn);  flipBit(0, 0, arrIn);
  someMoves(arrIn);
}

/*
Function: someMoves
Desc: This function is responsible for making the generator 
      generate a path
      Uses recursion! If it gets stuck, 
      it calls the mazeStart function which calls itself again
Inputs: arr2In - 2 dimensional array of all 0's to be modified 
Return: None
*/
void someMoves(int arr2In[][SIZE])
{
  int move = getRand();
  //printf("move in some is %d\n", move);
  if(checkBit(arr2In, move) != 0){}
  else{moveBit(move, arr2In);}
  
  system("clear");printArr(arr2In);int s=isStuck(arr2In);//sleep(1); 
  if(arr2In[SIZE-1][SIZE-1] != 1 && s == 0)
  {someMoves(arr2In);}
  else if(s==1){mazeStart(arr2In);}
}

/*
Function: isStuck
Desc: This function determines of the generator got stuck somehow
      This function only triggers from someMoves
Inputs: arrIn - 2 dimensional array being modified for a path 
Return: stuck - A boolean value saying if the generator is stuck or not
*/
int isStuck(int arrIn[][SIZE])
{
  int row = cur_row;
  int col = cur_col;
  int stuck;  int count = 0;
  for(int i=0; i < 4; i++){count += checkBit(arrIn, i+1)>0?1:0;}
  stuck=count==4?1:0;
  return stuck;
}

/*
Function: checkBit
Desc: This function is called by someMoves to check if a move is possible
Inputs: arr2In - 2 dimension array being modified for a path
        move - the current move being tested
Return: count - a "scoring" of the move, if 0 is returned the move is possible
*/
int checkBit(int arr2In[][SIZE], int move)
{
  int row = cur_row;
  int col = cur_col;
  //printf("in check col is %d row is %d\n", col, row);
  int count = 0;
  //printf("move in check is %d\n", move);
  switch(move)
  {
    case 1: 
        //Check for Right wall
        if(row + 1 > SIZE-1){count++;}  
        //Check Right
        if(arr2In[col][row+1] == 1){count++;}       
        //Check Next Right
        if(arr2In[col][row+2] == 1){count++;}  
        //Check Next Up
        if(arr2In[col-1][row+1] == 1){count++;} 
        //Check Next Down
        if(arr2In[col+1][row+1] == 1){count++;} 
        break; 
    case 2: 
        //Check for Left wall
        if(row - 1 < 0){count++;}
        //Check Left
        if(arr2In[col][row-1] == 1){count++;}       
        //Check Next Left
        if(arr2In[col][row-2] == 1){count++;}  
        //Check Next Up
        if(arr2In[col-1][row-1] == 1){count++;}
        //Check Next Down
        if(arr2In[col+1][row-1] == 1){count++;}
        break;    
    case 3:  
        //Check for Down wall
        if(col + 1 > SIZE-1){count++;}
        //Check Down
        if(arr2In[col+1][row] == 1){count++;}    
        //Check Next Down
        if(arr2In[col+2][row] == 1){count++;}
        //Check Next Right
        if(arr2In[col+1][row+1] == 1){count++;} 
        //Check Next Left
        if(arr2In[col+1][row-1] == 1){count++;} 
        break; 
    case 4: 
        //Check for Up wall
        if(col- 1 < 0){count++;}
        //Check Up
        if(arr2In[col-1][row] == 1){count++;}       
        //Check Next Up
        if(arr2In[col-2][row] == 1){count++;}
        //Check Next Right
        if(arr2In[col-1][row+1] == 1){count++;} 
        //Check Next Left
        if(arr2In[col-1][row-1] == 1){count++;}
        break; 
    default : printf("Here"); break;
  }
  //printf("count is %d\n", count);
  return count;
}

/*
Function: moveBit
Desc: Function called from someMoves, 
      this function updates global variables to the new position
Inputs: move - the move being applied to the globals
        arr2In - the array being updated with the new bit
Return: None
*/
void moveBit(int move, int arr2In[][SIZE])
{
  int row = cur_row;
  int col = cur_col;
  //printf("move in move is %d\n", move);
  switch(move)
  {
    case 1: //Right
        row++;  break;
    case 2: //Left
        row--;  break;
    case 3:  //Down
        col++;  break;
    case 4: //Up
        col--;  break;
    default : printf("Somethings wrong!\n"); break;
  }  
    //printf("in move col is %d row is %d\n", col, row);
    flipBit(col, row, arr2In);      
    cur_row = row;
    cur_col = col;  
}

/*
Function: flipBit
Desc: Flips a bit at a location (0 to 1)
Inputs: m - the y coordinate
        n - the x coordinate
        arr2In - the array being modified
Return: None
*/
void flipBit(int m, int n, int arr2In[][SIZE])
{
  arr2In[m][n] = 1;
  //printf("The bit at %d,%d has been flipped!\n", m, n);
}

/*
Function: arr2Zero
Desc: This function zeroes out the 2 dimensional array passed into it
Inputs: arr2In - the array to be zero'd out
Return: None
*/
void arr2Zero(int arr2In[][SIZE])
{
  for(int i = 0; i < SIZE ; i++)
  {
    for(int j = 0; j < SIZE ; j++)
    {arr2In[i][j] = 0;}
  }
}

/*
Function: printArr
Desc: This function prints a 2 dimensional array that is passed into it
Inputs: arr2In - the 2 dimensional array to be printed
Return: None
*/
void printArr (int arr2In[][SIZE])
{ 
  for(int i = 0; i < SIZE ; i++)
  {
    for(int j = 0; j < SIZE ; j++)
    {printf("%d\t", arr2In[i][j]);}
    printf("\n");
  }
  printf("\n");
}

/*
Function: getRand
Desc: Gets a random number 1 - 4
Inputs: None
Return: r+1 - the random number generated incremented by 1
*/
int getRand()
{
  int r = rand() % 4;
  return r+1;
}

///STUFF FOR THE BONUS!

/*
Function: getRandier
Desc: A random number generator that allows any number to be passe din
Inputs: num - the maximum number that can be generated
Return: r - the random number
*/
int getRandier(int num)
{
  int r = rand() % num;
  return r;
}

/*
Function: mazify
Desc: Converts a created pathway into a maze by randomly flipping bits
Inputs: arr2In - the path being converted into a maze
Return: None
*/
void mazeify(int arr2In[][SIZE])
{
  int val=0;
  for(int i=0; i<SIZE; i++)
  {
    for(int j=0; j<SIZE; j++)
    {     
          val = getRandier(10); //printf("%d", val); 
          if(val >= 7 && arr2In[i][j] != 1){flipBit(i, j, arr2In);}
          //Smaller number more bits flipped
    }
  }
}

/*
Function: solverStart
Desc: Starts the execution of the solver
Inputs: arrIn - the maze to be solved
Return: None
*/
void solverStart(int arrIn[][SIZE])
{
  cur_row = 0; cur_col = 0;  
  flip2Bit(0, 0, arrIn);
  solver(arrIn);
}

/*
Function: solver
Desc: A recursive function that calls itself until it solves a maze
      First it checks if the move is possible, 
      then saves its current position if it is
      It then moves itself and displays the updated maze
      It then checks if it is stuck, if it is a while loop is started
      This while loop starts loading previous saves 
      until the solver can get itself unstuck
      This process repeats until the maze is solved
Inputs: arr2In - the maze being solved
Return: None
*/
void solver(int arr2In[][SIZE])
{
  int move = getRand();
  if(solverCheck(arr2In, move) != 0){}
  else{savePoint(arr2In);moveSolver(arr2In, move);} 

  system("clear");printArr(arr2In);int s=solvStuck(arr2In);//sleep(1);
  if(arr2In[SIZE-1][SIZE-1] != 2 && s == 0)
  {solver(arr2In);}
  else if(s==1)
  {
    while(arr2In[SIZE-1][SIZE-1] != 2 && s==1)
    {unStuckYourself(arr2In);s=solvStuck(arr2In);}
    if(arr2In[SIZE-1][SIZE-1]!=2){solver(arr2In);}
  }  
}

/*
Function: solverCheck
Desc: Checks if a move is valid for the solver
Inputs: arr2In - the array being solved
        move - the move being tested
Return: count - a "scoring" of if a move is possible or not,
                a move is possible if 0 is returned
*/
int solverCheck(int arr2In[][SIZE], int move)
{
  int row = cur_row;
  int col = cur_col;
  //printf("in check col is %d row is %d\n", col, row);
  int count = 0;
  //printf("move in check is %d\n", move);
  switch(move)
  {
    case 1: 
        //Check for Right wall
        if(row + 1 > SIZE-1){count++;}  
        //Check Right
        if(arr2In[col][row+1] == 0 ||
           arr2In[col][row+1] == 2){count++;}     
        //Check Next Right
        if(arr2In[col][row+2] == 2){count++;}  
        //Check Next Up
        if(arr2In[col-1][row+1] == 2){count++;} 
        //Check Next Down
        if(arr2In[col+1][row+1] == 2){count++;} 
        break; 
    case 2: 
        //Check for Left wall
        if(row - 1 < 0){count++;}
        //Check Left
        if(arr2In[col][row-1] == 0 ||
           arr2In[col][row-1] == 2){count++;}    
        //Check Next Left
        if(arr2In[col][row-2] == 2){count++;}  
        //Check Next Up
        if(arr2In[col-1][row-1] == 2){count++;}
        //Check Next Down
        if(arr2In[col+1][row-1] == 2){count++;}
        break;    
    case 3:  
        //Check for Down wall
        if(col + 1 > SIZE-1){count++;}
        //Check Down
        if(arr2In[col+1][row] == 0 ||
           arr2In[col+1][row] == 2){count++;}    
        //Check Next Down
        if(arr2In[col+2][row] == 2){count++;}
        //Check Next Right
        if(arr2In[col+1][row+1] == 2){count++;} 
        //Check Next Left
        if(arr2In[col+1][row-1] == 2){count++;} 
        break;       
        break; 
    case 4: 
        //Check for Up wall
        if(col- 1 < 0){count++;}
        //Check Up
        if(arr2In[col-1][row] == 0 ||
           arr2In[col-1][row] == 2){count++;}
        //Check Next Up
        if(arr2In[col-2][row] == 2){count++;}
        //Check Next Right
        if(arr2In[col-1][row+1] == 2){count++;} 
        //Check Next Left
        if(arr2In[col-1][row-1] == 2){count++;}      
        break; 
    default : printf("Here"); break;
    }
  //printf("count is %d\n", count);
  return count;  
}

/*
Function: moveSolver
Desc: Updates the global variables storing the current position of the solver
Inputs: arr2In - the array being solved
        move - the move being applied
Return: None
*/
void moveSolver(int arr2In[][SIZE], int move)
{
  int row = cur_row;
  int col = cur_col;
  //printf("move in move is %d\n", move);
  switch(move)
  {
    case 1: //Right
        row++;  break;
    case 2: //Left
        row--;  break;
    case 3:  //Down
        col++;  break;
    case 4: //Up
        col--;  break;
    default : printf("If you're reading this something went wrong\n"); break;
    }  
    //printf("in move col is %d row is %d\n", col, row);
    flip2Bit(col, row, arr2In);      
    cur_row = row;
    cur_col = col;  
}

/*
Function: solvStuck
Desc: This function checks if the solver is stuck 
Inputs: arrIn - the array being solved
Return: stuck - a boolean value determining if the solver is stuck
*/
int solvStuck(int arrIn[][SIZE])
{
  int row = cur_row;
  int col = cur_col;
  int stuck;  int count = 0;
  for(int i=0; i < 4; i++){count += solverCheck(arrIn, i+1)>0?1:0;}
  stuck=count==4?1:0;
  return stuck;
}

/*
Function: flip2Bit
Desc: Flips a bit at a location (1 to 2)
Inputs: m - the y coordinate
        n - the x coordinate
        arr2In - the array being modified
Return: None
*/
void flip2Bit(int m, int n, int arr2In[][SIZE])
{
  arr2In[m][n] = 2;  
}

/*
Function: savePoint
Desc: This function saves the previous movements of the solver
      to be referenced later by the unstuck function
Inputs:arrIn - the current 2 dimensional array
Return: None
*/
void savePoint(int arrIn[][SIZE])
{
  struct iter current;
  current.y = cur_row;
  current.x = cur_col;
  for(int i=0; i<SIZE; i++)
  {
      for(int j=0; j<SIZE; j++)
      {
          current.pos[i][j] = arrIn[i][j];
      }
  }
  iters[numIter] = current;
  numIter++;
}

/*
Function: printAllSaves
Desc: This is more of a debug function not used in the program,
      The purpose of this function is to print all saves that currently exist
Inputs:
Return:
*/
void printAllSaves()
{
  for(int i = 0; i < numIter; i++)
  {
      printf("ITERATION : %d. POSITION X: %d, POSITION Y: %d\n", i, iters[i].x, iters[i].y);
      printArr(iters[i].pos);
  }
}

/*
Function: unStuckYourself
//I may or may not have momentarily vented my frustration in naming this function
Desc: This function is triggered when the solver is stuck
      The goal of this function is to unwind through previous saves
      until a possible move can be made
Inputs: arrIn - the 2 dimensional array being solved
Return: None
*/
void unStuckYourself(int arrIn[][SIZE])
{
    //printf("Unstucking...\n");
    struct iter ref;
    if(numIter<stuckCount){stuckCount=0;}
    else{numIter-=stuckCount;stuckCount++;}
    //printf("Stuck number %d numIter %d\n", stuckCount, numIter);
    ref = iters[numIter];
    cur_row = ref.y;
    cur_col = ref.x;
    for(int i=0; i<SIZE; i++)
    {
        for(int j=0; j<SIZE; j++)
        {
             arrIn[i][j] = ref.pos[i][j];
        }
    }
}

/*
Function: getIntInput
Desc: Finally! Input validation! This makes it so the user can only enter numbers
Inputs: ptr - a pointer to a variable storing the input
Return: None
*/
void getIntInput(int* ptr)
{
  int t = scanf("%d", ptr)?0:1;getchar();
  if(t==1){printf("Bad input\n");getIntInput(ptr);}
}
