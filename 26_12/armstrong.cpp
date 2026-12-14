#include <iostream>
#include <cmath>
using namespace std;
//write keith and happy numbers program
/*void armstrong(int digits){
    
    int start=pow(10,(digits-1));
    int end=pow(10,digits)-1;
    for(int i=start;i<=end;i++){
        int sum=0;
        for(int j=0;j<digits;j++){
            int temp=to_string(i)[j]-'0';
            sum+=pow(temp,digits);
        }
        if(sum==i){
            cout<<i<<" ";
        }
    }
}*/

//stack overflow for 5 and 6 digits, recursion size cannot exceed 281–562 KB

void armstrong(int digits,int step,int end);

void armstrong(int digits){
    int step=pow(10,(digits-1));
    int end=pow(10,digits)-1;
    armstrong(digits,step,end);
}

void armstrong(int digits,int step,int end){
    int i=step;
    int sum=0;
    for(int j=0;j<digits;j++){
        int temp=to_string(i)[j]-'0';
        sum+=pow(temp,digits);
    }
    if(sum==i){
        cout<<i<<" ";
    }
    if(step==end){
        return;
    }
    armstrong(digits,step+1,end);
}

int main(){
    int n=6;
    
    for(int i=1;i<=n;i++){
        cout<<"armstrong numbers of length "<<i<<": ";
        armstrong(i);
        cout<<endl;
    }
    return 0;
}
