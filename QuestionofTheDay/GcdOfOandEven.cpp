#include<bits/stdc++.h>
using namespace std;
int main(int argc, char const *argv[])
{
  int n;cin>>n;
  int sumEven = 0;
  int sumOdd = 0;
  for (int i = 1; i <= 2*n; i++)
  {
    if (i%2==0)
    {
      sumEven+=i;
    }else{
      sumOdd+=i;
    }
  }

  int ans = __gcd(sumEven,sumOdd);
  

  
  return 0;
}
