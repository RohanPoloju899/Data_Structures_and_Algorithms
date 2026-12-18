#include <iostream>
#include <vector>
using namespace std;

bool is_sorted(vector<int> arr,int step=0);

int main(){
    vector<int> arr={1,2,3,85,5,6};
    cout<<is_sorted(arr);
    return 0;
}

bool is_sorted(vector<int> arr,int step){
    cout<<arr[step]<<" < "<<arr[step+1]<<": ";
    if(arr[step]<=arr[step+1]){
        cout<<"true"<<endl;
    }
    if(arr[step]>arr[step+1]){
        cout<<"false"<<endl;
        return false;
    }
    if(step==arr.size()-2){
        return true;
    }
    return is_sorted(arr,step+1);
}


