#include<bits/stdc++.h>
using namespace std;

void Reverse(int i,vector<int>& nums){
    if (i>=nums.size()/2)
    {
        return;
    }
    swap(nums[i],nums[nums.size()-1-i]);
    Reverse(i+1,nums);
}

bool Palindrone(int i,string &s){
    if (i>=s.size()/2)
    return true;

    if(s[i]!=s[s.size()-1-i]){
        return false;
    }
    return Palindrone(i+1,s);
}

int main(int argc, char const *argv[])
{
    // int n;cin>>n;
    // vector<int> nums(n);
    // for (int i = 0; i < n; i++)
    // cin>>nums[i];

    string s;cin>>s;
    
    // Reverse(0,nums);

    cout<<Palindrone(0,s);

    // for(int x:nums){
    //     cout<<x<<" ";
    // }

    return 0;
}
