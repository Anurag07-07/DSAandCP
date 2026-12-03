#include<bits/stdc++.h>
using namespace std;
void Print1toN(int i,int n){
    if(i>n){
        return;
    }
    cout<<i<<" ";
    Print1toN(i+1,n);
}

void PrintNto1(int i){
    if(i<1){
        return;
    }
    cout<<i<<" ";
    PrintNto1(i-1);
}

void BPrint1toN(int i,int n){
    if (i<1)
    {
        return;
    }
    BPrint1toN(i-1,n);
    cout<<i<<" ";
}

void BPrintNto1(int i,int n){
    if (i>n)
    {
        return;
    }
    BPrintNto1(i+1,n);
    cout<<i<<" ";
}

int main(int argc, char const *argv[])
{
    int n;cin>>n;
    //From 1 TO N
    // Print1toN(1,n);
    //Print N to 1
    // PrintNto1(n);
    // BPrint1toN(n,n);
    //Backtrack N to 1 
    BPrintNto1(1,n);
    return 0;
}
