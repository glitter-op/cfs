#include <iostream>
#include <string>
#include <cctype>
using namespace std;

// Encrypt
string encrypt(string text, int key) {
    string result = "";

    for (char ch : text) {
        if (isupper(ch)) {
            result += char((ch - 'A' + key) % 26 + 'A');
        }
        else if (islower(ch)) {
            result += char((ch - 'a' + key) % 26 + 'a');
        }
        else {
            result += ch;
        }
    }

    return result;
}

// Decrypt
string decrypt(string text, int key) {
    string result = "";

    for (char ch : text) {
        if (isupper(ch)) {
            int val = (ch - 'A' - key) % 26;
            if (val < 0) val += 26;
            result += char(val + 'A');
        }
        else if (islower(ch)) {
            int val = (ch - 'a' - key) % 26;
            if (val < 0) val += 26;
            result += char(val + 'a');
        }
        else {
            result += ch;
        }
    }

    return result;
}

int main() {
    int choice;

    while (true) {
        cout << "\n1) Encrypt\n2) Decrypt\n3) Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        cin.ignore(); // clear newline

        if (choice == 1) {
            string text;
            int key;

            cout << "Enter message: ";
            getline(cin, text);

            cout << "Enter key: ";
            cin >> key;

            cout << "Encrypted message: " << encrypt(text, key) << endl;
        }
        else if (choice == 2) {
            string text;
            int key;

            cout << "Enter encrypted message: ";
            getline(cin, text);

            cout << "Enter key: ";
            cin >> key;

            cout << "Decrypted message: " << decrypt(text, key) << endl;
        }
        else if (choice == 3) {
            break;
        }
        else {
            cout << "INVALID CHOICE!!" << endl;
        }
    }

    return 0;
}