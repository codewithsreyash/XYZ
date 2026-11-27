#include <iostream>
#include <string>
using namespace std;

// Hamming Code (7,4)
// Bit layout (1-indexed): p1 p2 d1 p4 d2 d3 d4
int main() {
    int b[8] = {0};
    string data, received;

    cout << "Enter 4 data bits: ";
    cin >> data;

    if (data.size() != 4 || data.find_first_not_of("01") != string::npos) {
        cout << "Enter exactly 4 binary bits.\n";
        return 0;
    }

    // Place data bits at positions 3, 5, 6, 7
    b[3] = data[0] - '0';
    b[5] = data[1] - '0';
    b[6] = data[2] - '0';
    b[7] = data[3] - '0';

    // Calculate parity bits at positions 1, 2, 4
    b[1] = b[3] ^ b[5] ^ b[7];
    b[2] = b[3] ^ b[6] ^ b[7];
    b[4] = b[5] ^ b[6] ^ b[7];

    cout << "Hamming code: ";
    for (int i = 1; i <= 7; i++)
        cout << b[i];
    cout << endl;

    cout << "Enter received 7 bits: ";
    cin >> received;

    if (received.size() != 7 ||
        received.find_first_not_of("01") != string::npos) {
        cout << "Enter exactly 7 binary bits.\n";
        return 0;
    }

    for (int i = 1; i <= 7; i++)
        b[i] = received[i - 1] - '0';

    // Recompute parity checks (syndrome bits)
    int s1 = b[1] ^ b[3] ^ b[5] ^ b[7];
    int s2 = b[2] ^ b[3] ^ b[6] ^ b[7];
    int s4 = b[4] ^ b[5] ^ b[6] ^ b[7];

    // Syndrome value = position of the erroneous bit
    int error = s1 + 2 * s2 + 4 * s4;

    if (error == 0) {
        cout << "No error detected.\n";
    } else {
        cout << "Error at bit position: " << error << endl;
        b[error] = 1 - b[error];   // flip the wrong bit

        cout << "Corrected code: ";
        for (int i = 1; i <= 7; i++)
            cout << b[i];
        cout << endl;
    }

    cout << "Original data: "
         << b[3] << b[5] << b[6] << b[7] << endl;

    return 0;
}
