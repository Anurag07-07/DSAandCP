#include<bits/stdc++.h>
using namespace std;
void SubarraySumEqualZero(vector<int>& nums){
  //Brute
  int total = 0;
  int n = nums.size();
  for (int i = 0; i < n; i++)
  {
    for (int j = i; j < n; j++)
    {
      int sum = 0;
        for (int k = i; k <= j; k++)
        {
          sum += nums[k];
        }
      if (sum==0)
      {
        total++;
      }
    }
  }

  //Better

  // vector<int> psum(n,0);
  // psum[0] = nums[0];
  // for (int i = 1; i < n; i++)
  // {
  //   psum[i] = psum[i-1]+nums[i];
  // }
  

  // int total = 0;
  // int n = nums.size();
  // for (int i = 0; i < n; i++)
  // {
  //   for (int j = i; j < n; j++)
  //   {
  //     int sum = 0;
  //     if (i==0)
  //     {
  //       sum = psum[j];
  //     }else{
  //       sum = psum[j]-psum[i-1];
  //     }
  //     if (sum==0)
  //     {
  //       total++;
  //     }
  //   }
  // }
  

  //Optimal PrefixSsum + Hashmap
  // unordered_map<int,int> mp;
  // mp[0] = 1;
  // int total = 0;
  // int sum = 0;
  // for(int x:nums){
  //   sum +=x;
  //   if (mp.count(sum))
  //   {
  //     total+=mp[sum];
  //   }
  //   //Increase the Count that how many times this subarray with sum = some value came  
  //   mp[sum]++;
  // }
}

void SubarraySumEqualK(vector<int>& nums,int K){
  //Brute
  // int total = 0;
  // int n = nums.size();
  // for (int i = 0; i < n; i++)
  // {
  //   for (int j = i; j < n; j++)
  //   {
  //     int sum = 0;
  //       for (int k = i; k <= j; k++)
  //       {
  //         sum += nums[k];
  //       }
  //     if (sum==K)
  //     {
  //       total++;
  //     }
  //   }
  // }

  //Better

  // vector<int> psum(n,0);
  // psum[0] = nums[0];
  // for (int i = 1; i < n; i++)
  // {
  //   psum[i] = psum[i-1]+nums[i];
  // }
  

  // int total = 0;
  // int n = nums.size();
  // for (int i = 0; i < n; i++)
  // {
  //   for (int j = i; j < n; j++)
  //   {
  //     int sum = 0;
  //     if (i==0)
  //     {
  //       sum = psum[j];
  //     }else{
  //       sum = psum[j]-psum[i-1];
  //     }
  //     if (sum==K)
  //     {
  //       total++;
  //     }
  //   }
  // }
  

  //Optimal PrefixSum + Hashmap
  unordered_map<int,int> mp;
  mp[0] = 1;
  int total = 0;
  int sum = 0;
  for(int x:nums){
    sum +=x;
    if (mp.count(sum-K))
    {
      total+=mp[sum-K];
    }
    //Increase the Count that how many times this subarray with sum = some value came  
    mp[sum]++;
  }
}
int main(int argc, char const *argv[])
{
  vector<int> nums{0,0,5,5,0,0};
  return 0;
}
