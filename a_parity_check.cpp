#include <iostream>
#include <string>
using namespace std;

// Parity Check (even parity)
int main() {
    string data, received;
    int count = 0;

    cout << "Enter data bits: ";
    cin >> data;

    // Count the number of 1s in the data
    for (char bit : data)
        if (bit == '1')
            count++;

    // Even parity: parity bit makes total number of 1s even
    char parity = (count % 2 == 0) ? '0' : '1';
    string code = data + parity;

    cout << "Transmitted code: " << code << endl;
    cout << "Enter received code: ";
    cin >> received;

    // Receiver counts 1s again
    count = 0;
    for (char bit : received)
        if (bit == '1')
            count++;

    if (count % 2 == 0)
        cout << "No error detected.\n";
    else
        cout << "Error detected.\n";

    return 0;
}
