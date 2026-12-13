#include <iostream>
using namespace std;

void pyramid(int n){
    
    for(int i=1;i<=n;i++){
        int space=n-i;
        for(int j=1;j<=space;j++){
            cout<<"  ";
        }
        int count=1+(i-1)*2;
        if(i==1||i==n){
            for(int j=1;j<=count;j++){
                cout<<"* ";
            }
        }
        else{
            cout<<"* ";
            for(int j=2;j<count;j++){
                cout<<"  ";
            }
            cout<<"* ";
        }
        cout<<endl;
    }
}


int main(){
    pyramid(5);
    return 0;
}
