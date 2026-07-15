#include<bits/stdc++.h>
using namespace std;
long long binpow(long long a,long long n){
  if (n==0)
  {
    return 1;
  }
  long long res = binpow(a,n/2);
  if (n%2==0)
  {
    return res*res;
  }else{
    return res*res*a;
  }
  
}

long long binpow(long long a,long long b){
  long long res = 1;
  while (b>0)
  {
    if (b&1==1)
      res = res*a;
    
    a = a*a;
    b = b>>1;  
  }
}

long long bitpow(long long a,long long b,long long m){
  long long res = 1;
  while (b)
  {
    if (b&1)
    {
      res = (res*a)%m;
    }
    a = (a*a)%m;
    b = b>>1;
  }
  return res;  
}

int main(int argc, char const *argv[])
{
  return 0;
}