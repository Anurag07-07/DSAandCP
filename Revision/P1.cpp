// #include <bits/stdc++.h>
// using namespace std;

// #define ll long long
// #define endl '\n'
// #define all(x) (x).begin(), (x).end()

// class Solution {
// public:
//     void Swap(TreeNode* root){
//       if (root==nullptr)
//       {
//         return;
//       }

//       swap(root->left,root->right);
      
//       Swap(root->left);
//       Swap(root->right);
//     }
//     bool isSymmetric(TreeNode* root) {
//       //Swap one tree Side
//       Swap(root->right);
      
      
//     }
//     void solve() {
//         int n;
//         cin >> n;

//         vector<int> nums(n);
//         for (auto &x : nums) cin >> x;

//         int i = 0;
//         int j = n-1;
//         while (i<=j)
//         {
//           while (i<n && nums[i]%2==0)
//           {
//             i++;
//           }

//           while (j>=0 && nums[j]%2!=0)
//           {
//             j--;
//           }

//           if (i<j)
//           {
//             swap(nums[i],nums[j]);
//             i++;j--;
//           }
//         }
//     }

//      vector<int> twoSum(vector<int>& numbers, int target) {
//       int n = numbers.size();
//       int i = 0;
//       int j = n-1;
//       while (i<j)
//       {
//         if (numbers[i]+numbers[j]==target)
//         {
//           return {i+1,j+1};
//         }else if (numbers[i]+numbers[j]>target)
//         {
//           j--;
//         }else{
//           i++;
//         }
        
//       }
//       return {0};
//     }
// };

// int main() {
//     ios_base::sync_with_stdio(false);
//     cin.tie(NULL);

//     int t;
//     cin >> t;

//     Solution s;
//     while (t--) {
//         s.solve();
//     }
//     return 0;
// }

#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countKDifference(vector<int>& nums, int k) {
      int n =  nums.size();
      int i = 0;
      unordered_map<int,vector<int>> mp;
      for (int i = 0; i < nums.size(); i++)
      {
        mp[nums[i]].push_back(i);
      }
      
      int count = 0;
      for (int i = 0; i < n; i++)
      {
        if (mp.count(nums[i]+k))
        {
          for(int j = 0; j<mp[nums[i]+k].size();j++)
          {
            if (nums[j]>i)
            {
              count+=(mp[nums[i]+k].size()-j);
              break;
            }
          }
          
        }else if(mp.count(nums[i]-k)){
          for(int j = 0; j<mp[nums[i]+k].size();j++)
          {
            if (nums[j]>i)
            {
              count+=(mp[nums[i]-k].size()-j);
              break;
            }
          }
        }
      }
      return count;    
    }
};