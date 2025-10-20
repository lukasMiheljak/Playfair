#include <string>
#include <sstream>
#include <fstream>
#include <iostream>
#include <vector>
using namespace std;

ofstream out;

string inputText(const string &pot) {
    ifstream input(pot);
    stringstream sstream;

    if (!input.is_open()) {
        return string();
    }

    sstream << input.rdbuf();
    return sstream.str();
}

vector<vector<char>> playfairPrepare(string& key) {
    vector<char> Chars = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'K', 'L', 'M',
            'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z'};

    for (int i = 0; i < key.length(); i++) {
        for (int j = i + 1; j < key.length();) {
            if (key[i] == key[j]) {
                key.erase(j, 1);
            } else {
                ++j;
            }
        }
    }

    for (int i = 0; i < key.length(); i++) {
        for (int j = 0; j < Chars.size(); j++) {
            if (Chars[j] == key[i]) {
                swap(Chars[j], Chars[i]);
            }
        }
    }

    for (size_t i = key.length(); i < Chars.size(); i++) {
        for (size_t j = key.length(); j < Chars.size() - 1; j++) {
            if (Chars[j] > Chars[j + 1]) swap(Chars[j], Chars[j+1]);
        }
    }

    vector matrix(5, vector<char>(5));

    for(int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            matrix[i][j] = (Chars[i * 5 + j]);
        }
    }

    for(int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            cout << matrix[i][j] << " ";
        }
        cout << endl;
    }

    return matrix;
}

string playfairEncode(string& text, string& key) {
    vector<vector<char>> matrix = playfairPrepare(key);
    string codedText;

    for (int i = 0; i < text.length(); i += 2) {
        if (text[i] == text[i + 1] && i + 1 < text.length()) {
            text[i + 1] = 'X';
        }
    }
    if (text.length() % 2 != 0) {
        text += 'X';
    }

    char A, B;
    int x1, y1, x2, y2;

    for (int l = 0; l < text.length(); l += 2) {
        A = text[l];
        B = text[l + 1];

        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {
                if (matrix[i][j] == A) {
                    x1 = i;
                    y1 = j;
                }
            }
        }
        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {
                if (matrix[i][j] == B) {
                    x2 = i;
                    y2 = j;
                }
            }
        }

        if (x1 != x2 && y1 != y2) {
            A = matrix[x1][y2];
            B = matrix[x2][y1];
        } else if (x1 == x2) {
            A = matrix[x1][(y1 + 1) % 5];
            B = matrix[x2][(y2 + 1) % 5];
        } else if (y1 == y2) {
            A = matrix[(x1 + 1) % 5][y1];
            B = matrix[(x2 + 1) % 5][y2];
        }

        codedText += A;
        codedText += B;
    }

    return codedText;
}

string playfairDecode(string& text, string& key) {
    vector<vector<char>> matrix = playfairPrepare(key);
    string decodedText;

    char A, B;
    int x1, y1, x2, y2;

    for (int l = 0; l < text.length(); l += 2) {
        A = text[l];
        B = text[l + 1];

        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {
                if (matrix[i][j] == A) {
                    x1 = i;
                    y1 = j;
                }
            }
        }
        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {
                if (matrix[i][j] == B) {
                    x2 = i;
                    y2 = j;
                }
            }
        }

        if (x1 != x2 && y1 != y2) {
            A = matrix[x1][y2];
            B = matrix[x2][y1];
        } else if (x1 == x2) {
            A = matrix[x1][(y1 + 4) % 5];
            B = matrix[x2][(y2 + 4) % 5];
        } else if (y1 == y2) {
            A = matrix[(x1 + 4) % 5][y1];
            B = matrix[(x2 + 4) % 5][y2];
        }

        decodedText += A;
        decodedText += B;
    }

    return decodedText;
}

void outputEncodedCode(string& code) {
    ofstream file("out_e.txt");

    if (file.is_open()) {
        file << code;
        file.close();
    }
}

void outputDecodedCode(string& code) {
    ofstream file("out_d.txt");

    if(file.is_open()) {
        file << code;
        file.close();
    }
}

int main(int argc, const char *const argv[]) {
    if (argc != 4) return -1;

    string mode = argv[1];
    string key = argv[2];
    for (int i = 0; i < key.length(); i++) {
        if (isblank(key[i])) {
            key.erase(i,1);
            i--;
            continue;
        }

        key[i] = toupper(key[i]);
        if (key[i] == 'J') {
            key[i] = 'I';
        }
    }
    string text = inputText(argv[3]);
    for (int i = 0; i < text.length(); i++) {
        if (isblank(text[i])) {
            text.erase(i,1);
            i--;
            continue;
        }

        if (text[i] == 'J') text[i] = 'I';

        text[i] = toupper(text[i]);
    }

    if (mode == "e") {
        string EncodedText = playfairEncode(text, key);
        outputEncodedCode(EncodedText);

        cout << EncodedText << endl;
    } else if (mode == "d") {
        string DecodedText = playfairDecode(text, key);
        outputDecodedCode(DecodedText);

        cout << DecodedText << endl;
    }

    return 0;
}
