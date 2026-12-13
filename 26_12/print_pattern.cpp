#include <iostream>
using namespace std;

void printPattern(int m,int n,int step=1){
    if(step==1||step==m){
        for(int i=1;i<=n;i++){
            cout<<"* ";
        }
    }
    else{
        cout<<"* ";
        for(int i=2;i<n;i++){
            cout<<"  ";
        }
        cout<<"* ";
    }
    cout<<endl;
    if(step==m){
        return;
    }
    else{
        printPattern(m,n,step+1);
    }
}
int main(){
    printPattern(3,5);
    return 0;
}

