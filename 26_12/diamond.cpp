#include <iostream>
using namespace std;

/*void diamond(int n,int step){
    for(int i=1;i<=n;i++){
        int space=n-i;
        for(int j=1;j<=space;j++){
            cout<<"  ";
        }
        int count=1+(i-1)*2;
        if(i==1){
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
    for(int i=n-1;i>=1;i--){
        int space=n-i;
        for(int j=1;j<=space;j++){
            cout<<"  ";
        }
        int count=1+(i-1)*2;
        if(i!=1){
            cout<<"* ";
            for(int j=2;j<count;j++){
                cout<<"  ";
            }
            cout<<"* ";
            
        }
        else{
            for(int j=1;j<=count;j++){
                cout<<"* ";
            }
        }
        cout<<endl;
    }
}*/

void diamond(int n,int step=1){
    if(step<=n){
        int space=n-step;
        for(int j=1;j<=space;j++){
            cout<<"  ";
        }
        int count=1+(step-1)*2;
        if(step==1){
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
    else if(step>n){
        int i=2^n-step;
        int space=n-i;
        for(int j=1;j<=space;j++){
            cout<<"  ";
        }
        int count=1+(i-1)*2;
        if(i!=1){
            cout<<"* ";
            for(int j=2;j<count;j++){
                cout<<"  ";
            }
            cout<<"* ";
            
        }
        else{
            for(int j=1;j<=count;j++){
                cout<<"* ";
            }
        }
        cout<<endl;
    }
    if(step==(2*n-1)){
        return;
    }
    diamond(n,step+1);
}



int main(){
    diamond(5);
    return 0;
}
