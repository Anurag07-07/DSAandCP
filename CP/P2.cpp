// #include<bits/stdc++.h>
// using namespace std;
// int main(int argc, char const *argv[])
// {

//   int n;cin>>n;
//   vector<int> nums(n+1,0);
//   for(int &i:nums) cin>>i;

//   int sum1 = 0;
//   for (int i = 0; i < n; i++)
//   {
//     sum1 = sum1^nums[i];
//   }


//   int sum2 = 0;
//   for (int i = 1; i <= n; i++)
//   {
//     sum2 = sum2^i;
//   }
  
//   cout<<(sum1^sum2)<<endl;
  
//   return 0;
// }


// #include<bits/stdc++.h>
// using namespace std;

// class Solution {
// public:
//     int maxValidPairSum(vector<int>& nums, int k) {
//       int n= nums.size();
//       vector<int> psum(n,0);
//       psum[n-1] = nums[n-1];
//       for (int i = n - 2; i >= 0; i--)
//         psum[i] =  max(nums[i],psum[i+1]);

//       int maxi = INT_MIN;

//       for (int i = 0; i < n-k; i++)
//         maxi = max(maxi,nums[i]+psum[i+k]);

        
//         return maxi;
//     }
// };



// class Solution {
// public:
//     int minOperations(string s1, string s2) {

//     }
// };



// int main(int argc, char const *argv[])
// {
//   Solution s;
//   vector<int> nums{1,3,5,2,8};
//   int k = 2;
//   s.maxValidPairSum(nums,k);
//   return 0;
// }


// #include<bits/stdc++.h>
// using namespace std;
// int main(int argc, char const *argv[])
// {
//   __gcd(nums,b)
//   return 0;
// }

// character hc ,dc
// monster hm dm 


// monocrap has k coins 
// in 1 coin i an upgrade the attack by w 
// in 1 coin i an upgrade the health by a


// #include <bits/stdc++.h>
// using namespace std;

// #define ll long long
// #define endl '\n'
// #define all(x) (x).begin(), (x).end()

// class Solution {
// public:
//     void solve() {
//       //Character
//       long long hc,ac;cin>>hc>>ac;
//       //Monster
//       long long hm,am;cin>>hm>>am;

//       //Coins attack health
//       long long k,w,a;cin>>k>>w>>a;



//       for (int i = 0; i <= k; i++)
//       {
//         //Find the Health after buying it for some amount of coins
//         long long newhealth = (hc+(i*(a))); 
//         long long newattack = (ac+((k-i)*(w)));
        
//         long long count1 = (newhealth+am-1)/am;
//         long long count2 = (hm+newattack-1)/newattack;

//         if (count2<=count1)
//         {
//           cout<<"YES"<<endl;
//           return;
//         }
//       }

//       cout<<"NO"<<endl;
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
//         vector<int> nums(n-1);
//         for(auto &i:nums) cin>>i;

//         int xor1 = 0;
//         for (int i = 1; i <= n ; i++)
//         {
//           xor1 = xor1^i;
//         }

//         int xor2 = 0;
//         for (int i = 0; i < nums.size(); i++)
//         {
//           xor2 = xor2^nums[i];
//         }
        
//         int ans = xor1^xor2;


//         cout<<ans<<endl;
//     }
// };

// int main() {
//     ios_base::sync_with_stdio(false);
//     cin.tie(NULL);

//     Solution s;
//         s.solve();

//     return 0;
// }

// array = n size  


// #include <bits/stdc++.h>
// using namespace std;

// #define ll long long
// #define endl '\n'
// #define all(x) (x).begin(), (x).end()

// class Solution {
// public:
//     void solve() {
//        long long n;
//         cin >> n;

//         vector<long long> nums(n);
//         for (auto &x : nums) cin >> x;

//         long long moves = 0;
//         for (long long i = 1; i < n; i++)
//         {
//           if (nums[i]<=nums[i-1])
//           {
//             moves+=abs(nums[i]-nums[i-1]);
//             nums[i] = nums[i-1];
//           }
//         }

//         cout<<moves<<endl;
        
//     }
    

// };


// int main() {
//     ios_base::sync_with_stdio(false);
//     cin.tie(NULL);


//     Solution s;
//         s.solve();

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
//         int divisors = 0;
//         for (int i = 1; i <= sqrt(n); i++)
//         {
//           if (i*i==n) 
//           {
//             divisors+=1;
//           }else if (n%i==0)
//           {
//             divisors+=2;
//           }
          
//         }
//         cout<<divisors<<endl;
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
// #include<bits/stdc++.h>
// using namespace std;
// class Solution {
// public:
//     int findTheDistanceValue(vector<int>& arr1, vector<int>& arr2, int d) {
//       int n1 = arr1.size();
//       int n2 = arr2.size();
//       int count = 0;

//       for (int i = 0; i < n1; i++)
//       {
//         int j;
//         for ( j= 0; j < n2; j++)
//         {
//           if(abs(arr1[i]-arr2[j])<=d)
//           {
//             break;
//           }
//         }


//         if (j==n2)
//         {
//           count++;
//         }
        
        
//       }

//       return count;
      
//     }
// };


// #include <bits/stdc++.h>
// using namespace std;

// #define ll long long
// #define endl '\n'
// #define all(x) (x).begin(), (x).end()

// class Solution {
// public:
//   bool isPossible(int duplicate,int distinct,int mid){
//     if (duplicate>=mid && distinct>=mid)
//     {
//       return true;
//     }else if (duplicate>=mid){
//       int leftduplicate =  duplicate-mid;

//       if (leftduplicate>=1 && distinct+1>=mid)
//       {
//         return true;
//       }

//     }
//     return false;
//   }
//     void solve() {
//         int n;
//         cin >> n;

//         vector<int> nums(n);
//         for (auto &x : nums) cin >> x;


//         if (nums.size()==1)
//         {
//           cout<<0<<endl;
//           return;
//         }
        
//         unordered_map<int,int> m;
//         for(int x:nums)
//           m[x]++;


//         // logic here
//         int duplicate = INT_MIN;
//         for (auto i = m.begin(); i != m.end(); i++)
//           duplicate = max(duplicate,i->second);

//         int distinct = m.size()-1;
        

//         int start = 1;
//         int end = nums.size()/2;
//         int ans = start;
//         while (start<=end)
//         {
//           int mid = start+(end-start)/2;
//           if (isPossible(duplicate,distinct,mid))
//           {
//             ans = mid;
//             start = mid+1;
//           }else{
//             end = mid-1;
//           }
//         }
//         cout<<ans<<endl;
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

// n students 
// arr [4 8 4 1 4 ]
// [3 4 5 ] [ 1 1 1]
     

// 1 1 1 1 1 2 8 9 
// duplicate = 5
// n/2 = 4
// [1 1 1 1]
// duplicate - n/2 = 5 4 = 1
// n = duplicate = 3
// []


// 4 2 4 1 4 3 4
// duplicate = 4
// distinct = 3

// [1][2] = 1
// [4 4] [2 3]  = 2
// [4 4 4] [2 1 3] = 3

// start = 1
// end = 7
// mid = 4

// [ 4 4 4 4 ]  [ dont have four distinct element]
 
// end = mid-1
// start = 1 end = 3
// mid = 2

// [ 4 4 ] [ 1 2 ]
// ans = 2
// start = mid+1
// start = 3 end = 3
// mid = 3
// [4 4 4] [1 2 3] 
// ans = 3
// start = 4 end = 3



// 1 1 1 1 3

// duplicate = 4
// distinct = 1
// start = 1 end = 5
// mid = 3
// [1 1 1][]

// so i will found the duplcate left = duplicate-mid
// i will check ok i dont have mid amount of distinct element 
// but will i have duplicate left 
// if yes then i will check if distinct+1 = mid return true else false 


// long long n 
// multiply n with 2
// divide it by 6 if it is possible

// maybe i will multiply the n with 2 when after multiply i got number whivh is divisible by  6

// #include <bits/stdc++.h>
// using namespace std;

// #define ll long long
// #define endl '\n'
// #define all(x) (x).begin(), (x).end()

// class Solution {
// public:
//     void solve() {
//         long long n;
//         cin >> n;

//         if (n==1){
//           cout<<0<<endl;
//           return;
//         }

//         if (n==0)
//         {
//           cout<<-1<<endl;
//           return;
//         }

//         bool flag = false;

//         long long count = 0;
//         while (true)
//         {
//           if (n<1)
//           {
//             break;
//           }

//           if (n==1)
//           {
//             cout<<count<<endl;
//             return;
//           }

//           if (n%6==0)
//           {
//             n = n/6;
//             count++;
//           }else{
//             n = n*2;
//             count++;
//           }
//         }

//         cout<<-1<<endl;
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

// AAAACACBA

// A->6
// B->1
// C->2
//D ->3

class Solution {
public:
    void solve() {
        string s;cin>>s;
        map<char,int> mp;
        for(int x:s)
          mp[x]++;

         int count = 0;
         for (auto i = mp.begin(); i != mp.end(); i++)
         {
          if (i->second%2==1)
          {
            count++;
          }
         }
         
         if(count>1){
          cout<<"NO SOLUTION"<<endl;
         }else{
          string s1;
          string s2;
          for (auto i = mp.begin(); i != mp.end(); i++)
          {
            if (i->second%2==0)
            {
              while (i->second)
              {
                  s1.push_back(i->first);
                  i->second--;
                  s2.push_back(i->first);
                  i->second--;
              }
            }
          }

          for (auto i = mp.begin(); i != mp.end(); i++)
          {
            if(i->second%2!=0)
              while (i->second)
              {
                s1.push_back(i->first);
                i->second--;
              }
          }
          reverse(s2.begin(),s2.end());
          string s3 = s1+s2;

          cout<<s3<<endl;
         }
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    Solution s;
        s.solve();

    return 0;
}

