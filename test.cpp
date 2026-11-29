#include<bits/stdc++.h>
using namespace std;

void print(unordered_map<int,vector<pair<int,int>>> &arr, int V){
    for(int i=0; i<V; i++){
        cout<<i << "->";
        for(auto it : arr[i]){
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



    unordered_map<int,vector<pair<int,int>>> arr={
        {0, {{1,4}, {2,3}}},
        {1, {{0,4}, {2,1}, {3,2}}},
        {2, {{0,3}, {1,1}, {3,5}}},
        {3, {{1,2}, {2,5}, {4,7}}},
        {4, {{3,7}}}
    };



    print(arr,arr.size());


    return 0;
}


