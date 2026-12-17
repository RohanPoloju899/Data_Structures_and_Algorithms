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
        vector<int> rod;
        for(int j=1;j<=d;j++){
            rod.insert(rod.begin()+(j-1),counter++);
        }
        hanoi.insert(hanoi.end(),rod);
    }
    for(int i=0;i<r;i++){
        cout<<"rod "<<i+1<<": ";
        for(int j=0;j<d;j++){
            cout<<hanoi[i][j]<<" ";
        }
        cout<<endl;
    }
    cout<<"after deletion:"<<endl;
    for(int i=0;i<r;i++){
        for(int j=0;j<d;j++){
            hanoi[i].erase(hanoi[i].begin());
        }
    }
    for(int i=0;i<hanoi.size();i++){
        cout<<"rod "<<i+1<<": ";
        for(int j=0;j<hanoi[i].size();j++){
            cout<<hanoi[i][j]<<" ";
        }
        cout<<endl;
    }
}






