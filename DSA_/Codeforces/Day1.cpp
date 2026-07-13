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

        
//         if (n>2 && n%2==0)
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
//       string s;cin>>s;
//       int len = s.length();

//       if (len<=10)
//       {
//         cout<<s<<endl;
//       }else{
//         int num = s.length()-2;
//         cout<<s[0]<<num<<s[s.length()-1]<<endl;
//       }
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
//         vector<int> a(3);
//         for (auto &x : a) cin >> x;

//         int count = 0;
//         for(int x:a){
//           count+=x;
//         }

//         if(count>=2){
//           return 1;
//         }

//         return 0;
//     }
// };

// int main() {
//     ios_base::sync_with_stdio(false);
//     cin.tie(NULL);

//     int t;
//     cin >> t;

//     Solution s;
//     int ans = 0;
//     while (t--) {
//       ans+=s.solve();
//     }

//     cout<<ans<<endl;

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
//         string s;cin>>s;
//         int UpperCase = 0;
//         int lowerCase = 0;

//         for(int i = 0;i<s.length();i++){
//           if (s[i]>=65 && s[i]<=90)
//           {
//             UpperCase++;
//           }else if (s[i]>=97 && s[i]<=122)
//           {
//             lowerCase++;
//           }
//         }

//         if (UpperCase>lowerCase)
//         {
//           for (int i = 0; i < s.length(); i++)
//           {
//             s[i] = toupper(s[i]);
//           }
//         }else if (UpperCase<lowerCase)
//         {
//           for (int i = 0; i < s.length(); i++)
//           {
//             s[i] = tolower(s[i]);
//           }
//         }else{
//           for (int i = 0; i < s.length(); i++)
//           {
//             s[i] = tolower(s[i]);
//           }
//         }

//         cout<<s<<endl;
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
//       int x = 0;
//       int y = 0;
//       int z = 0;
//       int n;cin>>n;
//       while (n--)
//       {
//         int a,b,c;cin>>a>>b>>c;
//         x+=a;
//         y+=b;
//         z+=c;
//       }

//       if (x==0 && y==0 && z==0)
//       {
//         cout<<"YES"<<endl;
//       }else{
//         cout<<"NO"<<endl;
//       }
      
            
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
      string s;cin>>s;
       int ones = 0;
       int maxones = INT_MIN;
       int i = 0;
       while (i<s.length())
       {
          if (s[i]=='1')
          {
            ones++;
          }else{
            maxones = max(maxones,ones);
            ones = 0;
            
          }
          i++;
        }
        maxones = max(maxones,ones);        
       i = 0;
       int zeros = 0;
       int maxzeros = INT_MIN; 
       while (i<s.length())
       {
          if (s[i]=='0')
          {
            zeros++;
          }else{
            maxzeros = max(maxzeros,zeros);
            zeros = 0;
          }
          i++;
        }
        
        maxzeros = max(maxzeros,zeros);
       if (maxzeros>=7 || maxones>=7)
       {
        cout<<"YES"<<endl;
       }else{
        cout<<"NO"<<endl;
       }
       
    }
};

int main() {


    Solution s;
        s.solve();

    return 0;
}