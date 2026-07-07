#include <bits/stdc++.h>
using namespace std;


class Graph
{
public:
  int vertics, edges;
  int u, v;
  vector<vector<int>> adjList;
  void UndirectUnweightedGraph()
  {
    cin >> vertics >> edges;

    adjList.resize(vertics + 1);
    for (int i = 0; i < edges; i++)
    {
      cin >> u >> v;
      adjList[u].push_back(v);
      adjList[v].push_back(u);
    }
  }


  void BFS()
  {
    int start = 0;
    // Visited Array
    vector<bool> visited(vertics, false);

    queue<int> q;
    // Pehla Node Visited  and ab usko Push kar do
    visited[start] = true;
    q.push(start);

    while (!q.empty())
    {
      // Pehla wala nikalo
      int elem = q.front();
      q.pop();
      cout<<elem<<" ";
      // Sare Neigbour daal do
      for (int x : adjList[elem])
      {
        if (visited[x]==false)
        {
          visited[x] = true;
          q.push(x);
        }
      }
    }
  }

  void DFSRecursive(int node,vector<vector<int>>& adj,vector<bool>& visited){
    //Current Node ko visited Mark Kar do
    visited[node] = 1;
    cout<<node<<" ";

    //Use Sare neighbour par loop chalao
    for(int x:adj[node]){
      // if not visited store it
      if (!visited[x])
      {
        DFSRecursive(x,adj,visited);
      }
    }    
  }

  void DFSIterative(){
    vector<int> visited(vertics,false);
    int start = 0;
    stack<int> st;
    st.push(start);
    visited[start] = true;

    while (!st.empty())
    {
      int temp = st.top();
      st.pop();
      cout<<temp<<endl;

      for(int x:adjList[temp]){
        if (!visited[x])
        {
          visited[x] = true;
          st.push(x);
        }
      }
    }
  }

  bool isCycleBFS(int start,vector<bool>& visited){
    queue<pair<int,int>> q;
    q.push(make_pair(start,-1));
    visited[start] = true;
    while (!q.empty())
    {
      pair<int,int> temp = q.front();
      q.pop();

      int node = temp.first;
      int parent = temp.second;

      for(int x:adjList[node]){
        if (!visited[x])
        {
          visited[x] = true;
          q.push(make_pair(x,node));
        }else if (parent!=x)
        {
          return true;
        }
      }
    }
    return false;
  }
  
  bool isCycleDFS(int start,int parent,vector<bool>& visited){
    visited[start] = true;

    for(int x:adjList[start]){
      if (!visited[x])
      {
        if (isCycleDFS(x,start,visited))
        {
          return true;
        }
      }else if (x!=parent)
      {
        return true;
      }
    }
    return false;
  }

  bool detectCycleBFS(int V) {
    vector<bool> visited(V,false);

    for (int i = 0; i < V; i++)
    {
      if (!visited[i])
      {
        if (isCycleBFS(i,visited))
        {
          return true;
        }
        
      }
      
    }
    return false;
  }

  bool detectCycleDFS(int V) {
    vector<bool> visited(V,false);

    for (int i = 0; i < V; i++)
    {
      if (!visited[i])
      {
        if (isCycleDFS(i,-1,visited))
        {
          return true;
        }
      }
    }
    return false;
  }
};



int main(int argc, char const *argv[])
{
  Graph g;
  g.UndirectUnweightedGraph();
  g.BFS();
  return 0;
}
