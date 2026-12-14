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
/*void print_happy(int n){
    cout<<n<<": ";
    int temp=n;
    vector<int> arr;
    while(true){
        string str=to_string(temp);
        int sum_of_squares=0;
        for(int i=0;i<str.size();i++){
            int temp_digit=str[i]-'0';
            sum_of_squares+=pow(temp_digit,2);
            cout<<temp_digit<<"^2 ";
            if(i!=str.size()-1){
                cout<<"+ ";
            }
        }
        cout<<"= "<<sum_of_squares;
        if(sum_of_squares==1){
            return;
        }
        cout<<"-> ";
        arr.push_back(sum_of_squares);
        temp=sum_of_squares;
    }
}*/
void print_happy(int n,vector<int> arr);

void print_happy(int n){
    cout<<n<<": ";
    vector<int> arr;
    print_happy(n,arr);
}

void print_happy(int n,vector<int> arr){
    int temp=n;
    string str=to_string(temp);
    int sum_of_squares=0;
    for(int i=0;i<str.size();i++){
        int temp_digit=str[i]-'0';
        sum_of_squares+=pow(temp_digit,2);
        cout<<temp_digit<<"^2 ";
        if(i!=str.size()-1){
            cout<<"+ ";
        }
    }
    cout<<"= "<<sum_of_squares;
    if(sum_of_squares==1){
        return;
    }
    cout<<"-> ";
    arr.push_back(sum_of_squares);
    temp=sum_of_squares;
    print_happy(temp,arr);
}

int main(){
    //cout<<is_happy(19);
    int n=100;
    for(int i=1;i<=n;i++){
        if(is_happy(i)){
            print_happy(i);
            cout<<endl;
        }
    }
    return 0;
}
