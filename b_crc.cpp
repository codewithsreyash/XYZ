#include <iostream>
#include <string>
using namespace std;

// CRC (Cyclic Redundancy Check)
int main() {
    string data, gen, code, received;

    cout << "Enter data bits: ";
    cin >> data;
    cout << "Enter generator bits: ";
    cin >> gen;

    // Generator must be at least 2 bits and start and end with 1
    if (gen.size() < 2 || gen[0] != '1' || gen.back() != '1') {
        cout << "Enter a valid generator.\n";
        return 0;
    }

    // Append (generator length - 1) zeros to the data
    string temp = data + string(gen.size() - 1, '0');

    // Modulo-2 (XOR) division
    for (int i = 0; i <= (int)temp.size() - (int)gen.size(); i++) {
        if (temp[i] == '1') {
            for (int j = 0; j < (int)gen.size(); j++)
                temp[i + j] = (temp[i + j] == gen[j]) ? '0' : '1';
        }
    }

    // Remainder = last (generator length - 1) bits
    string rem = temp.substr(temp.size() - gen.size() + 1);
    code = data + rem;

    cout << "CRC code: " << code << endl;
    cout << "Enter received code: ";
    cin >> received;

    if (received.size() != code.size()) {
        cout << "Invalid code length.\n";
        return 0;
    }

    // Receiver divides the received code by the same generator
    temp = received;

    for (int i = 0; i <= (int)temp.size() - (int)gen.size(); i++) {
        if (temp[i] == '1') {
            for (int j = 0; j < (int)gen.size(); j++)
                temp[i + j] = (temp[i + j] == gen[j]) ? '0' : '1';
        }
    }

    // If remainder is non-zero, an error occurred
    bool error = false;
    for (int i = temp.size() - gen.size() + 1; i < (int)temp.size(); i++)
        if (temp[i] == '1')
            error = true;

    if (error)
        cout << "Error detected by CRC.\n";
    else
        cout << "No error detected by CRC.\n";

    return 0;
}
