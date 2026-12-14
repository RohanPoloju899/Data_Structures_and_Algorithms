#include <iostream>
#include <map>
#include <cmath>
using namespace std;

bool isPrime(int n){
    for(int i=2;i<=int(pow(n,0.5));i++){
        if(n%i==0){
            return false;
        }
    }
    return true;
}

/*void prime_factors(int n){
    int original=n;
    map<int,int> arr;
    int divisor=2;
    while(n>1){
        if(isPrime(divisor)){
            int quotient;
            int count=0;
            while(n%divisor==0){
                quotient=n/divisor;
                n=quotient;
                count++;
            }
            if(count>0){
                arr.emplace(divisor,count);
            }
        }
        divisor++;
    }
    cout<<original<<" = ";
    for(auto it=arr.begin();it!=arr.end();it++){
        cout<<it->first<<" ^ "<<it->second;
        if(next(it)!=arr.end()){
            cout<<" * ";
        }
    }
}*/

void prime_factors(int n,int divisor,map<int,int> arr,int original);

void prime_factors(int n,int divisor=2,map<int,int> arr={}){
    int original=n;
    prime_factors(n,divisor,arr,original);
}

void prime_factors(int n,int divisor,map<int,int> arr,int original){
    if(isPrime(divisor)){
        int quotient;
        int count=0;
        while(n%divisor==0){
            quotient=n/divisor;
            n=quotient;
            count++;
        }
        if(count>0){
            arr.emplace(divisor,count);
        }
    }
    if(n==1){
        cout<<original<<" = ";
        for(auto it=arr.begin();it!=arr.end();it++){
            cout<<it->first<<" ^ "<<it->second;
            if(next(it)!=arr.end()){
                cout<<" * ";
            }
        }
        return;
    }
    prime_factors(n,divisor+1,arr,original);
}

int main(){
    prime_factors(1025);
    return 0;
}
