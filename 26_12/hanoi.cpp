/*cout<<is_valid_move({3},1)<<endl;
    cout<<is_valid_move({1},3)<<endl;
    cout<<is_valid_move({},1)<<endl;*/

#include <iostream>
#include <vector>
using namespace std;

void build_hanoi(int r,int d);

bool is_valid_move(vector<int> arr,int n);

void next_moves(int r,int d)

vector<vector<int>> hanoi;

int main(){
    int r=3;
    int d=3;
    build_hanoi(r,d);
}

void next_moves(vector<vector<int>> hanoi){
    while(true){
        
    }
}

void build_hanoi(int r,int d){
    int counter=1;
    for(int i=1;i<=r;i++){
        vector<int> temp;
        hanoi.insert(hanoi.end(),temp);
    }
    for(int i=d;i>=1;i--){
        hanoi[0].insert(hanoi[0].end(),i);
    }
    for(int i=0;i<r;i++){
        cout<<"rod "<<i+1<<": ";
        for(int j=0;j<hanoi[i].size();j++){
            cout<<hanoi[i][j]<<" ";
        }
        cout<<endl;
    }
}

bool is_valid_move(vector<int> arr,int n){
    if(arr.empty() || arr.back()>n ){
        return true;
    }
    else{
        return false;
    }
}






