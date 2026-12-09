#include <iostream>
using namespace std;

//void printSum1(int n,int step=1,int sum=0);

void printSum(int n,int step,int sum=0);

void printSum(int n){
    printSum(n,n,0);
}

int main(){
    //printSum1(10);
    printSum(10);
    return 0;
}

/*void printSum1(int n,int step,int sum){
    sum+=step;
    cout<<"Sum upto "<<step<<" is: "<<sum<<endl;
    if(step==n){
        return;
    }
    printSum1(n,step+1,sum);
}*/

void printSum(int n,int step,int sum){
    sum+=step;
    cout<<"Sum upto "<<step<<" is: "<<sum<<endl;
    if(step==1){
        return;
    }
    printSum(n,step-1,sum);
}







