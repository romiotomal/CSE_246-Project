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
    vector<string> names = {
        "Uttara",       // 0
        "Kuril",        // 1
        "Basundhara",   // 2
        "Pallabi",      // 3
        "Mahakhali",    // 4
        "Badda",        // 5
        "Mirpur-1",     // 6
        "Mirpur 11",    // 7
        "Mirpur 10",    // 8
        "Gabtoli",      // 9
        "Agargaon",     // 10
        "Gulshan",      // 11
        "Rampura",      // 12
        "Aftabnagar",   // 13
        "Banasree",     // 14
        "Demra",        // 15
        "Mohammadpur",  // 16
        "Tejgaon",      // 17
        "Malibag",      // 18
        "Dhanmondi",    // 19
        "Karwan Bazar", // 20
        "Shahbag",      // 21
        "DU",           // 22
        "New Market",   // 23
        "Puran Dhaka",  // 24
        "Keraniganj",   // 25
        "Kamalapur",    // 26
        "Khilgaon",     // 27
        "Mugda",        // 28
        "Jatrabari"     // 29
    };

    int V = names.size();
    vector<vector<pair<int, int>>> arr(V);

    // edges: {u, v, w}
    vector<vector<int>> edges = {
        {0, 3, 15},   // Uttara - Pallabi
        {0, 1, 15},   // Uttara - Kuril
        {3, 1, 15},   // Pallabi - Kuril
        {3, 4, 10},   // Pallabi - Mahakhali (ছবিতে মান নেই, ডিফল্ট 10 ধরা হয়েছে)
        {4, 1, 20},   // Mahakhali - Kuril
        {1, 2, 10},   // Kuril - Basundhara
        {1, 5, 10},   // Kuril - Badda
        {2, 5, 50},   // Basundhara - Badda
        {3, 6, 10},   // Pallabi - Mirpur-1
        {3, 7, 10},   // Pallabi - Mirpur 11
        {6, 7, 10},   // Mirpur-1 - Mirpur 11 (ছবিতে মান নেই, ডিফল্ট 10 ধরা হয়েছে)
        {6, 9, 10},   // Mirpur-1 - Gabtoli
        {7, 8, 10},   // Mirpur 11 - Mirpur 10
        {8, 10, 15},  // Mirpur 10 - Agargaon
        {9, 16, 20},  // Gabtoli - Mohammadpur
        {16, 10, 15}, // Mohammadpur - Agargaon
        {16, 19, 15}, // Mohammadpur - Dhanmondi
        {10, 17, 15}, // Agargaon - Tejgaon
        {11, 5, 15},  // Gulshan - Badda
        {11, 17, 10}, // Gulshan - Tejgaon (ছবিতে মান নেই, ডিফল্ট 10 ধরা হয়েছে)
        {5, 12, 15},  // Badda - Rampura
        {12, 13, 20}, // Rampura - Aftabnagar (ছবিতে 20/30 দেওয়া আছে)
        {12, 14, 15}, // Rampura - Banasree
        {12, 18, 20}, // Rampura - Malibag
        {14, 15, 30}, // Banasree - Demra
        {19, 17, 15}, // Dhanmondi - Tejgaon
        {19, 20, 15}, // Dhanmondi - Karwan Bazar
        {17, 20, 10}, // Tejgaon - Karwan Bazar
        {20, 21, 10}, // Karwan Bazar - Shahbag
        {21, 22, 10}, // Shahbag - DU
        {22, 23, 10}, // DU - New Market
        {22, 24, 10}, // DU - Puran Dhaka
        {24, 25, 15}, // Puran Dhaka - Keraniganj (ছবিতে 15 এবং বৃত্তে 50 দেওয়া আছে)
        {18, 27, 15}, // Malibag - Khilgaon
        {27, 26, 10}, // Khilgaon - Kamalapur (ছবিতে মান নেই, ডিফল্ট 10 ধরা হয়েছে)
        {27, 28, 10}, // Khilgaon - Mugda
        {26, 24, 15}, // Kamalapur - Puran Dhaka
        {26, 28, 10}, // Kamalapur - Mugda (ছবিতে মান নেই, ডিফল্ট 10 ধরা হয়েছে)
        {24, 28, 20}, // Puran Dhaka - Mugda
        {28, 29, 10}  // Mugda - Jatrabari
    };

    for (const auto& e : edges) {
        int u = e[0], v = e[1], w = e[2];
        arr[u].push_back({v, w});
        arr[v].push_back({u, w});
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

    setRoad(edges, closed, 17, 20, false);      // reopen it (then rebuild again)

    return 0;
}


