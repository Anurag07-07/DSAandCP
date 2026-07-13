#include<bits/stdc++.h>
using namespace std;
int main(int argc, char const *argv[])
{
  long long t;cin>>t;
  while (t--)
  {
    int n ;cin>>n;
    if (n==2)
    {
      cout<<-1<<endl;
      continue;
    }
    
    vector<long long> psum(n,0);
    psum[0] = 1;
    psum[1] = 2;
    long long sum = 3;
    
    for (int i = 2; i < n; i++)
    {
      psum[i] = sum;
      sum += psum[i];
    }
  
    for(long long x:psum){
      cout<<x<<" ";
    }
  }
  

  return 0;
}
