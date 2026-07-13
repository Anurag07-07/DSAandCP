#include<bits/stdc++.h>
using namespace std;
int main(int argc, char const *argv[])
{
  vector<int> arr{1,2,3,4,5};
  arr.resize(arr.size()+1);
  int elem;cin>>elem;
  for (int i = arr.size()-2; i >=0 ; i--)
  {
    arr[i+1] =  arr[i];
  }
  arr[0]  = elem;

  for(int x:arr){
    cout<<x<<" " ;
  }
  
  return 0;
}
