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

        // logic here
        long long sum = 0;
        for (int i = 0; i < n; i++)
        {
          long long val1 = (1LL*(i+1)*(i+2))/2;
          sum += a[i];

          if (val1>sum)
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