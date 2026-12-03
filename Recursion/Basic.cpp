#include<bits/stdc++.h>
using namespace std;
void func(int count){
    if(count==4){
        return; 
    }

    count++;
    func(count);
}
int main(){
    //Intro 
    func(0);
    return 0;
}