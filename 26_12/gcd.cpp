#include <iostream>
using namespace std;

int gcd(int a,int b);

int main(){
    int a=40;
    int b=24;
    int result=gcd(a,b);
    cout<<"gcd of "<<a<<" and "<<b<<" is: "<<result;
    return 0;
}

int gcd(int a,int b){
    
    int quotient;
    int remainder=0;
    int min=(a<b)?a:b;
    int max=(a>b)?a:b;
    int dividend=max;
    int divisor=min;
    while(true){
        quotient=dividend/divisor;
        remainder=dividend%divisor;
        cout<<dividend<<" = "<<divisor<<"*"<<quotient<<" + "<<remainder<<endl;
        if(remainder==0){
            return divisor;
        }
        else{
            dividend=divisor;
            divisor=remainder;
        }
    }
    return 1;
}
