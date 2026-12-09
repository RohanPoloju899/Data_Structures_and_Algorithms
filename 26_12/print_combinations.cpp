#include <iostream>
#include <vector>
using namespace std;

void printCombinations(vector<int> arr,int n){
    int left=0;
    int right=1;
    while(right<=arr.size()-1){
        cout<<arr[left]<<" ";
        cout<<arr[right]<<" ";
        cout<<endl;
        left++;
        right++;
    }
}

int main(){
    vector<int> arr={1,2,3,4,5,6,7};
    printCombinations(arr,2);
    return 0;
}
