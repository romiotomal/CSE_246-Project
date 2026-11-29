#include<bits/stdc++.h>
using namespace std;

void print(unordered_map<char,vector<pair<char,int>>> &arr, int V){
    for(auto p : arr){
        cout<<p.first << "->";
        for(auto it : p.second){
            cout<<"{"<<it.first<<","<<it.second<<"}";
        }
        cout << endl;
    }
}

int main(){
    cout<<"hello world\n";
    
    // int V,E;
    // cout<< "Enter number of VERTEX and EDGES: \n";
    // cin >> V >> E;
    //vector<vector<pair<int,int>>> arr(V);

    // int u,v,w;
    // cout<<"Enter connecting nodes and their weight respectively: \n";

    // for(int i=0; i<E; i++){
    //     cin >> u >> v >> w;
    //     arr[u].push_back({v,w});
    // }



    unordered_map<char,vector<pair<char,int>>> arr={
        {'A', {{'B',4}, {'C',3}}},
        {'B', {{'A',4}, {'C',1}, {'D',2}}},
        {'C', {{'A',3}, {'B',1}, {'D',5}}},
        {'D', {{'B',2}, {'C',5}, {'E',7}}},
        {'E', {{'D',7}}}
    };



    print(arr,arr.size());


    return 0;
}


