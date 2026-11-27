#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int n, windowSize, lost;
    cout << "Enter number of frames: ";
    cin >> n;
    cout << "Enter window size: ";
    cin >> windowSize;
    cout << "Enter frame number to lose once (0 for no loss): ";
    cin >> lost;
    bool lossDone = false;

    for (int base = 1; base <= n; base += windowSize) {
        int end = min(base + windowSize - 1, n);

        cout << "\nSending frames: ";
        for (int j = base; j <= end; j++) cout << j << " ";
        cout << "\nAcknowledgements received:\n";

        for (int j = base; j <= end; j++) {
            if (!lossDone && j == lost) {
                lossDone = true;
                cout << "Frame " << j << " LOST! (NAK / timeout)" << endl;
            } else {
                cout << "ACK for Frame " << j << endl;
            }
        }
        if (lossDone && lost >= base && lost <= end) {
            cout << "Retransmitting only Frame " << lost << endl;
            cout << "ACK for Frame " << lost << endl;
        }
    }
    cout << "\nAll frames transmitted successfully.\n";
    return 0;
}
