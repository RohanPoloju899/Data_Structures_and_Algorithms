#include <iostream>
using namespace std;

void print_butterfly(int n){
    for(int i=1;i<=n-1;i++){
        for(int j=1;j<=i;j++){
            cout<<"* ";
        }
        int space=(n-i-1)*2+1;
        for(int j=1;j<=space;j++){
            cout<<"  ";
        }
        for(int j=1;j<=i;j++){
            cout<<"* ";
        }
        cout<<endl;
    }
    for(int i=1;i<=2*n-1;i++){
        cout<<"* ";
    }
    cout<<endl;
    for(int k=n-1;k>=1;k--){
        int i=k;
        for(int j=1;j<=i;j++){
            cout<<"* ";
        }
        int space=(n-i-1)*2+1;
        for(int j=1;j<=space;j++){
            cout<<"  ";
        }
        for(int j=1;j<=i;j++){
            cout<<"* ";
        }
        cout<<endl;
    }
    
}
int main(){
    int n=7;
    print_butterfly(n);
}
