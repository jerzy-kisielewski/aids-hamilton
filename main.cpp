#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <stack>
#include <ctime>
#include <fstream>

using namespace std;
using namespace chrono;

template<typename Func>
long long measure(Func f) {
    auto start = high_resolution_clock::now();
    f();
    auto end = high_resolution_clock::now();
    return duration_cast<microseconds>(start - end).count();
}

class Graph {
    int n;
    vector<vector<int>> adjMatrix;

public:
    Graph(int vertices) : n(vertices) {
        adjMatrix.resize(n, vector<int>(n, 0));
    }

    void addEdge(int u, int v) {
        if (u != v && !adjMatrix[u][v]) {
            adjMatrix[u][v] = 1;
            adjMatrix[v][u] = 1;
        }
    }

    void removeEdge(int u, int v) {
        adjMatrix[u][v] = 0;
        adjMatrix[v][u] = 0;
    }

    bool hasEdge(int u, int v) {
        return adjMatrix[u][v];
    }

    int degree(int v) {
        int deg = 0;
        for (int i = 0; i < n; i++)
            deg += adjMatrix[v][i];
        return deg;
    }

    int edgeCount() {
        int cnt = 0;
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++)
                cnt += adjMatrix[i][j];
        return cnt;
    }

    int maxEdges() {
        return n * (n - 1) / 2;
    }

    void display() {
        cout << "\nMacierz sasiedztwa:\n";
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++)
                cout << adjMatrix[i][j] << " ";
            cout << endl;
        }
    }

    void generateHamiltonGraph(double saturationPercent) {
        vector<int> vertices(n);
        for (int i = 0; i < n; i++)
            vertices[i] = i;

        random_device rd;
        mt19937 g(rd());

        shuffle(vertices.begin(), vertices.end(), g);

        for (int i = 0; i < n; i++) {
            int u = vertices[i];
            int v = vertices[(i + 1) % n];
            addEdge(u, v);
        }

        int targetEdges = (saturationPercent / 100.0) * maxEdges();

        uniform_int_distribution<> dist(0, n - 1);

        while (edgeCount() + 3 <= targetEdges) {
            int a = dist(g);
            int b = dist(g);
            int c = dist(g);

            if (a == b || b == c || a == c)
                continue;

            if (!hasEdge(a, b) &&
                !hasEdge(b, c) &&
                !hasEdge(c, a)) {

                addEdge(a, b);
                addEdge(b, c);
                addEdge(c, a);
            }
        }
    }

    void generateNonHamiltonGraph50() {
        generateHamiltonGraph(50);

        int isolated = 0;

        for (int i = 0; i < n; i++) {
            if (adjMatrix[isolated][i]) {
                removeEdge(isolated, i);
            }
        }
    }

    bool isEulerian() {
        for (int i = 0; i < n; i++) {
            if (degree(i) % 2 != 0)
                return false;
        }
        return true;
    }

    void findEulerCycle(bool print = true) {
        if (!isEulerian()) {
            cout << "\nGraf nie jest eulerowski.\n";
            return;
        }

        vector<vector<int>> temp = adjMatrix;

        stack<int> currPath;
        vector<int> circuit;

        currPath.push(0);
        int currV = 0;

        while (!currPath.empty()) {

            bool hasEdgeFlag = false;

            for (int i = 0; i < n; i++) {
                if (temp[currV][i]) {

                    currPath.push(currV);

                    temp[currV][i] = 0;
                    temp[i][currV] = 0;

                    currV = i;
                    hasEdgeFlag = true;
                    break;
                }
            }

            if (!hasEdgeFlag) {
                circuit.push_back(currV);
                currV = currPath.top();
                currPath.pop();
            }
        }

        if (print) {
            cout << "\nCykl Eulera:\n";

            for (int i = circuit.size() - 1; i >= 0; i--)
                cout << circuit[i] << " ";
            cout << endl;
        }
    }

    bool isSafe(int v, vector<int>& path, int pos) {

        if (!adjMatrix[path[pos - 1]][v])
            return false;

        for (int i = 0; i < pos; i++) {
            if (path[i] == v)
                return false;
        }

        return true;
    }

    bool hamiltonUtil(vector<int>& path, int pos) {

        if (pos == n) {
            return adjMatrix[path[pos - 1]][path[0]];
        }

        for (int v = 1; v < n; v++) {

            if (isSafe(v, path, pos)) {

                path[pos] = v;

                if (hamiltonUtil(path, pos + 1))
                    return true;

                path[pos] = -1;
            }
        }

        return false;
    }

    void findHamiltonCycle(bool print = true) {

        vector<int> path(n, -1);

        path[0] = 0;

        if (!hamiltonUtil(path, 1)) {
            cout << "\nBrak cyklu Hamiltona.\n";
            return;
        }

        if (print) {
            cout << "\nCykl Hamiltona:\n";

            for (int i = 0; i < n; i++)
                cout << path[i] << " ";

            cout << path[0] << endl;
        }
    }
};

void testing();

int main() {

    srand(time(0));

    int n;
    cout << "Podaj liczbe wierzcholkow: ";
    cin >> n;

    Graph g(n);

    int option;

    do {
        cout << "\n===== MENU =====\n";
        cout << "1. Generuj graf Hamiltonowski 30%\n";
        cout << "2. Generuj graf Hamiltonowski 70%\n";
        cout << "3. Generuj graf nie-Hamiltonowski 50%\n";
        cout << "4. Wyswietl graf\n";
        cout << "5. Znajdz cykl Eulera\n";
        cout << "6. Znajdz cykl Hamiltona\n";
        cout << "7. Testuj\n";
        cout << "0. Wyjscie\n";
        cout << "Wybor: ";
        cin >> option;

        switch (option) {

        case 1:
            g = Graph(n);
            g.generateHamiltonGraph(30);
            cout << "Wygenerowano graf 30%\n";
            break;

        case 2:
            g = Graph(n);
            g.generateHamiltonGraph(70);
            cout << "Wygenerowano graf 70%\n";
            break;

        case 3:
            g = Graph(n);
            g.generateNonHamiltonGraph50();
            cout << "Wygenerowano graf nie-Hamiltonowski 50%\n";
            break;

        case 4:
            g.display();
            break;

        case 5:
            g.findEulerCycle();
            break;

        case 6:
            g.findHamiltonCycle();
            break;

        case 7:
            testing();
            break;
        case 0:
            break;

        default:
            cout << "Bledna opcja\n";
        }

    } while (option != 0);

    return 0;
}

void testing() {
    ofstream file("times.txt");
    for (int n = 5; n <= 20; n += 1) {
        Graph g30(n);
        g30.generateHamiltonGraph(30);

        long long euler30 = measure([&]() {
            g30.findEulerCycle(false);
        });

        long long hamilton30 = measure([&]() {
            g30.findHamiltonCycle(false);
        });

        file << n << " 30 "
             << euler30 << " "
             << hamilton30 << "\n";
        Graph g70(n);
        g70.generateHamiltonGraph(70);

        long long euler70 = measure([&]() {
            g70.findEulerCycle(false);
        });

        long long hamilton70 = measure([&]() {
            g70.findHamiltonCycle(false);
        });

        file << n << " 70 "
             << euler70 << " "
             << hamilton70 << "\n";
    }
    file.close();
}
void testingNonHamilton() {

    ofstream file("non_hamilton.txt");

    file << "n hamilton_time\n";

    for (int n = 5; n <= 30; n += 1) {

        Graph g(n);

        g.generateNonHamiltonGraph50();

        long long time = measure([&]() {
            g.findHamiltonCycle(false);
        });

        file << n << " "
             << time << "\n";
    }

    file.close();
}