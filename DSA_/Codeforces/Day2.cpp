#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

class Solution {
public:
    void solve() {
      string s1;cin>>s1;
      string s2;cin>>s2;

      reverse(s1.begin(),s1.end());

      if (s1==s2)
      {
        cout<<"YES";
      }else{
        cout<<"NO";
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






