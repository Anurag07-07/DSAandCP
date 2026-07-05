#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

class Solution {
public:
    int LengthofLongestSubarraywithAtmostKFrequency(vector<int>& nums,int k) {
        int  start = 0;
        int end = 0;
        int n = nums.size();
        unordered_map<int,int> count;
        int len = 0;
        while (end<n)
        {
          count[nums[end]]++;
          while (count[nums[end]]>k)
          {
            count[nums[start]]--;
            start++;
          }
          
          len = max(len,end-start+1);
          end++;
        }
        return len;
    }

    int CountSubarrayWhereMaxElementAppearAtLeastKTimes(vector<int>& nums,int k) {
        
      //Increase window size till size != k 
      //when size equal to k  decrease the size 
      //Find Max
        int  start = 0;
        int end = 0;
        int n = nums.size();
        int maxelem = *max_element(nums.begin(),nums.end());
        int count = 0;
        int total = 0;
        while (end<n)
        {
          if (nums[end]==maxelem)
            count++;
          while (count==k)
          {
            total+=n-end;
            if (nums[start]==maxelem)
            {
              count--;
            }
           start++; 
          }
          end++;
        }
      return total;   
    }

    int SubarraywithKDifferentIntegerAtLeast(vector<int>& nums,int k){
      int total = 0;
      unordered_map<int,int> freq;
      int start = 0,end = 0,n = nums.size(),count=0;
      while (end<n)
      {
        freq[nums[end]]++;
        if (freq[nums[end]]==1)
        count++;
        
        while(count==k){
          total+=n-end;
          freq[nums[start]]--;
          if(freq[nums[start]]==0)
          count--;
          start++;
        } 
        end++;  
      }
      
      freq.clear();
      start = 0,end = 0,n = nums.size(),count=0;
      k++;

      while (end<n)
      {
        freq[nums[end]]++;
        if (freq[nums[end]]==1)
        count++;
        
        while(count==k){
          total-=n-end;
          freq[nums[start]]--;
          count--;
          start++;
        }
        
        end++;  
      }
     return total; 
    }

    int SubarraywithKDifferentIntegerAtMost(vector<int>& nums,int k){
      // Window Increase when diff<=k
      // Window Decrease when diff>k
    }
};

int main() {

    return 0;
}