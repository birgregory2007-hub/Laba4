#include <iostream>
#include <vector>
#include <iomanip>
#include <string>
#include <locale>

using namespace std;

int main() {
    setlocale(LC_ALL, "rus");
    string key;
    int N, maxVal;

    cout << "Введите ключ: ";
    cin >> key;
    cout << "Введите N: ";
    cin >> N;
    cout << "Введите maxVal: ";
    cin >> maxVal;

    vector<int> S(256);
    for (int i = 0; i < 256; i++) S[i] = i;

    for (int i = 0, j = 0; i < 256; i++) {
        j = (j + S[i] + (unsigned char)key[i % key.size()]) % 256;
        swap(S[i], S[j]);
    }

    cout << "\nСгенерированные байты:\n";
    for (int k = 0, i = 0, j = 0; k < N; k++) {
        i = (i + 1) % 256;
        j = (j + S[i]) % 256;
        swap(S[i], S[j]);
        int byte = S[(S[i] + S[j]) % 256];
        cout << setw(4) << byte << (k % 10 == 9 ? "\n" : "");
    }

    for (int i = 0; i < 256; i++) S[i] = i;
    for (int i = 0, j = 0; i < 256; i++) {
        j = (j + S[i] + (unsigned char)key[i % key.size()]) % 256;
        swap(S[i], S[j]);
    }

    cout << "\nЧисла [0, " << maxVal << "]:\n";
    for (int k = 0, i = 0, j = 0; k < N; k++) {
        unsigned int val = 0;
        for (int b = 0; b < 4; b++) {
            i = (i + 1) % 256;
            j = (j + S[i]) % 256;
            swap(S[i], S[j]);
            val = (val << 8) | S[(S[i] + S[j]) % 256];
        }
        cout << setw(5) << (val % (maxVal + 1)) << (k % 10 == 9 ? "\n" : "");
    }

    return 0;
}
