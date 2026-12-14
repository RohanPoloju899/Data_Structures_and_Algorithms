#include <iostream>
#include <vector>
using namespace std;

void print_hanoi(vector<vector<int>> arr,int number_of_rods){
    for(int i=0;i<number_of_rods;i++){
        cout<<"rod "<<i+1<<": ";
        for(auto x:arr[i]){
            cout<<x<<" ";
        }
        cout<<endl;
    }
}

void hanoi(int number_of_disks,int number_of_rods){
    vector<vector<int>> hanoi(number_of_rods);
    for(int i=number_of_disks;i>=1;i--){
        hanoi[0].push_back(i);
    }
    print_hanoi(hanoi,number_of_rods);
}

int main(){
    int number_of_rods=3;
    int number_of_disks=3;
    hanoi(number_of_disks,number_of_rods);
    return 0;
}
