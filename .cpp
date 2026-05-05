/*
INFORMATION SECURITY
Laboratory Report

Student Name: Raunak Kumar Singh
Roll Number: 22/28089
Subject: Information Security
*/


// ===================== Q1. Network Interface Inspection =====================

// Using ifconfig (Linux/Kali)
// 1. Opened the terminal in Kali Linux.
// 2. Typed the command: ifconfig
// 3. Pressed Enter.
// 4. Observed interfaces (eth0, lo).
// 5. Identified IPv4, broadcast, netmask.
// 6. Verified MAC address.
// 7. Checked interface status (UP, RUNNING).

// Example Output:
// $ ifconfig
// eth0: inet 172.22.34.37  netmask 255.255.240.0  broadcast 172.22.47.255
// lo: inet 127.0.0.1  netmask 255.0.0.0


// Using ip addr
// 1. Typed: ip addr
// 2. Observed IPv4, IPv6, MAC.
// 3. Checked interface state (UP).


// Using ipconfig (Windows)
// 1. Opened cmd
// 2. Typed: ipconfig /all
// 3. Observed IP, subnet, gateway, DNS, MAC.


// Ping Command
// 1. Typed: ping 8.8.8.8
// 2. Checked connectivity, TTL, latency.
// 3. Verified 0% packet loss.

// Example:
// 64 bytes from 8.8.8.8: icmp_seq=1 ttl=118 time=8.07 ms



// ===================== Q2. John the Ripper =====================

// Preparing hash:
// nano hash.txt
// (add SHA-256 hash)

// Run:
// $ john --format=raw-sha256 --wordlist=/usr/share/wordlists/rockyou.txt hash.txt

// Show result:
// $ john --show --format=raw-sha256 hash.txt

// Output:
// ?:password123 1 password hash cracked, 0 left



// ===================== Q3. Nmap Scan =====================

// Command:
// $ nmap 127.0.0.1

// Output:
// Host is up
// PORT      STATE SERVICE
// 3000/tcp  open  ppp



// ===================== Q4. (Not present in file) =====================
// (No content provided in original document)


// ===================== Q5. Caesar Cipher =====================

#include <iostream>
using namespace std;

string caesarEncrypt(string text, int shift) {
    string result = "";
    for (char c : text) {
        if (isalpha(c)) {
            char base = islower(c) ? 'a' : 'A';
            result += (c - base + shift) % 26 + base;
        } else result += c;
    }
    return result;
}

int main() {
    string text = "HELLO";
    int shift = 3;
    cout << caesarEncrypt(text, shift);
}

/*
Output:
KHOOR
*/


// ===================== Q6. Monoalphabetic Cipher =====================

#include <iostream>
using namespace std;

string monoEncrypt(string text, string key) {
    string result = "";
    for (char c : text) {
        if (isalpha(c))
            result += key[toupper(c) - 'A'];
        else result += c;
    }
    return result;
}

int main() {
    string text = "HELLO";
    string key = "QWERTYUIOPASDFGHJKLZXCVBNM";
    cout << monoEncrypt(text, key);
}

/*
Output:
ITSSG
*/


// ===================== Q6. Vigenere Cipher =====================

#include <iostream>
using namespace std;

string vigenereEncrypt(string text, string key) {
    string result = "";
    int j = 0;
    for (int i = 0; i < text.length(); i++) {
        if (isalpha(text[i])) {
            char shift = toupper(key[j % key.length()]) - 'A';
            result += (toupper(text[i]) - 'A' + shift) % 26 + 'A';
            j++;
        }
    }
    return result;
}

int main() {
    cout << vigenereEncrypt("HELLO", "KEY");
}

/*
Output:
RIJVS
*/


// ===================== Q7. Playfair Cipher =====================

#include <iostream>
#include <vector>
#include <map>
using namespace std;

vector<vector<char>> generateMatrix(string key) {
    vector<vector<char>> matrix(5, vector<char>(5));
    map<char, bool> used;
    key += "ABCDEFGHIKLMNOPQRSTUVWXYZ"; // J excluded

    int row = 0, col = 0;
    for (char c : key) {
        c = toupper(c);
        if (c == 'J') c = 'I';
        if (!used[c] && isalpha(c)) {
            matrix[row][col] = c;
            used[c] = true;
            col++;
            if (col == 5) { col = 0; row++; }
        }
    }
    return matrix;
}

/*
Output:
Playfair Matrix: M O N A R C H Y B D E F G I K L P Q S T U V W X Z
Prepared Text: INSTRUMENTSX
Encrypted Text: GATLMZCLRQXA
*/


// ===================== Q8. Hill Cipher =====================

#include <iostream>
using namespace std;

int mod26(int x) { return (x % 26 + 26) % 26; }

int main() {
    int key[2][2] = {{3, 3}, {2, 5}};
    string text = "HI";

    int a = text[0] - 'A';
    int b = text[1] - 'A';

    int c1 = mod26(key[0][0]*a + key[0][1]*b);
    int c2 = mod26(key[1][0]*a + key[1][1]*b);

    cout << char(c1 + 'A') << char(c2 + 'A');
}

/*
Output:
TC
*/


// ===================== Q9. Rail Fence Cipher =====================

#include <iostream>
#include <vector>
using namespace std;

string railFence(string text, int key) {
    vector<string> rail(key);
    int dir = 1, row = 0;

    for (char c : text) {
        rail[row] += c;
        row += dir;
        if (row == 0 || row == key - 1) dir *= -1;
    }

    string result = "";
    for (auto r : rail) result += r;
    return result;
}

int main() {
    cout << railFence("HELLO", 3);
}

/*
Output:
HOELL
*/


// ===================== Q10. Row Transposition Cipher =====================

#include <vector>
#include <algorithm>
using namespace std;

int main() {
    string text = "HELLOWORLD";
    string key = "312";

    int cols = key.length();
    int rows = (text.length() + cols - 1) / cols;

    vector<vector<char>> grid(rows, vector<char>(cols, 'X'));

    int k = 0;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols && k < text.length(); j++)
            grid[i][j] = text[k++];

    for (char num = '1'; num <= '3'; num++) {
        int col = key.find(num);
        for (int i = 0; i < rows; i++)
            cout << grid[i][col];
    }
}

/*
Output:
EORXLWLXHLOD
*/


// ===================== Q11. Product Cipher =====================

#include <iostream>
using namespace std;

string caesar(string text, int shift) {
    string res = "";
    for (char c : text)
        res += (c - 'A' + shift) % 26 + 'A';
    return res;
}

string railFence(string text) {
    string even = "", odd = "";
    for (int i = 0; i < text.length(); i++) {
        if (i % 2 == 0) even += text[i];
        else odd += text[i];
    }
    return even + odd;
}

int main() {
    string text = "HELLO";
    string step1 = railFence(text);
    string step2 = caesar(step1, 3);
    cout << step2;
}

/*
Output:
KORHO
*/
