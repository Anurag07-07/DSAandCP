// #include<bits/stdc++.h>
// using namespace std;
// int sum(int n){
//   if (n==1)
//   {
//     return 1;
//   }
//   return n+sum(n-1);
// }

// int factorial(int n){
//   if (n==0)
//   {
//     return 1;
//   }
//   return n*factorial(n-1);
// }


// int evenandOdd(int n){
//   if (n&1==1)
//   {
//     cout<<"Odd\n";
//   }else{
//     cout<<"Even\n";
//   }
// }

// int Sum1(int n){
//   if (n==0)
//   {
//     return 0;
//   }
//   return n+Sum1(n-1);
// }
// int Sum2(int n){
//   int sum = 0;
//   for (int i = 1; i <=n ; i++)
//   {
//     sum+=i;
//   }
//   return sum;
// }

// int Sum3(int n){
//   return (n*(n+1))/2;
// }

// int Closest(int n,int m){
//   if (n%m==0)
//   {
//     return n;
//   }
  
//   int i = 0;
//   while (true)
//   {
//     int left = n-i;
//     int right = n+i;

//     //Check that The Value Which is Found is Correct or not
//     bool left_divisible = left%m==0;
//     bool right_divisible = right%m==0;

//     if (left_divisible&&right_divisible)
//     {
//       if (abs(left)>=abs(right))
//       {
//         return left;
//       }else{
//         return right;
//       }
      
//     }else if (left_divisible)
//     {
//       return left;
//     }else if(right_divisible){
//       return right;
//     }
//     i++;  
//   }
// }

// int Closest1(int n,int m){
//   int rem = n%m;
  
//   int val1 = n-rem;
//   int val2 = n>=0 ? val1+m : val1-m;

//   if (abs(n-val1)>abs(n-val2))
//   {
//     return val1;
//   }else if(abs(n-val1)<abs(n-val2)){
//     return val2;
//   }else 
//   {
//     if (abs(val1)>abs(val2))
//     {
//       return val1;
//     }else{
//       return val2;
//     }
    
//   }
  
// }


// void ConsecutiveSum(int n){
//   int count = 0;
//   for(int i = 1;i<n;i++){
//     int sum = 0;
//     for (int j = i; j < n; j++)
//     {
//       sum += j;
//       if(sum>n) break;
//       if (sum==n)
//       {
//         count++;
//       }
      
//     }
    
//   }

//   cout<<count<<endl;
// }

// void ConsecutiveSum1(int n){
//   int count = 0;
//   //The minimum 
//   cout<<count<<endl;
// }


// int main(int argc, char const *argv[])
// {
//   int n,m;cin>>n>>m;
//   // cout<<sum(n)<<"\n";
//   // cout<<factorial(n)<<"\n";
//   // cout<<evenandOdd(n)<<"\n";
//   // cout<<Sum1(n)<<"\n";
//   // cout<<Sum2(n)<<"\n";
//   // cout<<Sum3(n)<<"\n";
//   // cout<<Closest(n,m)<<"\n";
//   ConsecutiveSum(n);
//   return 0;
// }




// #include <bits/stdc++.h>
// using namespace std;

// #define ll long long
// #define endl '\n'
// #define all(x) (x).begin(), (x).end()

// class Solution {
// public:
//     void solve() {
//         double b;
//         int e;
//         cin >> b >> e;


//         bool neg = false; 
//         if(e<0){
//           neg = true;
//           e = -e;
//         } 

//         double ans = 1.0;
        
//         for (int i = 0; i < e; i++)
//         {
//           ans*=b;
//         }

//         if (neg)
//         {
//           cout<<(1/(ans))<<endl;
//           return;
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


// #include<bits/stdc++.h>
// using namespace std;
// int main(int argc, char const *argv[])
// {
//   cout<<setprecision(5)<<endl;
//   double b,e;
//   cin>>b>>e;

//   long long n = e;
//   if(n<0){
//     n = -n;
//     b = 1.0/b;
//   }

//   int ans = 1.0;
//   while (n)
//   {
//     if (n%2==1)
//     {
//       ans = ans*b;
//       n = n-1;
//     }else{
//       b = b*b;
//       n = n/2;
//     }
    
//   }



  
//   return 0;
// }


#include<bits/stdc++.h>
using namespace std;
bool Sieve(){
  int n;cin>>n;
  vector<int> prime(n+1,true);
        prime[0]= false;
        prime[1]= false;

  for (int i = 2; i*i <= n; i++)
  {
    if (prime[i])
    {
      for (int j = i*i; j<=n; j+=i)
      {
        prime[j] = false;
      }
      
    }
    
  }
  
  return prime[n];  
}