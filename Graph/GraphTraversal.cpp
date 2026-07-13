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
      cout << elem << " ";
      // Sare Neigbour daal do
      for (int x : adjList[elem])
      {
        if (visited[x] == false)
        {
          visited[x] = true;
          q.push(x);
        }
      }
    }
  }

  void DFSRecursive(int node, vector<vector<int>> &adj, vector<bool> &visited)
  {
    // Current Node ko visited Mark Kar do
    visited[node] = 1;
    cout << node << " ";

    // Use Sare neighbour par loop chalao
    for (int x : adj[node])
    {
      // if not visited store it
      if (!visited[x])
      {
        DFSRecursive(x, adj, visited);
      }
    }
  }

  void DFSIterative()
  {
    vector<int> visited(vertics, false);
    int start = 0;
    stack<int> st;
    st.push(start);
    visited[start] = true;

    while (!st.empty())
    {
      int temp = st.top();
      st.pop();
      cout << temp << endl;

      for (int x : adjList[temp])
      {
        if (!visited[x])
        {
          visited[x] = true;
          st.push(x);
        }
      }
    }
  }

  bool isCycleBFS(int start, vector<bool> &visited)
  {
    queue<pair<int, int>> q;
    q.push(make_pair(start, -1));
    visited[start] = true;
    while (!q.empty())
    {
      pair<int, int> temp = q.front();
      q.pop();

      int node = temp.first;
      int parent = temp.second;

      for (int x : adjList[node])
      {
        if (!visited[x])
        {
          visited[x] = true;
          q.push(make_pair(x, node));
        }
        else if (parent != x)
        {
          return true;
        }
      }
    }
    return false;
  }

  bool isCycleDFS(int start, int parent, vector<bool> &visited)
  {
    visited[start] = true;

    for (int x : adjList[start])
    {
      if (!visited[x])
      {
        if (isCycleDFS(x, start, visited))
        {
          return true;
        }
      }
      else if (x != parent)
      {
        return true;
      }
    }
    return false;
  }

  bool detectCycleBFS(int V)
  {
    vector<bool> visited(V, false);

    for (int i = 0; i < V; i++)
    {
      if (!visited[i])
      {
        if (isCycleBFS(i, visited))
        {
          return true;
        }
      }
    }
    return false;
  }

  bool detectCycleDFS(int V)
  {
    vector<bool> visited(V, false);

    for (int i = 0; i < V; i++)
    {
      if (!visited[i])
      {
        if (isCycleDFS(i, -1, visited))
        {
          return true;
        }
      }
    }
    return false;
  }

  void DFSTopo()
  {
    visited[node] = -1;

    for (int j = 0; j < adjList[node]; j++)
    {
      if (!visited[adj][node])
        ;
      {
        DFSTopo(adj[node][j], adj, visited, s)
      }
    }

    s.push(node);
  }

  bool isBipartite(int V)
  {
    vector<int> color(V, -1);
    queue<int> q;

    for (int i = 0; i < V; i++)
    {
      if (color[i] == -1)
      {
        q.push(i);
        color[i] = 0;

        while (!q.empty())
        {
          int node = q.front();
          q.pop();

          for (int j = 0; j < adjList[node].size(); j++)
          {
            // Color not assigned to them
            if (color[adjList[node][j]] == -1)
            {
              color[adjList[node][j]] = (color[node] + 1)%2;
              q.push(adjList[node][j]);
            }
            // Color is already assigned
            else
            {
              if (color[node] == color[adjList[node][j]])
              {
                return 0;
              }
            }
          }
        }
      }
    }
    return 1;
  }


  bool isBDFS(int node,vector<int>& color){
    for(int x:adjList[node]){
      if (color[x]==-1)
      {
        color[x] = (color[node]+1)%2;
        if (!isBDFS(x,color))
        {
          return 0;
        }else{
          if (color[node]==color[x])
          {
            return 0;
          }
        }
      }
    }
    return 1;    
  }

  bool isBipartite(int V){
    vector<int> color(V,-1);

    for (int i = 0; i < V; i++)
    {
      if (color[i]==-1)
      {
        color[i] = 0;
        if (isBDFS(i,color))
        {
          return 0;
        }
        
      }
      
    }

    return 1;
    
  }


  bool isBipartiteGraph(int V){
    //Color array to track visited
    vector<int> color(V,-1);
    //Create queue to insert neighbour
    queue<int> q;
    for (int i = 0; i < V; i++)
    {
      //For first Node
      if (color[i]==-1)
      {
        color[i] = 0;
        q.push(i);

      //Insert the Child
      while (!q.empty())
      {
        //Find the parent
        int parent = q.front();
        q.pop();
        for(int x:adjList[parent]){
          if (color[x]==-1)
          {
            color[x] = (color[parent]+1)%2;
            q.push(x);
          }else{
            if (color[parent]==color[x])
            {
              return 0;
            }
            
          }
        }
      }
    }
    }
    return 1;
  }

  void TopoSort(int V)
  {
    // Find DFS
    vector<int> visited(V, 0);
    stack<int> s;

    for (int i = 0; i < V; i++)
    {
      if (!visited[i])
        DFSTopo(i, visited, s);
    }

    vector<int> ans;
    while (!s.empty())
    {
      ans.push_back(s.top())
          s.pop();
    }
  }

  void KhanAlgorithm(int V)
  {
    vector<int> ans;
    vector<int> Indegree(V, 0);

    for (int i = 0; i < V; i++)
    {
      for (int j = 0; j < adjList[i].size(); j++)
      {
        Indegree[adjList[i][j]]++;
      }
    }

    queue<int> q;

    for (int i = 0; i < V; i++)
    {
      if (Indegree[i] == 0)
        q.push(i);

      while (!q.empty())
      {
        int node = q.front();
        q.pop();
        ans.push_back(node);

        for (int j = 0; j < adjList[node].size(); j++)
        {
          Indegree[adjList[node][j]]--;
          if (Indegree[adjList[node][j]] == 0)
          {
            q.push(adjList[node][j]);
          }
        }
      }
    }
    return ans;
  }

  bool DetectCycleDirected(int Node, vector<bool> &path, vector<bool> &visited)
  {
    visited[Node] = 1;
    path[Node] = 1;
    for (int i = 0; i < adjList[Node].size(); i++)
    {
      if (path[adjList[Node][i]])
        return 1;

      if (visited[adjList[Node][i]])
        continue;

      if (DetectCycleDirected(adjList[Node][i], path))
        return 1;
    }

    path[Node] = 0;
    return 0;
  }

  bool CycleDetectionPath(int V)
  {
    vector<bool> path(V, 0);
    vector<bool> visited(V, 0);
    for (int i = 0; i < V; i++)
    {
      if (!visited[i] && DetectCycleDirected(i, path, visited))
      {
        return 1;
      }
    }

    return 0;
  }

  bool CycleDetectionKahn(int V)
  {
    vector<int> indegree(V, 0);

    // Calculate indegree
    for (int i = 0; i < V; i++)
    {
      for (int j = 0; j < adjList[i].size(); j++)
      {
        indegree[adjList[i][j]]++;
      }
    }

    queue<int> q;

    // Push all nodes with indegree 0
    for (int i = 0; i < V; i++)
    {
      if (indegree[i] == 0)
        q.push(i);
    }

    int count = 0;

    while (!q.empty())
    {
      int node = q.front();

      q.pop();
      count++;

      for (int j = 0; j < adjList[node].size(); j++)
      {
        indegree[adjList[node][j]]--;

        if (indegree[adjList[node][j]] == 0)
        {
          q.push(adjList[node][j]);
        }
      }
    }
    return count != V;
  }

  void DFSTOPO(int node, vector<int> &visited, stack<int> &st)
  {
    visited[node] = true;

    for (int x : adjList[node])
    {
      if (!visited[x])
      {
        visited[x] = true;
        DFSTOPO(x, visited, st);
      }
    }

    st.push(node);
  }

  void TopoSort(int V)
  {
    vector<int> visited(V, false);
    stack<int> st;
    for (int i = 0; i < V; i++)
    {
      if (!visited[i])
      {
        DFSTOPO(i, visited, st);
      }
    }

    vector<int> ans;
    while (!st.empty())
    {
      ans.push_back(st.top());
      st.pop();
    }
  }
};

int main(int argc, char const *argv[])
{
  Graph g;
  g.UndirectUnweightedGraph();
  g.BFS();
  return 0;
}
