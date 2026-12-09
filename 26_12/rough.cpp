#include <iostream>
#include <cstdlib>
using namespace std;

void selector(int m,int n);

void nearestMultiple(int m,int n,int left,int right,int step);

void nearestMultiple(int m,int n){
    int q=m/n;
    int left,right;
    if(m>=0&&n>=0){
        left=q;
        right=q+1;
    }
    else if(m<0&&n<0){
        left=q+1;
        right=q;
    }
    else{
        if(m>=n){
            left=q;
            right=q-1;
        }
        else if(m<n){
            left=q-1;
            right=q;
        }
    }
    nearestMultiple(m,n,left,right,1);
}

void nearestMultiple1(int m,int n,int left,int right,int step);

void nearestMultiple1(int m,int n){
    int q=m/n;
    int left,right;
    if(m>=0&&n>=0){
        left=q;
        right=q+1;
    }
    else if(m<0&&n<0){
        left=q+1;
        right=q;
    }
    else{
        if(m>=n){
            left=q;
            right=q-1;
        }
        else if(m<n){
            left=q-1;
            right=q;
        }
    }
    nearestMultiple1(m,n,left,right,1);
}

int main(){
    cout<<"Program for 17,6: "<<endl;
    selector(17,6);
    cout<<endl;
    cout<<endl;
    cout<<"Program for 6,17:"<<endl;
    selector(6,17);
    cout<<endl;
    cout<<endl;
    cout<<"Program for -6,-17:"<<endl;
    selector(-6,-17);
    cout<<endl;
    cout<<endl;
    cout<<"Program for -17,-6:"<<endl;
    selector(-17,-6);
    cout<<endl;
    cout<<endl;
    cout<<"Program for 17,-6: "<<endl;
    selector(17,-6);
    cout<<endl;
    cout<<endl;
    cout<<"Program for -6,17:"<<endl;
    selector(-6,17);
    cout<<endl;
    cout<<endl;
    return 0;
}

void selector(int m,int n){
    if(m>=0&&n>=0){
        if(m>=n){
            nearestMultiple(m,n);
        }
        else{
            nearestMultiple1(m,n);
        }
    }
    else if(m<0&&n<0){
        if(m>=n){
            nearestMultiple1(m,n);
        }
        else{
            nearestMultiple(m,n);
        }
    }
    else{
        nearestMultiple1(m,n);
    }
}

void nearestMultiple(int m,int n,int left,int right,int step){
    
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
            cout<<left*n<<" is nearest multiple to "<<m<<endl;
        }
        else if(right_distance<=left_distance){
            cout<<right*n<<" is nearest multiple to "<<m<<endl;
        }
        return;
    }
}
    
void nearestMultiple1(int m,int n,int left,int right,int step){
    if(step>left){
        cout<<(n*step)<<" ";
        nearestMultiple1(m,n,left,right,step-1);
    }
    else if(step==left){
        cout<<n*step<<endl;
        cout<<"left: "<<left*n<<endl;
        cout<<"right: "<<right*n<<endl;
        int left_distance=abs(m-(left*n));
        int right_distance=abs((right*n)-m);
        if(left_distance<=right_distance){
            cout<<left*n<<" is nearest multiple to "<<m<<endl;
        }
        else if(right_distance<left_distance){
            cout<<right*n<<" is nearest multiple to "<<m<<endl;
        }
        return;
    }
}






#include <iostream>
#include <cstdlib>
using namespace std;

void leftRight(int m,int n){
    int left,right;
    int q=m/n;
    //cout<<"q = "<<q<<endl;
    if(m>=0&&n>=0){
        left=q;
        right=q+1;
    }
    else if(m<0&&n<0){
        left=q+1;
        right=q;
    }
    else{
        if(m>=n){
            left=q;
            right=q-1;
        }
        else if(m<n){
            left=q-1;
            right=q;
        }
    } 
    cout<<left*n<<" -> "<<m<<" -> "<<right*n<<endl;
    
}


int main(){
    leftRight(17,6);
    leftRight(6,17);
    leftRight(-6,-17);
    leftRight(-17,-6);
    leftRight(17,-6);
    leftRight(-6,17);
}










