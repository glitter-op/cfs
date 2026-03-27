#include <iostream>
#include <string>
#include <cctype>
using namespace std;

// Modular inverse
int mod_inverse(int a) {
    for (int i = 0; i < 26; i++) {
        if ((a * i) % 26 == 1) {
            return i;
        }
    }
    return -1;
}

// GCD
int gcd(int a, int b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

// Encrypt
string encrypt(string text, int a, int b) {
    string result = "";

    for (char ch : text) {
        if (isupper(ch)) {
            int p = ch - 'A';
            int c = (a * p + b) % 26;
            result += char(c + 'A');
        }
        else if (islower(ch)) {
            int p = ch - 'a';
            int c = (a * p + b) % 26;
            result += char(c + 'a');
        }
        else {
            result += ch;
        }
    }

    return result;
}

// Decrypt
string decrypt(string text, int a, int b) {
    string result = "";
    int a_inv = mod_inverse(a);

    for (char ch : text) {
        if (isupper(ch)) {
            int c = ch - 'A';
            int p = ((c - b) * a_inv) % 26;
            if (p < 0) p += 26;
            result += char(p + 'A');
        }
        else if (islower(ch)) {
            int c = ch - 'a';
            int p = ((c - b) * a_inv) % 26;
            if (p < 0) p += 26;
            result += char(p + 'a');
        }
        else {
            result += ch;
        }
    }

    return result;
}

// MAIN
int main() {
    string text;
    int a, b;

    cout << "Enter the message: ";
    getline(cin, text);

    cout << "Enter first key (a): ";
    cin >> a;

    cout << "Enter second key (b): ";
    cin >> b;

    if (gcd(a, 26) != 1) {
        cout << "Invalid key! 'a' must be coprime to 26." << endl;
    } 
    else {
        string enc = encrypt(text, a, b);
        cout << "Encrypted message: " << enc << endl;

        string dec = decrypt(enc, a, b);
        cout << "Decrypted message: " << dec << endl;
    }

    return 0;
}