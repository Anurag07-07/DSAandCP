#include<bits/stdc++.h>
using namespace std;

bool valid(int i,int j){
  return i>=0&& i<r && j>=0 && j<c;
}

int Number_of_Island(){
  /*
  Element can connect diagonally
  and one connect with all the adjacent one 

  Steps
  Find one and put island  = 1
  and check all connected one store it inside q
  We have to mark them visited which will track all the visited one

  Jisko visit kiya usko queue me daal ke 0 bna do 

  */
  vector<vector<char>> island = {
    {'1','1','1','0','1','1'},
    {'0','1','1','0','0','1'},
    {'1','0','0','0','0','0'},
    {'1','0','1','0','1','1'},
    {'1','1','0','0','1','1'},
  };

  
  int r = island.size();
  int c = island[0].size();
  
  queue<pair<int,int>> q;

  int row[8]={-1,-1,-1,1,1,1,0,0};
  int col[8]={-1,0,1,-1,0,1,-1,1};

  int count = 0;
  for (int i = 0; i < r; i++)
  {
    for (int j = 0; j < c; j++)
    {
      if (island[i][j]==1)
      {
        count++;
        //Make all one convert to zero
        q.push(make_pair(i,j));
        island[i][j] = '0';

        while (!q.empty())
        {
          int new_i = q.front().first; 
          int new_j = q.front().second;
          q.pop();
          
          //Total 8 Direction
          for (int k = 0; k < 8; k++)
          {
            if (valid(new_i+row[k],new_j+col[k])&&island[new_i+row[k]][new_j+col[k]]=='1'){
              island[new_i+row[k]][new_j+col[k]] = '0';
              q.push(make_pair(new_i+row[k],new_j+col[k]));
            }
          }
                  
        }
      }
      }
      
    }
    return count;   
}

void ZerostoX(vector<vector<char>> mat,int n,int m){
  /*
  Boundary zeroes not replaced 
  */
  int r = n;
  int c = m;

  //Apply BFS Opertaion in border where 0 is present
  //Replace O with T
  queue<pair<int,int>> q;
  for (int j = 0; j < c; j++)
  {
    if (mat[0][j]=='O')
    {
      q.push(make_pair(0,j));
      mat[0][j] = 'T';
    }
    
  }

  for (int i = 1; i < r; i++)
  {
    if (mat[i][0]=='O')
    {
      q.push(make_pair(i,0));
      mat[i][0] = 'T';
    }
    
  }

  for (int j = 1; j < r-1; j++)
  {
    if (mat[r-1][j]=='O')
    {
      q.push(make_pair(r-1,j));
      mat[r-1][j] = 'T';
    }
    
  }

  for (int i = 1; i < c-1; i++)
  {
    if (mat[i][c-1]=='O')
    {
      q.push(make_pair(i,c-1));
      mat[i][c-1] = 'T';
    }
    
  }

  while (!q.empty())
  {
    int i = q.front().first;
    int j = q.front().second;
    q.pop();
    int row[4] = {-1,1,0,0};
    int col[4] = {0,0,-1,1};
    for (int k = 0; k < 4; k++)
    {
      if (valid(i+row[k],j+col[k])&& mat[i+row[k]][j+col[k]]=='O')
      {
        mat[i+row[k]][j+col[k]] = 'T';
        q.push(make_pair(i+row[k],j+col[k]));
      }
    }
  }

  //Replace all o with x
  //Repalce all t with 0
  for (int i = 0; i < r; i++)
  {
    for (int j = 0; j < c; j++)
    {
      if (mat[i][j]=='O')
      {
        mat[i][j] = 'X';
      }
      else if(mat[i][j]=='T'){
        mat[i][j] = 'O';
      }
      
    }
    
  }
  
}
  

int r;int c;
bool valid(int i,int j){
  return i>=0&&i<r && j>=0 && j<c;
}

int CovidSpread(vector<vector<int>> hospital){
  r = hospital.size();
  c = hospital[0].size();

  queue<pair<int,int>>q;

  for (int i = 0; i < r; i++)
  {
    for (int j = 0; j < c; j++)
    {
      if (hospital[i][j]==2)
      {
        q.push(make_pair(i,j));
      }
      
    }
    
  }


  int timer = 0;
  while (!q.empty())
  {
    timer++;
    int curr_patient = q.size();
    while (curr_patient--)
    {
      int i = q.front().first;
      int j = q.front().second;
      q.pop();
      int row[4] = {-1,1,0,0};
      int col[4] = {0,0,-1,1};
      for (int k = 0; k < 4; k++)
      {
        if (valid(i+row[k],j+col[k]) &&  hospital[i+row[k]][j+col[k]]==1)
        {
          hospital[i+row[k]][j+col[k]] = 2;
          q.push(make_pair(i+row[k],j+col[k]));
        }
      }
      
    }
    
  }

  for (int i = 0; i < r; i++)
  {
    for (int j = 0; j < c; j++)
    {
      if (hospital[i][j]==1)
      {
        return -1;
      }
      
    }
    
  }
  return timer-1;
}


int main(int argc, char const *argv[])
{
  /* code */
  return 0;
}
