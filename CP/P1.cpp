// #include <bits/stdc++.h>
// using namespace std;

// #define ll long long
// #define endl '\n'
// #define all(x) (x).begin(), (x).end()

// class Solution {
// public:
//     void solve() {

//         vector<int> a(4);
//         for (auto &x : a) cin >> x;

//         // logic here
//         int largest = *max_element(a.begin(),a.end());
//         int second_max = INT_MIN;
//         for (int i = 0; i < a.size(); i++)
//         {
//           if ( a[i]>second_max && a[i]!=largest)
//           {
//             second_max = a[i];
//           }
//         }


//         int candidate1 = 0;
//         int candidate2 = 0;

//         if (a[0]>a[1])
//         {
//           candidate1 = a[0];
//         }else{
//           candidate1 = a[1];
//         }

//         if (a[2]>a[3])
//         {
//           candidate2 = a[2];
//         }else{
//           candidate2 = a[3];
//         }

//         if ((candidate1==second_max && candidate2==largest) || (candidate2==second_max && candidate1==largest) )
//         {
//           cout<<"YES"<<endl;
//         }else{
//           cout<<"NO"<<endl;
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
//     void solve() {
//       string s;cin>>s;
//       int n = s.length();
//       for (int i = 0; i < s.length(); i++)
//       {
//         if (s[i]=='1')
//         {
//           if (i<n-1 && (s[i+1]!='1' && s[i+1]!='4'))
//           {
//             cout<<"NO"<<endl;
//             return;
//           }
          
//         }else if (s[i]=='4')
//         {
//           if (i<n-1 && s[i+1]!='1' && (s[i+1]!='4' || (i<s.length()-2 && s[i+1]=='4' && s[i+2]=='4')))
//           {
//             cout<<"NO"<<endl;
//             return;
//           }   
//         }else{
//           cout<<"NO"<<endl;
//           return;
//         }
//       }
//       cout<<"YES"<<endl;
//     }
// };

// int main() {
//     ios_base::sync_with_stdio(false);
//     cin.tie(NULL);

//     Solution s;
//         s.solve();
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
      long long hc,dc;cin>>hc>>dc;
      long long hm,dm;cin>>hm>>dm;
      long long k,w,a;cin>>k>>w>>a;

      for (int i = 0; i <= k; i++)
      {
        long long h = i*a+hc;
        long long d = (k-i)*w+dc;
        long long count1 = (h+(dm-1))/dm;
        long long count2 = (hm+(d-1))/d;

        if (count1>=count2)
        {
          cout<<"YES"<<endl;
          return;
        }
        
      }
      cout<<"NO"<<endl;
      return;
      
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