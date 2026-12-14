#include <iostream>
#include <vector>
using namespace std;

/*bool isKeith(int n){
    vector<int> temp;
    string str=to_string(n);
    int digits=str.size();
    for(int i=0;i<digits;i++){
        int temp_digit=str[i]-'0';
        temp.push_back(temp_digit);
    }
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
    vector<int> temp;
    string str=to_string(n);
    int digits=str.size();
    for(int i=0;i<digits;i++){
        int temp_digit=str[i]-'0';
        temp.push_back(temp_digit);
    }
    return isKeith(n,temp);
}

bool isKeith(int n,vector<int> temp){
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
    return isKeith(n,temp);
}

/*void printKeith(int n){
    cout<<n<<": ";
    vector<int> temp;
    string str=to_string(n);
    int digits=str.size();
    for(int i=0;i<digits;i++){
        int temp_digit=str[i]-'0';
        temp.push_back(temp_digit);
        cout<<temp_digit<<"-> ";
    }
    while(true){
        int next_sum=0;
        for(int i=0;i<temp.size();i++){
            next_sum+=temp[i];
        }
        if(next_sum==n){
            cout<<next_sum;
            return;
        }
        cout<<next_sum<<"-> ";
        temp.push_back(next_sum);
        temp.erase(temp.begin());
    }
}*/

void printKeith(int n,vector<int> temp);

void printKeith(int n){
    cout<<n<<": ";
    vector<int> temp;
    string str=to_string(n);
    int digits=str.size();
    for(int i=0;i<digits;i++){
        int temp_digit=str[i]-'0';
        temp.push_back(temp_digit);
        cout<<temp_digit<<"-> ";
    }
    printKeith(n,temp);
}

void printKeith(int n,vector<int> temp){
    int next_sum=0;
    for(int i=0;i<temp.size();i++){
        next_sum+=temp[i];
    }
    if(next_sum==n){
        cout<<next_sum;
        return;
    }
    cout<<next_sum<<"-> ";
    temp.push_back(next_sum);
    temp.erase(temp.begin());
    printKeith(n,temp);
}

int main(){
    int n=1000;
    for(int i=14;i<=n;i++){
        if(isKeith(i)){
            printKeith(i);
            cout<<endl;
        }
    }
    return 0;
}
