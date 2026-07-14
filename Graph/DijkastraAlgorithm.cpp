#include<bits/stdc++.h>
using namespace std;

int minDist(vector<int>& dist,vector<bool>& visited,int n){
  //abhi koi mila nahi to yahi maan liya
  int mini =  INT_MAX;
  int mini_node = -1;

  //Ab Dhundhte hai min
  for (int i = 0; i < n; i++)
  {
    //Agar Unvisited hai tabhi consider hoga
    //Agar Wo Min se chota hai
    if (!visited[i] && dist[i]<mini)
    {
      mini = dist[i];
      mini_node = i;
    }
    
  }
  return mini_node;
}
void Dijkastraarray(int src,vector<vector<pair<int,int>>>& graph,int n){
  //Initially Koi Visited nahi hai
  //Sabki Distance max and intial Visited false
  vector<int> dist(n,INT_MAX);
  vector<bool> visited(n,false);

  //Abhi jaha khada hu uska distance 0
  dist[src] = 0;
  //Ab Ek node to set hai to baki bache n-1 node ko visit karna hai 
  for (int i = 0; i < n-1; i++)
  {
    //Ab Sabse Chota Unvisited Node Dhundho
    int u = minDist(dist,visited,n); 
    //Agar Mini mila hi nahi 
    if (u==-1)
    {
      break;
    }

    //Minimum milte hi hi usko viisted mark kar do 
    visited[u] = true;

    //Baki Ab Usse Connect Node ko Explore karo
    for(auto x:graph[u]){
      int v = x.first;
      int weight = x.second;

      //Ab Dekho ki Es node se agle Node par jane me jo nya rasta nikla wo minimum hai to update kar do distance
      if (!visited[v] && dist[u]!=INT_MAX && dist[u]+weight<dist[v])
      {
        dist[v] = dist[u]+weight;
      }
      
    }
  }

  for (int i = 0; i < n; i++)
  {
    cout<<i<<" "<<dist[i]<<endl;
  }
  
  
}

void Dijkastra(int src,vector<vector<pair<int,int>>>& graph,int n){
  //Select the Node from where we start
  //Find The Shortest Path using min heap maybe 
  //Reach the Index and mark them as visited
  //Perform the Operation till all node is node is not visited

  //Abhi koi node visited nahi hai 
  vector<int> dist(n,INT_MAX);

  //Ab Jis Node se chalu kiya uski distance 0
  dist[src] = 0;

  //Sare Connected Node ko heap me daal do min heap ek baar me
  //Min Node mil jayega
  priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> q;

  //Ab Har Node and Uska Distance Store kar do Heap me
  q.push({0,src});
  while (!q.empty())
  {
    //Abhi Jo node visit ho gya
    int current_node = q.top().second;
    //Us Node ki distance
    int current_dist = q.top().first;
    q.pop();

    //Ab Nya Node daalo 
    //Pehle Ye Check kar lo ki kya node ka distance better to nahi hai
    //Better Matlab uski distance pehle se hi kam hai  
    if (current_dist>dist[current_node]) continue;

    //Nahi To Phir update karo distance and queue me daal do
    for(auto x:graph[current_node]){
      int neighbour = x.first;
      int weight = x.second;

      if (dist[current_node]+weight<dist[neighbour])
      {
        dist[neighbour] = dist[current_node]+weight;
        q.push({dist[neighbour],neighbour});
      }
      
    }
    
  }

  for (int i = 0; i < n; i++)
    cout<<i<<" "<<dist[i]<<"\n";
}

vector<int> shortestPath(int V,int m,vector<vector<int>>& graph){
  vector<pair<int,int>> adj[V+1];
  for(int i = 0;i<m;i++){
    int u = graph[i][0];
    int v = graph [i][1];

    int weight = graph[i][2];
    adj[u].push_back({v,weight});
    adj[v].push_back({u,weight});
  }

  vector<bool> Explored(V+1,0);
  vector<int> dist(V+1,INT_MAX);

  vector<int> parent(V+1,-1);
  priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> q;
  q.push({0,1});
  dist[1] = 0;

  while (!q.empty())
  {
    int node = q.top().second;
    q.pop();
    if (Explored[node])
    {
      continue;
    }

    Explored[node] = 1;
    for (int i = 0; i < adj[node]; i++)
    {
      int  neighbour = adj[node][j].first;
      int  weight = adj[node][j].second;

      if (!Explored[neighbour]&&dist[node]+weight<dist[neighbour])
      {
        q.push({dist[neighbour],neighbour});
        parent[neighbour] = node;
      }
      
    }
  }

  vector<int> path;
  if (parent[V]==-1)
  {
    path.push_back(-1);
    return path;
  }
  
  int dest = V;
  while (dest!=-1)
  {
    path.push_back(dest);
    dest = parent[dest];
  }

  path.push_back(dist[V]);
  reverse(path.begin(),path.end());

  return path;
  
}

int main(int argc, char const *argv[])
{

  int n = 5;
  vector<vector<pair<int,int>>> graph(n);
  graph[0].push_back({1,4});
  graph[0].push_back({2,2});
  graph[0].push_back({2,3});
  graph[0].push_back({3,2});
  graph[0].push_back({4,3});
  graph[0].push_back({1,1});
  graph[0].push_back({3,4});
  graph[0].push_back({4,5});
  graph[0].push_back({4,1});
  Dijkastra(0,graph,n);
  return 0;
}
