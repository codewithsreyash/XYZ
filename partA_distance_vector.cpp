#include <iostream>
#include <string>
using namespace std;

const int INF = 999;

int main() {
    int n, cost[10][10], d[10][10];

    cout << "Enter number of routers: ";
    cin >> n;
    cout << "Enter cost matrix (999 for no link):\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            cin >> cost[i][j];
            d[i][j] = cost[i][j];
        }

    // Bellman-Ford: D[i][j] = min(cost[i][v] + D[v][j])
    for (int r = 0; r < n - 1; r++)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                for (int v = 0; v < n; v++)
                    if (cost[i][v] + d[v][j] < d[i][j])
                        d[i][j] = cost[i][v] + d[v][j];

    cout << "\nDistance Vector Routing Tables:\n";
    for (int i = 0; i < n; i++) {
        cout << "\nRouter " << i + 1 << ":\nDest\tCost\n";
        for (int j = 0; j < n; j++)
            cout << j + 1 << "\t" << (d[i][j] >= INF ? "Unreachable" : to_string(d[i][j])) << "\n";
    }
    return 0;
}
