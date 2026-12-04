#include<bits/stdc++.h>
using namespace std;
const int INF=1e9;

void print(vector<vector<pair<int,int>>> &arr, vector<string> &names){
    for(int i=0; i<arr.size(); i++){
        cout<<names[i]<<"->";
        for(auto it : arr[i]){
            cout<<"{"<<names[it.first]<<","<<it.second<<"} ";
        }
        cout<<endl;
    }
}

// close (state=true) or reopen (state=false) the road u-v; returns false if there is no such road
bool setRoad(vector<vector<int>> &edges, vector<bool> &closed, int u, int v, bool state){
    for(int i=0; i<(int)edges.size(); i++){
        if((edges[i][0]==u && edges[i][1]==v) || (edges[i][0]==v && edges[i][1]==u)){
            closed[i]=state;
            return true;
        }
    }
    return false;
}

// rebuild the adjacency list using only the open roads
void rebuild(vector<vector<pair<int,int>>> &arr, vector<vector<int>> &edges, vector<bool> &closed){
    for(auto &row : arr) row.clear();
    for(int i=0; i<(int)edges.size(); i++){
        if(closed[i]) continue;
        int u=edges[i][0], v=edges[i][1], w=edges[i][2];
        arr[u].push_back({v, w});
        arr[v].push_back({u, w});
    }
}

// BFS from src: visited[x]=true means x can be reached from src
vector<bool> bfs(vector<vector<pair<int,int>>> &arr, int src){
    vector<bool> visited(arr.size(), false);
    queue<int> q;
    visited[src]=true;
    q.push(src);
    while(!q.empty()){
        int u=q.front();
        q.pop();
        for(auto it : arr[u]){
            if(!visited[it.first]){
                visited[it.first]=true;
                q.push(it.first);
            }
        }
    }
    return visited;
}


vector<vector<int>> floyd(vector<vector<pair<int,int>>> &arr){
    int n=arr.size();
    vector<vector<int>> dist(n, vector<int>(n, INF));
    for(int i=0; i<n; i++){
        dist[i][i]=0;
        for(auto it : arr[i]){
            dist[i][it.first]=min(dist[i][it.first], it.second);
        }
    }
    for(int k=0; k<n; k++){
        for(int i=0; i<n; i++){
            for(int j=0; j<n; j++){
                if(dist[i][k]<INF && dist[k][j]<INF && dist[i][k]+dist[k][j]<dist[i][j]){
                    dist[i][j]=dist[i][k]+dist[k][j];
                }
            }
        }
    }
    return dist;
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



    vector<bool> closed(edges.size(), false);   // false = road open
    int W=20;                                   // warehouse (Karwan Bazar)

    setRoad(edges, closed, 17, 20, true);       // close Tejgaon - Karwan Bazar
    rebuild(arr, edges, closed);                // graph without closed roads
    vector<bool> ok=bfs(arr, W);                // who can the warehouse still reach?
    for(int i=0; i<V; i++){
        if(!ok[i]) cout<<names[i]<<" -> Pending"<<endl;
    }
    vector<vector<int>> dist=floyd(arr);        // new shortest distances
    cout<<names[W]<<" to "<<names[17]<<": "<<dist[W][17]<<endl;

    setRoad(edges, closed, 17, 20, false);


    return 0;
}


