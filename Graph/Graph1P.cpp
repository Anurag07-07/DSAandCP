#include<bits/stdc++.h>
using namespace std;
void UndirecctedUnweightGraphTraversalandInsertion(){
  int vertex,edges;cin>>vertex>>edges;

  vector<vector<bool>>AdjMatrix(vertex,vector<bool>(vertex,0));

  for (int i = 0; i < edges; i++)
  {
    int u,v;cin>>u>>v;
    AdjMatrix[u][v] = 1;
    AdjMatrix[v][u] = 1;
  }
  

  for (int i = 0; i < vertex; i++)
  {
    for (int j = 0; j < vertex; j++)
    {
      cout<<AdjMatrix[i][j]<<" ";
    }
    cout<<endl;
  }
}


void UndirecctedweightGraphTraversalandInsertion(){
  int vertex,edges;cin>>vertex>>edges;
  vector<vector<int>>AdjMatrix(vertex,vector<int>(vertex,0));

  int u,v,weight;
  for (int i = 0; i < edges; i++)
  {
    cin>>u>>v>>weight;
    AdjMatrix[u][v] = weight;
    AdjMatrix[v][u] = weight;
  }

  // for (int i = 0; i < vertex; i++)
  // {
  //   for (int j = 0; j < vertex; j++)
  //   {
  //     cout<<AdjMatrix[i][j]<<" ";
  //   }
  // cout<<endl;    
  // }

}

void DirectedUnweightedGraph(){
  int vertex,edges;
  cin>>vertex>>edges;

  vector<vector<bool>> AdjMatrix(vertex,vector<bool>(vertex,0));
  int u,v;
  for (int i = 0; i < edges; i++)
  {
    cin>>u>>v;
    AdjMatrix[u][v] = 1;
  }
  
  for (int i = 0; i < vertex; i++)
  {
    for (int j = 0; j < vertex; j++)
    {
      cout<<AdjMatrix[i][j]<<" ";
    }
    cout<<endl;
  }
  
}
int main(int argc, char const *argv[])
{
  // UndirecctedweightGraphTraversalandInsertion(); 
  DirectedUnweightedGraph(); 
  return 0;
}
