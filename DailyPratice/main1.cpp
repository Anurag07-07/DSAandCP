// #include <bits/stdc++.h>
// using namespace std;

// #define ll long long
// #define endl '\n'
// #define all(x) (x).begin(), (x).end()

// class Solution {
// public:
//     bool solve() {
//         int n;
//         cin >> n;

//         vector<int> nums(n);
//         for (auto &x : nums) cin >> x;

//         // logic here

//         // for (int i = 0; i < n-1; i++)
//         // {
//         //   //Find Sum1
//         //   int sum1 = 0;
//         //   for (int j = 0; j <=i; j++)
//         //     sum1+=nums[j];

//         //   //Find Sum2 
//         //   int sum2 = 0;
//         //   for(int j = i+1;j<n;j++)
//         //     sum2+=nums[j];

//         //   if (sum1==sum2)
//         //   {
//         //     return true;
//         //   }
            
//         //   return false;
//         //   // Time O(n^2)


//         // }

//         //Better
//       //   vector<int> psum(n,0);
//       //   psum[0] = nums[0];
//       //   for (int i = 1; i < n; i++)
//       //   {
//       //     psum[i] = psum[i-1]+nums[i];
//       //   }

//       //   for(int x:psum){
//       //     cout<<x<<" ";
//       //   }

//       //   cout<<endl;


//       //   for (int i = 0; i < n; i++)
//       //   {
//       //     int left = psum[i];
//       //     int right = psum[n-1]-psum[i];

//       //     if (left==right)
//       //     {
//       //       return true;
//       //     }
//       //   }
        
//       // return false;  
//       // Space = O(n)
//       // Time  = O(n) 
//         int total = accumulate(nums.begin(),nums.end(),0);

//         int leftsum = 0;
//         for(int x:nums){
//           leftsum+=x;
//           if (total-leftsum==leftsum)
//           {
//             return true;
//           }
          
//         }

//         return false;
//         // Time = O(n)
//         // Space = O(1)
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


// #include <bits/stdc++.h>
// using namespace std;

// #define ll long long
// #define endl '\n'
// #define all(x) (x).begin(), (x).end()

// class Solution {
// public:
//     bool solve() {
//         int n;
//         cin >> n;

//         vector<int> nums(n);
//         for (auto &x : nums) cin >> x;

//         // // logic here
//         // int maxsum = INT_MIN;
//         // for (int i = 0; i < n; i++)
//         // {
//         //   for (int j = i; j < n; j++)
//         //   {
//         //     int sum = 0;
//         //     for (int k = i; k <=j; k++)
//         //     {
//         //       sum += nums[k];
//         //     }

//         //     maxsum = max(maxsum,sum);
            
//         //   }
          
//         // }

//         // return maxsum;
//         // Time Complexity = O(n^3)
        
//         // Better 
//         // vector<int> psum(n,0);
//         // psum[0] = nums[0];
//         // for (int i = 1; i < n; i++)
//         // {
//         //   psum[i] = psum[i-1]+nums[i];
//         // }
        
//         // int maxsum = INT_MIN;
//         // for (int i = 0; i < n; i++)
//         // {
//         //   for (int j = i; j < n; j++)
//         //   {
//         //     int sum = 0;
//         //     if (i==0)
//         //     {
//         //       sum = psum[j];
//         //     }else{
//         //       sum = psum[j]-psum[i-1];
//         //     }
            
//         //     maxsum = max(maxsum,sum);
            
//         //   }
          
//         // }

//         // return maxsum;
//         // Time C = O(n^2)
//         // Space = O(n) 


//         int sum = 0;
//         int maxsum = INT_MIN;
//         for(int x:nums){
//           sum +=x;
//           if (sum<0)
//           {
//             sum = 0;
//           }

//           maxsum = max(sum,maxsum);
          
//         }
//         return maxsum;
//         // Time =  O(n)
//         // Space = O(1)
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

// #include <bits/stdc++.h>
// using namespace std;

// #define ll long long
// #define endl '\n'
// #define all(x) (x).begin(), (x).end()

// class Solution {
// public:
//     int solve() {
//         int n;
//         cin >> n;

//         vector<int> nums(n);
//         for (auto &x : nums) cin >> x;

        // logic here
        // int maxdiff = INT_MIN;
        // for (int i = 0; i < n-1; i++)
        // {
        //   for (int j = i+1; j < n; j++)
        //   {
        //     if (nums[i]<nums[j])
        //     {
        //       int diff = nums[j]-nums[i];
        //       maxdiff = max(maxdiff,diff);
        //     }
            
        //   }
          
        // }

        // return maxdiff;
        // Time = O(n^2)
        // Space = O(N)

        // vector<int> psum(n,0);
        // psum[n-1] = 0;
        // for (int i = n - 2; i >= 0; i--)
        // {
        //   psum[i] = max(psum[i+1],nums[i+1]);
        // }

        // int maxdiff = 0;
        // for (int i = 0; i <n; i++)
        // {
        //   maxdiff = max(maxdiff,psum[i]-nums[i]);
        // }
        
        // return maxdiff == 0 ? -1 : maxdiff; 
        // Time = O(n)
        // Space = O(n)
        
        // int maxdiff = 0;
        // int diff = INT_MAX;
        // for (int i = 0; i < n; i++)
        // {
        //   int val = nums[i]-diff;
        //   maxdiff = max(maxdiff,val);
        //   diff = min(diff,nums[i]);
        // }

        // return maxdiff == 0 ?  -1 : maxdiff;
        // Time = O(n)
        // Space = O(1)
        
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

// #include <bits/stdc++.h>
// using namespace std;

// #define ll long long
// #define endl '\n'
// #define all(x) (x).begin(), (x).end()

// class Solution {
// public:
//     void solve() {
//         int n;
//         cin >> n;
//         int count = 0;
//         string s;cin>>s;
//         int maxhash = 0;
//         int hash = 0;
//         for(char c:s){
//            if (c=='*')
//            {
//                    maxhash  = max(maxhash,count);
//                    count  = 0;
//                 }else{
//                         count++;
//                 }
//         }
//         maxhash  = max(maxhash,count);
        
//         if (maxhash%2==0)
//         {
//                 cout<<(maxhash/2)<<endl;
//         }else{
//                 cout<<((maxhash)/2)+1<<endl;
//         }
        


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

#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

class Solution {
public:
    void solve() {
        int n;
        cin >> n;

        vector<int> a(n);

        for (auto &x : a) cin >> x;
        int sum = 0;
        for (int i = 0; i < n; i++)
        {
                //Hone Kitne Chahiye 
                int val1 = (i*(i+1))/2;
                sum += a[i];
                if (sum<val1)
                {
                        cout<<"NO"<<endl;
                        return;
                }
                
        }

        cout<<"YES"<<endl;
        
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;

    Solution s;
    while (t--) {
        s.solve();
    }

    return 0;
}