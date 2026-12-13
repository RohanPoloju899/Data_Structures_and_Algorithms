#include <iostream>
#include <cmath>
using namespace std;
//write keith and happy numbers program
void armstrong(int digits){
    // digits=n;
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
}

int main(){
    int n=10;
    //armstrong(3);
    for(int i=1;i<=n;i++){
        cout<<"armstrong numbers of length "<<i<<": ";
        armstrong(i);
        cout<<endl;
    }
    return 0;
}
