#include <bits/stdc++.h>
using namespace std;

const int V = 44;
const int MAX_ROADS = 120;
const int MAX_PARCELS = 100;
const int CAPACITY = 15;
const double INF = 1000000.0;

struct Road {
    int u, v;
    double distance;
    bool closed;
};

struct Parcel {
    string id;
    int destination, weight;
    char priority;
    double revenue, fromWarehouse;
    bool delivered;
    bool reachable; 
};

// HTML ভিজ্যুয়ালাইজেশনে ডাটা পাঠানোর জন্য স্ট্রাকচার
struct StopLog {
    string parcelId;
    char priority;
    int fromNode;
    int toNode;
    double dist;
    vector<int> path;
};

struct TripLog {
    int tripNo;
    int loadWeight;
    double totalDist;
    vector<StopLog> stops;
    vector<int> returnPath;
    double returnDist;
};

Road roads[MAX_ROADS];
int roadCount = 0;

double shortest[V][V];
int nextVertex[V][V];
bool adjacency[V][V];

const char *place[V] = {
    "Uttara", "Airport", "Khilkhet", "Karil Bishwa Road",
    "Banani (Rakoll)", "ECB Chattar", "Gulshan-2", "Mohakhali",
    "Pallabi", "Kalshi", "Mirpur-10", "Mirpur-2",
    "Technical", "Agargaon", "Gabtoli", "Technical-15",
    "Mohammadpur", "Shyamoli", "Asad Gate", "Dhanmondi",
    "Bashundhara", "Natun Bazar", "Badda", "Gulshan-1",
    "Science Lab", "Rampura", "Aftabnagar", "Banashree",
    "Malibagh", "Mouchak", "Farmgate", "Moghbazar",
    "Shahbagh", "Tejgaon", "New Market", "Azimpur",
    "Kakrail", "Motijheel", "Kamalapur", "Motijheel-2",
    "Jatrabari", "DU", "Keraniganj", "Sadarghat"
};

void addRoad(int u, int v, double d) {
    if (roadCount >= MAX_ROADS) return;
    roads[roadCount].u = u;
    roads[roadCount].v = v;
    roads[roadCount].distance = d;
    roads[roadCount].closed = false;
    roadCount++;
}

void buildMap() {
    addRoad(0,1,3.3); addRoad(0,8,10.5);
    addRoad(1,2,2.6); addRoad(2,3,1.5);
    addRoad(3,5,4.5); addRoad(3,20,1.1); 
    addRoad(4,5,3.9); addRoad(4,31,1.5);
    addRoad(5,9,1.8); addRoad(5,30,3.9);
    addRoad(6,23,1.6); addRoad(6,21,1.5);
    addRoad(7,13,3.5); addRoad(7,31,2.0); 
    addRoad(7,24,2.2); addRoad(3,4,4.4);
    addRoad(8,9,2.2); addRoad(8,10,2.3); 
    addRoad(9,10,3.2); addRoad(10,11,2.5);
    addRoad(10,13,3.8); addRoad(11,12,1.8);
    addRoad(12,14,1.8); addRoad(12,15,1.7);
    addRoad(13,16,2.6); addRoad(13,30,3.0);
    addRoad(14,16,5.0); addRoad(15,16,2.8);
    addRoad(15,24,4.5); addRoad(16,17,2.8);
    addRoad(16,18,2.5); addRoad(16,34,4.0);
    addRoad(17,18,1.8); addRoad(17,19,1.8);
    addRoad(18,30,1.5); addRoad(18,19,1.8);
    addRoad(19,30,2.5); addRoad(19,24,1.2);
    addRoad(20,21,1.9); addRoad(21,22,2.1);
    addRoad(21,23,1.5); addRoad(22,25,1.2);
    addRoad(22,23,1.2); addRoad(23,24,1.6);
    addRoad(23,31,2.0); addRoad(24,30,1.5);
    addRoad(24,34,1.2); addRoad(24,32,1.2);
    addRoad(25,26,1.2); addRoad(25,27,2.5);
    addRoad(25,29,2.3); addRoad(26,27,1.2);
    addRoad(27,28,2.2); addRoad(28,29,0.9);
    addRoad(28,36,1.2); addRoad(28,38,2.2);
    addRoad(29,31,1.0); addRoad(29,36,0.9);
    addRoad(30,31,2.2); addRoad(30,32,2.4);
    addRoad(30,33,1.5); addRoad(30,36,2.4);
    addRoad(31,32,2.2); addRoad(31,37,1.0);
    addRoad(32,36,0.8); addRoad(32,37,2.2);
    addRoad(32,41,1.8); addRoad(32,40,2.2);
    addRoad(33,31,1.8); addRoad(34,35,1.3);
    addRoad(35,43,3.5); addRoad(36,37,1.2);
    addRoad(36,40,1.2); addRoad(37,38,2.2);
    addRoad(37,40,1.0); addRoad(37,43,2.5);
    addRoad(38,40,1.0); addRoad(39,40,3.5);
    addRoad(39,43,4.2); addRoad(40,41,2.2);
    addRoad(40,42,3.5); addRoad(41,43,2.5);
    addRoad(42,43,4.5); addRoad(7,30,2.9);
    addRoad(8,11,2.5);
}

void prepareGraph() {
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            adjacency[i][j] = false;
            if (i == j) {
                shortest[i][j] = 0;
                nextVertex[i][j] = i;
            } else {
                shortest[i][j] = INF;
                nextVertex[i][j] = -1;
            }
        }
    }

    for (int i = 0; i < roadCount; i++) {
        if (roads[i].closed) continue;

        int u = roads[i].u;
        int v = roads[i].v;
        double d = roads[i].distance;

        adjacency[u][v] = true;
        adjacency[v][u] = true;

        if (d < shortest[u][v]) {
            shortest[u][v] = d;
            shortest[v][u] = d;
            nextVertex[u][v] = v;
            nextVertex[v][u] = u;
        }
    }

    // Floyd-Warshall
    for (int k = 0; k < V; k++) {
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                if (shortest[i][k] < INF && shortest[k][j] < INF && shortest[i][k] + shortest[k][j] < shortest[i][j]) {
                    shortest[i][j] = shortest[i][k] + shortest[k][j];
                    nextVertex[i][j] = nextVertex[i][k];
                }
            }
        }
    }
}

bool bfsReachable(int start, int target) {
    bool visited[V] = {false};
    int q[V];
    int front = 0, rear = 0;

    q[rear++] = start;
    visited[start] = true;

    while (front < rear) {
        int u = q[front++];
        if (u == target) return true;

        for (int v = 0; v < V; v++) {
            if (adjacency[u][v] && !visited[v]) {
                visited[v] = true;
                q[rear++] = v;
            }
        }
    }
    return false;
}

vector<int> getPathNodes(int from, int to) {
    vector<int> path;
    if (nextVertex[from][to] == -1) return path;
    int cur = from;
    path.push_back(cur);
    int steps = 0;
    while (cur != to && steps < V) {
        cur = nextVertex[cur][to];
        path.push_back(cur);
        steps++;
    }
    return path;
}

void printRoute(int from, int to) {
    vector<int> path = getPathNodes(from, to);
    if (path.empty()) {
        cout << "No route available\n";
        return;
    }
    for (size_t i = 0; i < path.size(); i++) {
        cout << place[path[i]];
        if (i + 1 < path.size()) cout << " -> ";
    }
    cout << "\n";
}

bool parcelBefore(Parcel a, Parcel b) {
    if (a.priority != b.priority) return a.priority == 'U';
    if (a.fromWarehouse != b.fromWarehouse) return a.fromWarehouse < b.fromWarehouse;
    return a.id < b.id;
}

void merge(Parcel a[], int left, int mid, int right) {
    Parcel temp[MAX_PARCELS];
    int i = left, j = mid + 1, k = left;
    while (i <= mid && j <= right) {
        if (parcelBefore(a[i], a[j])) temp[k++] = a[i++];
        else temp[k++] = a[j++];
    }
    while (i <= mid) temp[k++] = a[i++];
    while (j <= right) temp[k++] = a[j++];
    for (i = left; i <= right; i++) a[i] = temp[i];
}

void mergeSort(Parcel a[], int left, int right) {
    if (left >= right) return;
    int mid = (left + right) / 2;
    mergeSort(a, left, mid);
    mergeSort(a, mid + 1, right);
    merge(a, left, mid, right);
}

void knapsack(Parcel pending[], int n, bool selected[]) {
    int dp[MAX_PARCELS + 1][CAPACITY + 1] = {0};
    for (int i = 1; i <= n; i++) {
        int weight = pending[i - 1].weight;
        int value = (int)round(pending[i - 1].revenue);
        if (pending[i - 1].priority == 'U') value += 10000; 

        for (int c = 0; c <= CAPACITY; c++) {
            dp[i][c] = dp[i - 1][c];
            if (weight <= c) {
                if (dp[i - 1][c - weight] + value > dp[i][c]) {
                    dp[i][c] = dp[i - 1][c - weight] + value;
                }
            }
        }
    }

    for (int i = 0; i < n; i++) selected[i] = false;
    int c = CAPACITY;
    for (int i = n; i >= 1; i--) {
        if (dp[i][c] != dp[i - 1][c]) {
            selected[i - 1] = true;
            c -= pending[i - 1].weight;
        }
    }
}

void showRoadList() {
    cout << "\n================ AVAILABLE ROADS ================\n";
    for (int i = 0; i < roadCount; i++) {
        cout << setw(2) << i << ": " << place[roads[i].u] << " <-> " << place[roads[i].v]
             << " (" << roads[i].distance << " km)\n";
    }
    cout << "=================================================\n";
}

void showLocationList() {
    cout << "\n============== DHAKA LOCATIONS (0-43) ==============\n";
    for (int i = 0; i < V; i++) {
        cout << setw(2) << i << ": " << left << setw(20) << place[i];
        if ((i + 1) % 2 == 0) cout << "\n";
    }
    cout << right << "\n====================================================\n";
}

// HTML পেজের জন্য data.js ফাইল জেনারেট করার ফাংশন
void exportDataForHTML(int warehouse, int totalParcels, int delivered, int totalTrips, 
                       double dailyDistance, double dailyRevenue, 
                       Parcel parcels[], const vector<TripLog>& tripLogs) {
    ofstream out("data.js");
    out << "const DELIVERY_DATA = {\n";
    out << "  warehouse: " << warehouse << ",\n";
    out << "  capacity: " << CAPACITY << ",\n";
    out << "  places: [";
    for (int i = 0; i < V; i++) {
        out << "\"" << place[i] << "\"" << (i + 1 < V ? ", " : "");
    }
    out << "],\n";

    out << "  roads: [\n";
    for (int i = 0; i < roadCount; i++) {
        out << "    { id: " << i << ", u: " << roads[i].u << ", v: " << roads[i].v 
            << ", dist: " << roads[i].distance << ", closed: " << (roads[i].closed ? "true" : "false") << " }"
            << (i + 1 < roadCount ? ",\n" : "\n");
    }
    out << "  ],\n";

    out << "  parcels: [\n";
    for (int i = 0; i < totalParcels; i++) {
        out << "    { id: \"" << parcels[i].id << "\", dest: " << parcels[i].destination 
            << ", weight: " << parcels[i].weight << ", priority: \"" << parcels[i].priority << "\""
            << ", revenue: " << parcels[i].revenue << ", reachable: " << (parcels[i].reachable ? "true" : "false")
            << ", delivered: " << (parcels[i].delivered ? "true" : "false") << " }"
            << (i + 1 < totalParcels ? ",\n" : "\n");
    }
    out << "  ],\n";

    out << "  trips: [\n";
    for (size_t t = 0; t < tripLogs.size(); t++) {
        out << "    {\n";
        out << "      tripNo: " << tripLogs[t].tripNo << ",\n";
        out << "      loadWeight: " << tripLogs[t].loadWeight << ",\n";
        out << "      totalDist: " << tripLogs[t].totalDist << ",\n";
        out << "      stops: [\n";
        for (size_t s = 0; s < tripLogs[t].stops.size(); s++) {
            const auto& st = tripLogs[t].stops[s];
            out << "        { parcelId: \"" << st.parcelId << "\", priority: \"" << st.priority 
                << "\", from: " << st.fromNode << ", to: " << st.toNode << ", dist: " << st.dist << ", path: [";
            for (size_t p = 0; p < st.path.size(); p++) {
                out << st.path[p] << (p + 1 < st.path.size() ? ", " : "");
            }
            out << "] }" << (s + 1 < tripLogs[t].stops.size() ? ",\n" : "\n");
        }
        out << "      ],\n";
        out << "      returnDist: " << tripLogs[t].returnDist << ",\n";
        out << "      returnPath: [";
        for (size_t p = 0; p < tripLogs[t].returnPath.size(); p++) {
            out << tripLogs[t].returnPath[p] << (p + 1 < tripLogs[t].returnPath.size() ? ", " : "");
        }
        out << "]\n    }" << (t + 1 < tripLogs.size() ? ",\n" : "\n");
    }
    out << "  ],\n";

    out << "  report: {\n";
    out << "    totalParcels: " << totalParcels << ",\n";
    out << "    delivered: " << delivered << ",\n";
    out << "    unreachable: " << (totalParcels - delivered) << ",\n";
    out << "    totalTrips: " << totalTrips << ",\n";
    out << "    dailyDistance: " << fixed << setprecision(1) << dailyDistance << ",\n";
    out << "    dailyRevenue: " << (int)round(dailyRevenue) << "\n";
    out << "  }\n";
    out << "};\n";
    out.close();
}

int main() {
    buildMap();

    char choice;
    cout << "Do you want to see the Road List before closing roads? (y/n): ";
    cin >> choice;
    if (choice == 'y' || choice == 'Y') showRoadList();

    int closedCount;
    cout << "\nNumber of closed roads: ";
    cin >> closedCount;

    for (int i = 0; i < closedCount; i++) {
        int closedID;
        cout << "Enter closed road ID #" << (i + 1) << " (0 to " << roadCount - 1 << "): ";
        cin >> closedID;

        if (closedID >= 0 && closedID < roadCount) {
            roads[closedID].closed = true;
            cout << "-> Closed: " << place[roads[closedID].u] << " <-> " << place[roads[closedID].v] << "\n";
        } else {
            cout << "-> Invalid road ID. Skipped.\n";
        }
    }

    prepareGraph();

    const int warehouse = 30;
    cout << "\nAutomatically selected warehouse: " << place[warehouse] << "\n";

    showLocationList();

    int n;
    cout << "\nNumber of parcels today: ";
    cin >> n;

    if (n < 1 || n > MAX_PARCELS) {
        cout << "Parcel count must be between 1 and " << MAX_PARCELS << ".\n";
        return 0;
    }

    Parcel parcels[MAX_PARCELS];

    for (int i = 0; i < n; i++) {
        cout << "\n--- Parcel #" << (i + 1) << " ---\n";
        cout << "Destination vertex (0-43): ";
        cin >> parcels[i].destination;

        cout << "Weight (1-8 kg): ";
        cin >> parcels[i].weight;

        cout << "Priority (U=Urgent, N=Normal): ";
        cin >> parcels[i].priority;
        parcels[i].priority = toupper(parcels[i].priority);

        if (parcels[i].destination < 0 || parcels[i].destination >= V ||
            parcels[i].weight < 1 || parcels[i].weight > 8 ||
            (parcels[i].priority != 'U' && parcels[i].priority != 'N')) {
            cout << "Invalid parcel information.\n";
            return 0;
        }

        parcels[i].id = string("DHK-") + parcels[i].priority + to_string(1001 + i);
        cout << "-> Auto-generated Parcel ID: " << parcels[i].id << "\n";

        parcels[i].fromWarehouse = shortest[warehouse][parcels[i].destination];
        parcels[i].revenue = 100 + parcels[i].fromWarehouse * 20;
        if (parcels[i].priority == 'U') parcels[i].revenue += 150;

        parcels[i].delivered = false;
        parcels[i].reachable = true;
    }

    cout << "\n____________ BFS CONNECTIVITY ____________\n";
    for (int i = 0; i < n; i++) {
        parcels[i].reachable = bfsReachable(warehouse, parcels[i].destination);
        cout << "Parcel " << parcels[i].id << " (" << place[parcels[i].destination] << "): ";
        cout << (parcels[i].reachable ? "Reachable.\n" : "Not reachable (Route blocked).\n");
    }
    cout << "________________________________________\n";

    int trips = 0;
    int delivered = 0;
    double dailyDistance = 0;
    double dailyRevenue = 0;
    vector<TripLog> tripLogs;

    while (true) {
        Parcel pending[MAX_PARCELS];
        int pendingCount = 0;

        for (int i = 0; i < n; i++) {
            if (!parcels[i].delivered && parcels[i].reachable) {
                pending[pendingCount++] = parcels[i];
            }
        }

        if (pendingCount == 0) break;

        mergeSort(pending, 0, pendingCount - 1);

        bool selected[MAX_PARCELS];
        knapsack(pending, pendingCount, selected);

        Parcel loaded[MAX_PARCELS];
        int loadedCount = 0;
        int loadWeight = 0;

        for (int i = 0; i < pendingCount; i++) {
            if (selected[i]) {
                loaded[loadedCount++] = pending[i];
                loadWeight += pending[i].weight;
            }
        }

        if (loadedCount == 0) break;

        trips++;
        TripLog currentTrip;
        currentTrip.tripNo = trips;
        currentTrip.loadWeight = loadWeight;

        cout << "\n_______________ TRIP " << trips << " _______________\n";
        cout << "Vehicle capacity: " << CAPACITY << " kg\n";
        cout << "Loaded weight: " << loadWeight << " kg\n";

        int current = warehouse;
        double tripDistance = 0;

        for (int priorityGroup = 0; priorityGroup < 2; priorityGroup++) {
            bool hasParcelInGroup = false;
            for (int i = 0; i < loadedCount; i++) {
                if (priorityGroup == 0 && loaded[i].priority == 'U') hasParcelInGroup = true;
                if (priorityGroup == 1 && loaded[i].priority == 'N') hasParcelInGroup = true;
            }
            if (!hasParcelInGroup) continue;

            if (priorityGroup == 0) cout << "\n____________ URGENT DELIVERIES ____________\n";
            else cout << "\n____________ NORMAL DELIVERIES _____________\n";

            bool handled[MAX_PARCELS] = {false};

            for (int count = 0; count < loadedCount; count++) {
                int best = -1;
                for (int i = 0; i < loadedCount; i++) {
                    if (handled[i]) continue;
                    if (priorityGroup == 0 && loaded[i].priority != 'U') continue;
                    if (priorityGroup == 1 && loaded[i].priority != 'N') continue;

                    if (best == -1 || shortest[current][loaded[i].destination] < shortest[current][loaded[best].destination]) {
                        best = i;
                    }
                }

                if (best == -1) break;

                Parcel p = loaded[best];
                handled[best] = true;

                cout << "Parcel " << p.id << " destination: " << place[p.destination] << "\n";
                cout << "Route: ";
                printRoute(current, p.destination);
                cout << "Distance: " << fixed << setprecision(1) << shortest[current][p.destination] << " km\n\n";

                StopLog sLog;
                sLog.parcelId = p.id;
                sLog.priority = p.priority;
                sLog.fromNode = current;
                sLog.toNode = p.destination;
                sLog.dist = shortest[current][p.destination];
                sLog.path = getPathNodes(current, p.destination);
                currentTrip.stops.push_back(sLog);

                tripDistance += shortest[current][p.destination];
                current = p.destination;
                dailyRevenue += p.revenue;
                delivered++;

                for (int j = 0; j < n; j++) {
                    if (parcels[j].id == p.id) parcels[j].delivered = true;
                }
            }
        }

        cout << "Return route: ";
        printRoute(current, warehouse);
        cout << "Return distance: " << fixed << setprecision(1) << shortest[current][warehouse] << " km\n";

        currentTrip.returnPath = getPathNodes(current, warehouse);
        currentTrip.returnDist = shortest[current][warehouse];

        tripDistance += shortest[current][warehouse];
        currentTrip.totalDist = tripDistance;
        dailyDistance += tripDistance;

        tripLogs.push_back(currentTrip);

        cout << "Trip distance including return: " << tripDistance << " km\n";
        cout << "Trip completed.\n";
    }

    cout << "\n______________ DAILY REPORT ______________\n";
    cout << "Warehouse: " << place[warehouse] << "\n";
    cout << "Total parcels: " << n << "\n";
    cout << "Delivered: " << delivered << "\n";
    cout << "Pending/unreachable: " << n - delivered << "\n";
    cout << "Total trips: " << trips << "\n";
    cout << "Total distance (including return): " << fixed << setprecision(1) << dailyDistance << " km\n";
    cout << "Estimated total revenue: " << (int)round(dailyRevenue) << " BDT\n";

    // HTML ভিজ্যুয়ালাইজেশনের জন্য ডাটা সেভ করা হচ্ছে
    exportDataForHTML(warehouse, n, delivered, trips, dailyDistance, dailyRevenue, parcels, tripLogs);
    cout << "\n[SUCCESS] Visualization data exported to 'data.js'. Open 'map.html' in your browser!\n";

    return 0;
}