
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

//         vector<int> a(n);
//         for (auto &x : a) cin >> x;

//         // Brute
//         // vector<int> even;
//         // vector<int> odd;
//         // for(int x:a){
//         //     if (x%2==0)
//         //     {
//         //         even.push_back(x);
//         //     }else{
//         //         odd.push_back(x);
//         //     }
            
//         // }
//         // vector<int> ans;
//         // for(int x:even){
//         //     ans.push_back(x);
//         // }

//         // for(int x:odd){
//         //     ans.push_back(x);
//         // }

//         // for(int x:ans){
//         //     cout<<x<<" ";
//         // }
//         // O(3*n) O(n)
//         // O(3*n) O(n)
//         //Better
//         // int i = 0;
//         // int j = a.size()-1;
//         // while (i<j)
//         // {
//         //     while(i<n && a[i]%2==0){
//         //         i++;
//         //     }
//         //     while (j>=0 && a[j]%2!=0)
//         //     {
//         //         j--;
//         //     }
//         //     if(i<j){
//         //         swap(a[i],a[j]);
//         //     }
//         // }

//         // for(int x:a){
//         //     cout<<x<<" ";
//         // }

//         // Time = O(n)
//         // Space = O(1)

//         // int i = 0;
//         // int  j = n-1;

//         // while (i<j)
//         // {
//         //     if (a[i]%2==0)
//         //     {
//         //         i++;
//         //     }else if (a[i]%2==1)
//         //     {
//         //         j--;
//         //     }else{
//         //         swap(a[i],a[j]);
//         //         i++;
//         //         j--;
//         //     }
//         // }

//         partition(a.begin(),a.end(),[](int x){
//             return x%2==0;
//         });

//         for(int x:a){
//             cout<<x<<" ";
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

// #include <bits/stdc++.h>
// using namespace std;

// #define ll long long
// #define endl '\n'
// #define all(x) (x).begin(), (x).end()

// class Solution {
// public:
//     vector<int> solve() {
//         int n;
//         cin >> n;

//         vector<int> a(n);
//         for (auto &x : a) cin >> x;


//         //Brute Force
//         //Time => O(n^2)
//         //Space => O(1) 
//         int target;cin>>target;

//         // for (int i = 0; i < n-1; i++)
//         // {
//         //     for (int j = i+1; j < n; j++)
//         //     {
//         //         if(a[i]+a[j]==target){
//         //             return {i+1,j+1};
//         //         }
//         //     }
            
//         // }

//         // return {-1,-1};
//         int  i = 0;
//         int j = n-1;
//         while (i<j)
//         {
//             int sum = a[i]+a[j];
//             if (sum==target)
//             {
//                 return {i+1,j+1};
//             }else if (sum>target)
//             {
//                 j--;
//             }else{
//                 i++;
//             }
//         }

//         return {-1,-1};        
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

//         vector<int> a(n);
//         for (auto &x : a) cin >> x;

//         // logic here
//         // Brute 
//         int target;cin>>target;
//         // for (int i = 0; i < n-1; i++)
//         // {
//         //     for (int j = i+1; j < n; j++)
//         //     {
//         //         if (abs(a[i]-a[j])==target)
//         //         {
//         //             return true;
//         //         }
//         //     }
            
//         // }
//         // return false;
//         int i = 0;
//         int j = 1;
//         while (j<n)
//         {
//             int x = abs(a[j]-a[i]);
//             if (x==target)
//             {
//                 return true;
//             }else if (x<target)
//             {
//                 j++;
//             }else{
//                 i++;
//             }

//             if (i==j)
//             {
//                 j = i+1;
//             }
            
//         }
//     return false;        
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

//         string s;cin>>s;
//         int hash = 0;
//         int i = 0;
//         int maxi = INT_MIN;        
//         while (i<n)
//         {
//             if (s[i]=='*')
//             {
//                 maxi= max(maxi,hash);
//                 hash = 0;
//             }else{
//                 hash++;
//             }
//             i++;
//         }
        
//         maxi= max(maxi,hash);
//         if (maxi%2==0)
//         {
//             cout<<maxi/2<<endl;
//         }else{
//             cout<<(maxi+1)/2<<endl;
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
            
        }
        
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