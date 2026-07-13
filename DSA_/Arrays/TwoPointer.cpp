#include<bits/stdc++.h>
using namespace std;
bool LinearSearch(vector<int>& nums,int x){
    for (int i = 0; i < nums.size(); i++)
    {
        if (nums[i]==x)
        {
            return true;
        }
        
    }
    return false;
}

bool BinarySearh(vector<int>& nums,int x){
    int start = 0;
    int n = nums.size();
    int end = n-1;

    while (start<=end)
    {
        int mid= start+(end-start)/2;
        if (nums[mid]==x)
        {
            return true;
        }else if(nums[mid]>x){
            end = mid-1;
        }else{
            start = mid+1;
        }
        
    }

    return false;
    
}



int main(int argc, char const *argv[])
{
    // int* arr[10];
    // int arr[]={1,2,3,4,5};
    // int n = sizeof(arr)/sizeof(arr[0]);
    // for(int i = 0;i<n;i++){
    //     cout<<arr[i]<<" ";
    // } 

    // int n = 5;
    // int* a = &n;
    // cout<<a<<endl;
    // cout<<*a<<endl;

    // cout<<*arr<<endl;
    // cout<<*(arr+1)<<endl;


    //Intialize Dynamic Array
    // int *arr = new int[5];
    
    // delete[] arr;
    // vector<int>arr;
    // for (int i = 0; i < 5; i++)
    // {
    //     int a;cin>>a;
    //     arr.push_back(a);
    // }
    
    // for (int i = 0; i < arr.size(); i++)
    // {
    //     cout<<arr[i]<<" ";
    // }
     
    // vector<int> arr(5,0);

    // for(int &x:arr) cin>>x;
    // for(int x:arr) cout<<x<<" ";

    // vector<int> arr{1,2,3,4,5};
    // arr.push_back(6);
    
    // for(int x:arr){
    //     cout<<x<<" ";
    // }
    // cout<<endl;
    // //Front Insertion
    // arr.resize(arr.size()+1);
    // for (int i = arr.size()-2; i >= 0; i--)
    // {
    //     arr[i+1] = arr[i];
    // }

    // arr[0] = 45;

    // for(int x:arr){
    //     cout<<x<<" ";
    // }

    // vector<int> arr{1,2,3,4,5};
    // int n = arr.size();
    // for (int i = 1; i < n; i++)
    // {
    //     arr[i-1] =  arr[i];
    // }
    // arr.pop_back();
    // for(int x:arr){
    //     cout<<x<<" ";
    // }
    // int index = -1;
    //  for(int i = 0;i<n;i++){
    //     if(arr[i]==2){
    //         index = i;
    //         break;
    //     }
    //  }
     
    //  arr.erase(arr.begin()+index);
    // for(int x:arr){
    //     cout<<x<<endl;
    // }

    // vector<int> arr{1,2,3,2,4,2,5,6};
    // int x = 2;
    // int i = 0;
    // for(int j = 0;j<arr.size();j++){
    //     if(arr[j]!=x){
    //         arr[i++] = arr[j];
    //     }
    // }

    // arr.erase(arr.begin()+i,arr.end());

    // for(int x:arr){
    //     cout<<x<<" ";
    // }

    // int x = 2;
    // vector<int> arr{1,2,3,4,5,8,9};
    
    // if (BinarySearh(arr,x))
    // {
    //     cout<<"YES"<<endl;
    // }else{
    //     cout<<"NO"<<endl;
    // }
    
    
    return 0;
}


