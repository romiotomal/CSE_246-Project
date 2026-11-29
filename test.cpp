#include<bits/stdc++.h>
using namespace std;

void print(vector<vector<pair<int,int>>> &arr, int V){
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
    
    int V,E;
    cout<< "Enter number of VERTEX and EDGES: \n";
    cin >> V >> E;
    vector<vector<pair<int,int>>> arr(V);

    int u,v,w;
    cout<<"Enter connecting nodes and their weight respectively: \n";

    for(int i=0; i<E; i++){
        cin >> u >> v >> w;
        arr[u].push_back({v,w});
    }
    print(arr,V);


    return 0;
}


