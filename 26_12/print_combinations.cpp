#include <iostream>
#include <vector>
using namespace std;

/*void printCombinations(vector<int> arr){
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
}*/

void printCombinations(vector<int> arr){
    for(int left=arr.begin()-arr.begin();left<=arr.size()-1;left++){
        for(int right=left;right<=arr.size()-1;right++){
            for(int pointer=left;pointer<=right;pointer++){
                cout<<arr[pointer]<<" ";
            }
            cout<<endl;
        }
    }
}

int main(){
    vector<int> arr={1,2,3,4,5,6,7,4,8,9,10};
    printCombinations(arr);
    return 0;
}
