#include <iostream>
#include <vector>
#include <set>
#include <string>
using namespace std;

vector<vector<char>> generate_matrix(string key) {
    // convert to uppercase & replace J with I
    for (char &ch : key) {
        ch = toupper(ch);
        if (ch == 'J') ch = 'I';
    }

    vector<char> matrix;
    set<char> used;

    for (char ch : key) {
        if (isalpha(ch) && used.find(ch) == used.end()) {
            matrix.push_back(ch);
            used.insert(ch);
        }
    }

    string alphabet = "ABCDEFGHIKLMNOPQRSTUVWXYZ"; // J excluded
    for (char ch : alphabet) {
        if (used.find(ch) == used.end()) {
            matrix.push_back(ch);
            used.insert(ch);
        }
    }

    vector<vector<char>> result(5, vector<char>(5));
    for (int i = 0; i < 25; i++) {
        result[i / 5][i % 5] = matrix[i];
    }

    return result;
}

pair<int, int> find_position(vector<vector<char>> &matrix, char ch) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (matrix[i][j] == ch) {
                return {i, j};
            }
        }
    }
    return {-1, -1};
}

string prepare_text(string text) {
    // uppercase + replace J with I
    for (char &ch : text) {
        ch = toupper(ch);
        if (ch == 'J') ch = 'I';
    }

    string result = "";
    int i = 0;

    while (i < text.length()) {
        if (i + 1 < text.length() && text[i] != text[i + 1]) {
            result += text[i];
            result += text[i + 1];
            i += 2;
        } else {
            result += text[i];
            result += 'X';
            i += 1;
        }
    }

    if (result.length() % 2 != 0) {
        result += 'X';
    }

    return result;
}

string encrypt(string text, vector<vector<char>> &matrix) {
    text = prepare_text(text);
    string result = "";

    for (int i = 0; i < text.length(); i += 2) {
        char a = text[i], b = text[i + 1];

        auto [r1, c1] = find_position(matrix, a);
        auto [r2, c2] = find_position(matrix, b);

        if (r1 == r2) { // same row
            result += matrix[r1][(c1 + 1) % 5];
            result += matrix[r1][(c2 + 1) % 5];
        } 
        else if (c1 == c2) { // same column
            result += matrix[(r1 + 1) % 5][c1];
            result += matrix[(r2 + 1) % 5][c2];
        } 
        else { // rectangle
            result += matrix[r1][c2];
            result += matrix[r2][c1];
        }
    }

    return result;
}

string decrypt(string text, vector<vector<char>> &matrix) {
    string result = "";

    for (int i = 0; i < text.length(); i += 2) {
        char a = text[i], b = text[i + 1];

        auto [r1, c1] = find_position(matrix, a);
        auto [r2, c2] = find_position(matrix, b);

        if (r1 == r2) { // same row
            result += matrix[r1][(c1 - 1 + 5) % 5];
            result += matrix[r2][(c2 - 1 + 5) % 5];
        } 
        else if (c1 == c2) { // same column
            result += matrix[(r1 - 1 + 5) % 5][c1];
            result += matrix[(r2 - 1 + 5) % 5][c2];
        } 
        else { // rectangle
            result += matrix[r1][c2];
            result += matrix[r2][c1];
        }
    }

    return result;
}

int main() {
    string key;
    cout << "Enter keyword: ";
    cin >> key;

    vector<vector<char>> matrix = generate_matrix(key);

    cout << "\nMatrix:\n";
    for (auto &row : matrix) {
        for (char ch : row) {
            cout << ch << " ";
        }
        cout << endl;
    }

    string text;
    cout << "Enter text: ";
    cin >> text;

    string enc = encrypt(text, matrix);
    cout << "Encrypted: " << enc << endl;

    string dec = decrypt(enc, matrix);
    cout << "Decrypted: " << dec << endl;

    return 0;
}