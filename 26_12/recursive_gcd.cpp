#include <iostream>
using namespace std;

void gcd(int m,int n,int dividend,int divisor);
void gcd(int m,int n){
    int dividend=m;
    int divisor=n;
    gcd(m,n,dividend,divisor);
}
void gcd(int m,int n,int dividend,int divisor){
    int quotient=dividend/divisor;
    int remainder=dividend%divisor;
    cout<<dividend<<" = "<<divisor<<" * "<<quotient<<" + "<<remainder<<endl;
    
    if(remainder==0){
        cout<<"gcd of "<<m<<" and "<<n<<" is "<<divisor;
        return;
    }
    dividend=divisor;
    divisor=remainder;
    gcd(m,n,dividend,divisor);
}

int main(){
    gcd(1728,1440);
}
