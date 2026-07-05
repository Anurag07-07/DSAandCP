// Subarray sum divisible by k
#include<bits/stdc++.h>
using namespace std;

void SubarraySumDivisiblebyK(vector<int>& nums,int K){
  int sum = 0;
  unordered_map<int,int> mp;
  mp[0] = 1;
  int count = 0;
  for(int x:nums){
    sum+=x;
    int rem = sum%K;
    if (rem<0)
      rem = rem+K;
    
    if (mp.count(rem))
    {
      count+=mp[rem];
    }

    mp[rem]++;
  }
}

//Subarray Product Less than K
// K = 999 
//Sliding Window Protocol 
/*
Start from 1 and multiply each element 
If the value is less than k in count add the size of window 
WHy ?
 consider window [5,10] now we get 20 so window become [5,10,20] 
 which is product less than k this is one subarray another one is 
 20*10 which is less than k and same for 20 only 
 so for particular number there are window size subarray
 now if product is greater than k remove last value form window and 
 divide the product by that value
*/

int Solution(vector<int>& nums,int k){
  int start = 0;
  int end = 0;
  int product = 1;
  int count = 0;
  int n = nums.size();
  while (end<n)
  {
    product*=nums[end];
    while (product>=k && start<=end)
    {
      product/=nums[start];
      start++;
    }

    count += end-start+1;
    end++;
    
  }
  return count;
}

// LC 2302

int main(int argc, char const *argv[])
{
  vector<int> nums1{3,5,6,3,9,4,6,9};
  vector<int> nums2{2,5,10,8,100,1000,515};
  return 0;
}
