#include <iostream>
using namespace std;

int main() {
    int n, lost;
    cout << "Enter number of frames: ";
    cin >> n;
    cout << "Enter frame number to lose once (0 for no loss): ";
    cin >> lost;
    bool lossDone = false;

    for (int i = 1; i <= n; i++) {
        cout << "\nSending Frame " << i << endl;
        if (i == lost && !lossDone) {
            lossDone = true;
            cout << "Frame " << i << " LOST!" << endl;
            cout << "Timeout! Retransmitting Frame " << i << endl;
        }
        cout << "Acknowledgement received for Frame " << i << endl;
    }
    cout << "\nAll frames transmitted successfully.\n";
    return 0;
}
