#include <iostream>
using namespace std;

void isEven(int n);
void isEven(int n,int step);

void isEven(int n){
    isEven(n,n);
}

int main(){
    isEven(-11);
    return 0;
}

void isEven(int n,int step){
    if(step==0){
        cout<<n<<" is Even";
        return;
    }
    else if(step==1||step==-1){
        cout<<n<<" is Odd";
        return;
    }
    if(step>0){
        isEven(n,step-2);
    }
    else if(step<0){
        isEven(n,step+2);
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
