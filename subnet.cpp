#include <iostream>
#include <string>
#include <sstream>
#include <cstdint>
#include <cstdlib>
using namespace std;

// Convert IPv4 address to a 32-bit integer
uint32_t ipToInt(string ip) {
    stringstream ss(ip);
    string part;
    uint32_t address = 0;

    for (int i = 0; i < 4; i++) {
        if (!getline(ss, part, '.'))
            return 0;

        int octet = stoi(part);

        if (octet < 0 || octet > 255)
            return 0;

        address = (address << 8) | octet;
    }
    return address;
}

// Convert 32-bit integer to IPv4 address
string intToIp(uint32_t address) {
    return to_string((address >> 24) & 255) + "." +
           to_string((address >> 16) & 255) + "." +
           to_string((address >> 8) & 255) + "." +
           to_string(address & 255);
}

// Generate subnet mask from CIDR prefix
uint32_t getMask(int prefix) {
    if (prefix == 0)
        return 0;

    return 0xFFFFFFFF << (32 - prefix);
}

int main() {
    string ip;
    int prefix;

    cout << "========================================\n";
    cout << "           SUBNET CALCULATOR\n";
    cout << "========================================\n";

    cout << "Enter IPv4 address: ";
    cin >> ip;

    cout << "Enter CIDR prefix (0-32): ";
    cin >> prefix;

    if (prefix < 0 || prefix > 32) {
        cout << "Invalid CIDR prefix!\n";
        return 0;
    }

    uint32_t address = ipToInt(ip);
    uint32_t mask = getMask(prefix);

    uint32_t network = address & mask;
    uint32_t broadcast = network | (~mask);

    uint64_t totalAddresses = 1ULL << (32 - prefix);
    uint64_t usableHosts;

    if (prefix <= 30)
        usableHosts = totalAddresses - 2;
    else
        usableHosts = totalAddresses;

    cout << "\n---------- SUBNET DETAILS ----------\n";
    cout << "IP Address       : " << ip << endl;
    cout << "Subnet Mask      : " << intToIp(mask) << endl;
    cout << "Network Address  : " << intToIp(network) << endl;
    cout << "Broadcast Address: " << intToIp(broadcast) << endl;

    if (prefix <= 30) {
        cout << "First Host       : " << intToIp(network + 1) << endl;
        cout << "Last Host        : " << intToIp(broadcast - 1) << endl;
    } else {
        cout << "First Host       : Not applicable\n";
        cout << "Last Host        : Not applicable\n";
    }

    cout << "Total Addresses  : " << totalAddresses << endl;
    cout << "Usable Hosts     : " << usableHosts << endl;

    system("pause");
    return 0;
}
