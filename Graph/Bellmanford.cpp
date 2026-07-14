#include<bits/stdc++.h>
using namespace std;

//Undirected me nahi lagega
//Negative weight me bhi nahi lagega
vector<int> Bellman(int V,vector<vector<int>>& edges,int S){
  vector<int> dist(V,1e8);
  dist[S] = 0;
  int e = edges.size();

  bool flag = 0;

  for (int i = 0; i < V; i++)
  {
    //Relax all the Edges
    for (int j = 0; j < e; j++)
    {
      int u = edges[j][0];
      int v = edges[j][1];
      int weight = edges[j][2];

      if(dist[u]==1e8){
        continue;
      }

      if (dist[u]+weight<dist[v])
      {
        flag = 1;
        dist[v] = dist[u]+weight;
      }
      
    }
    

    if (!flag)
    {
      return dist;
    }
    
  }

  for (int i = 0; i < V; i++)
  {
    //Relax all the Edges
    for (int j = 0; j < e; j++)
    {
      int u = edges[j][0];
      int v = edges[j][1];
      int weight = edges[j][2];

      if (dist[u]+weight<dist[v])
      {
        vector<int> ans;
        ans.push_back(-1);
        return ans;
      }
      
    }
    
  }
  
}
int main(int argc, char const *argv[])
{
  /* code */
  return 0;
}
