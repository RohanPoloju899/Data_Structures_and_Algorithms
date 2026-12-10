#include <iostream>
#include <vector>
using namespace std;

void printCombinations(vector<int> arr){
    for(int i=0;i<arr.size();i++){
        int left=arr.begin()-arr.begin();
        int right=left+i;
        while(right<=arr.size()-1){
            for(int j=left;j<=right;j++){
                cout<<arr[j]<<" ";
            }
            cout<<endl;
            left++;
            right++;
        }
    }
}

int main(){
    vector<int> arr={1,2,3,4,5,6,7};
    printCombinations(arr);
    return 0;
}
