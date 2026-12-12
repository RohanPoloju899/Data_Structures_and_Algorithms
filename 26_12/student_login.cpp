#include <iostream>
#include <map>
using namespace std;

int main(){
    struct attribute{
        string name;
        int counter;
    };
    map<int,attribute> students;
    string input;
    int id=101;
    while(true){
        cout<<"Enter Student name: ";
        cin>>input;
        if(input=="exit"){
            break;
        }
        int found=false;
        for(auto &pointer:students){
            if(pointer.second.name==input){
                pointer.second.counter++;
                cout<<"Welcome back..."<<endl;
                cout<<"ID: "<<pointer.first;
                cout<<", Name: "<<pointer.second.name;
                cout<<", Counter: "<<pointer.second.counter<<endl;
                found=true;
                break;
            }
        }
        if(!found){
            students.emplace(id,attribute{input,1});
            cout<<"New student..."<<endl;
            cout<<"ID: "<<id;
            cout<<", Name: "<<students.at(id).name;
            cout<<", Counter: "<<students.at(id).counter<<endl;
            id++;
        }
        else{
            
        }
    }
}
