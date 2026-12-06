#include <iostream>
#include <cmath>
using namespace std;

void isPrime(int n,int step=2);

int main(){
    int n=1009;
    isPrime(n);
    return 0;
}

void isPrime(int n,int step){
    if(n%step==0){
        cout<<n<<" is divisible by "<<step<<endl;
        cout<<n<<" is composite number";
        return;
    }
    else{
        cout<<n<<" is not divisible by "<<step<<endl;
    }
    double sqrte=sqrt(n);
    if(step==floor(sqrte)){
        cout<<n<<" is not divisible by all numbers less than its square root: "<<sqrte<<", hence,"<<n<<" is prime number.";
        return;
    }
    isPrime(n,step+1);
}


    
