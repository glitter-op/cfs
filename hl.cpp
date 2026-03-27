#include <iostream>
#include <vector>
#include <cmath>
#include <string>
using namespace std;

// Convert text to numbers
vector<int> text_to_numbers(string text) {
    vector<int> nums;
    for (char c : text) {
        nums.push_back(toupper(c) - 65);
    }
    return nums;
}

// Convert numbers to text
string numbers_to_text(vector<int> nums) {
    string result = "";
    for (int n : nums) {
        result += char((n % 26) + 65);
    }
    return result;
}

// Modular inverse
int mod_inverse(int a) {
    a = a % 26;
    for (int i = 1; i < 26; i++) {
        if ((a * i) % 26 == 1) return i;
    }
    return -1;
}

// Determinant (only for 2x2 matrix)
int determinant(vector<vector<int>> K) {
    return K[0][0] * K[1][1] - K[0][1] * K[1][0];
}

// GCD
int gcd(int a, int b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

// Check invertibility
bool is_valid(vector<vector<int>> K) {
    int det = determinant(K);
    return gcd(det, 26) == 1;
}

// Inverse matrix mod 26 (only 2x2)
vector<vector<int>> matrix_inverse(vector<vector<int>> K) {
    int det = determinant(K);
    det = (det % 26 + 26) % 26;

    int det_inv = mod_inverse(det);
    if (det_inv == -1) return {};

    vector<vector<int>> adj(2, vector<int>(2));

    // adjugate matrix
    adj[0][0] = K[1][1];
    adj[0][1] = -K[0][1];
    adj[1][0] = -K[1][0];
    adj[1][1] = K[0][0];

    // mod 26 and multiply by det_inv
    vector<vector<int>> inv(2, vector<int>(2));
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            inv[i][j] = (det_inv * ((adj[i][j] % 26 + 26) % 26)) % 26;
        }
    }

    return inv;
}

// Encrypt
string encrypt(string text, vector<vector<int>> K) {
    int n = K.size();

    // remove spaces & uppercase
    string clean = "";
    for (char c : text) {
        if (c != ' ') clean += toupper(c);
    }

    while (clean.length() % n != 0) {
        clean += 'X';
    }

    vector<int> nums = text_to_numbers(clean);
    vector<int> result;

    for (int i = 0; i < nums.size(); i += n) {
        vector<int> block(n);
        for (int j = 0; j < n; j++) block[j] = nums[i + j];

        vector<int> cipher(n, 0);
        for (int r = 0; r < n; r++) {
            for (int c = 0; c < n; c++) {
                cipher[r] += K[r][c] * block[c];
            }
            cipher[r] %= 26;
        }

        result.insert(result.end(), cipher.begin(), cipher.end());
    }

    return numbers_to_text(result);
}

// Decrypt
string decrypt(string text, vector<vector<int>> K) {
    vector<vector<int>> invK = matrix_inverse(K);
    if (invK.empty()) return "Invalid key matrix!";

    int n = K.size();
    vector<int> nums = text_to_numbers(text);
    vector<int> result;

    for (int i = 0; i < nums.size(); i += n) {
        vector<int> block(n);
        for (int j = 0; j < n; j++) block[j] = nums[i + j];

        vector<int> plain(n, 0);
        for (int r = 0; r < n; r++) {
            for (int c = 0; c < n; c++) {
                plain[r] += invK[r][c] * block[c];
            }
            plain[r] = (plain[r] % 26 + 26) % 26;
        }

        result.insert(result.end(), plain.begin(), plain.end());
    }

    return numbers_to_text(result);
}

// MAIN
int main() {
    vector<vector<int>> K = {
        {3, 3},
        {2, 5}
    };

    string text;
    cout << "Enter plaintext: ";
    cin >> text;

    if (!is_valid(K)) {
        cout << "Invalid key matrix!" << endl;
    } else {
        string enc = encrypt(text, K);
        cout << "Encrypted: " << enc << endl;

        string dec = decrypt(enc, K);
        cout << "Decrypted: " << dec << endl;
    }

    return 0;
}