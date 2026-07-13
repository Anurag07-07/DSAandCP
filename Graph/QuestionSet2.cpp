#include<bits/stdc++.h>
using namespace std;

bool PrerequisiteTask(){
  int N = 4;int P = 3;
  vector<pair<int,int>> pre = {{1,0},{2,1},{3,2}};
  /*
  Graph me cycle aayi to khel kahtam
  Use Khan Algorithm and check if all not are visited or not 
  if not it means size != N  Cycle Present
  Return false

  */ 

 vector<int> adjList[N];
 vector<int> Indegree(N,0);
  for (int i = 0; i < P; i++)
  {
    adjList[pre[i].second].push_back(pre[i].first);
    Indegree[pre[i].first]++;
  }

  //Kahn Algo
  queue<int> q;
  for (int i = 0; i < N; i++)
  {
    if (!Indegree[i])
      q.push(i);
      int count = 0;

    while (!q.empty())
    {
      int node = q.front();
      q.pop();
      count++;

      for (int j = 0; j < adjList[node].size(); j++)
      {
        Indegree[adjList[node][j]]--;
        if(!Indegree[adjList[node][j]])
        q.push(Indegree[adjList[node][j]]);
      }
      
    }
    
    return count==N;
  }
  
  //Size == N No Cycle all task Completed
}



bool FindOrder(){
  int N = 4;int P = 3;
  vector<vector<int,int>> pre = {{1,0},{2,1},{3,2}};
  /*
  Graph me cycle aayi to khel kahtam
  Use Khan Algorithm and check if all not are visited or not 
  if not it means size != N  Cycle Present
  Return false

  */ 

 vector<int> adjList[N];
 vector<int> Indegree(N,0);
  for (int i = 0; i < P; i++)
  {
    adjList[pre[i][1]].push_back(pre[i][0]);
    Indegree[pre[i][0]]++;
  }

  //Kahn Algo
  queue<int> q;
  for (int i = 0; i < N; i++)
  {
    if (!Indegree[i])
      q.push(i);
    vector<int> ans;
    while (!q.empty())
    {
      int node = q.front();
      q.pop();
      ans.push_back(node);

      for (int j = 0; j < adjList[node].size(); j++)
      {
        Indegree[adjList[node][j]]--;
        if(!Indegree[adjList[node][j]])
        q.push(Indegree[adjList[node][j]]);
      }
      
    }

    vector<int> temp;
    
    return ans.size()==N ? temp;
  }
  
}

string AlienDictionary(string dict[],int K,int N){
//  Create Adjancency List 
//  Apply Kahn Algo  
int K = 4; //Use first 4 char of english alphabet
vector<int > adjList[K];
vector<int> Indegree(K,0);

  for (int i = 0; i < N; i++)
  {
    string str1 = dict[i],str2 = dict[i+1];
    int j = 0,k = 0;
    while (j<str1.size() && k<str2.size() && str1[j]==str2[k] )
    {

      if (j==str1.size())
        continue;
      
      j++;
      k++;
      adjList[str1[j]-'a'].push_back(str2[k]-'a');
      Indegree[str2[k]-'a']++;
    }


    //Kahn Algo 

    
    queue<int> q;
    for (int i = 0; i < K; i++)
    {
      if (!Indegree[i])
        q.push(i);
        string ans;
      while (!q.empty())
      {
        int node = q.front();
        q.pop();
        char c = 'a'+node;
        ans+=c;

        for (int j = 0; j < adjList[node].size(); j++)
        {
          Indegree[adjList[node][j]]--;
          if(!Indegree[adjList[node][j]])
          q.push(Indegree[adjList[node][j]]);
        } 
      }
    }
    return ans;
}




int MinimumTime(){
  vector<int> adj[n];
  for (int i = 0; i < relations.size(); i++)
  {
    adj[realtions[i][0]-1].pushback(realtions[i][1]-1);
  }

  vector<int> indegree(n,0);
  for (int i = 0; i < n; i++)
  {
    for (int j = 0; j < adj[i].size(); j++)
    {
      indegree[adj[i][j]]++;
    }
    
  }

  queue<int> q;
  for(int i = 0;i<n;i++)
  if(!indegree[i])
  q.push(i);

  //Maximum Time To Complete Previous Course
  vector<int> courseTime(n,0);
  while (!q.empty())
  {
    int  node = q.front();
    q.pop();

    for (int j = 0; j < adjList[node].size(); j++)
    {
      indegree[adjList[node][j]]--;
      if (!indegree[adjList[node][j]])
      {
        q.push(adjList[node][j]);

        //maximum Time To Complete Previous Course + Present Course Time
        courseTime[adjList[node][j]] = max(courseTime[adjList[node][j]],courseTime[node]+time[node]);
      }
      
    }
    
  }

  int ans = 0;
  for (int i = 0; i < n; i++)
  {
    ans = max(ans,courseTime[i]+time[i]);
  }
    
  return ans;
}

int main(int argc, char const *argv[])
{
  /* code */
  return 0;
}
