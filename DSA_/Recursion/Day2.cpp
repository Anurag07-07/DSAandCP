#include<bits/stdc++.h>
using namespace std;


// void towerOfHanoi(int n, int from, int to, int aux) {
//   if (n==0)
//   {
//     return;
//   }
  
//   towerOfHanoi(n-1,from,aux,to);
//   cout<<n<<" "<<" from "<<from<<" to "<<to<<endl;
//   towerOfHanoi(n-1,aux,to,from);
// }

// int KnightTour(){
//   int n,m;cin>>n>>m;
//   int totalmoves = 0;
//   int dx[] = {-2,-2,-1,1,2,2,-1,1};
//   int dy[] = {-1,1,2,2,-1,1,-2,-2};
  
//   for (int i = 0; i < n; i++)
//   {
//     for (int j = 0; j < m; j++)
//     {
//       int attacking = 0;
//       for (int k = 0; k <= 7; k++)
//       {
//         int posx = i+dx[k];
//         int posy = j+dy[k];

//         if((posx>=0 && posx<n) && (posy>=0 && posy<m)){
//           attacking++;
//         }
//       }

//       int totalpos = n*m;
//       int ans = totalpos-1-attacking;
//       totalmoves+=ans;
//     }
    
//   }

//   cout<<totalmoves<<endl;
  
// }

// int KnightMove(){
//   int n,m;cin>>n>>m;
//   long long totalmoves = n*m;
//   long long totalmoves = totalmoves*(totalmoves-1);

//   //How many 3*2 and 2*3 matrixs i have
//   int m1;
//   if(n>=3 && m>=2){
//     m1 = (n-2)*(m-1);
//   }

//   int m2;
//   if(n>=2 && m>=3){
//     m2 = (n-1)*(m-2);
//   }

//   int attacking = 4*(m1+m2);

//   int ans = totalmoves-attacking;

//   cout<<ans<<endl;
// }

// int Josephus(vector<int>& arr,int index,int k){
  // int n;cin>>n;
  // int k;cin>>k;
  // vector<int> arr;

  // for(int i = 1;i<=n;i++){
  //   arr.push_back(i);
  // }

  // int index = 0;

  // while(arr.size()>1)
  // {
  //   int index = (index+(k-1))%arr.size();
  //   arr.erase(arr.begin()+index);
  // }

  // cout<<arr[0]<<endl;

//   if (arr.size()==1)
//   {
//     return arr[0];
//   }

//   index =( index+(k-1))%arr.size();

//   arr.erase(arr.begin()+index);

//   Josephus(arr,index,k);
  
// }

int Jospehus(int n,int k){
  if(n==1){
    return 0;
  }

  return (Jospehus(n-1,k)+k)%n;
}


int main(int argc, char const *argv[])
{
  // int n = 3;
  // towerOfHanoi(n,1,3,2);
  // return 0;
  // KnightTour();
  // Josephus();
}


