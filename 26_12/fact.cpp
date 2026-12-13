#include <iostream>
using namespace std;

/*void fact(int n,int result=1,int step=1){
    result*=step;
    if(step==n){
        cout<<result;
        return;
    }
    fact(n,result,step+1);
}*/

void fact(int n,int result,int step);
void fact(int n){
    fact(n,1,n);
}
void fact(int n,int result,int step){
    result*=step;
    if(step==1){
        cout<<result;
        return;
    }
    fact(n,result,step-1);
}
int main(){
    fact(5);
}

