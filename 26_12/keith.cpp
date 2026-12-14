#include <iostream>
#include <vector>
using namespace std;

/*bool isKeith(int n){
    vector<int> temp;
    //int sum_of_digits=0;
    string str=to_string(n);
    int digits=str.size();
    for(int i=0;i<digits;i++){
        int temp_digit=str[i]-'0';
        //sum_of_digits+=temp_digit;
        temp.push_back(temp_digit);
    }
    //temp.push_back(sum_of_digits);
    while(true){
        int next_sum=0;
        for(int i=0;i<temp.size();i++){
            next_sum+=temp[i];
        }
        if(next_sum==n){
            return true;
        }
        else if(next_sum>n){
            return false;
        }
        temp.push_back(next_sum);
        temp.erase(temp.begin());
    }
}*/
bool isKeith(int n,vector<int> temp);

bool isKeith(int n){
    
}

bool isKeith(int n,vector<int> temp){
    
}

int main(){
    cout<<isKeith(197);
    /*int n=100;
    for(int i=14;i<=n;i++){
        if(isKeith(i)){
            cout<<i<<" ";
        }
    }*/
    return 0;
}
