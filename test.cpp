#include<bits/stdc++.h>
using namespace std;

void print(vector<vector<pair<int,int>>> &arr, vector<string> &names){
    for(int i=0; i<arr.size(); i++){
        cout<<names[i]<<"->";
        for(auto it : arr[i]){
            cout<<"{"<<names[it.first]<<","<<it.second<<"} ";
        }
        cout<<endl;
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



    // unordered_map<char,vector<pair<char,int>>> arr={
    //     {'A', {{'B',4}, {'C',3}}},
    //     {'B', {{'A',4}, {'C',1}, {'D',2}}},
    //     {'C', {{'A',3}, {'B',1}, {'D',5}}},
    //     {'D', {{'B',2}, {'C',5}, {'E',7}}},
    //     {'E', {{'D',7}}}
    // };


    vector<string> names={"Dhaka","Gazipur","Narayanganj","Tangail","Mymensingh"};
    int V=names.size();
    vector<vector<pair<int,int>>> arr(V);
    // edges: u v w  (0=Dhaka, 1=Gazipur, 2=Narayanganj, 3=Tangail, 4=Mymensingh)
    vector<vector<int>> edges={
        {0,1,40},
        {0,2,20},
        {1,2,50},
        {1,3,90},
        {2,3,100},
        {3,4,70}
    };
    for(auto e : edges){
        int u=e[0], v=e[1], w=e[2];
        arr[u].push_back({v,w});
        arr[v].push_back({u,w});
    }



    print(arr,names);


    return 0;
}


