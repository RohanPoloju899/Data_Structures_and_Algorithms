#include <iostream>
using namespace std;

void print_num(int n,int step=1){
    if(step==n){
        cout<<n;
        return;
    }
    cout<<step<<" ";
    step++;
    print_num(n,step);
}

void print_num1(int n){
    if(n==1){
        cout<<1;
        return;
    }
    cout<<n<<" ";
    print_num1(n-1);
}
int main(){
    print_num(10);
    cout<<endl;
    print_num1(10);
    return 0;
}
