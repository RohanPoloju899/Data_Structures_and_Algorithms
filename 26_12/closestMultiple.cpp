#include <iostream>
using namespace std;

void closestMultiple(int m,int n,int divisor,int step);

void closestMultiple(int m,int n){
    closestMultiple(m,n,m/n,1);
}

int main(){
    closestMultiple(7,4);
    return 0;
}

void closestMultiple(int m,int n,int divisor,int step){
    cout<<n*step<<" ";
    if(step==divisor){
        if(m>=n){
            cout<<n*(step+1)<<" ";
            return;
        }
        else{
            cout<<n*(step-1)<<" ";
            return;
        }
    }
    if(m>n){
        closestMultiple(m,n,divisor,step+1);
    }
    else{
        closestMultiple(m,n,divisor,step-1);
    }
}
