#include <iostream>
using namespace std;

void isEven(int n);

int main(){
    isEven(-11);
    return 0;
}

void isEven(int n){
    if(n==0){
        cout<<n<<" is Even";
        return;
    }
    else if(n==1){
        cout<<n<<" is Odd";
        return;
    }
    if(n>0){
        isEven(n-2);
    }
    else{
        isEven(n+2);
    }
}




/*void isEven(int n,int step){
    if(step==n){
        cout<<n<<" is Even";
        return;
    }
    else if(step==(n-1)){
        cout<<n<<" is Odd";
        return;
    }
    if(n>0){
        isEven(n,step+2);
    }
    else{
        isEven(n,step-2);
    }
}*/
