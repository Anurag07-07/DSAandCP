#include<bits/stdc++.h>
using namespace std;

int fibonacci(int n){
    if(n<=1){
        return n;
    }
    return fibonacci(n-1)+fibonacci(n-2);
}

void PrintSubsequnce(int index,vector<int> &nums,vector<int> &temp){
    if (index==nums.size())
    {
        for (int i = 0; i < temp.size(); i++)
        {
            cout<<temp[i]<<" ";
        }
        cout<<endl;
        return;
    }
    
    //If I Pick the Element
    temp.push_back(nums[index]);
    PrintSubsequnce(index+1,nums,temp);
    temp.pop_back();
    //If I Not Pick the Element
    PrintSubsequnce(index+1,nums,temp);
}

void PrintSumofSubsequnceEqualK(int index,vector<int> &nums,int sum,int k,vector<int>& temp){
    if (index==nums.size())
    {
        if (sum==k)
        {
            for(int i = 0; i < temp.size(); i++)
            {
                cout<<temp[i]<<" ";
            }
            cout<<endl;
        }
        return;
    }
    
    //If I Pick the Element
    temp.push_back(nums[index]);
    sum+=nums[index];
    PrintSumofSubsequnceEqualK(index+1,nums,sum,k,temp);
    sum-=nums[index];
    temp.pop_back();
    //If I Not Pick the Element
    PrintSumofSubsequnceEqualK(index+1,nums,sum,k,temp);
}

bool PrintSumofSubsequnceEqualKOnlyOne(int index,vector<int> &nums,int sum,int k,vector<int>& temp){
    if (index==nums.size())
    {
        if (sum==k)
        {
            for(int i = 0; i < temp.size(); i++)
            {
                cout<<temp[i]<<" ";
            }
            return true;
        }else{
            return false;
        }
    }
    
    //If I Pick the Element
    temp.push_back(nums[index]);
    sum+=nums[index];
    if (PrintSumofSubsequnceEqualKOnlyOne(index+1,nums,sum,k,temp)==true)
    {
        return true;
    }
    sum-=nums[index];
    temp.pop_back();
    //If I Not Pick the Element
    if (PrintSumofSubsequnceEqualKOnlyOne(index+1,nums,sum,k,temp))
    {
        return true;
    }
    return false;    
}

int CountSumofSubsequnceEqualK(int index,vector<int> &nums,int sum,int k,vector<int>& temp){
    if (index==nums.size())
    {
        if (sum==k)
        {
            return 1;
        }else{
            return 0;
        }
    }
    
    //If I Pick the Element
    temp.push_back(nums[index]);
    sum+=nums[index];
    int value1 = CountSumofSubsequnceEqualK(index+1,nums,sum,k,temp);
    sum-=nums[index];
    temp.pop_back();
    //If I Not Pick the Element
    int value2 = CountSumofSubsequnceEqualK(index+1,nums,sum,k,temp);
    return value1+value2;
}

int main(int argc, char const *argv[])
{
    //Fibonacci
    int n;cin>>n;
    // cout<<fibonacci(n);

    //Print All Subsequence
    vector<int> nums(n);
    for (int i = 0; i < n; i++)
    {
        cin>>nums[i];
    }

    vector<int> temp;
    // PrintSubsequnce(0,nums,temp);
    
    //Sum of Subsequence Equal to K 
    int k;cin>>k;
    // PrintSumofSubsequnceEqualK(0,nums,0,k,temp);
    // PrintSumofSubsequnceEqualKOnlyOne(0,nums,0,k,temp);
    cout<<CountSumofSubsequnceEqualK(0,nums,0,k,temp);
    return 0;
}
