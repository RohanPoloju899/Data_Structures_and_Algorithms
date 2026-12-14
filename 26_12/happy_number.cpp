#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

/*bool is_happy(int n){
    int temp=n;
    vector<int> arr;
    while(true){
        string str=to_string(temp);
        int sum_of_squares=0;
        for(int i=0;i<str.size();i++){
            sum_of_squares+=pow(str[i]-'0',2);
        }
        if(sum_of_squares==1){
            return true;
        }
        for(int i=0;i<arr.size();i++){
            if(sum_of_squares==arr[i]){
                return false;
            }
        }
        arr.push_back(sum_of_squares);
        temp=sum_of_squares;
    }
}*/

bool is_happy(int n,vector<int> arr={}){
    int temp=n;
    string str=to_string(temp);
    int sum_of_squares=0;
    for(int i=0;i<str.size();i++){
        sum_of_squares+=pow(str[i]-'0',2);
    }
    if(sum_of_squares==1){
        return true;
    }
    for(int i=0;i<arr.size();i++){
        if(sum_of_squares==arr[i]){
            return false;
        }
    }
    arr.push_back(sum_of_squares);
    temp=sum_of_squares;
    return is_happy(temp,arr);
}

int main(){
    //cout<<is_happy(19);
    int n=100;
    for(int i=1;i<=n;i++){
        if(is_happy(i)){
            cout<<i<<" ";
        }
    }
    return 0;
}
