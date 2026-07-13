#include<bits/stdc++.h>
using namespace std;
void ShortestPathBFS(int src,int n,vector<vector<int>>& adj){
  vector<int> dist(n,INT_MAX);
  queue<int> q;
  dist[src] = 0;
  q.push(src);

  while (!q.empty())
  {
    int node = q.front();
    q.pop();
    
    for(int neighbour:adj[node]){
      if (dist[node]+1<dist[neighbour])
      {
        dist[neighbour] = dist[node]+1;
        q.push(neighbour);
      }
      
    }
  }

  for (int i = 0; i < n; i++)
  {
    if (dist[i]==INT_MAX)
    {
      cout<<i<<" -> Unreached\n "; 
    }else{
      cout<<i<<" -> "<<dist[i]<<"\n";
    }
    
  }
}


void TopoSort(int node,vector<vector<pair<int,int>>>& adj,vector<bool>& visited,stack<int>& st){
  visited[node] = 1;

  for(auto x:adj[node]){
    int edge = x.first;
    if (!visited[edge])
    {
      TopoSort(edge,adj,visited,st);
    }
    
  }
  st.push(node);
}


void ShortestPathDAG(int src,int n,vector<vector<pair<int,int>>>& adj){
  vector<bool> visited(n,false);
  stack<int> s;

  for (int i = 0; i < n; i++)
  {
    if (!visited[i])
    {
      TopoSort(i,adj,visited,s);
    }
  }


  vector<int> dist(n,INT_MAX);
  dist[src] = 0;
  while (!s.empty())
  {
    int node = s.top();
    s.pop();
    if(dist[node]!=INT_MAX){
      for(auto edge:adj[node]){
        int neighbour = edge.first;
        int weight = edge.second;
        if (dist[node]+weight<dist[neighbour])
        {
          dist[neighbour] = dist[node]+weight;
        }
        
      }
    }
  }
  
  
}

int main(int argc, char const *argv[])
{
  int n= 5;
  vector<vector<int>> adj(n);
  adj[0].push_back(1);
  adj[0].push_back(2);
  adj[1].push_back(2);
  adj[1].push_back(3);
  adj[3].push_back(4);

  ShortestPathBFS(0,n,adj);
  return 0;
}
