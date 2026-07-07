#include<bits/stdc++.h>
using namespace std;

void BFS(){
  //Create a Boolean Array for visited element
  vector<bool> visited(vertics,false);

  //Use Queue
  int start = 0;
  visited[start] = true;
  queue<int> q;
  q.push(start);

  while(!q.empty()){
     //Find the Topmost Element
     int curr = q.front();
     q.pop();

     //Print the Current Element
     cout<<curr<<" ";

     //Insert all the Element
     for(int x:adjList[curr]){
     	if(visited[x]==false){
	   visited[x] = true;
	   q.push(x);
	}
     }
  }
}
