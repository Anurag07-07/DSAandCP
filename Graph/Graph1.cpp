#include<bits/stdc++.h>
using namespace std;

// void UndirectedUnweightGraph(){
//   int vertics,edges;
//   cin>>vertics>>edges;
//   vector<vector<bool>> adjMatrix(vertics,vector<bool>(vertics,0));
//   int u,v;
  

//   for (int i = 0; i < edges; i++)
//   {
//     cin>>u>>v;
//     adjMatrix[u][v]  = 1;
//     adjMatrix[v][u]  = 1;
//   }

//   for (int i = 0; i < vertics; i++)
//   {
//     for (int j = 0; j <vertics; j++)
//     {
//       cout<<adjMatrix[i][j]<<" ";
//     }
//     cout<<endl;
//   }
  
// }


// void WeightUndirectedGraph(){
//   int vertics,edges;
//   cin>>vertics>>edges;

//   vector<vector<int>> adjMatrix(vertics,vector<int>(vertics,0));

//   int u,v,weight;
//   for (int i = 0; i < edges; i++)
//   {
//     cin>>u>>v>>weight;
//     adjMatrix[u][v] = weight;
//     adjMatrix[v][u] = weight;
//   }

//   for (int i = 0; i < vertics; i++)
//   {
//     for (int j = 0; j < vertics; j++)
//     {
//       cout<<adjMatrix[i][j]<<" "; 
//     }
//     cout<<endl;
//   }
// }

// void DirectedUnweight(){
//   int vertics,edges;
//   cin>>vertics>>edges;
  

//   vector<vector<bool>> adjMatrix(vertics,vector<bool>(vertics,0));

//   int u,v;
//   for (int i = 0; i < edges; i++)
//   {
//     cin>>u>>v;
//     adjMatrix[u][v] = 1;
//   }

//   for (int i = 0; i < vertics; i++)
//   {
//     for (int j = 0; j < vertics; j++)
//     {
//       cout<<adjMatrix[i][j]<<" ";
//     }
//     cout<<endl;
//   }
// }

// void Directedweight(){
//   int vertics,edges;
//   cin>>vertics>>edges;
  

//   vector<vector<int>> adjMatrix(vertics,vector<int>(vertics,0));

//   int u,v,weight;
//   for (int i = 0; i < edges; i++)
//   {
//     cin>>u>>v>>weight;
//     adjMatrix[u][v] = weight;
//   }

//   for (int i = 0; i < vertics; i++)
//   {
//     for (int j = 0; j < vertics; j++)
//     {
//       cout<<adjMatrix[i][j]<<" ";
//     }
//     cout<<endl;
//   }
// }

void UnidirectList(){
 int vertics,edges;cin>>vertics>>edges;

 vector<vector<pair<int,int>>> adjList(vertics+1);

 int u,v,weight;
 for(int i = 0;i<edges;i++){
   cin>>u>>v>>weight;
   adjList[u].push_back(make_pair(v,weight));
   adjList[v].push_back(make_pair(u,weight));
 }

 for(int i = 0;i<vertics;i++){
   cout<<i<<" --> ";
   for(int j = 0;j<adjList[i].size();j++){
   	cout<<"("<<adjList[i][j].first<<" "<<adjList[i][j].second<<")";
   }
   cout<<endl;
 }
}

void DirectList(){
 int vertics,edges;cin>>vertics>>edges;

 vector<vector<int>> adjList(vertics+1);

 int u,v;
 for(int i = 0;i<edges;i++){
   cin>>u>>v;
   adjList[u].push_back(v);
 }

 for(int i = 0;i<vertics;i++){
   cout<<i<<" --> ";
   for(int j = 0;j<adjList[i].size();j++){
    cout<<adjList[i][j]<<" ";
   }
   cout<<endl;
 }
}

void DirectListWeight(){
 int vertics,edges;cin>>vertics>>edges;

 vector<vector<pair<int,int>>> adjList(vertics+1);

 int u,v,weight;
 for(int i = 0;i<edges;i++){
   cin>>u>>v>>weight;
   adjList[u].push_back(make_pair(v,weight));
 }

 for(int i = 0;i<vertics;i++){
   cout<<i<<" --> ";
   for(int j = 0;j<adjList[i].size();j++){
   	cout<<"("<<adjList[i][j].first<<" "<<adjList[i][j].second<<")";
   }
   cout<<endl;
 }
}


int main(int argc, char const *argv[])
{
  // UndirectedUnweightGraph();
  // WeightUndirectedGraph();
  // Directedweight();
  //UndirectedUNweightedListGraph();
  // UnidirectList();
  // DirectList();
  DirectListWeight();
  return 0;
}
