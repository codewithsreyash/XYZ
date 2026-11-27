#include <iostream>
#include <string>
using namespace std;

const int INF = 999;

int main() {
    int n, cost[10][10];

    cout << "Enter number of routers: ";
    cin >> n;
    cout << "Enter cost matrix (999 for no link):\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> cost[i][j];

    cout << "\nLink State Routing Tables:\n";
    for (int s = 0; s < n; s++) {          // Dijkstra from every router
        int d[10], vis[10] = {0};
        for (int i = 0; i < n; i++) d[i] = INF;
        d[s] = 0;

        for (int c = 0; c < n; c++) {
            int u = -1;
            for (int i = 0; i < n; i++)    // nearest unvisited node
                if (!vis[i] && (u == -1 || d[i] < d[u])) u = i;
            vis[u] = 1;
            for (int v = 0; v < n; v++)    // relax edges
                if (cost[u][v] != INF && d[u] + cost[u][v] < d[v])
                    d[v] = d[u] + cost[u][v];
        }

        cout << "\nRouter " << s + 1 << ":\nDest\tCost\n";
        for (int j = 0; j < n; j++)
            cout << j + 1 << "\t" << (d[j] >= INF ? "Unreachable" : to_string(d[j])) << "\n";
    }
    return 0;
}
