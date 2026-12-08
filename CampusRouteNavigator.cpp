#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
#include <cstdlib>
using namespace std;

const int MAX_VERTICES = 6;

class IntQueue {
private:
    int* data;
    int capacity;
    int head;
    int tail;
    int count;
public:
    IntQueue(int cap) {
        capacity = cap;
        data = new int[capacity];
        head = 0;
        tail = 0;
        count = 0;
    }
    ~IntQueue() {
        delete[] data;
    }
    IntQueue(const IntQueue&) = delete;
    IntQueue& operator=(const IntQueue&) = delete;
    bool isEmpty() const {
        return count == 0;
    }
    bool enqueue(int value) {
        if (count == capacity) {
            return false;
        }
        data[tail] = value;
        tail = (tail + 1) % capacity;
        count++;
        return true;
    }
    int dequeue() {
        if (count == 0) {
            return -1;
        }
        int value = data[head];
        head = (head + 1) % capacity;
        count--;
        return value;
    }
};

class CampusRouteGraph {
private:
    string landmarks[MAX_VERTICES];
    int adjMatrix[MAX_VERTICES][MAX_VERTICES];
    int numVertices;
    bool validIndex(int index) const {
        return index >= 0 && index < numVertices;
    }
    void runBFS(int start, int* parent, int* dist, int* order, int& orderCount);
    int countRoutes() const;
    int degreeOf(int index) const;
public:
    CampusRouteGraph();
    void addLandmark(string name);
    void addRoute(int src, int dest);
    void displayMap();
    void displayLandmarkList();
    void checkDirectConnection(int src, int dest);
    void findFewestTransfersBFS(int start, int target);
    void viewReachableStops(int start);
    int getNumVertices() const;
};

CampusRouteGraph::CampusRouteGraph() {
    numVertices = 0;
    for (int i = 0; i < MAX_VERTICES; i++) {
        for (int j = 0; j < MAX_VERTICES; j++) {
            adjMatrix[i][j] = 0;
        }
    }
}

void CampusRouteGraph::addLandmark(string name) {
    if (numVertices >= MAX_VERTICES) {
        cout << "Cannot add more landmarks. The map is full.\n";
        return;
    }
    landmarks[numVertices] = name;
    numVertices++;
}

void CampusRouteGraph::addRoute(int src, int dest) {
    if (!validIndex(src) || !validIndex(dest)) {
        cout << "Invalid landmark selection. No route was added.\n";
        return;
    }
    if (src == dest) {
        cout << "A route must connect two different landmarks.\n";
        return;
    }
    if (adjMatrix[src][dest] == 1) {
        cout << "A direct route between " << landmarks[src] << " and " << landmarks[dest] << " already exists.\n";
        return;
    }
    adjMatrix[src][dest] = 1;
    adjMatrix[dest][src] = 1;
    cout << "Route added: " << landmarks[src] << " <-> " << landmarks[dest] << "\n";
}

int CampusRouteGraph::countRoutes() const {
    int total = 0;
    for (int i = 0; i < numVertices; i++) {
        for (int j = i + 1; j < numVertices; j++) {
            total += adjMatrix[i][j];
        }
    }
    return total;
}

int CampusRouteGraph::degreeOf(int index) const {
    int degree = 0;
    for (int j = 0; j < numVertices; j++) {
        degree += adjMatrix[index][j];
    }
    return degree;
}

void CampusRouteGraph::runBFS(int start, int* parent, int* dist, int* order, int& orderCount) {
    for (int i = 0; i < numVertices; i++) {
        parent[i] = -1;
        dist[i] = -1;
    }
    orderCount = 0;
    IntQueue queue(numVertices);
    dist[start] = 0;
    queue.enqueue(start);
    while (!queue.isEmpty()) {
        int current = queue.dequeue();
        order[orderCount] = current;
        orderCount++;
        for (int next = 0; next < numVertices; next++) {
            if (adjMatrix[current][next] == 1 && dist[next] == -1) {
                dist[next] = dist[current] + 1;
                parent[next] = current;
                queue.enqueue(next);
            }
        }
    }
}

void CampusRouteGraph::displayLandmarkList() {
    for (int i = 0; i < numVertices; i++) {
        cout << "  [" << (i + 1) << "] " << landmarks[i] << "\n";
    }
}

void CampusRouteGraph::displayMap() {
    cout << "\n=== Campus Commuter Map ===\n";
    cout << "Landmarks: " << numVertices << " | Active direct routes: " << countRoutes() << "\n\n";
    cout << "+-----+--------------------------+-------+-------------------------------------------------------+\n";
    cout << "| No. | Landmark                 | Links | Direct Jeepney Routes To                              |\n";
    cout << "+-----+--------------------------+-------+-------------------------------------------------------+\n";
    for (int i = 0; i < numVertices; i++) {
        string connections = "";
        for (int j = 0; j < numVertices; j++) {
            if (adjMatrix[i][j] == 1) {
                if (connections != "") {
                    connections += ", ";
                }
                connections += landmarks[j];
            }
        }
        if (connections == "") {
            connections = "(no active routes)";
        }
        cout << "| " << setw(3) << (i + 1) << " | " << left << setw(24) << landmarks[i]
             << " | " << right << setw(5) << degreeOf(i) << " | " << left << setw(53) << connections
             << " |\n" << right;
    }
    cout << "+-----+--------------------------+-------+-------------------------------------------------------+\n";
    cout << "\nAdjacency Matrix (1 = direct route, 0 = none)\n    ";
    for (int j = 0; j < numVertices; j++) {
        cout << setw(3) << (j + 1);
    }
    cout << "\n";
    for (int i = 0; i < numVertices; i++) {
        cout << setw(3) << (i + 1) << " ";
        for (int j = 0; j < numVertices; j++) {
            cout << setw(3) << adjMatrix[i][j];
        }
        cout << "\n";
    }
}

void CampusRouteGraph::checkDirectConnection(int src, int dest) {
    if (!validIndex(src) || !validIndex(dest)) {
        cout << "Invalid landmark selection.\n";
        return;
    }
    if (src == dest) {
        cout << "Both selections are the same landmark.\n";
        return;
    }
    if (adjMatrix[src][dest] == 1) {
        cout << "YES - " << landmarks[src] << " and " << landmarks[dest]
             << " have a direct 1-ride jeepney route (no transfers).\n";
        return;
    }

    int* parent = new int[numVertices];
    int* dist = new int[numVertices];
    int* order = new int[numVertices];
    int orderCount = 0;
    runBFS(src, parent, dist, order, orderCount);

    cout << "NO - there is no direct jeepney route between " << landmarks[src]
         << " and " << landmarks[dest] << ".\n";
    if (dist[dest] == -1) {
        cout << "These landmarks are not connected by any sequence of routes.\n";
    } else {
        cout << "They are still reachable with " << (dist[dest] - 1) << " transfer(s) ("
             << dist[dest] << " rides). Use Option 4 for the step-by-step path.\n";
    }

    delete[] parent;
    delete[] dist;
    delete[] order;
}

void CampusRouteGraph::findFewestTransfersBFS(int start, int target) {
    if (!validIndex(start) || !validIndex(target)) {
        cout << "Invalid landmark selection.\n";
        return;
    }
    if (start == target) {
        cout << "You are already at " << landmarks[start] << ". No ride needed.\n";
        return;
    }

    int* parent = new int[numVertices];
    int* dist = new int[numVertices];
    int* order = new int[numVertices];
    int orderCount = 0;
    runBFS(start, parent, dist, order, orderCount);

    if (dist[target] == -1) {
        cout << "No route exists between " << landmarks[start] << " and " << landmarks[target]
             << ". Add a connection using Option 2.\n";
    } else {
        int* path = new int[numVertices];
        int length = 0;
        for (int v = target; v != -1; v = parent[v]) {
            path[length] = v;
            length++;
        }
        int rides = length - 1;
        int transfers = rides - 1;

        cout << "\n=== Fewest-Transfer Route ===\n";
        cout << landmarks[start] << "  -->  " << landmarks[target] << "\n\n";
        int step = 1;
        for (int i = length - 1; i > 0; i--) {
            cout << "  Step " << step << ": Ride jeepney from " << landmarks[path[i]]
                 << " to " << landmarks[path[i - 1]] << "\n";
            step++;
        }
        cout << "\nFull path: ";
        for (int i = length - 1; i >= 0; i--) {
            cout << landmarks[path[i]];
            if (i > 0) {
                cout << " -> ";
            }
        }
        cout << "\nTotal rides: " << rides << " | Transfers: " << transfers << "\n";
        if (transfers > 0) {
            cout << "Transfer point(s): ";
            for (int i = length - 2; i >= 1; i--) {
                cout << landmarks[path[i]];
                if (i > 1) {
                    cout << ", ";
                }
            }
            cout << "\n";
        } else {
            cout << "Direct ride - no transfer needed.\n";
        }
        cout << "BFS visit order until target found: ";
        for (int i = 0; i < orderCount; i++) {
            cout << landmarks[order[i]];
            if (order[i] == target) {
                break;
            }
            cout << " -> ";
        }
        cout << "\n";
        delete[] path;
    }

    delete[] parent;
    delete[] dist;
    delete[] order;
}

void CampusRouteGraph::viewReachableStops(int start) {
    if (!validIndex(start)) {
        cout << "Invalid starting landmark.\n";
        return;
    }

    int* parent = new int[numVertices];
    int* dist = new int[numVertices];
    int* order = new int[numVertices];
    int orderCount = 0;
    runBFS(start, parent, dist, order, orderCount);

    cout << "\n=== Stops Reachable From " << landmarks[start] << " (BFS Discovery Order) ===\n";
    for (int i = 1; i < orderCount; i++) {
        int stop = order[i];
        string transferText = to_string(dist[stop] - 1) + (dist[stop] == 2 ? " transfer" : " transfers");
        cout << "  " << i << ". " << left << setw(24) << landmarks[stop] << right
             << dist[stop] << (dist[stop] == 1 ? " ride  " : " rides ")
             << left << setw(13) << transferText << right
             << " via " << landmarks[parent[stop]] << "\n";
    }
    if (orderCount == 1) {
        cout << "  No other stops are reachable from here.\n";
    }
    cout << "\nReachable: " << (orderCount - 1) << " of " << (numVertices - 1) << " other landmarks.\n";
    if (orderCount < numVertices) {
        cout << "Not reachable: ";
        bool first = true;
        for (int i = 0; i < numVertices; i++) {
            if (dist[i] == -1) {
                if (!first) {
                    cout << ", ";
                }
                cout << landmarks[i];
                first = false;
            }
        }
        cout << "\n";
    }

    delete[] parent;
    delete[] dist;
    delete[] order;
}

int CampusRouteGraph::getNumVertices() const {
    return numVertices;
}

int readInt(const string& prompt, int low, int high) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (value >= low && value <= high) {
                return value;
            }
            cout << "Please enter a number from " << low << " to " << high << ".\n";
        } else {
            if (cin.eof()) {
                cout << "\nInput closed. Exiting program.\n";
                exit(0);
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Numbers only, please.\n";
        }
    }
}

int selectLandmark(CampusRouteGraph& graph, const string& label) {
    cout << "\n" << label << "\n";
    graph.displayLandmarkList();
    return readInt("Enter landmark number: ", 1, graph.getNumVertices()) - 1;
}

void pauseScreen() {
    string line;
    cout << "\nPress Enter to return to the menu...";
    if (!getline(cin, line)) {
        cout << "\nInput closed. Exiting program.\n";
        exit(0);
    }
}

void displayBanner() {
    cout << "\n==============================================================\n";
    cout << "     CHMSU CAMPUS & JEEPNEY ROUTE NAVIGATOR - BACOLOD CITY\n";
    cout << "==============================================================\n";
}

void displayMenu() {
    cout << "\n------------------------ COMMUTER MENU -----------------------\n";
    cout << " 1. Display Campus Commuter Map\n";
    cout << " 2. Add Route Connection\n";
    cout << " 3. Check Direct Route\n";
    cout << " 4. Find Fewest-Transfer Route (BFS)\n";
    cout << " 5. View All Reachable Stops from CHMSU Alijis (BFS Walk)\n";
    cout << " 0. Exit\n";
    cout << "--------------------------------------------------------------\n";
}

void loadDefaultMap(CampusRouteGraph& graph) {
    graph.addLandmark("CHMSU Alijis");
    graph.addLandmark("Libertad Market");
    graph.addLandmark("Bacolod Public Plaza");
    graph.addLandmark("Shopping Center");
    graph.addLandmark("Bata Terminal");
    graph.addLandmark("Mandalagan Terminal");

    graph.addRoute(0, 4);
    graph.addRoute(0, 3);
    graph.addRoute(4, 1);
    graph.addRoute(1, 2);
    graph.addRoute(3, 2);
    graph.addRoute(2, 5);
}

int main() {
    CampusRouteGraph graph;
    cout << "Loading default campus map...\n";
    loadDefaultMap(graph);

    displayBanner();

    int choice;
    do {
        displayMenu();
        choice = readInt("Enter your choice (0-5): ", 0, 5);

        switch (choice) {
            case 1:
                graph.displayMap();
                pauseScreen();
                break;
            case 2: {
                int a = selectLandmark(graph, "Select the FIRST landmark of the new route:");
                int b = selectLandmark(graph, "Select the SECOND landmark of the new route:");
                graph.addRoute(a, b);
                pauseScreen();
                break;
            }
            case 3: {
                int a = selectLandmark(graph, "Select the FIRST landmark:");
                int b = selectLandmark(graph, "Select the SECOND landmark:");
                graph.checkDirectConnection(a, b);
                pauseScreen();
                break;
            }
            case 4: {
                int a = selectLandmark(graph, "Select your START landmark:");
                int b = selectLandmark(graph, "Select your DESTINATION landmark:");
                graph.findFewestTransfersBFS(a, b);
                pauseScreen();
                break;
            }
            case 5:
                graph.viewReachableStops(0);
                pauseScreen();
                break;
            case 0:
                cout << "\nSalamat! Safe travels around Bacolod City.\n";
                break;
        }
    } while (choice != 0);

    return 0;
}
