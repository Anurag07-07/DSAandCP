#include<bits/stdc++.h>
using namespace std;
void Sum(int i,int sum){
    if(i<1){
        cout<<"The Sum is "<<sum<<" ";
        return;
    }
    Sum(i-1,sum+i);
}

void Factorial(int i,int prod){
    if(i<1){
        cout<<"The product is "<<prod<<" ";
        return;
    }
    Factorial(i-1,prod*i);
}

int SumFunc(int n){
    if(n<1){
        return 0;
    }
    return n+SumFunc(n-1);
}

int FacFunc(int n){
    if(n<1){
        return 1;
    }
    return n*FacFunc(n-1);
}

int main(int argc, char const *argv[])
{
    int n;cin>>n;
    //Parameterized
    // Sum(n,0);
    // Factorial(n,1);
    //Functional
    cout<<SumFunc(n)<<endl;
    cout<<FacFunc(n);
    return 0;
}
