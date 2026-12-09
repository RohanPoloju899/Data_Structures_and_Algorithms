#include <iostream>
#include <cstdlib>
using namespace std;

void nearestMultiple(int m,int n,int left,int right,int step);

void nearestMultiple(int m,int n){
    if(m>=n){
        nearestMultiple(m,n,m/n,(m/n)+1,1);
    }
    else{
        nearestMultiple(m,n,(m/n)-1,m/n,1);
    }
}

int main(){
    int m=4;
    int n=4;
    nearestMultiple(m,n);
    return 0;
}

void nearestMultiple(int m,int n,int left,int right,int step){
    if(m>=n){
        if(step<right){
            cout<<(n*step)<<" ";
            nearestMultiple(m,n,left,right,step+1);
        }
        else if(step==right){
            cout<<n*step<<endl;
            cout<<"left: "<<left*n<<endl;
            cout<<"right: "<<right*n<<endl;
            int left_distance=abs(m-(left*n));
            int right_distance=abs((right*n)-m);
            if(left_distance<right_distance){
                cout<<left*n<<" is nearest multiple to "<<m;
            }
            else if(right_distance<=left_distance){
                cout<<right*n<<" is nearest multiple to "<<m;
            }
            return;
        }
    }
    else{
        if(step>left){
            cout<<(n*step)<<" ";
            nearestMultiple(m,n,left,right,step-1);
        }
        else if(step==left){
            cout<<n*step<<endl;
            cout<<"left: "<<left*n<<endl;
            cout<<"right: "<<right*n<<endl;
            int left_distance=abs(m-(left*n));
            int right_distance=abs((right*n)-m);
            if(left_distance<=right_distance){
                cout<<left*n<<" is nearest multiple to "<<m;
            }
            else if(right_distance<left_distance){
                cout<<right*n<<" is nearest multiple to "<<m;
            }
            return;
        }
    }
}








