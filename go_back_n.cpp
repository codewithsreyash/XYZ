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

    int base = 1;
    while (base <= n) {
        int end = min(base + windowSize - 1, n);

        cout << "\nSending frames: ";
        for (int j = base; j <= end; j++) cout << j << " ";
        cout << endl;

        if (!lossDone && lost >= base && lost <= end) {
            lossDone = true;
            for (int j = base; j < lost; j++)
                cout << "ACK for Frame " << j << endl;
            cout << "Frame " << lost << " LOST!" << endl;
            if (lost < end)
                cout << "Receiver discards out-of-order frames "
                     << lost + 1 << " to " << end << endl;
            cout << "Timeout! Go back and retransmit from Frame "
                 << lost << endl;
            base = lost;
        } else {
            cout << "Acknowledgement received for frames "
                 << base << " to " << end << endl;
            base = end + 1;
        }
    }
    cout << "\nAll frames transmitted successfully.\n";
    return 0;
}
