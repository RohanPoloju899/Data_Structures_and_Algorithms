#include <iostream>
#include <vector>
using namespace std;

void hanoi(int r,int d);
int main(){
    int r=3;
    int d=3;
    hanoi(r,d);
}

void hanoi(int r,int d){
    vector<vector<int>> hanoi;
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

/*bool is_valid_move(vector<int> arr,int n){
    
}*/






