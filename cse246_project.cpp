#include <bits/stdc++.h>
using namespace std;

const int V = 46;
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
    "Jatrabari", "DU", "Keraniganj", "Sadarghat",
    "Bijoy Sarani", "Jahangir Gate"
};

void addRoad(int u, int v, double d) {
    if (roadCount >= MAX_ROADS) {
        return;
    }
    roads[roadCount].u = u;
    roads[roadCount].v = v;
    roads[roadCount].distance = d;
    roads[roadCount].closed = false;
    roadCount++;
}

void buildMap() {
    addRoad(0,1,3.3);   addRoad(0,8,10.5);  addRoad(1,2,2.6);   addRoad(2,3,1.5);
    addRoad(3,5,4.5);   addRoad(3,20,1.1);  addRoad(3,4,4.4);   addRoad(4,5,3.9);
    addRoad(4,6,1.4);   addRoad(4,7,1.8);   addRoad(4,31,1.5);  addRoad(5,9,1.8);
    addRoad(6,23,1.6);  addRoad(6,21,1.5);  addRoad(7,13,3.5);  addRoad(7,23,1.5);
    addRoad(7,31,2.0);  addRoad(7,33,2.3);  addRoad(8,9,2.2);   addRoad(8,10,2.3);  
    addRoad(8,11,2.5);  addRoad(9,10,3.2);  addRoad(10,11,2.5); addRoad(10,13,3.8); 
    addRoad(11,12,1.8); addRoad(12,14,1.8); addRoad(12,15,0.9); addRoad(14,16,4.5);
    addRoad(15,16,1.8); addRoad(15,17,1.1); addRoad(16,17,1.5); addRoad(16,18,1.6); 
    addRoad(13,16,2.6); addRoad(13,17,1.7); addRoad(17,18,1.8); addRoad(17,19,1.8); 
    addRoad(18,19,1.8); addRoad(18,30,1.5); addRoad(30,32,2.4); addRoad(42,43,4.5);
    addRoad(19,30,2.5); addRoad(19,24,1.2); addRoad(44,45,1.1); addRoad(45,7,0.9);
    addRoad(20,21,1.9); addRoad(21,22,2.1); addRoad(22,23,1.2); addRoad(22,25,1.4);
    addRoad(25,26,1.4); addRoad(25,27,1.8); addRoad(25,28,1.8); addRoad(25,29,2.3);
    addRoad(28,29,0.9); addRoad(28,36,1.2); addRoad(28,38,2.2); addRoad(29,31,1.0);
    addRoad(29,36,0.9); addRoad(13,30,3.0); addRoad(24,30,2.3); addRoad(30,31,2.2); 
    addRoad(30,33,1.5); addRoad(30,44,1.1); addRoad(44,13,1.6); addRoad(44,33,1.0);
    addRoad(23,31,2.0); addRoad(24,34,1.2); addRoad(24,32,1.2); addRoad(31,32,2.2);
    addRoad(31,37,1.0); addRoad(33,31,1.8); addRoad(32,36,0.8); addRoad(32,37,2.2);
    addRoad(32,41,1.8); addRoad(32,40,2.2); addRoad(34,35,1.3); addRoad(35,43,3.5);
    addRoad(36,37,1.2); addRoad(36,40,1.2); addRoad(37,38,2.2); addRoad(37,40,1.0);
    addRoad(37,43,2.5); addRoad(38,40,1.0); addRoad(39,40,3.5); addRoad(39,43,4.2);
    addRoad(40,41,2.2); addRoad(40,42,3.5); addRoad(41,43,2.5); 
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
        if (roads[i].closed == true) {
            continue;
        }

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
        if (u == target) {
            return true;
        }

        for (int v = 0; v < V; v++) {
            if (adjacency[u][v] == true && visited[v] == false) {
                visited[v] = true;
                q[rear++] = v;
            }
        }
    }
    return false;
}

void printRoute(int from, int to) {
    if (nextVertex[from][to] == -1) {
        cout << "No route available\n";
        return;
    }
    int cur = from;
    cout << place[cur];
    int steps = 0;
    while (cur != to && steps < V) {
        cur = nextVertex[cur][to];
        cout << " -> " << place[cur];
        steps++;
    }
    cout << "\n";
}

bool parcelBefore(Parcel a, Parcel b) {
    if (a.priority != b.priority) {
        return a.priority == 'U';
    }
    if (a.fromWarehouse != b.fromWarehouse) {
        return a.fromWarehouse < b.fromWarehouse;
    }
    return a.id < b.id;
}

void merge(Parcel a[], int low, int mid, int high) {
    Parcel temp[MAX_PARCELS];
    int i = low, j = mid + 1, k = low;

    while (i <= mid && j <= high) {
        if (parcelBefore(a[i], a[j])) {
            temp[k++] = a[i++];
        } else {
            temp[k++] = a[j++];
        }
    }

    while (i <= mid) temp[k++] = a[i++];
    while (j <= high) temp[k++] = a[j++];

    for (i = low; i <= high; i++) {
        a[i] = temp[i];
    }
}

void mergeSort(Parcel a[], int low, int high) {
    if (low >= high) return;
    int mid = (low + high) / 2;
    mergeSort(a, low, mid);
    mergeSort(a, mid + 1, high);
    merge(a, low, mid, high);
}

void knapsack(Parcel pending[], int n, bool selected[]) {
    int dp[MAX_PARCELS + 1][CAPACITY + 1] = {0};

    for (int i = 1; i <= n; i++) {
        int weight = pending[i - 1].weight;
        int value = (int)round(pending[i - 1].revenue);

        if (pending[i - 1].priority == 'U') {
            value += 10000;
        }

        for (int c = 0; c <= CAPACITY; c++) {
            dp[i][c] = dp[i - 1][c];
            if (weight <= c) {
                if (dp[i - 1][c - weight] + value > dp[i][c]) {
                    dp[i][c] = dp[i - 1][c - weight] + value;
                }
            }
        }
    }

    for (int i = 0; i < n; i++) {
        selected[i] = false;
    }

    int c = CAPACITY;
    for (int i = n; i >= 1; i--) {
        if (dp[i][c] != dp[i - 1][c]) {
            selected[i - 1] = true;
            c -= pending[i - 1].weight;
        }
    }
}

void showRoadList() {
    cout << "\n================ AVAILABLE ROADS (0-" << roadCount - 1 << ") ================\n";
    for (int i = 0; i < roadCount; i++) {
        cout << setw(2) << i << ": " << place[roads[i].u] << " <-> " << place[roads[i].v]
             << " (" << roads[i].distance << " km)"
             << (roads[i].closed ? " [CLOSED]" : "") << "\n";
    }
    cout << "=======================================================\n";
}

void showLocationList() {
    cout << "\n============== DHAKA LOCATIONS (0-" << V - 1 << ") ==============\n";
    for (int i = 0; i < V; i++) {
        cout << setw(2) << i << ": " << left << setw(20) << place[i];
        if ((i + 1) % 2 == 0) cout << "\n";
    }
    cout << right << "\n====================================================\n";
}

void deliverParcels(Parcel parcels[], int n, int warehouse) {
    if (n == 0) {
        cout << "\nNo parcels in queue. Add parcels first.\n";
        return;
    }

    prepareGraph();

    cout << "\n____________ BFS CONNECTIVITY ____________\n";
    for (int i = 0; i < n; i++) {
        parcels[i].delivered = false;
        parcels[i].reachable = bfsReachable(warehouse, parcels[i].destination);
        parcels[i].fromWarehouse = shortest[warehouse][parcels[i].destination];
        parcels[i].revenue = 100 + parcels[i].fromWarehouse * 20;
        if (parcels[i].priority == 'U') {
            parcels[i].revenue += 150;
        }

        cout << "Parcel " << parcels[i].id << " (" << place[parcels[i].destination] << "): ";
        if (parcels[i].reachable) {
            cout << "Reachable.\n";
        } else {
            cout << "Not reachable (Route blocked).\n";
        }
    }
    cout << "________________________________________\n";

    int trips = 0;
    int delivered = 0;
    double dailyDistance = 0;
    double dailyRevenue = 0;

    while (true) {
        Parcel pending[MAX_PARCELS];
        int pendingCount = 0;

        for (int i = 0; i < n; i++) {
            if (parcels[i].delivered == false && parcels[i].reachable == true) {
                pending[pendingCount++] = parcels[i];
            }
        }

        if (pendingCount == 0) {
            break;
        }

        mergeSort(pending, 0, pendingCount - 1);

        bool selected[MAX_PARCELS];
        knapsack(pending, pendingCount, selected);

        Parcel loaded[MAX_PARCELS];
        int loadedCount = 0;
        int loadWeight = 0;

        for (int i = 0; i < pendingCount; i++) {
            if (selected[i] == true) {
                loaded[loadedCount++] = pending[i];
                loadWeight += pending[i].weight;
            }
        }

        if (loadedCount == 0) {
            cout << "No parcel fits in vehicle. Delivery stopped.\n";
            break;
        }

        trips++;

        cout << "\n_______________ TRIP " << trips << " _______________\n";
        cout << "Vehicle capacity: " << CAPACITY << " kg\n";
        cout << "Loaded weight: " << loadWeight << " kg\n";

        int current = warehouse;
        double tripDistance = 0;

        for (int priorityGroup = 0; priorityGroup < 2; priorityGroup++) {
            if (priorityGroup == 0) {
                cout << "\n____________ URGENT DELIVERIES ____________\n";
            } else {
                cout << "\n____________ NORMAL DELIVERIES _____________\n";
            }

            bool handled[MAX_PARCELS] = {false};

            for (int count = 0; count < loadedCount; count++) {
                int best = -1;

                for (int i = 0; i < loadedCount; i++) {
                    if (handled[i] == true) continue;
                    if (priorityGroup == 0 && loaded[i].priority != 'U') continue;
                    if (priorityGroup == 1 && loaded[i].priority != 'N') continue;

                    if (best == -1 || shortest[current][loaded[i].destination] < shortest[current][loaded[best].destination]) {
                        best = i;
                    }
                }

                if (best == -1) {
                    break;
                }

                Parcel p = loaded[best];
                handled[best] = true;

                cout << "Parcel " << p.id << " destination: " << place[p.destination] << "\n";
                cout << "Route: ";
                printRoute(current, p.destination);

                cout << "Distance: " << fixed << setprecision(1) << shortest[current][p.destination] << " km\n\n";

                tripDistance += shortest[current][p.destination];
                current = p.destination;
                dailyRevenue += p.revenue;
                delivered++;

                for (int j = 0; j < n; j++) {
                    if (parcels[j].id == p.id) {
                        parcels[j].delivered = true;
                    }
                }
            }
        }

        cout << "Return route: ";
        printRoute(current, warehouse);

        cout << "Return distance: " << fixed << setprecision(1) << shortest[current][warehouse] << " km\n";

        tripDistance += shortest[current][warehouse];
        dailyDistance += tripDistance;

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
}

int main() {
    buildMap();

    const int warehouse = 30;
    Parcel parcels[MAX_PARCELS];
    int n = 0;
    int idCounter = 1001;
    int choice;

    while (true) {
        cout << "\n______________ DHAKA COURIER SYSTEM ______________\n";
        cout << "Warehouse: " << place[warehouse] << " (30)\n";
        cout << "1. Show Dhaka Locations (0-" << V - 1 << ")\n";
        cout << "2. Show Available Roads (0-" << roadCount - 1 << ")\n";
        cout << "3. Block / Unblock a Road\n";
        cout << "4. Add New Parcel\n";
        cout << "5. View Parcel Queue (" << n << ")\n";
        cout << "6. Clear Parcel Queue\n";
        cout << "7. Start Parcel Delivery\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Enter a number.\n";
            continue;
        }

        switch (choice) {
            case 1:
                showLocationList();
                break;

            case 2:
                showRoadList();
                break;

            case 3: {
                int roadID;
                cout << "Enter road ID (0 to " << roadCount - 1 << "): ";
                cin >> roadID;

                if (roadID >= 0 && roadID < roadCount) {
                    roads[roadID].closed = !roads[roadID].closed;
                    cout << "-> " << place[roads[roadID].u] << " <-> " << place[roads[roadID].v]
                         << " is now " << (roads[roadID].closed ? "CLOSED.\n" : "OPEN.\n");
                } else {
                    cout << "-> Invalid road ID.\n";
                }
                break;
            }

            case 4: {
                if (n >= MAX_PARCELS) {
                    cout << "Parcel queue is full.\n";
                    break;
                }

                int dest, weight;
                char prio;

                cout << "Destination vertex (0-" << V - 1 << ", excluding 30): ";
                cin >> dest;

                cout << "Weight (1-8 kg): ";
                cin >> weight;

                cout << "Priority (U=Urgent, N=Normal): ";
                cin >> prio;
                prio = toupper(prio);

                if (dest < 0 || dest >= V || dest == warehouse ||
                    weight < 1 || weight > 8 ||
                    (prio != 'U' && prio != 'N')) {
                    cout << "Invalid parcel information.\n";
                    break;
                }

                parcels[n].destination = dest;
                parcels[n].weight = weight;
                parcels[n].priority = prio;
                parcels[n].id = string("DHK-") + prio + to_string(idCounter++);
                parcels[n].delivered = false;
                parcels[n].reachable = true;

                cout << "-> Auto-generated Parcel ID: " << parcels[n].id << "\n";
                n++;
                break;
            }

            case 5:
                if (n == 0) {
                    cout << "\nParcel queue is empty.\n";
                } else {
                    cout << "\n______________ PARCEL QUEUE ______________\n";
                    for (int i = 0; i < n; i++) {
                        cout << (i + 1) << ". " << parcels[i].id << " -> "
                             << place[parcels[i].destination] << " (" << parcels[i].destination << ") | "
                             << parcels[i].weight << " kg | Priority: " << parcels[i].priority << "\n";
                    }
                    cout << "__________________________________________\n";
                }
                break;

            case 6:
                n = 0;
                idCounter = 1001;
                cout << "Parcel queue cleared.\n";
                break;

            case 7:
                deliverParcels(parcels, n, warehouse);
                break;

            case 0:
                cout << "Exiting...\n";
                return 0;

            default:
                cout << "Invalid choice. Try again.\n";
        }
    }

    return 0;
}