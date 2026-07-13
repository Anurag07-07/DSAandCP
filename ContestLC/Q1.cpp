#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

class Solution {
public:
    long long solve() {
        int n;
        cin >> n;

        // logic here
        long long digitSum = 0;
        long long SquareSum = 0;
        while (n!=0)
        {
          int last = n%10;
          digitSum+= last;
          SquareSum+= last*last;
          n = n/10;
        }
        
        return SquareSum-digitSum>=50;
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